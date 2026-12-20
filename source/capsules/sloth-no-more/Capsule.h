#pragma once

#include "Delays.h"
#include "Freeze.h"
#include "Glide.h"
#include "Modulation.h"
#include "Parameters.h"
#include "Resets.h"
#include "Sloths.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <type_traits>
#include <utility>

// Sloth No More: Input, then Freeze, then three Delays that hear the input, the loop or both, pushed about by three Sloths (Modulation.h says which moves what), then
// Mix and a ceiling. The page is ui/index.html.
namespace capsule
{
// The window's opening size, 0.8 of the page's stage (1180 x 772): the page scales itself to fit.
inline constexpr int editorWidth = 944;
inline constexpr int editorHeight = 618;

struct Settings
{
    Freeze::Settings freeze;
    Delays::Settings delays;
    Modulation modulation;
    enum class Feed { input, both, loop };
    Feed feed = Feed::both;   // what the delays hear
    double mix = 0.5, inputDb = 0.0, loopLevel = 0.0;   // Loop: the frozen loop, straight out
    bool inputMuted = false;
    bool bypass = false, kick = false;
    std::array<bool, resets.size()> reset {};   // pressed, as in Resets.h
};

class Capsule
{
public:
    // A frozen loop sounds on with nothing coming in. An hour, not infinity: release builds use fast maths, where
    // infinity isn't safe to pass on.
    static constexpr double tailSeconds = 3600.0;
    // What is frozen isn't saved, so a project that came back frozen would loop silence. The others are held.
    static constexpr auto notSaved = [] {
        std::array<const char*, 3 + resets.size()> ids { param::freeze.id, param::kick.id, param::fine.id };
        for (std::size_t i = 0; i < resets.size(); ++i)
            ids[3 + i] = resets[i].button->id;
        return ids;
    }();
    static constexpr const params::BoolParameter* midiFine = &param::fine;

    Capsule() : Capsule (freshSeed()) {}
    explicit Capsule (std::uint32_t firstSeed) : seed (firstSeed) {}

    template <typename Get>
    static Settings read (Get&& get) noexcept
    {
        const auto number = [&] (const auto& knob) { return static_cast<double> (get (knob)); };
        const auto part = [&] (const auto& knob) { return static_cast<double> (get (knob)) / 100.0; };
        const auto isOn = [&] (const auto& button) { return get (button) >= 0.5f; };

        Settings s;
        s.freeze = { isOn (param::freeze), part (param::position), number (param::size), number (param::pitch) };
        s.delays.ms = { number (param::delay1), number (param::delay2), number (param::delay3) };
        s.delays.level = { part (param::level1), part (param::level2), part (param::level3) };
        s.delays.feedback = part (param::feedback);
        s.delays.cross = part (param::cross);
        s.delays.grit = part (param::grit);
        s.delays.width = part (param::width);
        s.delays.chain = get (param::path) >= 0.5f;
        s.modulation.on = isOn (param::sloths);
        s.modulation.speed = number (param::speed);
        s.modulation.time = { part (param::delay1Mod), part (param::delay2Mod), part (param::delay3Mod) };
        s.modulation.level = { part (param::level1Mod), part (param::level2Mod), part (param::level3Mod) };
        s.modulation.position = part (param::positionMod);
        s.modulation.size = part (param::sizeMod);
        s.modulation.pitch = part (param::pitchMod);
        s.modulation.roam = part (param::roam);
        s.mix = part (param::mix);
        s.loopLevel = part (param::loopLevel);
        s.feed = static_cast<Settings::Feed> (std::clamp (static_cast<int> (std::lround (get (param::feed))), 0, 2));
        s.inputDb = number (param::input);
        s.inputMuted = isOn (param::inputMute);
        s.bypass = isOn (param::bypass);
        s.kick = isOn (param::kick);
        for (std::size_t i = 0; i < resets.size(); ++i)
            s.reset[i] = isOn (*resets[i].button);
        return s;
    }

    void prepare (double newRate, const Settings& settings)
    {
        rate = newRate;
        sloths.start (seed);
        freeze.prepare (rate);
        // A host can prepare again while Freeze is on. At the same rate the loop is kept (Freeze.h); at a new one it is gone,
        // so Freeze waits to be pressed again rather than looping silence.
        freezeHeld = settings.freeze.on && ! freeze.isOn();
        delays.prepare (rate, settings.delays, settings.modulation.delays (sloths.signals()));
        quick = glideOver (0.015, rate);
        aim (settings);
        for (auto* glide : { &input, &fromInput, &fromLoop, &loopOut, &dry, &wet, &bypass })
            glide->jump();
        kickHeld = settings.kick;
        kickNext = false;
        resetHeld = settings.reset;
        resetNext = {};
        untilTick = 0;
    }

