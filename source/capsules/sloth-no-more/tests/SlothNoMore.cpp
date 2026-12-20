// Sloth No More's own tests: that it can't run away or blow up, that Freeze loops what was just played, and that the
// sloths move what they should. How it should sound is judged by ear, against handoff/sketch.html. Run them with
// ./Tests "[capsule]".

#include <Capsule.h>
#include <algorithm>
#include <array>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <cstddef>
#include <functional>
#include <memory>
#include <numbers>
#include <string>
#include <utility>
#include <vector>

namespace
{
using Input = std::function<double (double)>;   // the sound at a time in seconds

double tone (double t, double hz = 220.0, double level = 0.3) { return level * std::sin (2.0 * std::numbers::pi * hz * t); }
double blip (double t) { return t < 0.1 ? tone (t) : 0.0; }
double silence (double) { return 0.0; }

struct Rig
{
    std::unique_ptr<capsule::Capsule> capsule;
    capsule::Settings settings;
    double rate, time = 0.0;

    Rig (const capsule::Settings& s, double sampleRate = 48000.0, std::uint32_t seed = 1234)
        : capsule (std::make_unique<capsule::Capsule> (seed)), settings (s), rate (sampleRate)
    {
        capsule->prepare (rate, settings);
    }

    // The left side of what comes out.
    std::vector<float> play (double seconds, const Input& input, std::size_t block = 64)
    {
        const auto total = static_cast<std::size_t> (std::lround (seconds * rate));
        std::vector<float> heard, left (block), right (block);
        heard.reserve (total);
        for (std::size_t done = 0; done < total;)
        {
            const auto count = std::min (block, total - done);
            for (std::size_t i = 0; i < count; ++i)
                left[i] = right[i] = static_cast<float> (input (time + static_cast<double> (i) / rate));
            capsule->process (left.data(), right.data(), static_cast<int> (count), settings);
            heard.insert (heard.end(), left.begin(), left.begin() + static_cast<std::ptrdiff_t> (count));
            time += static_cast<double> (count) / rate;
            done += count;
        }
        return heard;
    }
};

double loudness (const std::vector<float>& sound)
{
    auto sum = 0.0;
    for (const auto sample : sound)
        sum += static_cast<double> (sample) * static_cast<double> (sample);
    return std::sqrt (sum / static_cast<double> (std::max (std::size_t { 1 }, sound.size())));
}

bool allSane (const std::vector<float>& sound, double most = 1.0)
{
    return std::all_of (sound.begin(), sound.end(), [=] (float sample) {
        return capsule::isSane (static_cast<double> (sample)) && std::abs (static_cast<double> (sample)) <= most;
    });
}

// Only the delays are heard, clean, and nothing moves them.
capsule::Settings plain()
{
    capsule::Settings s;
    s.mix = 1.0;
    s.modulation.on = false;
    s.delays.grit = s.delays.feedback = s.delays.cross = 0.0;
    return s;
}

// Every sloth as far as it goes.
void wild (capsule::Settings& s)
{
    auto& m = s.modulation;
    m.on = true;
    m.speed = 16.0;
    m.time = { 1.0, -1.0, 1.0 };
    m.level = { 1.0, -1.0, 1.0 };
    m.position = m.size = m.pitch = m.roam = 1.0;
}
}

TEST_CASE ("The repeats die away up to 80% Feedback, whatever Cross and Path are", "[capsule]")
{
    for (const auto chain : { false, true })
        for (const auto cross : { 0.0, 0.5, 1.0 })
            for (const auto moving : { false, true })
            {
                CAPTURE (chain, cross, moving);
                auto s = plain();
                s.delays.feedback = 0.8;
                s.delays.cross = cross;
                s.delays.chain = chain;
                s.modulation.on = moving;
                Rig rig { s };
                const auto early = loudness (rig.play (3.0, blip));
                rig.play (57.0, silence);
                const auto late = loudness (rig.play (2.0, silence));
                CHECK (early > 0.001);
                CHECK (late < early * 0.1);
            }
}

TEST_CASE ("Everything up stays under the ceiling, at any rate", "[capsule]")
{
    for (const auto rate : { 44100.0, 48000.0, 96000.0, 192000.0 })
        for (const auto chain : { false, true })
        {
            CAPTURE (rate, chain);
            auto s = plain();
            wild (s);
            s.delays = { { 20.0, 2000.0, 20.0 }, { 1.0, 1.0, 1.0 }, 1.0, 0.5, 1.0, 1.0, chain };
            s.freeze.semitones = 24.0;
            Rig rig { s, rate };
            for (int i = 0; i < 6; ++i)
            {
                rig.settings.freeze.on = i % 2 == 1;
                rig.settings.kick = i % 2 == 0;
                rig.settings.freeze.length = i % 3 == 0 ? 0.04 : 4.0;
                CHECK (allSane (rig.play (0.7, [] (double t) { return tone (t, 110.0, 4.0); })));
            }
        }
}

