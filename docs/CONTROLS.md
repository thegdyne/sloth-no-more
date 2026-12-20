# Controls reference

**Generated from the plugin. Do not edit by hand.** It is regenerated when someone runs this, not on every build, so it can be behind the code:

```bash
scripts/run-in-container.sh ./build-linux/Tests "[.write-controls-doc]"
```

How the signal path works: [ARCHITECTURE.md](ARCHITECTURE.md). Default MIDI CCs: the capsule's `midi-map.json` (`source/capsules/<name>/midi-map.json`).

## Every parameter

| Control | Id | Type | Range | Default |
|---|---|---|---|---|
| Delay 1 | `delay_1` | Knob | 20 to 2000 ms | 240 ms |
| Delay 2 | `delay_2` | Knob | 20 to 2000 ms | 360 ms |
| Delay 3 | `delay_3` | Knob | 20 to 2000 ms | 540 ms |
| Delay 1 Mod | `delay_1_mod` | Knob | -100 to 100 % | 0 % |
| Delay 2 Mod | `delay_2_mod` | Knob | -100 to 100 % | 0 % |
| Delay 3 Mod | `delay_3_mod` | Knob | -100 to 100 % | 0 % |
| Feedback | `feedback` | Knob | 0 to 100 % | 50 % |
| Cross | `cross` | Knob | 0 to 100 % | 30 % |
| Freeze Position | `buf_pos` | Knob | 0 to 100 % | 0 % |
| Freeze Size | `buf_size` | Knob | 0 to 4 s | 4 s |
| Freeze Pitch | `buf_pitch` | Knob | -24 to 24 st | 0 st |
| Freeze Position Mod | `buf_pos_mod` | Knob | -100 to 100 % | 0 % |
| Freeze Size Mod | `buf_size_mod` | Knob | -100 to 100 % | 0 % |
| Freeze Pitch Mod | `buf_pitch_mod` | Knob | -100 to 100 % | 0 % |
| Sloth Speed | `chaos_rate` | Knob | 0.1 to 16 x | 1.5 x |
| Roam | `chaos_roam` | Knob | 0 to 100 % | 0 % |
| Grit | `grit` | Knob | 0 to 100 % | 25 % |
| Width | `width` | Knob | 0 to 100 % | 70 % |
| Level 1 | `out_1_lvl` | Knob | 0 to 100 % | 80 % |
| Level 2 | `out_2_lvl` | Knob | 0 to 100 % | 80 % |
| Level 3 | `out_3_lvl` | Knob | 0 to 100 % | 80 % |
| Level 1 Mod | `out_1_mod` | Knob | -100 to 100 % | 0 % |
| Level 2 Mod | `out_2_mod` | Knob | -100 to 100 % | 0 % |
| Level 3 Mod | `out_3_mod` | Knob | -100 to 100 % | 0 % |
| In / Out | `mix` | Knob | 0 to 100 % | 50 % |
| Input | `input_level` | Knob | -24 to 24 dB | 0 dB |
| Loop / Out | `loop_level` | Knob | 0 to 100 % | 0 % |
| Path | `path` | Steps | Side by Side, One into the Next | Side by Side |
| Delay Feed | `delay_feed` | Steps | Input, Both, Loop | Both |
| Freeze | `buf_freeze` | Switch | Off, On | Off |
| Sloths On | `chaos` | Switch | Off, On | On |
| Kick | `chaos_kick` | Switch | Off, On | Off |
| Bypass | `bypass` | Switch | Off, On | Off |
| Input Mute | `input_mute` | Switch | Off, On | Off |
| Fine | `fine` | Switch | Off, On | Off |
| Delays Reset | `delays_reset` | Switch | Off, On | Off |
| Delays Mod Reset | `delays_mod_reset` | Switch | Off, On | Off |
| Freeze Reset | `freeze_reset` | Switch | Off, On | Off |
| Freeze Mod Reset | `freeze_mod_reset` | Switch | Off, On | Off |
| Output Reset | `output_reset` | Switch | Off, On | Off |
| Output Mod Reset | `output_mod_reset` | Switch | Off, On | Off |
