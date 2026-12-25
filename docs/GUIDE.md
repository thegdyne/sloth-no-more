# Sloth No More: how to play it, and how it works

It catches the last four seconds of whatever you play or say, and throws them into three delays. Push a delay too far and it falls apart, and three slow, chaotic movers can do the pushing for you.

![The Sloth No More panel](images/panel.png)

It needs sound coming in: a voice, an instrument, a track. The movers are already going round on the screen, but at first they aren’t connected to anything. The first four sections are played by hand. After that comes how it works, then how to set it moving.

- **To turn a knob or fader,** drag it up or down. Hold Shift for fine movement.
- **To type a value,** double-click the control’s name, or the number beside it if it has one. Type, and press Enter.
- **To put one back,** double-click the knob or fader itself. Most go to where they started. **Feedback**, **Cross**, **Roam**, **Grit** and **Width** go to 0.
- **The name turns into the value** while you move a control.
- **The small “CC” numbers** are for a MIDI controller, a box of real knobs: each is the one that control answers to. Right-click the control to change it. While **FINE** is held, a MIDI knob moves 12 times less.

## Get an echo

**First, a warning.** Turned up past about 90%, **Feedback** howls by itself, with nothing coming in. It can sit silent for half a minute and then climb to full volume. Keep it at 80% or below until you’ve read [Feedback](#feedback-and-cross), above all in headphones.

1. **Put headphones on** if you’re using a microphone. Through speakers it hears the echoes and feeds back.
2. In the standalone app the microphone starts muted. Go to **Options**, then **Audio/MIDI Settings**, and untick **Mute audio input**. In a DAW, the software you record in, put the plugin on a track with sound coming in.
3. Say a word. It comes back three times in quick succession, once from each delay, moving from left to right, and then the repeats die away.
4. Turn **Delay 1**, **Delay 2** and **Delay 3**. Each is the time before its echo, in thousandths of a second. The coloured dots on the screen move along with them.

Turn one while it’s sounding and the pitch bends, as it would if you changed the speed of a tape.

If the left-hand meter hardly moves, turn **INPUT** up.

## Catch something

It has been recording since you opened it, and it never stops. So you press **FREEZE** after the good bit, not before.

1. Press **Reset** on **Three Delays**, to tidy up.
2. Say a sentence, about three seconds long. Press **FREEZE** as it ends.
3. Stop talking. The sentence goes round and round, but you only hear its echoes.
4. Push the **Loop / Out** fader up. That’s the loop itself, clean.
5. Turn **Size** down to about noon, pointing straight up, then turn **Position** slowly up. The yellow box on the screen is the part that plays. It starts on the oldest second, which may be silent, and shrinks when it meets the far end.

To catch something new, press **FREEZE** twice: once to let go, once to take the last four seconds. It goes on recording while it’s frozen, so you can already have played the next thing.

Leave it frozen for the next section.

## Send it into the delays

This is what the instrument is for, and **Delays Hear** is the control that does it. It decides what goes into the delays, and nothing else. You can always hear yourself as well, unless you turn yourself down.

1. Press **Reset** on **Freeze**, to get the whole sentence back. It stays frozen. Pull **Loop / Out** to the bottom, so the echoes are all you hear of the loop.
2. Press **LOOP**. Talk. Your voice is dry now, and only the sentence you caught echoes.
3. Press **INPUT**. The other way round: you echo, and the sentence fades out. It’s still looping, but nothing is listening to it. Push **Loop / Out** up and there it is, dry.
4. Press **BOTH**, which is how it starts. You and the loop go into the same three delays and pile up together.

| Delays Hear | What echoes while it’s frozen |
| --- | --- |
| **INPUT** | You. The loop plays only through **Loop / Out** |
| **BOTH** | You and the loop |
| **LOOP** | The loop. You stay clean on top |

Changing it never cuts off an echo that’s already going round. So you can catch a phrase, press **LOOP** for a moment to pour some in, then press **INPUT**, and what you poured in carries on until it fades.

**With nothing frozen, LOOP means silence goes in,** and the delays seem to have stopped working.

## Push it until it breaks

The shaded part of the screen says **BREAKS UP**. It starts at 1200 ms.

1. Press **Reset** on **Three Delays** and on **Output**. Keep the loop frozen, and press **LOOP** on **Delays Hear**.
2. Pull **Level 1** and **Level 2** to the bottom, and push **In / Out** to the top. Now you hear delay 3 and nothing else.
3. Turn **Delay 3** up to just short of the shading. It’s a long echo, and a clean one.
4. Keep going, slowly. At 1300 ms you’ll hardly notice. By 1500 it’s rough. At 2000, the top of the knob, the rubbish is more than half as loud as the sound.
5. Bring it back below the line. It’s clean again as soon as what’s already going round has died away.

<img src="images/guide-breakup.svg" width="400" alt="The same plain tone from a delay at 1200, 1500, 2000 and 2600 ms. The first is untouched and each one after is rougher">

To clear it all, press **Reset** on **Three Delays** and **Output**, press **BOTH**, and press **FREEZE** to let go.

## How it’s built

<img src="images/guide-signal-flow.svg" width="400" alt="Signal flow: Input feeds Freeze, Delays Hear and In / Out. The frozen loop feeds Delays Hear and Loop / Out. The three delays go through their levels to In / Out, and everything is added at the end">

**INPUT** and **MUTE** come first, so they affect the recording too. **MUTE** stops you being heard, echoed and recorded, while the loop and the echoes play on. Freeze and the delays work in mono. Your own sound stays in stereo.

### Freeze

- **Position** is where the loop starts, from the oldest sound on the left to the newest on the right.
- **Size** is how long it is, from 4 seconds down to 0.04. At the smallest it repeats 33 times a second, which you hear as a low buzz, and **Pitch** tunes it.
- **Pitch** goes two octaves either way in semitones, 12 to the octave. It’s the speed the loop plays at, so an octave up is over in half the time.

**A loop can’t run past the newest sound.** With **Size** full, as it opens, turning **Position** up only squeezes it. To move a loop along, make it shorter first.

<img src="images/guide-freeze.svg" width="400" alt="With Size at 4 seconds, turning Position up squeezes the loop against the end. With Size at 1 second it slides along, until it meets the end">

### Three delays

- **Side By Side:** all three hear the sound at the same time.
- **One Into The Next:** delay 1 feeds delay 2, which feeds delay 3, so the times add up.

<img src="images/guide-delays.svg" width="400" alt="Side By Side, the first echoes come at 240, 360 and 540 ms. One Into The Next, they come at 240, 600 and 1140 ms">

The screen shows each delay’s own time, and that’s what decides whether it breaks up. Three delays at 1200 ms, one into the next, make an echo 3.6 seconds late and still clean.

### Feedback and Cross

**Feedback** is how much of each echo goes back in to be echoed again.

| Feedback | The repeats, with the delays where they start |
| --- | --- |
| **0** | One echo from each delay |
| **50%** | Gone in about four seconds. It starts here |
| **80%** | Gone in about twelve |
| **90%** | Hang on for minutes |
| **Past about 92%** | Grow by themselves, up to full volume |

The delays make a faint hiss of their own, so a howl always has something to grow from, even in silence. **One Into The Next** howls a little sooner, from about 88%. To stop it, double-click the **Feedback** knob, not its name.

**Cross** sends the repeats next door instead: 1 to 2, 2 to 3, and 3 to 1. At 100% no delay repeats itself, and an echo travels from side to side. With **Feedback** at 0 it does nothing. In **One Into The Next** it’s only the last link, from delay 3 back to the start.

### Why it breaks up

The idea comes from the PT2399, a cheap echo chip meant for things like karaoke mixers, and since adopted by pedal makers for the way it goes wrong.

It stores sound as a stream of single bits. Each one says only whether the wave should go up or down next. The chip has room for about 44,000 of them, so the only way to get a longer delay is to take them more slowly. **A longer delay means fewer bits for each second of sound,** and in the end there aren’t enough to follow the wave.

The plugin does the same, but leaves the sound alone up to 1200 ms. That’s the safe zone. Past it, in the danger zone, the bits run out quickly. Loud sounds break up worse than quiet ones, and with **Feedback** up, a broken echo goes back in and is broken again.

### The way out

- **Level 1**, **2** and **3** are what you hear of each delay. At 0 it’s still running, and still feeding the others.
- **Grit** makes every echo duller and rougher, on either side of the line.
- **Width** sets how far apart the delays sit: 1 on the left, 2 in the middle, 3 on the right.
- **In / Out** is the balance between you and the echoes. If the plugin is on a send, where the DAW feeds it a copy of a track, push it to the top, or you’ll hear yourself twice.
- **Loop / Out** isn’t a balance, despite the name. It’s how much of the loop you hear directly, on top of everything else.
- **BYPASS** gives you the sound as it came. The loop and the echoes go on underneath, howl included.

## The sloths

A sloth is a slow, chaotic mover. It makes no sound. It only moves controls.

### Try one

1. Press **Reset** on **Three Delays** and **Output**. Play or say something every few seconds.
2. Beside **Delay 1** is a small black knob, tagged **S1**. Turn it up to about 50%.
3. A bright dot leaves the knob’s ring and starts to wander. That’s where sloth 1 has taken the delay. The echo bends in pitch as it goes.
4. Turn the small knob left of noon instead. Now it moves the opposite way.
5. Turn **Speed** up, then down.

Every small black knob works like that: how far, and which way. They all start at 0, which is off. **Reset Mod** puts a section’s small knobs back to 0.

### What they are

Each sloth is a dot following three equations. It circles on one side for a while, then swings across and circles on the other, a shape called a double scroll. Nothing in it is random, but the smallest difference at the start grows until two of them have nothing in common. That’s chaos in the strict sense.

As it opens, **S1** goes round about every four seconds, **S2** every five and a half, and **S3** every seven and a half. Left running for an hour or two, each one settles into a circuit it then repeats almost exactly. The circuits are different lengths, so the three together still take a long while to line up.

<img src="images/guide-sloths.svg" width="400" alt="The paths of the three sloths over a minute, each circling on two sides, and below them their left to right movement. No two match">

### What moves what

They’re wired in, so that no two controls of the same kind share a sloth. The tag says which it is.

| Sloth | What it can move |
| --- | --- |
| **S1** | **Delay 1**, **Pitch**, **Level 3**, and where delay 2 sits |
| **S2** | **Delay 2**, **Position**, **Level 1**, and where delay 3 sits |
| **S3** | **Delay 3**, **Size**, **Level 2**, and where delay 1 sits |

Each kind of control reads its sloth in a different way: one follows where it is, another how fast it’s moving. So the movements belong together without matching.

| Small knob at 100% | Reaches |
| --- | --- |
| **Delay 1**, **2**, **3** | Up to 2.3 times longer or shorter. Gentle at first: 20% is about 3% |
| **Position**, and the levels | The whole range |
| **Size** | Up to 8 times longer or shorter |
| **Pitch** | 12 semitones either way |

- **Speed** runs from a minute a lap for **S1** to more than two laps a second.
- **Roam** sends all three delays wandering between left and right.
- **Sloths On** starts lit. Press it and they stop, and every control goes back to where you set it.
- **Kick** throws all three to the opposite side at once.

### Patches to try

Clear everything before each one. Press **Reset** and **Reset Mod** in the three sections that have them, double-click **Speed** and **Roam**, and choose **Side By Side**. Then catch a sentence with **FREEZE** and press **LOOP**.

**Reading in the wrong order.** Type 0.6 into **Size**, 50 into **Position** and 0.4 into **Speed**. Turn the small knob beside **Position** to 35%. It wanders through the sentence, picking up words as it finds them. Talk over the top: you stay clean.

**In and out of the rough.** Pull **Level 1** and **Level 2** down. Type 1000 into **Delay 3** and turn its small knob to 80%. It spends about a third of its time past the line, and the pitch bends on the way in and out.

**Taking turns.** Set **Feedback** to 70%, **Level 1**, **2** and **3** to 50%, the small knob beside each to 100%, **Roam** to 100% and **Speed** to 1. The three echoes swell and sink and change places.

## Reading the screen

| What you see | What it is |
| --- | --- |
| **LAST 4 SECONDS** | What it has just heard, newest on the right |
| **FROZEN** | What it’s holding. The recording goes on, but you can’t see it |
| **Yellow box** | The part that loops, or would if you pressed **FREEZE** now |
| **Dots 1, 2 and 3** | Each delay’s time. Bigger is a higher **Level**, brighter is sounding |
| **Shaded part** | Where a delay breaks up. A sloth can push one past the end of its knob, as far as 2600 ms |
| **Dots between L and R** | Where each delay sits |
| **SLOTHS ASLEEP** | **Sloths On** is off |

## If it goes wrong

- **It’s howling:** double-click the **Feedback** knob, not its name. **MUTE** and **BYPASS** won’t stop it.
- **It’s lurching about:** press **Sloths On** to switch them off. The small knobs stay where they are for later.
- **It’s a mess:** press all three **Reset** and all three **Reset Mod** buttons, and double-click **Roam**, which no button resets.
- **No echoes:** check **Delays Hear** isn’t on **LOOP** with nothing frozen. Then check **In / Out** and the three levels.
- **Nothing comes in:** check **Mute audio input** is unticked, and **MUTE** on the panel is off.
- **FREEZE does nothing you can hear:** turn up **Loop / Out**, or set **Delays Hear** to **BOTH** or **LOOP** with **In / Out** off the bottom.
- **FREEZE caught silence:** **MUTE** was on, or you pressed it more than four seconds too late.
- **FREEZE is lit but there’s no loop:** the sample rate, an audio setting, has changed. Press **FREEZE** off, play something, and press it again.
- **The small knobs do nothing:** check **Sloths On** is lit.
- **Nothing on the screen moves:** many DAWs only run a plugin while they’re playing.
- **The loop has gone:** your settings are saved with the project, but **what’s frozen isn’t**. To keep a loop, record the output while it plays.

## Where it came from

It was inspired by a patch of three modules for Eurorack, a modular synth format, from [Nonlinearcircuits](https://www.nonlinearcircuits.com), designed by Andrew Fitch: **Triple Sloths** into **Let’s Splosh** into **Delay No More**. It isn’t a copy or an emulation of any of them.

- **Triple Sloths** is three slow chaotic circuits. That’s where the idea of the three sloths comes from, and the name. The module’s three run at wildly different speeds, the slowest taking over half an hour to go round, where these are close together.
- **Let’s Splosh** takes in four signals and gives back sixteen, made by adding, subtracting and splitting them. It turns a little chaos into a lot of related movements.
- **Delay No More** runs PT2399 delay chips into each other. It’s the source of the break-up, which is a sound of being pushed rather than driven, and of delays that spill into their neighbours.

The first sketch was wilder than this, and had a Splosh stage of its own. It didn’t add much, so it went. Reading each sloth in more than one way gives the same spread of related movements with nothing extra on the panel. A lot else came out too, to make it something you can play. What stayed was the way things pull on each other: one sloth reaching across four kinds of control, small knobs that turn either way so that two things can move against each other, and **Cross**.

The delays took a few goes. At first they were too clean, like any other delay. Then they broke up too early, and there was no clean echo to be had. So now there’s a safe zone up to 1200 ms, and a danger zone past it that you go into on purpose.

It opens still for the same reason. The chaos is there when you turn it up.
