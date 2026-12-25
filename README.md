# Sloth No More

Three dirty delays and a freeze, pushed about by three sloths, by Rumination Lab. The sloths are slow
chaotic movers: they drift delay times, levels, places and the frozen loop, never the same way twice.
Push a delay past 1200 ms and it starts to break up, the way a cheap delay chip does.

![The Sloth No More panel](docs/images/panel.png)

For macOS (AU and VST3), Windows and Linux (VST3 and a standalone app). Free and open source.

## Install

### macOS 11 or newer, Apple Silicon or Intel

Paste this into Terminal, then quit and reopen your DAW:

```bash
curl -fsSL https://raw.githubusercontent.com/thegdyne/sloth-no-more/main/scripts/install-mac.sh | bash
```

It installs the AU and the VST3 for you only, with no password. Logic uses the AU; Ableton and Bitwig
can use the VST3. The plugin isn't signed by Apple. If you download the zip with a browser instead,
macOS will block it until you clear that.

### Windows 10 or 11, 64-bit

Windows is still on 0.1.0.

1. Download the Windows zip from the
   [0.1.0 release](https://github.com/thegdyne/sloth-no-more/releases/tag/v0.1.0). Right-click it,
   Properties, tick Unblock, then extract it.
2. Copy `Sloth No More.vst3` into `C:\Program Files\Common Files\VST3` and rescan in your DAW, or
   run `Sloth No More.exe` on its own.

It isn't signed. If Windows warns you, press More info, then Run anyway. The window needs Microsoft's
WebView2, which Windows 11 includes.

### Linux (x86_64, glibc 2.38 or newer: Ubuntu 24.04, Mint 22, Fedora 40)

From the [latest release](https://github.com/thegdyne/sloth-no-more/releases/latest):

- **Ubuntu and Mint:** install the `.deb`, which has the standalone app and the VST3:
  `sudo apt install ./sloth-no-more_0.1.1_amd64.deb`
- **Other systems, for Bitwig and the like:** unpack the VST3 into `~/.vst3`:
  `mkdir -p ~/.vst3 && tar -xzf sloth-no-more-0.1.1-vst3-linux.tar.gz -C ~/.vst3`.
  The window needs WebKitGTK 4.1 (`webkit2gtk4.1` on Fedora).

## Start

There is a full guide, from first echo to what every part does: [docs/GUIDE.md](docs/GUIDE.md).

It opens still: every knob where its Reset puts it, and nothing moved by the sloths.

1. Put it on a track with sound coming in. You hear echoes straight away.
2. Turn up the small knob beside **Delay 1** (its attenuverter). Sloth 1 starts moving that delay's
   time. The dot on the knob's ring shows where it has taken it.
3. Play something, then press **FREEZE**. The delays now hear the frozen loop as well as you.
4. Turn **Position** right to squeeze the loop, and bring **Size** down to slide it about.

## The controls

- **Three Delays:** each up to 2000 ms. Past 1200 ms (the shaded part of the screen) a delay breaks
  up. **Feedback** is how long the repeats go on; up to 80% they always die away, above that it
  howls, even with nothing playing. **Cross** sends each delay's repeats into the next one.
  **Side By Side** feeds all three; **One Into The Next** feeds 1, then 2, then 3.
- **Delays Hear:** what goes into the delays: what comes in, the frozen loop, or both.
- **Freeze** loops a part of the last four seconds. It keeps recording, so the next freeze has what
  you just played. **Position** is where the loop starts, **Size** how long it is, **Pitch** whole
  semitones. The box on the screen is what loops.
- **The small knobs** beside Delay 1 to 3, Position, Size, Pitch and Level 1 to 3 set how far a sloth
  moves that control, and which way. The tag beside each says which sloth. No two controls of a kind
  share one. A control pushed past its end turns back.
- **Sloths:** **Speed**, **Roam** (moves where the three delays sit left to right), **Sloths On**
  (off holds them still and takes their effect away) and **Kick** (throws them to the other side).
- **Output:** **Grit** drives and dirties the delays, **Width** spreads them, a **Level** for each,
  **Loop / Out** plays the frozen loop straight out, **In / Out** is the balance between your sound and
  the echoes. Hover over a fader for what it does.
- **Reset** and **Reset Mod** in each section put its knobs back where they start, or its
  attenuverters to 0.
- **Input** and **Mute** at the top: the loop and the echoes play on when muted.
- **FINE:** while it is held, the knobs on your MIDI controller move 12 times less.

Hold Shift while dragging for fine control, and double-click to reset. Double-click a control's
name or number to type a value. Right-click a control to learn a MIDI CC. Every control and its CC:
[docs/CONTROLS.md](docs/CONTROLS.md).

What is frozen isn't saved with your project, only the settings.

## Build it

It is a JUCE plugin made from [Open Starter](https://github.com/thegdyne/open-starter) and
[Pamplejuce](https://github.com/sudara/pamplejuce).

- macOS: `scripts/build-local.sh` builds and installs the AU and the VST3, and validates the AU.
- Linux: [docs/LINUX.md](docs/LINUX.md), or `scripts/release.sh` for the `.deb` and the tarball.
- Windows: `.github/workflows/windows.yml`, run by hand from the Actions tab.
- How the code works: [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md). Contributing:
  [CONTRIBUTING.md](CONTRIBUTING.md).

## Licence

[AGPL-3.0](LICENSE).