    // In place, stereo. Kick and the Resets are read once a block, so a MIDI tap shorter than the host's buffer can be
    // missed. A press of a button is always longer.
    void process (float* left, float* right, int samples, const Settings& settings) noexcept
    {
        if (settings.kick && ! kickHeld)
            kickNext = true;
        kickHeld = settings.kick;
        for (std::size_t i = 0; i < resets.size(); ++i)
            resetNext[i] = resetNext[i] || (settings.reset[i] && ! resetHeld[i]);
        resetHeld = settings.reset;
        aim (settings);
        auto peakLeft = 0.0f, peakRight = 0.0f, inPeakLeft = 0.0f, inPeakRight = 0.0f;
        for (int i = 0; i < samples; ++i)
        {
            if (--untilTick <= 0)
            {
                untilTick = tickSamples;
                control (settings);
            }
            // Bypass is the sound as it came, so Input doesn't touch it.
            const auto asItCame = std::array { safe (left[i]), safe (right[i]) };
            const auto gain = input.tick (quick);
            const auto inLeft = asItCame[0] * gain, inRight = asItCame[1] * gain;
            const auto live = 0.5 * (inLeft + inRight), loop = freeze.tick (live);
            const auto echoes = delays.tick (live * fromInput.tick (quick) + loop * fromLoop.tick (quick));
            const auto dryNow = dry.tick (quick), wetNow = wet.tick (quick), through = bypass.tick (quick);
            const auto heardLoop = loop * loopOut.tick (quick);
            const auto out = [&] (double in, double echo, double came) {
                return static_cast<float> (ceiling (in * dryNow + echo * wetNow + heardLoop) * (1.0 - through) + came * through);
            };
            left[i] = out (inLeft, echoes.left, asItCame[0]);
            right[i] = out (inRight, echoes.right, asItCame[1]);
            inPeakLeft = std::max (inPeakLeft, static_cast<float> (std::abs (inLeft)));
            inPeakRight = std::max (inPeakRight, static_cast<float> (std::abs (inRight)));
            peakLeft = std::max (peakLeft, std::abs (left[i]));
            peakRight = std::max (peakRight, std::abs (right[i]));
        }
        raise (shownPeaks[0], peakLeft);
        raise (shownPeaks[1], peakRight);
        raise (shownInput[0], inPeakLeft);
        raise (shownInput[1], inPeakRight);
    }

    // The knobs a Reset moves. The plugin sets them.
    template <typename Out>
    void takeMoves (Out&& out) noexcept
    {
        for (std::size_t i = 0; i < resets.size(); ++i)
            if (std::exchange (resetNext[i], false))
                for (const auto* knob : resets[i].knobs)
                    out (*knob, resets[i].target (*knob));
    }

    // For the page, from the message thread.
    template <typename Out>
    void live (Out&& out)
    {
        // The peaks since the last call: the output's, and what comes in after Input.
        const auto takePeaks = [&out] (const char* name, Values<2>& peaks) {
            const std::array now { peaks[0].exchange (0.0f, std::memory_order_relaxed), peaks[1].exchange (0.0f, std::memory_order_relaxed) };
            out (name, now);
        };
        takePeaks ("out", shownPeaks);
        takePeaks ("input", shownInput);
        const auto send = [&out] (const char* name, const auto& values) {
            std::array<float, std::tuple_size_v<std::remove_cvref_t<decltype (values)>>> now {};
            for (std::size_t i = 0; i < now.size(); ++i)
                now[i] = values[i].load (std::memory_order_relaxed);
            out (name, now);
        };
        send ("aim", shownAim);       // ms, where the sloths have taken the knobs
        send ("ms", shownMs);         // and where the delays have got to
        send ("level", shownLevel);
        send ("pan", shownPlace);
        send ("loud", shownLoud);
        send ("line", shownLine);     // ms, past which a delay breaks up
        send ("loop", shownLoop);     // Position 0 to 1, Size in seconds, Pitch in semitones
        send ("slothX", shownX);
        send ("slothY", shownY);
        send ("view", shownView);     // frozen, and where the loop begins, how long it is and its playhead, 0 to 1
        std::array<float, Freeze::columns> wave {};
        freeze.wave (wave, shownView[0].load (std::memory_order_relaxed) > 0.5f);
        out ("wave", wave);
    }

private:
    template <std::size_t size>
    using Values = std::array<std::atomic<float>, size>;