TEST_CASE ("Mix at 0 and Bypass leave the sound alone", "[capsule]")
{
    for (const auto bypass : { false, true })
    {
        CAPTURE (bypass);
        auto s = plain();
        s.mix = bypass ? 1.0 : 0.0;
        s.bypass = bypass;
        s.delays.grit = 1.0;
        Rig rig { s };
        const auto heard = rig.play (0.5, [] (double t) { return tone (t); });
        auto furthest = 0.0;
        for (std::size_t i = 0; i < heard.size(); ++i)
            furthest = std::max (furthest, std::abs (static_cast<double> (heard[i]) - tone (static_cast<double> (i) / 48000.0)));
        CHECK (furthest < 0.0001);
    }
}

TEST_CASE ("Each delay lands when its knob says, at any rate", "[capsule]")
{
    for (const auto rate : { 44100.0, 96000.0 })
        for (std::size_t k = 0; k < 3; ++k)
        {
            CAPTURE (rate, k);
            auto s = plain();
            s.delays.level = { 0.0, 0.0, 0.0 };
            s.delays.level[k] = 1.0;
            s.delays.width = 0.0;
            Rig rig { s, rate };
            const auto heard = rig.play (0.8, [] (double t) { return t < 0.001 ? 0.5 : 0.0; });
            const auto loudest = std::max_element (heard.begin(), heard.end(), [] (float a, float b) { return std::abs (a) < std::abs (b); });
            const auto ms = static_cast<double> (loudest - heard.begin()) / rate * 1000.0;
            CHECK (std::abs (ms - s.delays.ms[k]) < 4.0);   // the drive's filter makes it about 1 ms late
        }
}

TEST_CASE ("Freeze loops what was just played, and the dry sound carries on", "[capsule]")
{
    auto s = plain();
    Rig rig { s };
    rig.play (2.0, [] (double t) { return tone (t); });
    rig.settings.freeze.on = true;
    rig.play (1.0, silence);
    for (int i = 0; i < 3; ++i)
        CHECK (loudness (rig.play (1.0, silence)) > 0.03);

    // Dry only, while it is frozen.
    rig.settings.mix = 0.0;
    rig.play (0.5, silence);
    CHECK (loudness (rig.play (0.2, [] (double t) { return tone (t); })) > 0.15);

    rig.settings.mix = 1.0;
    rig.settings.freeze.on = false;
    rig.play (2.0, silence);
    CHECK (loudness (rig.play (0.5, silence)) < 0.001);
}

TEST_CASE ("With Size at full, Position squeezes the loop, and the loop keeps playing as it moves", "[capsule]")
{
    auto s = plain();
    Rig rig { s };
    rig.play (5.0, [] (double t) { return tone (t); });
    rig.settings.freeze.on = true;
    rig.play (1.0, silence);
    const auto view = [&rig] {
        std::array<float, 4> shown {};
        rig.capsule->live ([&] (const char* name, auto values) {
            if (std::string (name) == "view")
                std::copy (values.begin(), values.end(), shown.begin());
        });
        return shown;
    };
    CHECK (std::abs (view()[1]) < 0.01f);
    CHECK (std::abs (view()[2] - 1.0f) < 0.01f);

    // Turned slowly, by hand: the loop shrinks from the left and never stops.
    for (int i = 1; i <= 50; ++i)
    {
        rig.settings.freeze.position = 0.5 * i / 50.0;
        CHECK (loudness (rig.play (0.04, silence)) > 0.05);
    }
    rig.play (0.5, silence);
    CHECK (std::abs (view()[1] - 0.5f) < 0.02f);
    CHECK (std::abs (view()[2] - 0.5f) < 0.02f);

    // A smaller loop slides.
    rig.settings.freeze.length = 1.0;
    rig.settings.freeze.position = 0.2;
    rig.play (1.0, silence);
    CHECK (std::abs (view()[1] - 0.2f) < 0.02f);
    CHECK (std::abs (view()[2] - 0.25f) < 0.02f);
}

