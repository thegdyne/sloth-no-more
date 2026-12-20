#pragma once

#include "Delays.h"
#include "Freeze.h"
#include "Sloths.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

// What the sloths move, and how far. Each kind of control takes all three sloths in a different order and from a
// different side, so no two controls of a kind move together and no signal is used twice. The page's S1 to S3 tags
// say the same.
namespace capsule
{
namespace route
{
using Order = std::array<std::size_t, Sloths::count>;
inline constexpr Order time { 0, 1, 2 };    // Delay 1, 2, 3: x
inline constexpr Order level { 1, 2, 0 };   // Level 1, 2, 3: y
inline constexpr Order place { 2, 0, 1 };   // where 1, 2, 3 sit: z
inline constexpr Order loop { 1, 2, 0 };    // Position, Size, Pitch: y and z together
}

struct Modulation
{
    // The attenuverters are -1 to 1, Roam is 0 to 1.
    bool on = true;
    double speed = 1.5;
    std::array<double, 3> time { 0.35, 0.35, 0.35 }, level { 0.4, 0.4, 0.4 };
    double position = 0.0, size = 0.0, pitch = 0.0, roam = 0.4;

    Delays::Moves delays (const Sloths::Signals& s) const noexcept
    {
        Delays::Moves moves;
        if (! on)
            return moves;
        for (std::size_t k = 0; k < 3; ++k)
        {
            // Gentle round the middle, so small moves are easy to set.
            moves.octaves[k] = s.x[route::time[k]] * time[k] * std::abs (time[k]) * 1.2;
            // From the fader down, to nothing at 100%. Minus turns the movement upside down.
            const auto way = level[k] < 0.0 ? -1.0 : 1.0;
            moves.gain[k] = 1.0 - std::abs (level[k]) * (0.5 - 0.5 * way * s.y[route::level[k]]);
            moves.place[k] = s.z[route::place[k]] * roam;
        }
        return moves;
    }

    Freeze::Moves freeze (const Sloths::Signals& s) const noexcept
    {
        if (! on)
            return {};
        const auto both = [&] (std::size_t i) { return std::clamp ((s.y[route::loop[i]] + s.z[route::loop[i]]) * 0.8, -1.0, 1.0); };
        return { both (0) * position, both (1) * size * 3.0, both (2) * pitch * 12.0 };
    }
};
}
