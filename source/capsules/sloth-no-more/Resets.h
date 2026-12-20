#pragma once

#include "Parameters.h"
#include <array>
#include <cstddef>
#include <span>

// The Reset buttons: which controls each one moves. The knobs go back to where they start, the attenuverters to 0.
// Switches stay as they are. The page has the same lists, so a click works while the host isn't playing.
namespace capsule
{
namespace reset
{
inline constexpr std::array<const params::FloatParameter*, 5> delays { &param::delay1, &param::delay2, &param::delay3, &param::feedback, &param::cross };
inline constexpr std::array<const params::FloatParameter*, 3> delaysMod { &param::delay1Mod, &param::delay2Mod, &param::delay3Mod };
inline constexpr std::array<const params::FloatParameter*, 3> freeze { &param::position, &param::size, &param::pitch };
inline constexpr std::array<const params::FloatParameter*, 3> freezeMod { &param::positionMod, &param::sizeMod, &param::pitchMod };
inline constexpr std::array<const params::FloatParameter*, 7> output { &param::grit, &param::width, &param::level1, &param::level2, &param::level3, &param::loopLevel, &param::mix };
inline constexpr std::array<const params::FloatParameter*, 3> outputMod { &param::level1Mod, &param::level2Mod, &param::level3Mod };
}

struct Reset
{
    const params::BoolParameter* button;
    std::span<const params::FloatParameter* const> knobs;
    bool toZero;

    float target (const params::FloatParameter& knob) const noexcept { return toZero ? 0.0f : knob.defaultValue; }
};

inline constexpr std::array resets {
    Reset { &param::delaysReset, reset::delays, false }, Reset { &param::delaysModReset, reset::delaysMod, true },
    Reset { &param::freezeReset, reset::freeze, false }, Reset { &param::freezeModReset, reset::freezeMod, true },
    Reset { &param::outputReset, reset::output, false }, Reset { &param::outputModReset, reset::outputMod, true }
};
}