TEST_CASE ("Prepared again while frozen: the loop stays at the same rate, and waits for Freeze at a new one", "[capsule]")
{
    auto s = plain();
    s.feed = capsule::Settings::Feed::loop;   // only the loop is heard
    Rig rig { s };
    rig.play (5.0, [] (double t) { return tone (t); });
    rig.settings.freeze.on = true;
    rig.play (1.0, silence);
    const auto before = loudness (rig.play (1.0, silence));
    CHECK (before > 0.05);

    rig.capsule->prepare (48000.0, rig.settings);
    rig.play (1.0, silence);
    CHECK (loudness (rig.play (1.0, silence)) > before * 0.8);

    rig.capsule->prepare (96000.0, rig.settings);
    rig.rate = 96000.0;
    rig.play (1.0, [] (double t) { return tone (t); });
    CHECK (loudness (rig.play (0.5, silence)) < 0.0001);
    rig.settings.freeze.on = false;
    rig.play (0.1, [] (double t) { return tone (t); });
    rig.settings.freeze.on = true;
    rig.play (1.0, silence);
    CHECK (loudness (rig.play (1.0, silence)) > 0.05);
}

TEST_CASE ("Freeze with little or nothing recorded is safe", "[capsule]")
{
    auto s = plain();
    s.freeze.on = true;
    Rig nothing { s };
    CHECK (loudness (nothing.play (1.0, silence)) < 0.0001);

    s.freeze.on = false;
    Rig little { s };
    little.play (0.01, [] (double t) { return tone (t); });
    little.settings.freeze.on = true;
    wild (little.settings);
    CHECK (allSane (little.play (2.0, silence)));
}

TEST_CASE ("The loop comes round without clicks, also while the sloths move it", "[capsule]")
{
    for (const auto moving : { false, true })
    {
        CAPTURE (moving);
        auto s = plain();
        s.freeze.length = 0.3;
        s.modulation.on = moving;
        s.modulation.speed = 4.0;
        s.modulation.time = s.modulation.level = {};
        s.modulation.roam = 0.0;
        s.modulation.position = s.modulation.size = 1.0;
        Rig rig { s };
        rig.play (4.5, [] (double t) { return tone (t); });
        rig.settings.freeze.on = true;
        rig.play (1.0, silence);
        const auto heard = rig.play (6.0, silence);
        auto sharpest = 0.0;
        for (std::size_t i = 2; i < heard.size(); ++i)
            sharpest = std::max (sharpest, std::abs (static_cast<double> (heard[i]) - 2.0 * static_cast<double> (heard[i - 1]) + static_cast<double> (heard[i - 2])));
        CHECK (sharpest < 0.003);   // a click of 1% of full scale is 0.01 or more
    }
}

TEST_CASE ("The host's buffer size doesn't change the sound", "[capsule]")
{
    capsule::Settings s;
    wild (s);
    s.modulation.speed = 3.0;
    Rig small { s }, large { s };
    const auto a = small.play (1.5, blip, 17), b = large.play (1.5, blip, 1024);
    REQUIRE (a.size() == b.size());
    auto furthest = 0.0f;
    for (std::size_t i = 0; i < a.size(); ++i)
        furthest = std::max (furthest, std::abs (a[i] - b[i]));
    CHECK (furthest < 0.00001f);
}

TEST_CASE ("No two controls of a kind share a sloth, and two copies don't move together", "[capsule]")
{
    namespace route = capsule::route;
    for (const auto& order : { route::time, route::level, route::place, route::loop })
        CHECK ((order[0] != order[1] && order[1] != order[2] && order[0] != order[2]));
    for (std::size_t k = 0; k < 3; ++k)
        CHECK ((route::time[k] != route::level[k] && route::level[k] != route::place[k] && route::time[k] != route::place[k]));

    capsule::Sloths one, other;
    one.start (1);
    other.start (2);
    auto apart = 0.0, low = 1.0, high = -1.0;
    for (int i = 0; i < 60000; ++i)
    {
        one.advance (0.001, 4.0);
        other.advance (0.001, 4.0);
        apart = std::max (apart, std::abs (one.signals().x[0] - other.signals().x[0]));
        low = std::min (low, one.signals().x[2]);
        high = std::max (high, one.signals().x[2]);
    }
    CHECK (apart > 0.3);
    CHECK (low < -0.4);   // the slowest one gets to both sides
    CHECK (high > 0.4);
}

