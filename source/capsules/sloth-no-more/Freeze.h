#pragma once

#include "Glide.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <utility>
#include <cmath>
#include <cstddef>
#include <vector>

// Always recording the last four seconds. Frozen, it loops a part of them, and carries on recording, so the next freeze has what was played since.
namespace capsule
{
class Freeze
{
public:
    static constexpr double seconds = 4.0, shortest = 0.04;
    static constexpr std::size_t columns = 200;   // of the page's waveform

    struct Settings
    {
        bool on = false;
        double position = 0.0;    // where the loop starts: 0 the oldest, 1 the newest
        double length = 4.0;      // seconds
        double semitones = 0.0;
    };
    struct Moves
    {
        double position = 0.0, octaves = 0.0, semitones = 0.0;   // octaves: of the length, 1 is twice as long
    };
    // Where the sloths have taken each control.
    struct Now
    {
        double position = 0.0, length = 4.0, semitones = 0.0;
    };

    void prepare (double newRate)
    {
        // Prepared again at the same rate, by a host's buffer change or restart: what was recorded and frozen stays.
        if (std::abs (newRate - rate) < 0.5 && keep > 1)
            return;
        rate = newRate;
        keep = static_cast<std::size_t> (seconds * rate);
        // The spare half second is for copying a frozen part out before it is recorded over.
        ring.assign (keep + static_cast<std::size_t> (rate / 2.0), 0.0f);
        loop.assign (keep, 0.0f);
        at = filled = oldest = have = 0;
        copied = keep;
        on = false;
        frozen = {};
        fadeIn = glideOver (0.015, rate);
        slide = glideOver (0.03, rate);
        toBegin = 0.0;
        toLength = 1.0;
        begin = head = old = 0.0;
        length = join = fade = 1.0;
        columnLength = std::max (std::size_t { 1 }, keep / columns);
        columnIn = columnLength;
        loudest = 0.0;
        columnAt.store (0, std::memory_order_relaxed);
        for (auto* shown : { &shownTape, &shownLoop })
            for (auto& value : *shown)
                value.store (0.0f, std::memory_order_relaxed);
    }

    // Every tickSamples.
    void set (const Settings& s, const Moves& m) noexcept
    {
        const auto starting = s.on && ! on;
        if (starting)
        {
            oldest = (at + ring.size() - keep) % ring.size();
            have = std::min (filled, keep);
            copied = 0;
            const auto first = columnAt.load (std::memory_order_relaxed);
            for (std::size_t i = 0; i < columns; ++i)
                shownLoop[i].store (shownTape[(first + i) % columns].load (std::memory_order_relaxed), std::memory_order_relaxed);
        }
        on = s.on;
        frozen.to = on ? 1.0 : 0.0;

        now.position = turnBack (s.position + m.position, 0.0, 1.0);
        now.length = turnBackTime (s.length * std::exp2 (m.octaves), shortest, seconds);
        now.semitones = std::round (turnBack (s.semitones + m.semitones, -24.0, 24.0));
        step = std::exp2 (now.semitones / 12.0);

        // Position is where the loop starts, across what has been recorded, oldest on the left. Size is how long it is,
        // but it never runs past the newest sound: with Size at full, moving Position right squeezes the loop.
        const auto whole = static_cast<double> (keep), first = whole - static_cast<double> (on ? have : keep);
        const auto least = std::round (shortest * rate);
        toBegin = std::min (std::round (first + now.position * (whole - first)), whole - least);
        toLength = std::clamp (std::round (now.length * rate), least, whole - toBegin);
        if (starting)
        {
            begin = head = toBegin;
            length = toLength;
            join = joinNow (length);
            fade = 0.0;
            old = -1.0;   // nothing to fade from
        }
    }