    // Different for every copy of the plugin, so two of them never move together.
    static std::uint32_t freshSeed() noexcept
    {
        static std::atomic<std::uint32_t> copies { 0 };
        const auto now = static_cast<std::uint64_t> (std::chrono::steady_clock::now().time_since_epoch().count());
        const auto mixed = (now + 0x9e3779b97f4a7c15u * (copies.fetch_add (1) + 1u)) * 0xbf58476d1ce4e5b9u;
        return static_cast<std::uint32_t> (mixed >> 32);
    }

    static double safe (float sample) noexcept
    {
        const auto value = static_cast<double> (sample);
        return isSane (value) ? std::clamp (value, -100.0, 100.0) : 0.0;
    }

    // Leaves anything under 0.7 alone, and never reaches 1.
    static double ceiling (double value) noexcept
    {
        const auto size = std::abs (value);
        return size <= 0.7 ? value : std::copysign (0.7 + 0.28 * std::tanh ((size - 0.7) / 0.28), value);
    }

    void aim (const Settings& s) noexcept
    {
        const auto angle = s.mix * std::numbers::pi / 2.0;
        // At either end the other side is exactly off.
        dry.to = s.mix >= 1.0 ? 0.0 : std::cos (angle);
        wet.to = std::sin (angle) * 1.7;
        bypass.to = s.bypass ? 1.0 : 0.0;
        input.to = s.inputMuted ? 0.0 : std::pow (10.0, s.inputDb / 20.0);
        fromInput.to = s.feed == Settings::Feed::loop ? 0.0 : 1.0;
        fromLoop.to = s.feed == Settings::Feed::input ? 0.0 : 1.0;
        loopOut.to = s.loopLevel;
    }

    void control (const Settings& s) noexcept
    {
        if (std::exchange (kickNext, false))
            sloths.kick();
        if (s.modulation.on)
            sloths.advance (static_cast<double> (tickSamples) / rate, s.modulation.speed);
        const auto& signals = sloths.signals();
        freezeHeld = freezeHeld && s.freeze.on;
        auto asked = s.freeze;
        asked.on = asked.on && ! freezeHeld;
        freeze.set (asked, s.modulation.freeze (signals));
        delays.set (s.delays, s.modulation.delays (signals));

        const auto& d = delays.show();
        for (std::size_t k = 0; k < Delays::count; ++k)
        {
            put (shownAim[k], d.aim[k]);
            put (shownMs[k], d.ms[k]);
            put (shownLevel[k], d.level[k]);
            put (shownPlace[k], d.place[k]);
            put (shownLoud[k], d.loud[k]);
            put (shownX[k], signals.x[k]);
            put (shownY[k], signals.y[k]);
        }
        put (shownLine[0], d.line);
        const auto& loop = freeze.where();
        put (shownLoop[0], loop.position);
        put (shownLoop[1], loop.length);
        put (shownLoop[2], loop.semitones);
        put (shownView[0], freeze.isOn() ? 1.0 : 0.0);
        put (shownView[1], freeze.shownBegin());
        put (shownView[2], freeze.shownLength());
        put (shownView[3], freeze.shownHead());
    }

    static void put (std::atomic<float>& shown, double value) noexcept { shown.store (static_cast<float> (value), std::memory_order_relaxed); }
    static void raise (std::atomic<float>& peak, float value) noexcept
    {
        auto now = peak.load (std::memory_order_relaxed);
        while (value > now && ! peak.compare_exchange_weak (now, value, std::memory_order_relaxed)) {}
    }

    std::uint32_t seed;
    double rate = 48000.0, quick = 0.001;
    Sloths sloths;
    Freeze freeze;
    Delays delays;
    Glide input, fromInput, fromLoop, loopOut, dry, wet, bypass;
    bool kickHeld = false, kickNext = false, freezeHeld = false;
    std::array<bool, resets.size()> resetHeld {}, resetNext {};
    int untilTick = 0;

    Values<2> shownPeaks {}, shownInput {};
    Values<3> shownAim {}, shownMs {}, shownLevel {}, shownPlace {}, shownLoud {}, shownX {}, shownY {}, shownLoop {};
    Values<4> shownView {};
    Values<1> shownLine {};
};
}