TEST_CASE ("A delay is as clean as before up to 1200 ms and breaks up past it", "[capsule]")
{
    // How far the tone stands above everything else, in dB.
    const auto clear = [] (double ms, double grit) {
        auto s = plain();
        s.delays.ms = { ms, ms, ms };
        s.delays.level = { 1.0, 0.0, 0.0 };
        s.delays.grit = grit;
        s.delays.width = 0.0;
        Rig rig { s };
        rig.play (3.0, [] (double t) { return tone (t, 400.0); });
        const auto start = rig.time;
        const auto heard = rig.play (2.0, [] (double t) { return tone (t, 400.0); });
        auto sine = 0.0, cosine = 0.0, all = 0.0;
        for (std::size_t i = 0; i < heard.size(); ++i)
        {
            const auto value = static_cast<double> (heard[i]);
            const auto angle = 2.0 * std::numbers::pi * 400.0 * (start + static_cast<double> (i) / rig.rate);
            sine += value * std::sin (angle);
            cosine += value * std::cos (angle);
            all += value * value;
        }
        const auto count = static_cast<double> (heard.size());
        const auto kept = 2.0 * (sine * sine + cosine * cosine) / (count * count);
        return 10.0 * std::log10 (kept / std::max (1e-12, all / count - kept));
    };
    CHECK (clear (400.0, 0.0) > 30.0);
    CHECK (clear (1150.0, 0.0) > 30.0);
    CHECK (std::abs (clear (1150.0, 0.25) - clear (400.0, 0.25)) < 3.0);
    CHECK (clear (2000.0, 0.0) < 12.0);
}

TEST_CASE ("Feedback at the top howls from nothing, and is quiet at 80%", "[capsule]")
{
    auto s = plain();
    s.delays.feedback = 0.8;
    Rig calm { s };
    calm.play (20.0, silence);
    CHECK (loudness (calm.play (1.0, silence)) < 0.001);

    s.delays.feedback = 1.0;
    Rig howl { s };
    howl.play (40.0, silence);
    const auto heard = howl.play (2.0, silence);
    CHECK (loudness (heard) > 0.05);
    CHECK (allSane (heard));
}

TEST_CASE ("Each Reset moves its own section's knobs once, and loading a project moves none", "[capsule]")
{
    const auto moved = [] (Rig& rig) {
        std::vector<std::pair<std::string, float>> list;
        rig.capsule->takeMoves ([&] (const auto& knob, float value) { list.emplace_back (knob.id, value); });
        return list;
    };
    for (std::size_t i = 0; i < capsule::resets.size(); ++i)
    {
        const auto& reset = capsule::resets[i];
        CAPTURE (reset.button->id);
        Rig rig { plain() };
        rig.settings.reset[i] = true;
        rig.play (0.01, silence);
        const auto list = moved (rig);
        REQUIRE (list.size() == reset.knobs.size());
        for (std::size_t k = 0; k < list.size(); ++k)
        {
            CHECK (list[k].first == reset.knobs[k]->id);
            CHECK (std::abs (list[k].second - (reset.toZero ? 0.0f : reset.knobs[k]->defaultValue)) < 0.0001f);
        }
        rig.play (0.1, silence);   // still held
        CHECK (moved (rig).empty());

        auto held = plain();
        held.reset[i] = true;
        Rig loaded { held };
        loaded.play (0.1, silence);
        CHECK (moved (loaded).empty());
    }
}

TEST_CASE ("A control pushed past an end turns back, and one at its end keeps moving", "[capsule]")
{
    CHECK (std::abs (capsule::turnBack (-1.3, -1.0, 1.0) + 0.7) < 1e-12);
    CHECK (std::abs (capsule::turnBack (1.2, 0.0, 1.0) - 0.8) < 1e-12);
    CHECK (std::abs (capsule::turnBack (0.4, 0.0, 1.0) - 0.4) < 1e-12);
    CHECK (std::abs (capsule::turnBackTime (3200.0, 20.0, 2600.0) - 2600.0 * 2600.0 / 3200.0) < 1e-6);

    // Delay 1 hard left, as far as Roam goes: it is hardly ever pinned there.
    capsule::Delays::Settings s;
    s.width = 1.0;
    capsule::Delays delays;
    capsule::Sloths sloths;
    sloths.start (3);
    capsule::Modulation m;
    m.roam = 1.0;
    delays.prepare (48000.0, s, m.delays (sloths.signals()));
    auto pinned = 0, moves = 0;
    for (int i = 0; i < 20000; ++i)
    {
        sloths.advance (0.01, 2.0);
        delays.set (s, m.delays (sloths.signals()));
        pinned += delays.show().place[0] <= -0.999 ? 1 : 0;
        moves += m.delays (sloths.signals()).place[0] != 0.0 ? 1 : 0;
    }
    CHECK (moves > 19000);
    CHECK (pinned < 200);
}