    // Records one sample of what came in, and gives the loop's: nothing when it isn't frozen.
    double tick (double live) noexcept
    {
        record (live);
        auto looped = 0.0;
        if (on || frozen.now > 0.0001)
        {
            // The loop moves on its own and the play head carries on through the sound under it, so moving it never
            // bends the pitch. The head goes back to the start, with a crossfade, when it reaches the end or falls behind.
            begin += (toBegin - begin) * slide;
            length += (toLength - length) * slide;
            head += step;
            if (old >= 0.0)
                old += step;
            if (fade < 1.0)
                fade = std::min (1.0, fade + step / join);
            if (fade >= 1.0 && (head >= begin + length - join - step || head < begin))
            {
                old = head;
                head = begin;
                fade = 0.0;
                join = joinNow (length);
            }
            const auto angle = fade * quarterTurn;
            looped = pick (head) * std::sin (angle);
            if (fade < 1.0 && old >= 0.0)
                looped += pick (old) * std::cos (angle);
        }
        return looped * frozen.tick (fadeIn);
    }

    const Now& where() const noexcept { return now; }
    bool isOn() const noexcept { return on; }
    // As parts of the four seconds.
    double shownBegin() const noexcept { return (on ? begin : toBegin) / static_cast<double> (keep); }
    double shownLength() const noexcept { return (on ? length : toLength) / static_cast<double> (keep); }
    double shownHead() const noexcept { return head / static_cast<double> (keep); }

    // The peaks of the four seconds, oldest first, from the message thread.
    void wave (std::array<float, columns>& out, bool ofLoop) const noexcept
    {
        const auto first = ofLoop ? 0 : columnAt.load (std::memory_order_acquire);
        const auto& shown = ofLoop ? shownLoop : shownTape;
        for (std::size_t i = 0; i < columns; ++i)
            out[i] = shown[(first + i) % columns].load (std::memory_order_relaxed);
    }

private:
    static constexpr double quarterTurn = 1.5707963267948966;
    static constexpr std::size_t copySpeed = 32;   // samples a sample: all four seconds in an eighth of one

    // Joins overlap by 20 ms of listening, or a quarter of a short loop.
    double joinNow (double ofLength) const noexcept { return std::min (0.02 * rate * step, ofLength * 0.25); }

    void record (double live) noexcept
    {
        ring[at] = static_cast<float> (live);
        at = at + 1 < ring.size() ? at + 1 : 0;
        filled = std::min (filled + 1, keep);
        for (std::size_t i = 0; i < copySpeed && copied < keep; ++i, ++copied)
            loop[copied] = ring[(oldest + copied) % ring.size()];

        loudest = std::max (loudest, std::abs (live));
        if (--columnIn > 0)
            return;
        const auto k = columnAt.load (std::memory_order_relaxed);
        shownTape[k].store (static_cast<float> (loudest), std::memory_order_relaxed);
        columnAt.store ((k + 1) % columns, std::memory_order_release);
        columnIn = columnLength;
        loudest = 0.0;
    }

    // The frozen sound at a place, between samples. Nothing outside it.
    double pick (double place) const noexcept
    {
        place = std::min (place, static_cast<double> (keep) - 2.0);
        if (place < 0.0)
            return 0.0;
        const auto i = static_cast<std::size_t> (place);
        const auto a = held (i), b = held (i + 1);
        return a + (b - a) * (place - static_cast<double> (i));
    }
    double held (std::size_t i) const noexcept
    {
        return static_cast<double> (copied == keep ? loop[i] : ring[(oldest + i) % ring.size()]);
    }

    double rate = 48000.0;
    std::vector<float> ring { 0.0f }, loop { 0.0f };
    std::size_t keep = 1, at = 0, filled = 0, oldest = 0, have = 0, copied = 1;

    Now now;
    bool on = false;
    Glide frozen;
    double fadeIn = 0.001, slide = 0.001, step = 1.0, toBegin = 0.0, toLength = 1.0;
    double begin = 0.0, length = 1.0, join = 1.0, head = 0.0, old = -1.0, fade = 1.0;

    std::size_t columnLength = 960, columnIn = 960;
    double loudest = 0.0;
    std::array<std::atomic<float>, columns> shownTape {}, shownLoop {};
    std::atomic<std::size_t> columnAt { 0 };
};
}
