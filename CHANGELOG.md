# Changelog

## 0.1.1

- **Light on Linux:** the panel is drawn with far less work. On Linux it could lag, and take most of a processor core.

## 0.1.0

First build, from the Sloth No More sketch (v7).

- **Three dirty delays,** side by side or one into the next, with one Feedback and one Cross. Past 1200 ms the delays break up the way a
  PT2399 does, and Feedback howls from 80% up.
- **Input** with a Mute and a meter, and a switch for what the delays hear: the input, the frozen loop or both.
- **Freeze:** loops what was just played, with Position, Size and Pitch. The dry sound carries on.
- **Three sloths,** slow chaotic movers. An attenuverter each for the delay times, the loop and the levels, and Roam for the places.
- **Loop / Out:** the frozen loop straight to the output. **In / Out** is the old Mix.
- **Freeze** starts, and resets, on the whole four seconds. Position is where the loop starts: with Size at full, moving it
  squeezes the loop. The loop moves smoothly, with the sloths or by hand, and the screen shows it as a box over the sound.
- **Opens still:** every knob where its Reset puts it and every modulation amount, Roam included, at 0.
- **At the ends:** a control the sloths push past its end turns back, as in ForeHead Looper, so nothing sticks there.
- **Reset** and **Reset Mod** for the delays, Freeze and Output.
- **MIDI:** the sketch's CCs, FINE on CC 99, and MIDI learn.