TEST_CASE ("The delays hear the input, the loop or both, as Delay Feed says", "[capsule]")
{
    using Feed = capsule::Settings::Feed;
    for (const auto feed : { Feed::input, Feed::both, Feed::loop })
    {
        CAPTURE (static_cast<int> (feed));
        auto s = plain();
        s.feed = feed;
        const auto play = [] (double t) { return tone (t); };

        // Not frozen: only the input is there to hear.
        Rig rig { s };
        rig.play (2.0, play);
        const auto fromInput = loudness (rig.play (0.5, play));
        CHECK ((feed == Feed::loop ? fromInput < 0.0001 : fromInput > 0.03));

        // Frozen, with nothing coming in: only the loop is.
        rig.settings.freeze.on = true;
        rig.play (2.0, silence);
        const auto fromLoop = loudness (rig.play (1.0, silence));
        CHECK ((feed == Feed::input ? fromLoop < 0.0001 : fromLoop > 0.03));
    }
}

TEST_CASE ("Loop sends the frozen loop straight out, and nothing when it isn't frozen", "[capsule]")
{
    auto s = plain();
    s.mix = 0.0;
    s.feed = capsule::Settings::Feed::input;
    s.loopLevel = 1.0;
    Rig rig { s };
    rig.play (2.0, [] (double t) { return tone (t); });
    CHECK (loudness (rig.play (0.5, silence)) < 0.0001);
    rig.settings.freeze.on = true;
    rig.play (0.5, silence);
    CHECK (loudness (rig.play (1.0, silence)) > 0.1);
    rig.settings.loopLevel = 0.0;
    rig.play (0.5, silence);
    CHECK (loudness (rig.play (0.5, silence)) < 0.0001);
}

TEST_CASE ("Input sets what is heard and recorded, and Mute stops it but not the loop", "[capsule]")
{
    auto s = plain();
    s.mix = 0.0;
    Rig rig { s };
    const auto play = [] (double t) { return tone (t, 220.0, 0.1); };
    rig.play (0.5, play);
    const auto usual = loudness (rig.play (0.5, play));
    rig.settings.inputDb = 6.0;
    rig.play (0.5, play);
    const auto louder = loudness (rig.play (0.5, play));
    CHECK (louder > usual * 1.95);
    CHECK (louder < usual * 2.05);

    rig.settings.inputMuted = true;
    rig.settings.freeze.on = true;
    rig.play (0.5, play);
    CHECK (loudness (rig.play (0.5, play)) < 0.0001);
    rig.settings.mix = 1.0;
    rig.play (1.0, play);
    CHECK (loudness (rig.play (1.0, play)) > 0.03);
}

TEST_CASE ("A level's attenuverter moves it both ways, and switching the sloths off puts everything back", "[capsule]")
{
    capsule::Sloths sloths;
    sloths.start (7);
    capsule::Modulation m;
    m.level = { 1.0, -1.0, 0.5 };
    m.position = m.size = m.pitch = 1.0;
    std::array<double, 3> lowest {}, highest {};
    auto opposite = true;
    for (int i = 0; i < 60000; ++i)
    {
        sloths.advance (0.001, 8.0);
        const auto lift = m.delays (sloths.signals()).lift;
        for (std::size_t k = 0; k < 3; ++k)
        {
            lowest[k] = std::min (lowest[k], lift[k]);
            highest[k] = std::max (highest[k], lift[k]);
        }
        auto turned = m;
        turned.level[0] = -m.level[0];
        opposite = opposite && std::abs (lift[0] + turned.delays (sloths.signals()).lift[0]) < 1e-12;
    }
    CHECK (opposite);
    for (std::size_t k = 0; k < 3; ++k)
    {
        CHECK (lowest[k] < -0.5 * std::abs (m.level[k]));
        CHECK (highest[k] > 0.5 * std::abs (m.level[k]));
    }
    m.on = false;
    const auto delays = m.delays (sloths.signals());
    const auto freeze = m.freeze (sloths.signals());
    for (std::size_t k = 0; k < 3; ++k)
    {
        CHECK (std::abs (delays.octaves[k]) < 1e-12);
        CHECK (std::abs (delays.lift[k]) < 1e-12);
        CHECK (std::abs (delays.place[k]) < 1e-12);
    }
    CHECK (std::abs (freeze.position) + std::abs (freeze.octaves) + std::abs (freeze.semitones) < 1e-12);
}
