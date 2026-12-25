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

**Freeze only ever hears what comes in.** The echoes are further down, so they’re never in the loop.

### Input

**INPUT** and **MUTE** come before everything, the recording included. **MUTE** stops you being heard, echoed and recorded, while the loop and the echoes play on. Leave it on for four seconds and there’s only silence to catch.

Freeze and the delays work in mono. Your own sound stays in stereo.

### Freeze

It’s four seconds of memory, always being written over. **FREEZE** takes a copy and loops it.

- **Position** is where the loop starts, from the oldest sound on the left to the newest on the right.
- **Size** is how long it is, from 4 seconds down to 0.04. Noon is about three quarters of a second.
- **Pitch** goes two octaves either way in whole semitones, 12 to the octave. It’s the speed the loop plays at, so an octave up is over in half the time.

**A loop can’t run past the newest sound.** With **Size** full, as it opens, turning **Position** up moves the start in while the end stays put. To move a loop along, make it shorter first. **Position** fully up always leaves the smallest loop.

<img src="images/guide-freeze.svg" width="400" alt="With Size at 4 seconds, turning Position up squeezes the loop against the end. With Size at 1 second it slides along, until it meets the end">

At the smallest **Size** the loop goes round 33 times a second. That’s too fast to count, so you hear a low buzz instead, and **Pitch** tunes it.

Moving **Position** never bends the pitch. The loop slides and the sound under it plays on.

### Three delays

A delay is a recording that plays back a moment later. The two buttons under the knobs say how the three are wired.

- **Side By Side:** all three hear the sound at the same time.
- **One Into The Next:** only delay 1 hears it. Delay 2 hears delay 1, and delay 3 hears delay 2. So the times add up.

<img src="images/guide-delays.svg" width="400" alt="Side By Side, the first echoes come at 240, 360 and 540 ms. One Into The Next, they come at 240, 600 and 1140 ms">

The screen shows each delay’s own time, not the total. Breaking up goes by its own time too: three delays at 1200 ms, one into the next, make an echo 3.6 seconds late and still clean.

### Feedback and Cross

**Feedback** is how much of each echo goes back in to be echoed again.

| Feedback | What the repeats do, with the delays where they start |
| --- | --- |
| **0** | One echo from each delay |
| **50%** | Gone in about four seconds. It starts here |
| **80%** | Gone in about twelve |
| **90%** | Hangs on for minutes |
| **Past about 92%** | Grows by itself, up to full volume |

Below 80% the repeats always die away, whatever else you do. Above it the knob gets steeper. Past about 90%, each trip round comes back louder than it went in. The delays make a faint hiss of their own, as the real chips do, so there’s always something to grow from. With the other knobs where they start, 100% reaches full volume from silence within half a minute. With sound going in it takes a couple of seconds. **One Into The Next** gets there a little sooner, from about 88%.

It won’t get louder than full, because the delays squash what’s in them. Full is still very loud. To play with it, have a hand on **Feedback**: double-click the knob itself, not its name, and it drops to 0. The howl stops as soon as the delays have played out what’s in them.

**Cross** sends the repeats next door. At 0, each delay feeds only itself. Turned up, 1 feeds 2, 2 feeds 3, and 3 feeds 1. At 100% no delay repeats itself at all, and an echo goes round the three of them, from side to side. It’s a share of **Feedback**, so with **Feedback** at 0 it does nothing.

In **One Into The Next** the first two links are already there, so **Cross** is only the last one: how much of delay 3 goes back to the start. Below 80% **Feedback** it’s held back, so that it can’t run away.

### Why it breaks up

The idea comes from the PT2399, a cheap echo chip meant for things like karaoke mixers, and since adopted by pedal makers for the way it goes wrong.

It stores sound as a stream of single bits. Each one says only whether the wave should go up or down next. That works if they come fast enough. But the chip has a fixed amount of memory, about 44,000 bits, and the only way to make those last longer is to take them more slowly. So **a longer delay means fewer bits for each second of sound**. Stretch it far enough and there aren’t enough to follow the wave. It overshoots, turns back too late, and overshoots again.

