#pragma once

#include "../../params/Params.h"

// Sloth No More's parameters: every control on the page (ui/index.html), with the sketch's ids, ranges, defaults and
// CCs (handoff/sketch.html), and since then Input, its Mute, Delay Feed, Loop, the Resets and FINE. A percentage is 0 to 100 here and 0 to 1 on the page, which the plugin doesn't
// see: they exchange positions.
namespace capsule::param
{
inline constexpr params::FloatParameter delay1 { "delay_1", "Delay 1", 20.0f, 2000.0f, 240.0f, 0.45f, "ms", 1 };
inline constexpr params::FloatParameter delay2 { "delay_2", "Delay 2", 20.0f, 2000.0f, 360.0f, 0.45f, "ms", 1 };
inline constexpr params::FloatParameter delay3 { "delay_3", "Delay 3", 20.0f, 2000.0f, 540.0f, 0.45f, "ms", 1 };
inline constexpr params::FloatParameter delay1Mod { "delay_1_mod", "Delay 1 Mod", -100.0f, 100.0f, 35.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter delay2Mod { "delay_2_mod", "Delay 2 Mod", -100.0f, 100.0f, 35.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter delay3Mod { "delay_3_mod", "Delay 3 Mod", -100.0f, 100.0f, 35.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter feedback { "feedback", "Feedback", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter cross { "cross", "Cross", 0.0f, 100.0f, 30.0f, 1.0f, "%", 1 };

inline constexpr params::FloatParameter position { "buf_pos", "Freeze Position", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter size { "buf_size", "Freeze Size", 0.04f, 4.0f, 4.0f, 0.4f, "s", 1 };
inline constexpr params::FloatParameter pitch { "buf_pitch", "Freeze Pitch", -24.0f, 24.0f, 0.0f, 1.0f, "st", 1 };   // whole semitones are heard
inline constexpr params::FloatParameter positionMod { "buf_pos_mod", "Freeze Position Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter sizeMod { "buf_size_mod", "Freeze Size Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter pitchMod { "buf_pitch_mod", "Freeze Pitch Mod", -100.0f, 100.0f, 0.0f, 1.0f, "%", 1 };

inline constexpr params::FloatParameter speed { "chaos_rate", "Sloth Speed", 0.1f, 16.0f, 1.5f, 0.35f, "x", 1 };
inline constexpr params::FloatParameter roam { "chaos_roam", "Roam", 0.0f, 100.0f, 40.0f, 1.0f, "%", 1 };

inline constexpr params::FloatParameter grit { "grit", "Grit", 0.0f, 100.0f, 25.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter width { "width", "Width", 0.0f, 100.0f, 70.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter level1 { "out_1_lvl", "Level 1", 0.0f, 100.0f, 80.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter level2 { "out_2_lvl", "Level 2", 0.0f, 100.0f, 80.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter level3 { "out_3_lvl", "Level 3", 0.0f, 100.0f, 80.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter level1Mod { "out_1_mod", "Level 1 Mod", -100.0f, 100.0f, 25.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter level2Mod { "out_2_mod", "Level 2 Mod", -100.0f, 100.0f, 25.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter level3Mod { "out_3_mod", "Level 3 Mod", -100.0f, 100.0f, 25.0f, 1.0f, "%", 1 };
// The frozen loop, straight to the output.
inline constexpr params::FloatParameter loopLevel { "loop_level", "Loop / Out", 0.0f, 100.0f, 0.0f, 1.0f, "%", 1 };
inline constexpr params::FloatParameter mix { "mix", "In / Out", 0.0f, 100.0f, 50.0f, 1.0f, "%", 1 };

// Everything that comes in: what is heard, recorded and sent to the delays.
inline constexpr params::FloatParameter input { "input_level", "Input", -24.0f, 24.0f, 0.0f, 1.0f, "dB", 1 };

inline constexpr params::SteppedParameter path { "path", "Path", { "Side by Side", "One into the Next" }, 2, 0, 1 };
// What the delays hear: what comes in, the frozen loop, or both.
inline constexpr params::SteppedParameter feed { "delay_feed", "Delay Feed", { "Input", "Both", "Loop" }, 3, 1, 1 };

inline constexpr params::BoolParameter freeze { "buf_freeze", "Freeze", false, 1 };
inline constexpr params::BoolParameter sloths { "chaos", "Sloths On", true, 1 };
inline constexpr params::BoolParameter kick { "chaos_kick", "Kick", false, 1 };
inline constexpr params::BoolParameter bypass { "bypass", "Bypass", false, 1 };
inline constexpr params::BoolParameter inputMute { "input_mute", "Input Mute", false, 1 };
// Pressed: which controls they move is in Resets.h.
inline constexpr params::BoolParameter delaysReset { "delays_reset", "Delays Reset", false, 1 };
inline constexpr params::BoolParameter delaysModReset { "delays_mod_reset", "Delays Mod Reset", false, 1 };
inline constexpr params::BoolParameter freezeReset { "freeze_reset", "Freeze Reset", false, 1 };
inline constexpr params::BoolParameter freezeModReset { "freeze_mod_reset", "Freeze Mod Reset", false, 1 };
inline constexpr params::BoolParameter outputReset { "output_reset", "Output Reset", false, 1 };
inline constexpr params::BoolParameter outputModReset { "output_mod_reset", "Output Mod Reset", false, 1 };
// Held: CCs move knobs finely, as Shift does a drag.
inline constexpr params::BoolParameter fine { "fine", "Fine", false, 1 };

// Host parameter order: floats, then stepped, then bools.
inline constexpr std::array floats {
    &delay1, &delay2, &delay3, &delay1Mod, &delay2Mod, &delay3Mod, &feedback, &cross,
    &position, &size, &pitch, &positionMod, &sizeMod, &pitchMod, &speed, &roam, &grit, &width,
    &level1, &level2, &level3, &level1Mod, &level2Mod, &level3Mod, &mix, &input, &loopLevel
};
inline constexpr std::array stepped { &path, &feed };
inline constexpr std::array bools { &freeze, &sloths, &kick, &bypass, &inputMute, &fine,
    &delaysReset, &delaysModReset, &freezeReset, &freezeModReset, &outputReset, &outputModReset
};
}