The plugin does the same sum. Up to 1200 ms it stays out of the way, which is far longer than the real chip would manage cleanly. That’s the safe zone. Past the line is the danger zone: the sound goes through single bits, and the rate falls away steeply with every step further. Loud sounds drag it down more, so shouting breaks up worse than talking. Past the line, there’s a hiss even when nothing is playing.

Three ways in and out:

- **By hand,** with a delay’s knob.
- **By repeats.** With **Feedback** up, a broken echo goes back in and is broken again.
- **By sloth.** [In and out of the rough](#patches-to-try) does that. A sloth can push a delay past the end of the knob, as far as 2600 ms.

### The way out

- **Level 1**, **2** and **3** are what you hear of each delay. At 0 it’s still running, and still feeding the others through **Cross**. In **One Into The Next**, pull down the first two to hear only the end of the line.
- **Grit** pushes the sound harder into the delays, which rounds off its peaks, then makes every echo duller and rougher. It works at any time, on either side of the line.
- **Width** sets how far apart the delays sit: 1 on the left, 2 in the middle, 3 on the right. At 0 they’re all in the middle.
- **In / Out** is a balance between you and the echoes. At the bottom it’s only you, at the top only the echoes. In the middle you’re 3 dB (decibels, the unit of level) quieter than you came in, which is a small drop.
- **Loop / Out** isn’t a balance, despite the name. It’s a level: how much of the loop you hear directly, added on top of everything else. **In / Out** doesn’t touch it.

Last is a soft ceiling. It rounds off peaks within 3 dB of full.

**If the plugin is on a send,** where the DAW feeds it a copy of a track, push **In / Out** to the top, or you’ll hear yourself twice.

**BYPASS** gives you the sound exactly as it came, so **INPUT** and **MUTE** don’t count. The loop and the echoes go on underneath, howl included, and they’re there when you come back.

## The sloths

A sloth is a slow, chaotic mover. It makes no sound. It only moves controls.

### One route first

1. Press **Reset** on **Three Delays** and **Output**. Play or say something every few seconds.
2. Beside **Delay 1** is a small black knob, tagged **S1**. Turn it up to about 50%.
3. A bright dot leaves the knob’s ring and starts to wander. That’s where sloth 1 has taken the delay. The echo bends in pitch as it goes.
4. Turn the small knob left of noon instead. Now it moves the opposite way.
5. Turn **Speed** up, then down. The dot and the bends speed up and slow down with it.

Every small black knob works like that. It sets how far, and which way. They all start at 0, which is off. The movement goes both ways from where you set the control, and turns back when it meets the end.

Moving a control like this is called modulation. **Reset Mod** puts a section’s small knobs back to 0.

### What they are

Each sloth is a dot following three equations. It circles on one side for a while, then swings across and circles on the other. Mathematicians call the shape a double scroll. Nothing in it is random: each position follows exactly from the one before. But the smallest difference at the start grows until two of them have nothing in common. That’s chaos in the strict sense.

All three follow the same equations, from different starting points and at different speeds. As it opens, **S1** goes round about every four seconds, **S2** every five and a half, and **S3** every seven and a half.

<img src="images/guide-sloths.svg" width="400" alt="The paths of the three sloths over a minute, each circling on two sides, and below them their left to right movement. No two match">

Load the plugin twice and the two copies start in different places, so they don’t move together.

**They do settle down in the end.** Left running, each sloth sooner or later drops into a circuit that it then repeats almost exactly. At the starting **Speed** nearly half have done so within half an hour, and nearly all within two hours. The circuits last about 18, 25 and 34 seconds, so all three together still take a long while to line up.

### What moves what

You can’t choose which sloth goes where. They’re wired in, so that no two controls of the same kind share one. The tag says which it is.

| Sloth | What it can move |
| --- | --- |
| **S1** | **Delay 1**, **Pitch**, **Level 3**, and where delay 2 sits |
| **S2** | **Delay 2**, **Position**, **Level 1**, and where delay 3 sits |
| **S3** | **Delay 3**, **Size**, **Level 2**, and where delay 1 sits |

One sloth reaches four kinds of control, and each kind reads it in a different way:

- **The delays** follow where it is, left to right.
- **The levels** follow how fast that’s changing.
- **Roam** follows how fast the second one is changing.
- **Position**, **Size** and **Pitch** follow the last two added together.

<img src="images/guide-one-sloth.svg" width="400" alt="Sloth 1 read three ways over 30 seconds. The three lines are related, but they peak at different moments">

They belong together without matching. **Delay 1** and **Level 3**, both on **S1**, have next to nothing in common when you measure them. **Pitch** and **Level 3** are closer, and do partly rise and fall together. Turn one of the two left of noon and they’ll pull against each other.

### How far they go

| At 100% | Reaches |
| --- | --- |
| **Delay 1**, **2**, **3** | Up to 2.3 times longer or shorter |
| **Position**, and the levels | The whole range |
| **Size** | Up to 8 times longer or shorter |
| **Pitch** | 12 semitones either way, in whole steps |

The delay amounts start gently: 20% moves the time by about 3%, and 50% by about 23%. The others are even all the way.

### Speed, Roam, Sloths On and Kick

- **Speed** goes from 0.10x to 16x. At the bottom **S1** takes a minute to go round. At the top it goes round more than twice a second, and small amounts on the delays turn into a wobble in pitch.
- **Roam** sends the three delays wandering between left and right. It’s one knob for all three, it only goes one way, and it has no tag. It works even with **Width** at 0.
- **Sloths On** starts lit. Press it and they stop where they are, and every control goes back to where you set it. Press it again and they carry on from the same spot.
- **Kick** throws all three to the opposite side at once. A delay with some modulation on it lurches to a new time. It won’t shake a sloth out of a circuit it has settled into: it carries on round the mirror image.

### Patches to try

Clear everything before each one. Press **Reset** and **Reset Mod** in the three sections that have them, double-click **Speed** and **Roam**, and choose **Side By Side** and **BOTH**. Each patch starts from there. Freezing something means catching a sentence first.

**Reading in the wrong order.** Freeze a sentence and press **LOOP**. Type 0.6 into **Size**, 50 into **Position** and 0.4 into **Speed**. Turn the small knob beside **Position** to 35%. It wanders through the sentence, picking up words as it finds them. Talk over the top: you stay clean.

**In and out of the rough.** Freeze something and press **LOOP**. Pull **Level 1** and **Level 2** down. Type 1000 into **Delay 3** and turn its small knob to 80%. It spends about a third of its time past the line, and the way in and the way out both bend the pitch.

**A tired tape motor.** Nothing frozen. Turn the small knobs on all three delays to 20%, and type 6 into **Speed**. The echoes waver, each at its own rate. Play long notes into it.

**Taking turns.** Freeze something and press **LOOP**. Set **Feedback** to 70%, **Level 1**, **2** and **3** to 50%, the small knob beside each to 100%, **Roam** to 100% and **Speed** to 1. The three echoes swell and sink and change places, and it’s never the same one in front for long.

**A machine in the wall.** Freeze something, press **LOOP**, and choose **One Into The Next**. It’s much louder than the others, so pull **Level 1**, **2** and **3** down to about 30% first. Turn **Size** fully down and move **Position** until the box sits on something loud. Set **Feedback** to 70%, and the small knob beside **Pitch** to 60%. The buzz climbs and drops in steps, and the delays smear them together.

## Reading the screen

| What you see | What it is |
| --- | --- |
| **LAST 4 SECONDS** | What it has just heard, newest on the right |
| **FROZEN** | What it’s holding. The recording goes on, but you can’t see it |
| **Yellow box** | The part that loops, or would if you pressed **FREEZE** now |
| **Orange line in it** | What’s playing |
| **Dots 1, 2 and 3** | Each delay’s time. A bigger dot has its **Level** higher. A brighter one is sounding |
| **Shaded part** | Where a delay breaks up |
| **Dots between L and R** | Where each delay sits |
| **SLOTHS** | The three of them, and where they’ve just been |
| **SLOTHS ASLEEP** | **Sloths On** is off |

A dot on a knob’s ring, or on a fader, is where a sloth has taken it. On the delay knobs it stops at 2000 ms. The screen shows the real time beyond that.

## Pulling it back

1. **It’s howling.** Double-click the **Feedback** knob, not its name. **MUTE** won’t help, as it only stops what’s coming in. **In / Out** at the bottom hides it but doesn’t stop it.
2. **It’s lurching about.** Press **Sloths On** to switch them off. Every control goes back to where you set it, and the small knobs stay put.
3. **It’s a mess.** Press all three **Reset** buttons. A howl dies away in about five seconds.
4. **It’s still moving.** Press all three **Reset Mod** buttons, and double-click the **Roam** knob, which no button resets.

**Reset** doesn’t touch **INPUT**, **MUTE**, **FREEZE**, **Speed**, **Roam**, **Delays Hear**, **Sloths On**, **BYPASS** or how the delays are wired.

## If you get lost

- **No echoes:** check **Delays Hear** isn’t on **LOOP** with nothing frozen. Then **In / Out**, which is all you and no echoes at the bottom, and the three levels.
- **Nothing comes in:** check **Mute audio input** is unticked, and **MUTE** on the panel is off.
- **FREEZE does nothing you can hear:** the loop needs a way out. Either **Loop / Out** is up, or **Delays Hear** is on **BOTH** or **LOOP** and **In / Out** is off the bottom.
- **FREEZE caught silence:** **MUTE** was on, or you pressed it more than four seconds too late.
- **FREEZE is lit but there’s no loop:** the sample rate, an audio setting, has changed, which empties it. Press **FREEZE** off, play something, and press it again.
- **Position only makes the loop shorter:** turn **Size** down first.
- **The small knobs do nothing:** check **Sloths On** is lit.
- **Kick does nothing:** no small knob is up, and **Roam** is at 0.
- **Nothing on the screen moves:** many DAWs only run a plugin while they’re playing.
- **The loop has gone:** your settings are saved with the project, but **what’s frozen isn’t**, and it opens unfrozen. If you want to keep a loop, record the output while it plays. Closing only the window is fine: everything plays on.

## Where it came from

It was inspired by a patch of three modules for Eurorack, a modular synth format, from [Nonlinearcircuits](https://www.nonlinearcircuits.com), designed by Andrew Fitch: **Triple Sloths** into **Let’s Splosh** into **Delay No More**. It isn’t a copy or an emulation of any of them.

- **Triple Sloths** is three slow chaotic circuits. That’s where the idea of the three sloths comes from, and the name. The module’s three run at wildly different speeds, the slowest taking over half an hour to go round, where these are close together.
- **Let’s Splosh** takes in four signals and gives back sixteen, made by adding, subtracting and splitting them. It turns a little chaos into a lot of related movements.
- **Delay No More** runs PT2399 delay chips into each other. It’s the source of the break-up, which is a sound of being pushed rather than driven, and of delays that spill into their neighbours.

The first sketch was wilder than this, and had a Splosh stage of its own. It didn’t add much, so it went. Reading each sloth in more than one way gives the same spread of related movements with nothing extra on the panel. A lot else came out too, to make it something you can play. What stayed was the way things pull on each other: one sloth reaching across four kinds of control, small knobs that turn either way so that two things can move against each other, and **Cross**.

The delays took a few goes. At first they were too clean, like any other delay. Then they broke up too early, and there was no clean echo to be had. So now there’s a safe zone up to 1200 ms, and a danger zone past it that you go into on purpose.

It opens still for the same reason. The chaos is there when you turn it up.
