# Mixology manual

Mixology is part of **Sonicology**: Voxology (vocals), Mixology (the mix) and Masterology (mastering), made to work
together. In your DAW's plug-in list all three are under Sonicology.

Manual for version 0.58.0 (the interface, live meters, the faders in Cubase, FL Studio, Ableton Live, Logic Pro and Cakewalk, Mixology Link, Analyze Mix, the smart
tools: Auto Mix, Polish, Balance, Clean Up, Vocal Pocket, Stereo Architect, Reference Match, the processing: EQ,
Dynamics, Tone and Stereo on any track or on the full mix, Space: reverb, delay and effects on a track or an FX
channel, ducking under the vocal, the Master page's finishing knobs, the suite link: Mixology sees Voxology
on your vocals and Masterology after it, the setup check, presets, the History: undo any change Mixology made, and the Sonicology Rack: the whole suite in one view).

**Setup check.** While the song plays, Mixology watches for problems in the Cubase project that no mixing move can
fix, and puts them at the top of the Mix Assistant (Overview), and in the Tracks page's top bar (click it for the
fix):
- **Your mix arrives in mono**: your tracks play in stereo (or are panned), but left and right are the same at the
  Stereo Out. Usually a mono group channel they play through; Mixology names the one it most likely is (for
  example your music group "Beat") and says which button to click in Cubase.
- **Vocals without Mixology Link**: a vocal with Voxology on it but no Mixology Link, so Mixology can't hear it on
  its own (add the Link under Voxology).
- **Mixology on a mono channel**: it belongs on the Stereo Out.
- **Two tracks with the same name**: Mixology tells tracks, their faders and their Mixology Links apart by name. Until
  you rename one, Auto Mix and the smart tools leave both alone (they say so), and the advice about them may be off.

**Voxology** makes each vocal sound great. **Mixology** makes all your tracks work together.
**Masterology** turns the finished mix into the master.

## What works in this build

| Part | Status |
| --- | --- |
| Interface: all 8 pages, light / dark look | Ready |
| Overview analyzer, loudness, peaks, headroom check | Live (what Mixology hears on its channel) |
| Stereo page: vectorscope and correlation | Live |
| Master page: loudness history, hand-off check for Masterology | Live |
| Tracks page: your real Cubase channels (names, faders, pan, mute, solo), 12 at a time | Live, both ways, through the Cubase bridge |
| The same in FL Studio (mixer inserts) and Ableton Live (tracks and return tracks) | Built and tested against a simulator, not yet in the real programs |
| The same in Logic Pro and Cakewalk, with Mixology as their Mackie Control (8 channels at a time) | New: built and tested against a simulator, not yet in the real programs |
| Mixology Link on a track: its level on the Tracks page, a Trim, the Assist EQ | Live |
| Analyze Mix and the Mix Assistant's advice; track roles; the analyzer's track colours | Live |
| Auto Mix, Balance, Clean Up, Vocal Pocket, Stereo Architect, Reference Match | Live |
| EQ, Dynamics, Tone, Stereo pages: processing on the track you pick (in its Mixology Link) or on the full mix | Live |
| Mono Check (Stereo page) | Live |
| Space page: reverbs, delay, chorus, phaser, special effects on a track or an FX channel (up to three at once), ducking | Live |
| Polish (and Auto Mix): EQ, compression, vocal reverb / delay and the mix's tone proposed for you | Live |
| AUTO on the EQ, Dynamics, Space, Tone and Stereo pages: one track, straight away, one Undo; the Beat role | New: tested in the engine and the browser preview, not yet in a DAW |
| Master page's finishing knobs (Glue, Tilt, Width, Trim on the Full Mix) | Live |
| Suite link: Voxology on your vocals (VOX tag, no second compressor / reverb / delay), Masterology's goal on the Master page, the hand-off to Masterology | Live (needs Voxology 0.52 and Masterology 0.29.3 or newer) |
| Setup check: a mono group or output on the way, vocals without Mixology Link (Mix Assistant, Tracks page) | Live |
| Presets: Mixology's starting points and yours, for tracks, FX channels and the Full Mix | Live |
| History: every change Mixology makes, step by step; go back to any point and forward again | Live |
| Mixology opens as you left it: the History, the advice and the restore points come back with the project | Live (passed in Cubase) |
| Your ears per vocal track: Too quiet / Sounds right / Too loud for one lead vocal track | Live |
| The Mix Assistant knows what's fixed (Done points) and opens the tool that fixes a point | Live: this is what we're testing now |
| Sonicology Rack: every Sonicology plug-in in the project in one view (the Rack tab) | New: tested in the engine, the plug-ins and the browser preview, not yet in a DAW |
| Sonicology Rack: turn knobs and switch modules of any Sonicology plug-in from the Rack | New in 0.27: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: mouse wheel, double-click for the default, one-click fixes in the Rack Coach, a bigger window, the automation and old-beta warnings | New in 0.28: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: UNDO / REDO, A / B and BYPASS for a track | New in 0.29: tested in the engine and the browser preview, not yet in a DAW |
| EQ Dynamic: the EQ page as a dynamic EQ (bells and shelves move only when their part of the sound pushes out) | New in 0.30: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: the SESSION page, gain staging in the Rack Coach, TURN ON HERE on the MODULES page | New in 0.31: tested in the browser preview, not yet in a DAW |
| Sonicology Rack: the track's fader (through Mixology's bridge), SAVE (Voxology's My Chains), Mixology Link's RACK button | New in 0.32: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: the insert-order check (Mixology Link before Voxology on a vocal) | New in 0.33: tested in the browser preview, not yet in a DAW |
| Sonicology Rack: the COACH page (ANALYZE & BUILD for a vocal, through Voxology's Auto-Edit: the plan, why, measured before and after, APPLY / UNDO) | New in 0.34: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: the COACH page on Mixology's tracks (AUTO's rules on all five pages at once, planned first, one History step) | New in 0.36: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: the COACH page on the master (through Masterology's Auto-Master), STOP while the Coach listens | New in 0.37: tested in the engine and the browser preview, not yet in a DAW |
| The Coach after APPLY (Already set / NOTHING TO CHANGE); RACK as a word; the manual in Settings | New in 0.38: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: WHAT TO FIX FIRST on the SESSION page (the Mix Assistant's points, the setup check and the Rack's warnings, worst first) | New in 0.39: tested in the browser preview, not yet in a DAW |
| The Coach's PREVIEW (hear the plan, flip PLAN / YOURS at the same loudness, KEEP PLAN or BACK TO YOURS) | New in 0.40: tested in the engine and the browser preview, not yet in a DAW |
| Sonicology Rack: move a module (drag its row; RESET ORDER), in Mixology Link, Mixology's Full Mix and Voxology | New in 0.41 (fixed in 0.41.1: a module now lands where you drop it): tested in the engine and the browser preview; 0.41.0 tried in Cubase |
| Sonicology Rack: GUIDED MIX (the SESSION page: setup, Analyze Mix, what to fix first, the Coach on each track, the master) | New in 0.42: tested in the browser preview (Mixology's part compiled against JUCE), not yet in a DAW |

Nothing changes your sound until you ask: every processing module starts switched off (the audio passes
through bit for bit). What can change it: the Cubase faders and pans Mixology moves, the Assist EQ / Trim in
each Mixology Link, and the modules you switch on (see "Processing" below).

## Where to put it

Insert **Mixology** on the **Stereo Out** (after your mix, before Masterology). It measures the whole mix
there (FL Studio: the Master insert; Ableton Live: the Main track). The Tracks page shows your channels through the
DAW bridge.

Insert **Mixology Link** on the tracks you want Mixology to hear one by one, after the track's other plug-ins.
It is light (no latency, very little CPU) and passes the sound through, apart from its Trim and the processing
you switch on for that track.

## Your DAW

Settings (the gear) > **DAW**. Mixology finds the program it runs in (Cubase or Nuendo, Studio One, FL Studio, Ableton
Live, REAPER, Bitwig Studio, Cakewalk by BandLab / Sonar) and writes every tip, step and fix for it: where the master channel is, how to lower a
clip's gain, add a send, make a mono group stereo, keep the outputs stereo. "Found: ..." uses the one it found; pick
another if it got it wrong. Voxology and Masterology share it: pick it in any of the three and the others follow (the
newest choice wins, also after you reopen the project). BandLab: pick **Cakewalk** (BandLab's desktop DAW for
Windows). BandLab's web studio (in the browser or the app) can't load plug-ins, so the three can't run there.

**Moving faders works in Cubase, FL Studio, Ableton Live, Logic Pro and Cakewalk.** Mixology moves their faders
through a small bridge script in the DAW, or (Logic Pro, Cakewalk) as the DAW's Mackie Control surface (see "The DAW
bridge" below); the Bridge tab in Settings is named after your DAW. In another DAW, Analyze Mix, the Mix Assistant, Mixology Link and every tool's EQ, compression, space and the mix's tone
work as usual; the Tracks page and the fader and pan moves don't: Auto Mix and Balance list those moves for you to set
by hand (untick their rows to apply the rest). A level and pan control inside each Mixology Link, so this works in any
DAW, is planned (docs/PLAN.md, "Link Mix mode").

## Light or dark

Click the **beaker logo** (top left). Same layout and colours; the background and knobs turn white.
Mixology remembers your choice.

## Pages

- **Overview**: the mix analyzer (your whole mix as a rainbow, and each kind of track as a coloured line:
  Kick, Bass, Drums, Vocals, Instruments, Other), L / R peak meters and loudness, six quick tone knobs (the full
  mix's EQ bands: the EQ page with Full Mix picked shows the same), **Analyze Mix**, and the Mix Assistant.
- **Tracks**: the MixConsole as Mixology sees it, 12 channels at a time. The scroll bar under the strips moves
  through all of them.
  The colour bar on top of each strip is the Cubase track colour. Every strip moves its real Cubase channel
  (see "Moving faders" below). Meters show on strips whose track has Mixology Link.
- **EQ**: six bands on the track you pick (or the full mix). Drag a point to change frequency and gain; scroll on
  it to change the width (Q); double-click it to make that band flat again. **Dynamic** (the chip on the graph's
  top-right corner; click: Off, 35 %, 65 %, 100 %) makes it a dynamic EQ: each bell and shelf moves only while its
  part of the sound pushes out over its usual level (a boomy note gets the cut, the rest of the track stays natural;
  a boost comes in only when that part gets loud). At 100 % a steady sound gets none of a band's move and a sound
  that jumps about 7 dB over its usual gets all of it; at 50 % half the move is always there. Low and high cuts stay
  as they are. Measured: a −9 dB bell on a steady 300 Hz tone, Dynamic 100 %: under 2.5 dB of cut while steady,
  over 5 dB while it jumps 9 dB.
- **Dynamics**: Compressor, Multiband, Transient, Gate / Expand, Limiter, with in / out meters and gain reduction.
- **Space**: Reverb, Delay, Chorus, Phaser, Hall, Room, Special FX on a track or an FX channel (up to three at
  once), each with its own controls, plus the effects' EQ and Ducking (they get quieter while the vocal sings). See
  "Space" below. While an effect is in use and the song plays, its picture comes alive with the beat (Cubase's tempo):
  lights bloom and fade with the reverb's Decay, echoes run down the delay's tunnel at its Time, the phaser's
  rings swirl at its Rate, a wave of light rolls through the hall, the Special FX crystal turns on every beat with
  shock waves and sparks. An effect nobody uses stands still.
- **Tone**: Tone Balance, Loudness, Clip Control, Harmonic, Analog Touch, Final Touch; your mix's tonal balance
  against the style's target (red line), and loudness.
- **Stereo**: Width (and Low / Mid / High Width), Mono Check, and how wide your mix is.
- EQ, Dynamics, Space, Tone and Stereo each have an **AUTO** button in their top row: it sets that page for the track
  you picked, straight away (see "AUTO on a page" below).
- **RACK** (after PRESETS): the Sonicology Rack, every Sonicology plug-in in the project in one view (see
  "Sonicology Rack" below).
- **This manual**: Settings (the gear) > **Manual**.
- **Master**: loudness over the last minute, a checklist for handing the mix to Masterology (the peaks and overall
  loudness count from the last time you pressed play), and four finishing
  knobs on the Full Mix (before Masterology): **Glue** (gentle bus compression), **Tilt** (+ brighter, − warmer),
  **Width** and **Trim** (the level going into Masterology, -24 to +12 dB: Final Touch's Output). Leave the loudness to
  Masterology.

Knobs: drag up / down (hold Shift for fine steps), scroll, or use the arrow keys. Double-click resets.

## The DAW bridge (one-time setup, about 5 minutes)

Mixology moves the real mixer faders through a small script inside your DAW (Cubase's MIDI Remote, an FL Studio
controller script, an Ableton Live control surface) and two virtual MIDI ports. The Sonicology installer puts the
script for each DAW in place. Logic Pro and Cakewalk need no script: Mixology acts as a **Mackie Control** (a hardware
mixer controller both know), on the same two ports. Settings (gear) > **Bridge** (named after your DAW: "Cubase Bridge", "FL Studio
Bridge", "Ableton Live Bridge") shows these steps for the DAW you picked.

**The two ports (every DAW).**
- **Windows:** install **loopMIDI** (free, by Tobias Erichsen). Click **+** twice and name the ports exactly
  `Mixology to Cubase` and `Cubase to Mixology` (the names say Cubase; they work for every DAW). Tick "Autostart" in
  loopMIDI's tray menu.
- **Mac:** nothing to install: Mixology makes these two ports itself while it runs (from the moment the project
  plays in Cubase, FL Studio, Live or Logic; in another DAW once Mixology's window has been open). They exist only
  while the DAW runs, so don't restart the DAW to find them: open its MIDI or control surface settings again and pick
  them there.

### Cubase

1. The Sonicology installer puts the script in place. Without it: copy the `Mixology` folder from the download's
   `Cubase MIDI Remote` folder into `Documents\Steinberg\Cubase\MIDI Remote\Driver Scripts\Local\` (Mac:
   `~/Documents/Steinberg/Cubase/MIDI Remote/Driver Scripts/Local/`).
2. Start Cubase. Open **Studio > Studio Setup > MIDI Port Setup** and untick **In 'All MIDI Inputs'**
   for both Mixology ports.
3. Open the **MIDI Remote** tab (lower zone). "Mixology Bridge" should appear on its own. If it doesn't,
   click **+** (Add MIDI Controller Surface), pick vendor **Mixology**, model **Bridge**, input
   `Mixology to Cubase`, output `Cubase to Mixology`.
4. Open Mixology (on the Stereo Out). **Settings > Cubase Bridge** turns green, and the Tracks page shows your
   channels.

### FL Studio

1. The installer puts the script in `Documents\Image-Line\FL Studio\Settings\Hardware\Mixology Bridge` (Mac:
   `~/Documents/Image-Line/FL Studio/Settings/Hardware/Mixology Bridge`).
2. In FL Studio: **Options > MIDI settings**. In the **Input** list pick `Mixology to Cubase`, tick **Enable**, set
   **Controller type** to **Mixology Bridge** and **Port** to **200**. In the **Output** list pick
   `Cubase to Mixology` and set its **Port** to **200** too (the same number: that is how FL knows where the script's
   answers go).
3. Open Mixology (on the Master insert). **Settings > FL Studio Bridge** turns green.

Mixology's strips are the mixer inserts in use: ones you renamed, or ones with an effect on them (Mixology Link
counts). Unused "Insert 37"s are left out, and the Master is never moved.

### Ableton Live

1. The installer puts the script in `Documents\Ableton\User Library\Remote Scripts\MixologyBridge` (Mac:
   `~/Music/Ableton/User Library/Remote Scripts/MixologyBridge`). Restart Live after installing.
2. In Live: **Settings > Link, Tempo & MIDI** (Live 11: Preferences > Link / Tempo / MIDI). In the first free **Control Surface** row pick **MixologyBridge**,
   Input `Mixology to Cubase`, Output `Cubase to Mixology`.
3. Open Mixology (on the Main track). **Settings > Ableton Live Bridge** turns green.

Mixology's strips are Live's tracks, then its return tracks, in mixer order; the Main track is never moved. Live
shows dB with one decimal, so an exact value you type lands within 0.05 dB.

### Logic Pro (Mac)

1. Nothing to install in Logic. Mixology (on the Stereo Out) makes the two ports as soon as the project plays.
2. Logic often finds the Mackie Control by itself (Settings > Logic Pro Bridge turns green). If not: **Logic Pro >
   Control Surfaces > Setup**, **New > Install**, pick **Mackie Designs: Mackie Control**, **Add**. With it selected,
   set **Output Port** to `Cubase to Mixology`, then **Input Port** to `Mixology to Cubase`.
3. Mixology's strips are the 8 channels the Mackie Control shows (Logic's tracks, in order). Logic shortens names to
   6 letters ("LdVcl"): Mixology matches them back to your tracks' full names through their Mixology Links. A short
   name that fits two of your tracks stays short (a guess could move the wrong fader): rename one so they differ.

### Cakewalk (Windows)

1. Nothing to install in Cakewalk (the two loopMIDI ports above are all it needs).
2. **Edit > Preferences > MIDI > Devices**: tick `Mixology to Cubase` under Inputs and `Cubase to Mixology` under
   Outputs, **Apply**.
3. **MIDI > Control Surfaces**: **Add New Controller/Surface** (the star), pick **Mackie Control**, Input Port
   `Mixology to Cubase`, Output Port `Cubase to Mixology`, **OK**, **Apply**.
4. Open Mixology (on the Master bus). **Settings > Cakewalk Bridge** turns green. The strips are the 8 tracks the
   Mackie Control shows; names are matched back to your tracks' full names as in Logic.

**How exact are Logic and Cakewalk?** A Mackie Control sees fader positions, not dB. Mixology knows where each DAW puts
0 dB and +6 dB, and learns the rest of the curve whenever the DAW's display shows a fader's dB (Logic does when you
edit a volume). Until then a move can be off by a fraction of a dB (more far below 0 dB): this is what we're testing.
Cakewalk's faders have 1024 steps, so a move lands within about 0.1 dB of what it aims for. Pans move in the DAW's
own steps (Logic: -64 to +63).

## Moving faders

Every strip on the Tracks page moves its real mixer channel (Cubase's MixConsole, FL Studio's mixer, Live's tracks):

- **Drag** the fader. **Double-click** the fader cap for 0 dB.
- **Mouse wheel** over a fader: 0.5 dB per notch (hold Shift for 0.1 dB).
- **Click the level** under the fader and type an exact value (`-6`, `0`, `-inf`), then Enter. Mixology keeps
  adjusting until your DAW shows exactly that number.
- **Pan** knob, **S** (solo) and **M** (mute).
- Moves made in your DAW show up in Mixology right away.

**More than 12 channels: the scroll bar** (top of the Tracks page) shows which 12 you see among all of them
("13–24 of 41"). Drag it, click where you want to be, or scroll the mouse wheel over it: the strips follow when you let
go (well under a second). The first time you open the Tracks page, Mixology reads every channel once to learn their
order ("Reading your channels…": the strips step through your project and come back). After you add, move or
rename tracks, touching the scroll bar reads them again.

**Padlock = protect.** Click a strip's padlock and it turns gold: Mixology will never move that channel (later
also Auto Mix won't). It is saved with the project and follows the channel when the bank moves.

**Restore.** Before Mixology changes a channel the first time, it remembers how it was. A small **↺** on a strip
puts that channel back; **↺ Restore** on the top bar puts back every channel Mixology changed (channels outside the
12 in view: move the bank to them and press Restore again). Settings > Bridge > **Keep the mix as it is
now** makes the current mix the new starting point. The restore points are saved with the project: Restore still
goes back to how the song was before Mixology's first change after you open it again.

Safety rules (always on):

- Every move names the channel you were looking at. If the bank moved or tracks were reordered or renamed in
  between, the move is refused (in Mixology, and again by the bridge script) instead of landing on another channel.
- A channel with automation **Write (W)** on is never moved (red **W** on the strip), so no automation gets
  recorded by accident (Cubase). FL Studio: no moves while it records. Live: no moves while it records with
  Automation Arm on. Logic and Cakewalk don't tell Mixology: keep Mixology's tracks in Read or Off while it moves
  faders. With **Read (R)** on (green **R**) you get a warning: if that channel has volume
  automation, playback moves the fader back.
- The Stereo Out (FL Studio's Master, Live's Main) is never part of the bank.
- Two channels with the same name: you can move them on the Tracks page, but Restore, Mixology Link and Auto Mix
  can't tell them apart (the name shows in amber, and the Mix Assistant says which name). Give one a different name.
- **Faders that move together** (Cubase's Q-Link left on with several channels selected, linked channels, tracks
  selected together in FL Studio or Live, a group with its volume linked in Logic or Cakewalk): when Mixology moves
  one fader, your DAW moves the others too, so every move lands on several channels. Mixology notices it from the
  faders themselves (a channel it didn't touch moving right after it moved another one, by the same amount, twice;
  after one such move it makes a small test move on that channel, 1.5 dB, and back). Then it stops what it was
  doing (Auto Mix, Balance, an Undo...), puts back the faders it had already moved (moving those back moves the
  linked ones back too), and a window says which channels move together and how to stop it in your DAW:
  - Cubase: Q-Link is on in the MixConsole (the Q-Link button at the top left) with several channels selected, or
    the channels are linked (Link Channels): switch Q-Link off, or click one channel so only it is selected (linked
    channels: right-click one > Unlink Channels).
  - FL Studio: several mixer tracks are selected in the Mixer: click one mixer track so only it is selected.
  - Ableton Live: several tracks are selected: click one track's title bar so only it is selected.
  - Logic Pro: several channel strips are selected in the Mixer, or they are in a group with Volume linked: click
    one channel strip so only it is selected, or untick Volume in the group's settings (Group Settings).
  - Cakewalk: the tracks are in a Quick Group or a fader group: click one track so only it is selected, and take
    the faders out of the group (right-click a fader > Remove from Group).
  - Studio One, REAPER, Bitwig (no fader bridge yet): selected tracks and groups move together there too, worth
    knowing when you set the faders from Mixology's list by hand.
  Once it's off, run Auto Mix (or the tool it stopped) again. A fader you move yourself, or automation playing
  (Read), never counts as linked.

## Mixology Link

Mixology Link is a small plug-in for each track. Version 1:

- **Shows the track's level** on its strip in Mixology's Tracks page (the meter shows the level after the fader,
  like Cubase's own meters). Its own window shows peaks and loudness too.
- **Knows which track it is on**: Cubase tells it the track's name and colour. Mixology pairs it with the channel
  of the same name (green chain icon on the strip). If two tracks share a name, the colour decides; if that's the
  same too, the chain turns amber and nothing is paired until you rename one.
- **Trim**: a clean volume change before the fader (-24 to +24 dB). Reference Match uses it to level-match your
  reference song.
- **Assist EQ** (bottom of its window): a **Low Cut** (12 dB / octave), a **Mud** dip (200 - 600 Hz) and a
  **Pocket** dip (1 - 6 kHz). Clean Up and Vocal Pocket set them; you can also change them like any plug-in
  parameter in Cubase (automation works). **Clear** takes them out. When they're off, the Link passes the audio
  through bit for bit.

- **Processing** (Milestone 5, bottom of its window): the EQ, Dynamics, Tone and Stereo modules Mixology's pages
  switched on for this track (see "Processing" below). **On / Off** switches all of them off for a before / after.
  Only the Limiter adds latency (5 ms, while it's on); Cubase compensates.
- **RACK** (top right of its window): the Sonicology Rack, opened on this track (see "Sonicology Rack" below).

Each Link also listens to its track about five times a second (tone in 31 bands, loudness, punch, stereo width,
left / right balance) for Analyze Mix and the analyzer's track colours. It runs on a background thread and
costs very little.

## Analyze Mix and the Mix Assistant

Analyze Mix listens to every track that has Mixology Link, and to the whole mix, while the song plays. Then the
Mix Assistant tells you, in plain words, what stands out, with **Do I need to fix it?** and how.

Every Mixology Link measures its track at the same moments (five times a second, on one shared clock), so Analyze
Mix can compare tracks moment by moment: whether two tracks really play together, the vocal against the beat. Update
Mixology Link together with Mixology (an older Link measures at its own moments).

1. Insert Mixology Link on your tracks (after their other plug-ins). Pick your mix style in the header.
2. Press **ANALYZE MIX**. Mixology first reads every channel's fader in Cubase (a second or two; the Tracks
   page flickers while it pages through).
3. Press play in Cubase. Play the busiest part (the hook or the drop): **20 seconds is enough**, up to 60.
   Press **Finish now**, or it finishes by itself at 60 seconds.
4. The Mix Assistant lists what it found, the things worth fixing first. Click a point to read it in full.
   A point a smart tool can fix has a button for it (**OPEN VOCAL POCKET ›**, **OPEN BALANCE ›**, **OPEN CLEAN UP ›**,
   **OPEN POLISH ›**): it opens that tool with its changes, to look at and apply.
5. Once a tool (or you) fixed a point, it moves to the end with a green tick: **Done since Mixology listened: play
   the song to check it**. The point is still about the mix as Mixology heard it before the fix; when it hears the
   song again (Auto Analyze while it plays, or Analyze Mix) the point goes, or comes back if the fix wasn't enough
   (then the tool offers a little more).

What it looks at:

- **Vocal level**: how loud the lead vocal sits against the rest of the mix while it sings, compared with your
  style (country, pop, R&B and folk sit the vocal more forward than rock). The rest of the mix is what Mixology
  hears on the Stereo Out, so a beat without a Link still counts. Since 0.55, sound on the Stereo Out that comes with
  the vocal counts for the vocal, not the beat: a vocal group, processing after the vocal's Link, its reverb and delay
  returns (Mixology checks what the Stereo Out holds while the vocal rests and while it sings). Before, that sound
  counted as music, so the vocal read buried and Auto Mix turned the music down. Each lead vocal track is also measured on its own
  (while it sings), so you can set your ears for one track (see "One vocal track at a time" below).
- **Kick and 808 / bass (punch)**, measured against released songs with separate kick and bass tracks (rap songs
  for Hip Hop, Trap, R&B, Afro and Latin; pop and electronic songs for Pop and Electronic). Mixology only names what is
  outside about 9 in 10 of them:
  - **Kick and bass fight for the low end**: when they hit together, most of their low end sits in the same place
    (released songs share 45-75 %; more than that is a fight).
  - **The kick hides under the bass**: the kick has much less low end than the 808 (in released songs it has about as
    much or more).
  - **The kick sits low in the mix**: the kick is quieter against the whole mix than in released songs of your genre.
  - **The kick's hits are flattened**: its peaks hardly stand above its body (heavy compression, a limiter or a
    clipper on it), so it loses the snap that makes it punch.
  - **The 808 / bass is mostly deep sub**: very little of it at 80-250 Hz, the part phones and car speakers play.
  The last three need Mixology Link on the kick and the 808 tracks and a genre with measured songs (the first two
  work in every genre). The 808 check ("mostly deep sub") also works without a kick track (since 0.50).
- **The drums on one track** (a drum loop or a whole kit on one channel, named "Drums ...", "Drum Loop" or "Kit", with
  no kick, snare or hats tracks of their own): **The drums sit low in the mix** when, while they play, they are further
  under the whole mix than in 9 in 10 released songs of your genre (kick, snare and hats together: about 6 dB under in
  rap, 9 dB in pop and electronic). This low, the kick can't punch and the 808 and the vocal take over. Before 0.50
  only a kick on its own track was judged, so a song with its drums on one loop got no drum advice at all.
- **Words covered**: instruments as loud as the vocal at 1.6 - 4 kHz (where words are understood).
- **Tone against your style**: muddy low mids, boxy mids, harsh upper mids, too much or too little low end, dull or very
  bright top. **Boxy mids** (since 0.56) is 500 - 800 Hz over your style: the cardboard, small-room sound that crowds
  the vocal. It names the instruments carrying the most of it (never the kick or the 808 / bass). When most of it is
  the vocal (since 0.57), it names the vocals carrying it too, and FIX IT trims them a little: in **Voxology's Tone EQ**
  where Voxology shapes the vocal (Voxology 0.81 or newer), else on Mixology's EQ page, 1 - 2 dB at most (a vocal's
  body lives there). Mixology's Voxology cuts on one vocal add up to 3 dB at most (since 0.58, counted from the History,
  so an Undo counts back): after that it says what's left is the voice itself. The low end is also judged in two halves, so one can't hide the other: **deep sub** (40-63 Hz, felt
  more than heard: phones and most speakers can't play it, but it still uses up loudness) and **punch** (80-125 Hz,
  the part of the kick and 808 that phones and car speakers play). Released songs differ a lot down there (the 808's
  note moves it), so Mixology only names a half that is clearly outside what songs in your style have: "Lots of deep
  sub", "The bass punch is light" or "Boomy bass".
- **A track that cancels itself in mono**: its left and right work against each other (usually a stereo widener or a
  wide chorus on it, or the audio itself), so on phones, Bluetooth speakers and club systems, which play in mono, it
  gets thin or disappears. **FIX IT** on that point flips the track's right side in its Mixology Link (Stereo page:
  Flip right side): it stays wide in stereo and full in mono. Check it with MONO CHECK; undo it in the History if it
  sounds odd in stereo, and remove the widener instead.
- **The 808 / bass against the kick**: when the 808 plays clearly louder (or quieter) against the kick than in
  released songs of your genre ("The 808 / bass is loud against the kick"), **FIX IT** (or **OPEN BALANCE**) turns it
  to where released songs have it. When the whole mix's low end is already where released songs have it (or
  lighter), the 808 isn't the problem: the point says **The kick is quiet next to the 808 / bass**, and FIX IT brings
  the kick up (up to 4 dB) instead of taking the 808 down.
- **Mixology can't measure your vocal against the music here** (since 0.53): after Balance or Auto Mix moved the vocal
  against the music by 3 dB or more, the next fresh listen (Auto Analyze or Analyze Mix) checks that the vocal moved
  about that much. When it hardly moved, something between your tracks and Mixology on the Stereo Out changes the
  level (most often a plug-in before Mixology there, which makes the mix sound louder than your tracks add up to),
  and another move would only push further: before 0.53 four Auto Mixes in a row could turn a song into all vocal and
  a little music. So Balance and Auto Mix stop moving the vocal against the music in that project (and leave channels
  without a Link alone), and this card says why. Set the vocal by ear with your faders, or put Mixology in the first
  insert slot on the Stereo Out and press **FIX IT** to let it measure again.
- **Low rumble** in tracks that don't need low end (vocals, keys...): a low cut makes room.
- **Stereo**: low end that isn't centred; tracks or a mix that could fall apart in mono.
- **Left / right balance**: a mix that is louder on one side, and the tracks pulling it there (for example
  several guitars all panned hard left).
- **A mono mix**: left and right of the Stereo Out the same (a mono group or output on the way). Panning then
  changes nothing, so Stereo Architect leaves the pans alone.
- **Tracks you can hardly hear**, tracks running very hot, and headroom for Masterology.
- **Channels without Mixology Link**: listed, so you know what the advice leaves out. The list comes from the channels
  Analyze Mix reads at the start, so renamed or deleted tracks drop out of it.

**FIX IT on a point** (since 0.48). Most points have their own **FIX IT** button. It makes only the changes for that
one point, on the tracks it names, and nothing else; like a smart tool's Apply, the change goes into the History, so
you can undo it there. Then play the song for about 20 seconds: when the point is fixed, it goes (with Auto Analyze
on), or press Analyze Mix. What each one does:

| Point | What FIX IT does |
| --- | --- |
| Muddy low mids, low rumble | Clean Up's cuts for it (the mud cuts, or the low cuts) |
| Boxy mids | A wide EQ dip (1.5 - 3 dB) where the mix is boxiest (500, 630 or 800 Hz) on the instruments carrying the most of it, the biggest the deepest, in a free EQ band. When most of it is the vocal: 1 - 2 dB out of the vocals carrying it, in Voxology's Tone EQ (its Mud or Nasal band, listed as "Voxology EQ"; Undo puts it back) or, without Voxology, on Mixology's EQ page. Polish and Auto Mix make the same changes |
| Dull or very bright top, harsh, too much or too little low end | The Full Mix's Tone Balance knob, part of the way toward your style |
| The bass punch is light / boomy | A bell around 100 Hz on the 808 / bass tracks (up for light, down for boomy), in a free EQ band |
| Lots of deep sub | A low shelf at 50 Hz turned down on the 808 / bass tracks |
| Kick and bass fight for the low end | The 808 / bass dips a little where the kick hits hardest |
| The kick sits low in the mix | The kick's fader up (at most 4 dB) |
| The kick hides under the bass, the 808 is loud (or quiet) against the kick | The 808 / bass faders to where released songs have them, but never so far that the mix's low end gets thinner than released songs (then the kick comes up instead) |
| The kick's hits are flattened | Dynamics' transient shaper on the kick: more attack |
| The drums sit low in the mix | The drum track up (at most 4 dB): its fader, then its Mixology Link's Trim once the fader is at the top |
| The 808 / bass is mostly deep sub | Tone's Harmonics on the 808 / bass, so phones and car speakers play its note |
| Low end not centred | Polish's change for it (the low end made mono) |
| A track cancels itself in mono | The track's right side flipped (Stereo page) |

The EQ and Tone changes need Mixology Link on those tracks (the Full Mix's on the Stereo Out). If a change can't be
made (no Link, all six EQ bands in use, a fader Mixology can't move), FIX IT says why and changes nothing. A point
without FIX IT (vocal level, words covered, panning) has the smart tool button that fixes it.

**Auto Analyze** (the switch under the advice, after your first Analyze Mix): whenever the song plays, Mixology
keeps listening and checks the advice every 15 seconds; the cards change only when the advice really changed ("Auto
Analyze, updated 2:14 PM"). When you move a fader or change a track's processing, it listens again from that moment
(the first check 20 seconds later), so the advice is always about the mix as it is now. It pauses when the song stops,
while Mixology applies a plan and while you listen to your reference song; it keeps listening with Mixology's window
closed (once the window has been open, or from the start in Cubase, FL Studio, Live, Logic and Cakewalk). It
only gives advice: it never moves anything. Voxology and Masterology don't move anything by themselves either, and the
three never chase each other's changes (see The three talk to each other). Your choice is saved with the project: open the project again and Auto
Analyze is still on and carries on from the advice you had. (A project saved before Mixology 0.14 has no advice
saved: there it reads the faders once when you press play, as Analyze Mix does, and the first advice comes about
20 seconds in.) Pick another style in the header and the next check gives advice for that style.

**Open the project again** and the advice is still there: the Mix Assistant says **Last session (Oct 15, 9:12 PM)**
over it. Mixology keeps what Analyze Mix heard with the project, so the smart tools work straight away and a role
you change still updates the advice. With Auto Analyze on, it listens again when you press play and the cards (and
the line above them) change when the mix sounds different now. Press **Analyze Mix** any time to start fresh.

**Recorded too hot?** When Voxology's Auto-Edit finds a vocal clipped or over the top of the meter in the recording
itself, Auto Mix, Balance, Polish and Vocal Pocket show **FIX THIS FIRST** above their changes: lower that vocal's clip
gain (how, in your DAW), then let Analyze Mix hear it again (Auto Analyze does it by itself). Their level moves are worked
out from how loud the vocal is now, so fixing it after would change the balance again. With more than one point the box
folds to one line (which tracks) so the changes stay readable: **SHOW** opens it, **HIDE** folds it again.
**FIX IT** (since 0.43, with Voxology 0.80 or newer) does it for you: each listed vocal's Voxology turns its **Input**
down until the loudest words peak around -6 dB, and moves its gate, Rider, Compressor and Saturation with it, so the
vocal sounds the same, only at a normal level. Then play the song for about 20 seconds so Mixology hears the new levels,
and open the tool again. Lowering the clip gain at the source is still a little better (your DAW's meters then read
right too); with an older Voxology FIX IT says so and you lower the clip gain by hand.

**Your tracks** (button under the Mix Assistant) shows what Analyze Mix heard for each track: its role, level
after the fader, peak and width. **Live view** switches the Mix Assistant back to the live readings.

**Track roles.** Mixology guesses each track's role from its name ("808", "Lead Vox", "Hi Hat"...), and from its
sound when the name doesn't say. It reads whole words, and what the track is wins over the part of the song:
"Keys - Verse" is keys, "Hats - Chorus" is hats, "Vox Double" is ad-libs, "Vox Delay" is an FX return. A song part on
its own ("Verse 1", "Hook") counts as a vocal. Click a strip's icon on the Tracks page (or the role in Your tracks) to set it
yourself, or to **leave a track out of Analyze Mix** (a reference song, a printed stem). Your choices are saved
with the project and the advice updates straight away, without listening again.

**Beat (whole)** is the role for a whole instrumental on one track (a two-track beat you sing over, common in hip hop,
R&B and pop): kick, snare, 808 and the rest already mixed together. Mixology finds it by name ("Beat", "Instrumental",
"Inst", "2-Track", "Riddim", "Backing Track", "Music", "Prod. by ..."; not "Beatbox", "Beat Vox" or Logic's "Inst 1")
and by sound (lows, mids and highs all at once, through most of the song). A track where Voxology runs in **Beat
mode** is a Beat too (unless you set its role yourself). On the Tracks page it has a note icon in violet; in the
analyzer it counts with the instruments. What changes for a Beat: Balance sets the vocal against it (the music) but
doesn't judge the instruments on top of it against each other (it can't hear the beat's own kick or 808); Stereo
Architect keeps it in the middle and never pairs it; Clean Up never cuts its low end; Vocal Pocket can dip it where it
covers the words; Polish and AUTO treat it like a finished mix (its tone against your style, at most a gentle glue,
no reverb on top, its low end in the middle). Roles saved before this version load as they were.

## The smart tools (left of the analyzer)

Every tool works from the last **Analyze Mix**, so analyze first (and again after big changes). Fader moves since
then are allowed for: apply a plan, open it again, and it finds nothing more to do (unless something was limited
to 6 dB). Each one opens a
list: every change it wants to make, **now → new**, and why, in plain words. Untick anything you don't want.
**Nothing changes until you press Apply.** Afterwards **Undo** puts back exactly what that tool changed (a fader or pan you moved yourself since then stays as you set it).

- **Balance**: fader levels. Each kind of instrument against the others (kick, 808 / bass, snare, hats, keys,
  synths, guitars; one "Drum Machine" track counts as the whole kit) using your genre's usual balance; only clear
  outliers move. A fader stops at +6 dB: what a track still needs past that goes on its Mixology Link's **Trim**, as a
  row of its own ("Trim +0.0 dB → +2.2 dB", since 0.50; before, it was only a note under LEFT AS IT IS). A Trim
  Mixology moved since it listened counts like a fader moved since. The 808 / bass also has to agree with the whole mix's low end (40 - 125 Hz): Balance never turns
  it down so far that the low end gets thinner than in released songs of your genre (or at all, when it's already
  thinner), and never up so far that it gets boomy. If the 808 reads loud next to the drums while the low end is just
  right, the drums are what's quiet: Balance says so and leaves the 808 (since 0.49; before, it could cut every
  808 / bass track by 6 dB and take the weight out of the beat). Drums on one track (a kit or loop, no kick, snare or
  hats tracks of their own) keep at least the level against the whole mix that "The drums sit low" asks for: Balance
  doesn't move the band up past them or pull them under it (since 0.58; before, FIX IT raised the drums and Balance
  pulled them back down, again and again). After **Apply** each change it made shows a green tick (done); play the song for about 20 seconds
  so Mixology hears the new balance before you open Balance again. The 808 / bass against the kick is measured on released songs: in rap the 808 sits about 5.5 dB
  under the kick (Trap 4 dB, as its 808s sit more forward), in pop and electronic 2.5 dB (before version 0.46.0
  Balance put a hip hop 808 1 dB over the kick, which buried the kick's punch). Then the lead vocal against the rest of the mix, at most 4 dB per Apply, and ad-libs under the
  vocal. The overall loudness stays the same, so you can judge before / after fairly (louder always sounds
  "better" at first). Tracks of one kind move together, so their balance among themselves stays yours. Channels
  without a Link (e.g. a printed beat) move with the rest of the band only when none of your instruments has a Link
  of its own; when such a channel carries a big part of the band, Mixology doesn't judge the instruments against each
  other (it can't hear the beat's parts). When your instruments do have Links, a channel without one is most likely a
  group they play through (like Voxology's "Beat" group) or a part of its own (a one-off vocal): since 0.54 Balance and
  Auto Mix leave it where it is and ask "Do your instruments play through it?". **Yes** makes it the **Music group**
  (the same as the Tracks page's Music group): the music then moves on that one fader. Before, Auto Mix moved the group
  and every instrument in it, so the music moved twice as far. A channel where Voxology listens in **Beat** mode (its key
  feed, like the user's "Beat" group that only tells Voxology the key) is never counted or moved as music when it has
  no Link (since 0.54.2): it isn't part of what you hear. Only if your instruments really play through it, mark it as
  the Music group yourself (test: mute it; if all the music goes silent, they play through it).
  **Your vocal, your ears.** At the top: "Your vocal right now sounds: Too quiet / Right / Too loud". Mixology
  measures where your vocal sits; your answer sets where it should sit, saved with the song. The advice, Balance
  and Auto Mix follow it from then on ("Use the style's level" goes back to the genre's usual level, as released
  songs have it, on every vocal track since 0.51.1). Your setting shows next to released songs' level ("Aiming for your
  setting (+0.2 dB against the band: 2.2 dB louder than released Hip Hop - West Coast songs (-2.0 dB))"), so a setting
  that keeps the vocal far louder or quieter than released songs is easy to spot. The same buttons are on the Mix
  Assistant's vocal points. A vocal setting saved before version 0.52 was made against Mixology's older levels
  (before they were measured on pro songs), so 0.52 clears it once, for the whole vocal and each track: Balance and
  Auto Mix start from the pro level, and your ears set it again from there.
  **One vocal track at a time.** A verse and a hook on their own tracks can want different levels. On the Mix
  Assistant's vocal point, **Set it for:** lists your lead vocal tracks: click one (it lights up), and Mixology says
  where that track sits while it sings; then **Too quiet / Sounds right / Too loud** set it for that track only (the
  window stays open for the next one). **All vocals** sets the whole vocal again; **Follow the whole vocal** takes a
  track's own setting away. Balance and Auto Mix then move each vocal track to its own level (the band makes room for
  the average), and the advice checks each one. Saved with the song.
  **Make room for Masterology** is a separate line at the bottom, unticked: "the whole mix -12.8 dB in one go" when
  the mix peaks at about +6.8 dB. It turns down Mixology's own **Final Output** on the Full Mix (Final Touch, on the
  master channel: Cubase's Stereo Out): one gain on the whole mix, after Mixology's own processing and before
  Masterology. Every track, FX return and group goes down together, also the ones that didn't play while Analyze Mix
  listened (a chorus while it heard a verse), so the balance stays exactly as it is, and Undo takes it back in one
  step. If Final Touch
  was off it switches on with its Width, Air and Glue left neutral. The amount comes from the mix's peaks where that
  gain sits (Mixology's own output since you last pressed play, or what Analyze Mix heard, whichever is higher), aiming
  for peaks around -6 dBTP (under -3); a Final Output you already set counts, so it is never applied twice. **The mix
  then plays that much quieter until Masterology brings it back: run Auto-Master in Masterology afterwards (again, if
  it already ran).** Best done last, when the balance is right. Very hot mixes: Final Output goes down to -24 dB at
  most; the line says how much is still left (pull all the track faders down together for the rest). Without
  Mixology on the master channel it isn't offered (the list says why): pull all the track faders down together
  instead. **Once you've made room**, it isn't offered again when later mixing makes the mix a dB or two louder: only
  when the peaks reaching Masterology pass -3 dBTP (its own limit), and then the line says the mix got louder since.
  The Mix Assistant's headroom point counts the room on Final Output as done, also after a new Analyze Mix.
- **Stereo Architect**: pans. Kick, bass, snare and the lead vocal in the middle. **Doubles** spread left and right
  (if one is already out on a side, it stays and its partner mirrors it). A name only says who *might* be a double
  ("Electric Rhythm" / "Electric Rhythm (D)", "Keys 1" / "Keys 2", "Vox Chorus 1" / "Vox Chorus 2"): Mixology spreads
  them only when Analyze Mix heard both play at the same time with their levels moving together, the way the same
  part played or sung twice does. Two different parts of a chorus, a call and its response, a lead and its ad-libs
  keep their pans, and the list says why in one line ("... sing at different times (different parts), so their pans
  stay"). Pairs it didn't hear together (one only plays in a part of the song Analyze Mix didn't hear) keep their pans
  too: play the part where both play and Analyze Mix again. Left and right you typed in the names ("Gtr L" / "Gtr R",
  "Left" / "Right") count as they are. A vocal part that sings while its name partner doesn't is a lead part: it
  belongs in the middle like the lead vocal. A mix that leans to one side is evened
  out with the tracks pulling it there. It only pans **mono** tracks: for a stereo track Cubase doesn't tell
  Mixology where its panner really sits. If Cubase reports pans your mix doesn't match (stereo tracks with Cubase's
  Combined Panner show one side only, e.g. "L100" on a full-width track), it leaves the pans alone and says so.
- **Clean Up**: Assist EQ. Low cuts on tracks with rumble they don't need (on vocals about 90 Hz; on keys and synths
  50 Hz, and only for rumble below about 45 Hz: their low notes are part of the sound), and mud
  dips (200 - 500 Hz) on the tracks carrying it when the mix is muddier than your style: the three carrying the most,
  five when the mix is 4 dB or more muddier than your style. When Mixology hears the mix with those dips in and it is
  still muddy, they go deeper (1 - 2 dB at a time, at the same frequency), up to 6 dB on an instrument and 4 dB on a
  vocal (it keeps its body). Once they're all at that limit, Clean Up says what's left, and the Mix Assistant's point
  says **Mixology has done what it can** with the rest to do by hand (a vocal's own boominess: Voxology's Tone EQ,
  or a little more distance from the mic next time you record).
- **Vocal Pocket**: Assist EQ. Gentle dips (2 - 4 dB) at 1.6 - 4 kHz in the instruments that cover the vocal's
  words, each where it overlaps the vocal most (always inside 1.6 - 4 kHz, the range the advice measures). When
  Mixology heard a track with its dip already in and it still covers the words, the dip goes a little deeper (at
  most 6 dB; past that, turn the track down or pan it instead). A dip made since Mixology listened counts as done; a
dip outside 1.6 - 4 kHz (e.g. at 5 kHz, from Mixology before 0.16) doesn't count: Vocal Pocket moves it. A dip
  already inside 1.6 - 4 kHz **stays where it is** and only ever gets deeper (Clean Up's mud dips too): once a dip is
  in, the overlap is biggest somewhere else, and before 0.25.1 the next Auto Mix moved the dip there, taking the old
  cut away (sometimes shallower). The list's NOW side shows the dip's own frequency.
- **Polish**: processing in each track's Mixology Link, worked out from what Analyze Mix heard. Every kind of track
  gets the same rules as the **AUTO** buttons on the processing pages (the table in "AUTO on a page" below), so Polish
  after AUTO, or AUTO after Polish, finds nothing more to do. A track that fits gets nothing.
  - **EQ**: a low cut where there is rumble the track doesn't need, a dip where it is muddy (250 - 500 Hz) or boxy
    (kick, snare), a harsh spot softened, a dull lead vocal's presence (around 3.5 kHz) and air, a dull snare's crack.
    Small moves (usually 1.5 - 4 dB, never more than 6), in an EQ band that's free (or the one already doing that job:
    it's adjusted, never doubled).
  - **Tone Balance** on a track: a dull or sharp top, a boomy low end, a broad tilt of at most about 3 dB. Polish
    makes each fix once: on the EQ or on Tone Balance, never both.
  - **Compressor**: where a vocal, the bass, keys, guitars or synths swing a lot in level between loud and quiet parts
    (about 4 dB off the loud parts); at most a gentle glue (1.5:1) on a whole beat. A track that is even already
    (Voxology on the vocal, for example) or that has a compressor switched on is left alone. **Multiband** for a bass
    whose low end jumps from note to note; the **Transient** shaper on a kick or snare whose hits are squashed or very
    spiky; a **gate** (drums) or gentle **expander** (vocals, guitars) only where Analyze Mix heard a steady noise
    floor between the phrases.
  - **Width**: a stereo kick, 808 or beat whose lows are spread gets them centred (Stereo, Low Width 0 %); a narrow
    stereo keys, synth, guitar or backing vocal a little wider (up to 140 %); a very wide track that falls apart in
    mono a little narrower (85 %).
  - **Space**: a reverb for the lead vocal. If you have an FX channel with Mixology Link (named like "FX 1-...",
    "Verb", "Delay"...), it goes there, 100 % wet, ducking under the vocal; send the vocal to it in Cubase at 0 dB
    (the list reminds you). Its **LEVEL** is set so the reverb sits where your style wants it under the vocal (about
    20 dB under in hip hop, 17 in pop / rock, 14 in gospel); with a send already in place, Mixology hears how much
    goes in and allows for it. If a reverb on an FX channel is already there, Polish checks its level and offers to
    turn it down (or up) when it's more than 3 dB off. When the vocal needs no EQ, the list says why ("already
    sounds balanced"). Without one, a little plate on the vocal itself (12 %). Hip hop, trap, R&B: a short plate;
    gospel, worship, cinematic: a hall. Ad-libs get a ping-pong delay (in the urban and pop styles). Snare, keys, guitars, synths and
    percussion get a small room, plate or hall by your style (trap stays dry, hip hop nearly dry, rock rooms,
    gospel / worship halls); kick, bass, hats and a whole beat stay dry. Effects you
    set up yourself are left alone (the notes name them, all of a track's layers), and a track playing two reverb
    types at once gets a tip: stacking two spaces can wash the sound out.
  - **The mix's tone**: when the whole mix is clearly short of (or has too much) low end, presence or air against
    your style, a gentle Tone Balance on the Full Mix.
  Apply and open it again: it finds nothing more to do. Undo puts every setting back.
- **Auto Mix**: all of the above together (levels, pans, Clean Up, Vocal Pocket and Polish). Clean Up and Vocal Pocket
  count what a track's EQ already cuts (yours, AUTO's or Polish's): nothing is cut twice.
- **Reference Match**: put a finished song you like on its own track under yours (same bars), insert Mixology
  Link on it and mute the track (its Link still hears it). Analyze Mix, then pick it in Reference Match. You see
  both tonal curves, five regions in words ("2.4 dB less low end"), loudness and width. **Hear the reference**
  plays it alone, its Trim matched to your mix's loudness, so you compare sound, not volume; **Back to your mix**
  mutes it again. The reference is always left out of the mix advice. Loudness differences are Masterology's
  job: don't push your mix up to match a mastered song.

**Groups (e.g. the "Beat" group Voxology listens to), found by ear.** Analyze Mix compares what the Stereo Out
plays with what the Links hear, moment by moment and band by band. From that it works out how your vocals and your
instruments reach the Stereo Out: a group fader at -6, a compressor on a group, Cubase's pan law. Whatever the
channels are called, a group is never counted as extra music and never moved as if it were; the levels Mixology
works with include what happens on the way (Your tracks shows it). Optional: tell Mixology which group the
instruments play through (its icon on the Tracks page > **Music group**, or the question in the Mix Assistant /
Balance): then Balance moves the music on that one fader instead of each instrument. A printed beat (real extra
music without a Link) is told apart: the Links can't explain it. Mixology then counts its fader in the
instruments' level, never counts the group as extra music, and moves the music on that one fader (vocal against
the music, room for Masterology) instead of moving every instrument and the group twice.

**Muted tracks.** A Mixology Link still hears its track when the track is muted (that's how Reference Match hears
your muted reference song). Analyze Mix and the analyzer's colours leave muted channels out, and channels that
aren't soloed while something else is.

**Safety.** Protected channels (padlock) are never touched (faders, pans or EQ). Channels writing automation (W)
are skipped. A fader moves at most 6 dB per Apply unless you press **Allow moves over 6 dB**. If you moved a fader
since Analyze Mix, the tool leaves it alone (analyze again). When channels are outside the 12 in view, the bank
steps through your project and comes back by itself (a second or two per page); nothing else can be moved
meanwhile. **Restore** (Tracks page) takes everything back to before Mixology's first change: faders, pans, mute /
solo and the Assist EQ Mixology set (the ↺ on a strip does it for that track). A fader, pan or Assist EQ you changed
yourself since stays as you set it. **Keep the mix as it is now** (Settings) makes the current state, Assist EQ
included, the new starting point.

## Processing (EQ, Dynamics, Tone, Stereo)

These four pages work on **one target at a time**, picked in the dropdown at the top right of each page (all four
share the pick):

- **A track**: every track with Mixology Link is in the list. The processing runs inside that track's Link
  (after its Trim and Assist EQ), so it's part of the track, like an insert plug-in.
- **Full Mix**: the processing runs inside Mixology on the Stereo Out, before Masterology.

Switching on:

- Every module starts **off**. Turn any of its knobs (or drag an EQ point) and it switches itself on; the green
  **ON** button switches it off and on again (a quick before / after).
- The lamps in the left column show which modules are on for this target (they pulse while they work on the sound).
- **Reset this module** puts its knobs back where they started.
- **AUTO** (top row of EQ, Dynamics, Space, Tone and Stereo) sets the page for the picked track: see "AUTO on a page".
- In a Link window, the **PROCESSING** strip lists what's on for that track; its **On / Off** button switches all
  of that track's processing off at once (a before / after for the whole track).
- Everything is a normal Cubase parameter of that Link (or of Mixology for the full mix): saved with the project,
  and it can be automated.

The modules (the sound runs through them in this order):

| Page | Module | What it does |
| --- | --- | --- |
| Dynamics | Gate / Expand | Turns the track down between notes. Gate closes by the full Range; Expander turns quiet parts down gently (2:1). |
| EQ | 6 bands | Bells, shelves, low / high cut. **Precision**: exact curves, 24 dB / octave cuts. **Smooth**: wider bells, 12 dB / octave cuts. **Natural**: small moves broad, big moves narrower (console style). |
| Dynamics | Compressor | Threshold, Ratio, Attack, Release, Makeup, Knee (Soft / Medium / Hard). |
| Dynamics | Multiband | Lows, mids and highs each held together by their own compressor; the knob says how much (it finds its own threshold). 3 or 2 bands. |
| Dynamics | Transient | Attack + / − (the front of each hit), Sustain + / − (the tail), Speed, Output, Mix; Focus on the lows or highs. |
| Tone | Tone Balance | Warmth, Presence, Air (gentle shelves and a bell), Glue (light compression), Punch (attack). |
| Tone | Loudness | Trim, Density (a blended-in compressor: fuller), Low End and Top End shelves. |
| Tone | Harmonic | Drive, Even / Odd (warm or edgy), Tone (brighter / darker harmonics), Mix. |
| Tone | Analog Touch | Tape (soft saturation, low bump, softer top), Console (subtle edge, channel bleed), Noise (hiss while it plays), Mix. |
| Tone | Clip Control | Rounds off peaks over the Threshold; Softness; Oversampling 1x - 8x (cleaner); Mix. |
| Stereo | Width | Width, Low / Mid / High Width (the side signal split at Low Below / High Above). 100 % = as it is. Mono tracks: nothing to widen (pan them). **Flip right side** (the chip under the correlation meter, on a track): turns the track's right side over, for a track whose left and right work against each other (correlation under 0: it cancels in mono). |
| Tone | Final Touch | Width, Air, Glue, Output (-24 to +12 dB; on the Full Mix it is the Master page's Trim, and what Make Room turns down). |
| Dynamics | Limiter | Nothing passes the Ceiling (sample or true peaks). Adds 5 ms of delay while it's on (switching it never clicks); your DAW lines the track up, also while the plug-in is bypassed. On the full mix, leave the final limiting to Masterology. |

**Mono Check** (Stereo page): the whole mix plays in mono while the red badge shows (the scope and meters keep
showing the mix as it really is, so you can still see its stereo picture). It switches itself off when
you leave the Stereo page or close Mixology, so a mixdown can never come out mono by mistake.

CPU: a module that's off costs nothing. An EQ and a compressor on a track cost about 1.5 % of one CPU core.

## Space (reverb, delay and effects)

Space gives a track (or an FX channel) up to **three effects at once**: **Reverb** (a plate), **Delay**,
**Chorus**, **Phaser**, **Hall**, **Room** and **Special FX**. It runs inside that track's Mixology Link, at the end
of its processing.

1. Top of the Space page: pick the **track** (Space never works on the Full Mix: a reverb on everything washes
   the mix out).
2. Pick the effect on the left and press **ON** (or turn one of its knobs, or pick a preset).
3. **Layers**: pick another effect and press **ON** to add it. Up to three play together (try a fourth and Mixology
   says "Up to 3 effects at once: switch one off first"). **ON** on a lit effect switches only that one off (the
   last one switches Space off). The green lamps on the left show every effect that is on. Each effect keeps its
   own knobs, its own **MIX** too, so you set how much of each you hear. Switching one on or off fades it in or out
   (no click); one you switch off fades out quickly, its tail with it.
4. **The order is always the same**, whichever you switched on first:
   - **Chorus** and **Phaser** first, one after the other, each blended in by its MIX;
   - then **Delay**, **Reverb**, **Hall**, **Room** and **Special FX** side by side on that sound, each at its MIX
     (as with one effect, the dry sound makes room for each).

   So a Chorus or Phaser in front of a Hall gives a chorused or phased hall, and a Delay's echoes and a Reverb's
   tail sit next to each other instead of piling into each other.
5. **USED AS** (for all of its effects):
   - **On this track**: **MIX** blends each effect into the track. Good for a touch of room or chorus on one sound.
   - **FX channel (100 % wet)**: only the effects come out, and **MIX** becomes **LEVEL**: how loud they come back
     (all of them together; each plays at full). How much of each track goes in is its Send in Cubase. This is
     how pros do vocal reverb and delay: in Cubase, add an **FX channel** (Project > Add Track > Effect, or any FX
     channel you have), put **Mixology Link** on it, pick it here, and send your vocals to it with their **Sends**
     in the MixConsole. A track whose name looks like an FX channel ("FX 1-...", "Verb", "Delay", "Return") is set to
     FX channel by itself the first time you switch Space on (not one whose name says it plays something, like
     "Space Pad").
   - An FX channel never plays the dry sound a second time. With only **Chorus** / **Phaser** on there, you hear
     their own sound without the dry part (the track already plays that): the chorus voices, or the Phaser's
     sweeping copy, whose sweep forms where the FX channel meets the track in the mix. With a Delay, Reverb, Hall,
     Room or Special FX on as well, Chorus / Phaser only shape what that effect hears, and only that effect comes
     back.
6. **EFFECT EQ** (right): the low cut and high cut on the sound of all the effects (200 Hz and 9 kHz to start: a
   reverb without boomy lows or hissy highs sits better). Double-click: back to the start.
7. **DUCKING**: pick the track(s) to duck under (usually your lead vocal, or All vocals) and the **AMOUNT**. All
   the effects dip while they play and bloom in the gaps, so the vocal stays clear. The bar shows how much they are
   ducked right now. The tracks they duck under need Mixology Link (each Link tells the others how loud its track
   is).

Good layers: **Phaser + Hall** on a synth or guitar (a phased hall); **Chorus + Delay** on ad-libs or background
vocals (wide echoes); **Delay + Reverb** on a lead vocal, each at a low MIX. Two reverb types together (Reverb,
Hall, Room, Special FX: say Hall + Room) stack two spaces and can wash the sound out; the note under the knobs and
Polish say so. One is usually enough.

**When an FX channel is still better**: the reverb all your vocals share. One reverb on an FX channel, with every
vocal sent to it, sounds like one room, and costs one reverb instead of one per track. Layers are for one track's
own sound (a phased hall on a synth, a chorus into a delay on the ad-libs).

Projects and presets from before layers open exactly as they were saved: their one effect plays (and its lamp
lights). The one change: an FX channel playing a Phaser alone no longer sends half of the dry sound back (it now
sends only the sweeping copy).

| Effect | Knobs |
| --- | --- |
| Reverb (plate) | Pre-delay (a gap before the reverb: keeps words clear), Decay (how long it rings), Damping (highs fade faster above this), Width, Mix |
| Delay | Time (note values, locked to Cubase's tempo: 1/8, dotted 1/8, 1/4...), Feedback (how many repeats), Tone (darker repeats), Ping-Pong (repeats bounce left / right), Mix |
| Chorus | Rate, Depth, Delay, Width, Mix |
| Phaser | Rate, Depth, Feedback, Center, Mix |
| Hall | Pre-delay, Decay (1 - 12 s), Size, Damping, Mix |
| Room | Pre-delay, Decay (short), Size, Early / Late (more walls or more tail), Mix |
| Special FX | **Shimmer** (pitched echoes, Shift, climb inside a big reverb), **Drift** (a huge drifting wash), **Swell** (each new note's effect fades in, like a reversed reverb), **Freeze** (holds the sound like an endless pad). Feedback, Motion, Tone, Mix |

Good starting points: lead vocal on an FX channel with **Vocal Plate** + a second FX channel with **Dotted 1/8**
delay, both ducking under the lead vocal. Adlibs: **Ping-Pong 1/8**. Drums: **Drum Room** on the track, Mix 15 %.

Your DAW is told that each Mixology Link and Mixology can ring on for up to a minute (their "tail"), so a reverb or
delay is never cut off when the track goes quiet, and switching Space on or off never interrupts the sound. A Space
effect uses 0.3 - 2.3 % of one CPU core (Delay the least, Hall the most); layers add up: two effects on a track
about 1.5 - 2.3 %, three about 2.5 - 4.5 % (Hall + Room + Special FX the most). Every feedback (Shimmer, Drift,
Delay) always dies away once the sound stops, at any setting, with layers too.

## AUTO on a page (EQ, Dynamics, Space, Tone, Stereo)

Each of the five processing pages has an **AUTO** button in its top row (EQ: next to the status line; Dynamics: left
of the track list; Space: at the top of the Effect EQ panel; Tone: left of the track list; Stereo: next to ON). Pick a
track on the page and press **AUTO**: Mixology sets that page's controls for that track, straight away, with the same
rules Polish and Auto Mix use. Use it while you work on one track; **Auto Mix** on the Overview does the whole mix.

- **One track at a time.** With **Full Mix** picked, AUTO says "Pick a track: AUTO works on one track at a time (Auto
  Mix on the Overview does the whole mix)." (On the Tone page the button hides while Full Mix is picked.)
- **Only that page.** AUTO on the EQ page moves only the EQ, on Dynamics only the dynamics, and so on. Faders, pans and
  the other pages stay as they are.
- **Straight away, in one line.** The page's line says what it did and what it heard, for example "AUTO: cut mud at
  315 Hz (-2.5 dB) and opened the top (+2.0 dB air): 'Keys' sounded muddy and dull for Hip Hop - Modern Clean". Move a
  control yourself and the line steps aside.
- **Undo** after the line takes back exactly what that AUTO changed. It is one step in the History ("AUTO EQ on
  'Keys'"): the newest step is undone there (and can be redone); if you changed other things since, only the controls
  still as AUTO left them go back, as a step of its own.
- **Nothing to change** is said too, with the reason: "'Keys' already fits: nothing to change.", "'Lead Vox': Voxology
  compresses it already, so Mixology adds no second compressor. Nothing to change.", "'Kick': a kick stays dry ...".
- It works from what **Analyze Mix** heard, so analyze first (Auto Analyze keeps it up to date).
- **All five pages at once:** the Sonicology Rack's **COACH** page runs these rules on every page of a track together,
  shows the plan and why first, and applies it as one History step (see "The Coach on a Mixology track").

**Same rules as Polish and Auto Mix.** AUTO is not a second opinion: it is Polish's rules for one page of one track.
Every move starts from how the track was when Analyze Mix listened and counts what the track's other controls doing
the same job changed since (Tone Balance's Air against an EQ shelf, the Assist EQ's mud dip against an EQ bell). So
AUTO twice, AUTO then Auto Mix, or Auto Mix then AUTO finds nothing more to do; EQ AUTO and Tone AUTO never make the
same fix twice; Clean Up and Vocal Pocket never cut what the EQ already cut.

**When Analyze Mix didn't hear the track** (it only plays in a chorus while Analyze Mix heard a verse, or you added it
since), AUTO listens to it first: the button lights up and breathes, and the line says "Play a part where 'Snare'
plays: AUTO is listening (3 of 8 s)". Play a part where that track plays: after about 8 seconds of it playing, AUTO
applies as usual. Press AUTO again to stop listening (nothing changes). It gives up after a minute and a half
without enough playing, and says so. While Analyze Mix itself is listening, AUTO waits (press it when Analyze Mix has
finished: it hears that track too). What AUTO heard goes into the advice for that one track (the rest stays as
Analyze Mix heard it), is saved with the project, and counts for Polish, Auto Mix and the other pages too. Listening
changes nothing in the mix.

What each page's AUTO does:

- **EQ** (the six bands, not the Assist EQ): a low cut by role where there is rumble (kick, bass and a whole beat only
  under their lowest notes), mud (250 - 500 Hz heavy for that kind of track and your style), a boxy kick or snare, a
  harsh spot, a dull or bright top, a boomy low end, a dull vocal's presence and air, a dull snare's crack.
- **Dynamics** (Gate / Expand, Compressor, Multiband, Transient; never the Limiter): see the table.
- **Space**: by role and style (the table; in trap everything but the vocals stays dry). On the **lead vocal**, AUTO sets up its reverb on your FX channel with
  Mixology Link when there is one (100 % wet, ducking under the vocal, its level by your style; the line names the FX
  channel), so AUTO on the vocal can change that FX channel's Space too. Without one, a little plate on the vocal.
  AUTO on the FX channel itself does the same.
- **Tone**: **Tone Balance** (Warmth, Presence, Air): a broad tilt of at most about 3 dB. And since 0.51 **Harmonic** on an
  808 / bass that is almost all deep sub (its 80 - 250 Hz more than 10 dB under its 40 - 63 Hz; 5 dB in Pop and
  Electronic, as in 9 in 10 released songs): Drive 35 %, Even / Odd 70 / 30, Mix 40 %, so phones, laptops, earbuds and car
  speakers play its notes. Auto Mix and Polish do the same. An 808 whose Harmonic is on already keeps yours.
- **Stereo**: the track's Width module: the lows of a stereo kick, bass or beat in the middle, a narrow stereo track a
  little wider, a very wide one that falls apart in mono a little narrower.

Every kind of track (the moves happen only when Mixology heard the problem; a track that fits gets nothing):

| Track | EQ | Dynamics | Space | Tone | Stereo |
| --- | --- | --- | --- | --- | --- |
| Kick | Low cut 30 Hz for rumble under its notes; box dip (315 - 500 Hz) | Transient (squashed or spiky hits); gate where noise sits between hits | Dry | Nothing (its tone is EQ and Transient) | Lows in the middle |
| Snare | Low cut 70 Hz; box dip (400 - 800 Hz); a harsh peak; crack (3.5 kHz) when dull | Transient; gate | Plate or room by style (hip hop 6 %, rock a room 14 %) | Crack (Presence) when dull | Narrower if very wide |
| Hats | Low cut 250 Hz; a harsh peak | Nothing | Dry | Air when dull | Narrower if very wide |
| Percussion | Low cut 120 Hz; mud; a harsh peak; top; boom | Gate | A small room (dry in hip hop, R&B, pop, electronic, trap) | Top, boom | Narrower if very wide |
| Bass / 808 | Low cut 25 Hz for rumble under its notes; mud | Compressor (4:1) or Multiband when the lows jump | Dry | Harmonic when it's almost all deep sub; otherwise nothing (its tone is its notes) | Lows in the middle |
| Keys, Guitar, Synth | Low cut (keys / synth 50 Hz, guitar 80 Hz); mud; a harsh peak; top; boom | Compressor (2.5:1); expander on guitar where noise | Room, plate or hall by style (synths dry in hip hop) | Top, boom | Wider if narrow, narrower if very wide |
| Lead vocal | Low cut 90 Hz; harsh dip; presence and air when dull | Compressor (3:1); expander where noise | Its reverb (FX channel, or a little plate) | Presence, Air when dull | Never widened |
| Ad-libs | Low cut 100 Hz; mud; a harsh peak | Compressor (3:1); expander | Ping-pong delay 1/8 (urban, pop, electronic) | Nothing | Wider if narrow |
| Beat (whole) | Low cut 25 Hz for rumble under its notes; mud against your style | A gentle glue (1.5:1) at most | Dry (it comes mixed) | Top and low end against your style | Lows in the middle |
| FX return | Left to you | Left to you | The lead vocal's reverb | Left to you | Left to you |
| Other | Low cut 60 Hz; mud; a harsh peak; top; boom | Nothing | Nothing (set its role) | Top, boom | Wider if narrow, narrower if very wide |

**What AUTO never does**: work on the Full Mix or the Master page (that's Masterology's job); move faders or pans
(Balance and Stereo Architect do the whole mix's); switch on the Limiter on a track; touch Analog Touch,
Clip Control, Loudness or Final Touch (taste, yours), or Harmonic on anything but an 808 / bass that is almost all deep sub; fight Voxology (a vocal where Voxology does the EQ, compression,
reverb or delay keeps those, and the line says so); add a second compressor, gate, transient shaper or Space to one
you set up yourself (yours stays as it is); widen a lead vocal or a mono track; touch a protected track (padlock).

## Mix styles

The style in the header (for example "Hip Hop - Modern Clean") is what Mixology aims for. Click it (or **Mix
style** at the top of PRESETS) to choose: first the **genre**, then its **style** in the pop-up. The arrows next to the name step
through the styles of the genre you're in.

| Genre | Styles |
| --- | --- |
| Hip Hop | Modern Clean, Boom Bap, West Coast, G-Funk, Old School, Lo-Fi, Pop Rap |
| Trap & Drill | Hard 808, Melodic, Drill, Rage, Plugg |
| R&B & Soul | Smooth R&B, 90s R&B, Alternative R&B, Neo-Soul, Classic Soul, Funk |
| Pop | Modern, Dance, Synth / 80s, Indie, Acoustic, Ballad, K-Pop, Hyperpop |
| Rock | Classic, Hard, Alternative, Indie, Punk / Pop Punk, Grunge, Metal, Modern Metal, Soft / Light, Blues Rock |
| Country | Modern, Country Pop, Classic, Outlaw / Southern, Bluegrass, Americana |
| Gospel | Contemporary, Traditional, Mass Choir, Urban Gospel |
| Worship | Modern, Live / Big Room, Acoustic, Hymns |
| Electronic | House, EDM / Big Room, Techno, Drum & Bass, Dubstep, Future Bass, Ambient |
| Latin | Reggaeton, Latin Pop, Salsa / Tropical, Bachata, Regional Mexican |
| Afro & Caribbean | Afrobeats, Amapiano, Reggae, Dancehall |
| Jazz & Blues | Jazz, Smooth Jazz, Blues |
| Folk & Acoustic | Singer-Songwriter, Folk, Indie Folk |
| Cinematic | Epic Trailer, Orchestral, Soft Score |

The style sets the Tone page's target curve and what Analyze Mix compares your mix with (tone, how loud the
vocal sits). Its genre also sets the levels Balance and Auto Mix aim for. The style is saved with the
project.

**Where the targets come from.** Since version 0.44.0 the targets are measured on released songs, not guessed:
- **Tone** (the Tone page's red line, Analyze Mix's tone advice, AUTO on the Tone page and Auto Mix): the typical
  balance of released songs in the style, measured the way Mixology measures your mix. The numbers come from
  AcousticBrainz's analysis of released recordings, sorted by their Discogs genre and style, using releases from 2000
  on wherever there are enough. A style with enough songs of its own (Boom Bap, Pop Rap, every rock style, House,
  Techno, Reggae...) has its own curve. The others use their genre's curve plus their own character (Lo-Fi's soft
  top, Hard 808's extra weight). Worship borrows Pop's curve, and Afrobeats and Amapiano borrow Hip Hop and Pop
  averaged until there are measured songs.
- **Vocal level** (Analyze Mix, Balance and Auto Mix): where the vocals sit against the rest in released songs with
  separate stems (MoisesDB, MUSDB18), measured the way Analyze Mix measures yours. They sit about 2 dB under the rest
  in rap, pop and R&B, 2.5 dB under in singer-songwriter, country, folk and jazz, 3 dB in rock and 4 dB in electronic
  songs. Your own setting ("sounds right / too loud / too quiet") still moves the vocal target as before.

What changed: the older, hand-set targets asked for about 10 dB more deep sub (40-60 Hz), about 3 dB less mids and
presence, and vocals 3-4 dB louder than released songs have. So Analyze Mix could call a finished pro song
"bass-light" and Auto Mix set vocals too loud. A song you mixed with an earlier version may now hear "the low end is
heavy", "muddy low mids" or "vocal too loud": that's the measured target talking.

**One style for the whole song (Voxology, Mixology and Masterology).** The three plug-ins share this list of styles.
Pick the style in any of them and the others in the project follow within a second (Mixology shows "Style: ...
(picked in another plug-in of the suite)"). The newest choice wins, also after you reopen the project. What each one
does with it:
- **Mixology**: everything above (the Tone page's target, Analyze Mix, Balance and Auto Mix levels).
- **Masterology**: the Auto-Master genre the style belongs to (Hip Hop and Trap: Trap / Hip-Hop; R&B and Gospel:
  R&B; Pop, Worship, Latin and Afro: Pop; Electronic: EDM; Rock: Rock; the rest: Acoustic). Your master doesn't
  change until you run Auto-Master again.
- **Voxology**: suggests the vocal STYLE Auto-Edit aims for (Rap for Hip Hop, Melodic for melodic trap, R&B for
  R&B...), only on a vocal track where you haven't picked the vocal style yourself. One song can have rap verses and
  a melodic hook: set each track's vocal style with its arrows and it stays.

## Presets

**PRESETS** (top bar) saves and loads a track's sound: its processing (EQ, Dynamics, Tone, Stereo, Space), on any
track with Mixology Link, or the Full Mix.

1. **For:** pick the track (it starts on the one the processing pages show). Its kind is shown next to it.
2. **For 'Lead Vox'**: the presets made for that kind of track come first. Click **LOAD**.
3. Not right? **UNDO** (at the top) puts back exactly what the track had.

- **Mixology presets**: starting points for each kind of track: the lead vocal ("Sit in the Beat" when Voxology is on
  it: EQ only, no second compressor; "Clear & Upfront" without Voxology), backing vocals, ad-libs, kick, 808, snare,
  hats, percussion, keys and pads, guitar; FX channel returns (vocal plate, hall, 1/4 echo); and the Full Mix (gentle
  glue, warm and wide, bright and modern). When Voxology compresses a vocal, the presets with a compressor aren't
  offered first for it.
- **My presets**: dial in a sound you like, type a name and **SAVE**. Yours are kept for every song and every project
  (in one small file next to Mixology's settings). Saving under a name you already used asks **REPLACE?** first.
  **DELETE** asks **SURE?** first.
- A preset sets every processing control (what it doesn't use is switched off), so a track sounds the same whatever
  it had before. It never touches the fader, the Trim, the Assist EQ or what Space ducks under. A track keeps its own
  routing: an FX channel stays a 100 % wet return.

## History (undo any change Mixology made)

The **clock-arrow button** in the top bar (left of the gear) opens the **History**: every change Mixology makes, newest
first, with the time. A step is one thing you did in Mixology:
- a fader drag, a pan, mute or solo, a Trim (on the Tracks page);
- knobs turned on one page of one track ("EQ on 'Lead Vox 1'"): turning more knobs there within a few seconds adds to
  the same step, so a drag is one step, not fifty;
- a preset loaded, Space ducking set;
- Auto Mix, Polish, Balance, Clean Up, Vocal Pocket, Stereo Architect (each one step, with every fader, pan, Assist EQ
  and control it changed), and their own Undo;
- AUTO on a page ("AUTO EQ on 'Keys'": one step with every control it set), and its Undo;
- Restore (one channel, or Restore all).

Click a step to see each change ("'Kick' fader −3.2 → −5.0 dB"). Then:
- **GO BACK HERE**: the mix goes back to how it was right after that step. Every later step is undone: faders and pans
  move back in Cubase, processing and Assist EQ go back in the Links. The undone steps stay, dimmed.
- **REDO TO HERE** on a dimmed step: forward again, up to that step.
- **UNDO** / **REDO** at the top: one step at a time. **UNDO EVERYTHING** at the bottom: back to the start.
- Change something new after going back, and the dimmed steps are gone (as in any editor).

Good to know:
- A fader or pan you moved in Cubase itself after Mixology moved it stays where you put it (the log says so). Moves
  you make in Cubase are not Mixology's: Cubase's own Edit > History has those.
- Faders need the DAW bridge connected; processing changes don't. A step that moved faders waits for the bridge as a
  whole (undoing only half of it would leave the History wrong): connect the bridge, then undo it.
- A track renamed or removed since: its processing changes are skipped (the message names it).
- The history is saved with the project (the last 200 steps), the same for every Mixology window. Open the song again
  and the steps are still there, under **EARLIER SESSIONS (SAVED WITH THE PROJECT)**, with their date: GO BACK HERE and
  UNDO work on them too (faders need the DAW bridge connected). A very long history keeps its newest steps. With the
  advice, Mixology adds about 1 MB to the project file (up to about 2 MB after a two-minute Auto Analyze on 30 tracks).

## How it works with Voxology and Masterology

1. Voxology on each vocal: tuning, cleanup, de-essing, compression, space.
2. Mixology on the Stereo Out: balance all tracks against each other (levels first, then masking and width).
3. Masterology after Mixology on the Stereo Out (or in a mastering project): final EQ, loudness and limiting.

Leave Masterology room: mix peaks between −6 and −3 dBTP, and the mix no louder than about 3 dB over Masterology's
target. The Master page's HAND-OFF checks tell you (with Masterology's own target and ceiling when it's there).
Final limiting is Masterology's job: keep Mixology's Limiter off on the Full Mix (or use it only as a safety).

### The three talk to each other (the suite link)

In the same project, the three plug-ins tell each other what they do. Nothing to set up: just use Voxology 0.52,
Mixology 0.21 and Masterology 0.29.3 (or newer). Update all three together (older and newer versions don't see each
other); the Sonicology installer always has matching ones.

- **Voxology on a vocal.** The Tracks page shows a small gold **VOX** tag under the track's icon (hover it to
  see what Voxology does there: compressing, de-essing, its reverb or delay...). Mixology then:
  - treats the track as a vocal (the lead, or the ad-libs when the track's name says so),
    even when its name doesn't say "vocal". Your own choice in the role menu still wins.
  - never stacks a second compressor where Voxology compresses, a second reverb on the lead vocal where Voxology
    adds its reverb, or a ping-pong delay on ad-libs where Voxology adds its delay. Auto Mix and Polish say so in
    their notes ("Voxology compresses it already").
  - warns when the lead gets reverb from Voxology **and** from an FX channel or its own Space (a reverb type
    among its effects; a Delay alone there doesn't count): one space is usually enough.
  - A **BEAT** tag: Voxology in Beat mode on that track (it only listens to the beat for the key).
  - answers each Voxology: Voxology's bottom bar says **MIXOLOGY ✓** only when Mixology found that track, and
    otherwise why not (**ADD LINK**: no Mixology Link on it; **RENAME TRACK**: two tracks share the name; **NO TRACK
    NAME**: the DAW doesn't give it; **NOT A VOCAL THERE**: you set another role). After Analyze Mix it also says how
    loud the vocal sits against the beat.
  - **owns the vocal's level** once it found the vocal and moves its fader (bridge connected) or Analyze Mix heard it:
    Voxology 0.53 then drops its FIT LEVEL button and Auto Analyze's "the beat is louder / quieter here" card for that
    vocal (it says to use Mixology's Balance or Auto Mix). Balance moves the music faders as well as the vocal's, and
    the music reaches Voxology's side-chain: without this the two would keep answering each other's moves.
- **Masterology after Mixology.** The Master page's HAND-OFF panel shows what Masterology aims for (for example
  "Masterology: −14 LUFS · −1.0 dBTP"; hover it for the goal and genre) and a check that it is there. Its checks
  use those numbers: peaks under −3 dBTP (2 dB under Masterology's ceiling when it's lower), and a mix more than 3 dB louder
  than the target is flagged (Masterology would only turn it down: ease off the bus compression and limiting).
- **Mixology's hand-off to Masterology.** Mixology tells Masterology the mix style you picked, the mix's peaks
  and loudness since you last pressed play, whether the mix is mono right now, and (after Analyze Mix) how its tone
  sits against the style, including what Mixology's own Full Mix EQ and Tone Balance add. Masterology shows it and
  can start from the matching genre. The Mixology on your master channel does this (with Mixology on a group too,
  the one on the channel called Stereo Out / Master / Main; when it goes, another takes over).
- **Masterology waits while Mixology changes the mix.** While a plan's faders are still moving, and for 4 seconds
  after any of Mixology's processing changes (a tool you applied, a Link or Full Mix knob, an undo in the History),
  Mixology tells Masterology it is changing the mix. Masterology 0.30's Auto Analyze then waits ("Waiting for
  Mixology"), drops the edits it offered for the mix before, and listens to the new mix from the start. So a mix
  change never turns into a master edit halfway through.
- **One song style** for all three (see Mix styles): pick it in any of them, the others follow. Only the project that
  plays takes part: with two projects open, the one that isn't active doesn't change the other's style or DAW, and
  loading a preset doesn't switch the song's style when the project already has one. Settings > DAW "Found: ..."
  picks the DAW Mixology found for all three.

The link only works inside one program: Voxology, Mixology and Masterology must run in the same DAW, in the same
process (they do, unless you mix in one project and master in another; then Masterology simply works on its own as
before). DAWs that can run each plug-in in its own process keep them apart: in Bitwig set Settings > Plug-ins >
Plug-in hosting to "By manufacturer" or "Together", in REAPER don't run them as separate / dedicated processes, in
FL Studio don't make them bridged.

## Sonicology Rack: your whole suite in one view

The Sonicology Rack shows every Sonicology plug-in in your project in one place: Voxology and Honey Tune on your
vocals, Mixology Link on your tracks, Mixology on the Full Mix and Masterology on the master. You see each track's
chain, what every module is doing, and how the plug-ins work together. You can also **turn knobs and switch modules** right in the Rack: the plug-in that owns them makes the change,
exactly as if you had done it in its own window (Cubase records it, and you can automate it).

**Open it:** the **RACK** tab after **PRESETS**, in the page tabs. It opens over this window,
and the window grows to about 85 % of your screen's height while it's open (the Rack shows a lot); **BACK TO MIXOLOGY**
(or Esc) brings you back, at the size the window had before.

**What it needs**
- Every Sonicology plug-in in the project at this version or newer (Voxology 0.57, Mixology 0.28, Masterology 0.33).
  An older one is missing from the Rack, and the Rack Coach warns you when it finds one: install the same beta of all
  three.
- **Press play.** Plug-ins join the Rack while your project plays (and only the project that plays), like the rest of
  the suite link. A stopped project shows "No Sonicology plug-ins are playing".
- **Named tracks.** The Rack matches plug-ins to tracks by the track's name. Two tracks with the same name get a
  warning: rename one.

**The RACK page**
- **The track picker** (top right, with arrows and a list): every track with a Sonicology plug-in, plus the Full Mix
  and the Master. The Rack starts on the Full Mix.
- **Signal Chain** (left): the picked track's modules top to bottom, grouped by plug-in, in the order the sound goes
  through them. Each says **ON**, **OFF**, **IDLE** (switched on but set to do nothing yet) or **RESTS** (Voxology's
  Pitch while Honey Tune tunes that track). Click one to look at it. **Chain Flow** (top) shows the same chain as a
  row of icons.
- **The module** (middle): its curve for an EQ (with the sound behind it) or its gain reduction / level over the last
  12 seconds, and its knobs exactly as set.
- **Change it from the Rack:**
  - **Drag a knob** up or down (hold **Shift** for fine moves). One drag is one move in Cubase's automation. The value
    under the knob follows as you drag.
  - **Mouse wheel** over a knob: a small nudge (hold **Shift** for a finer one); on a knob with a few options, the next
    or previous one.
  - **Double-click a knob** to put it back to its default.
  - **Click a knob with a few options** (Mode, Speed, Character...) to step to the next one.
  - **Click ON / OFF** at the top right of the module to switch it.
  - The line under the knobs says what you can do. Knobs that only show something (the key Pitch follows, what the
    Beat Listener hears, Masterology's Dynamics bands and loudness target) don't turn.
  - When a plug-in can't make a change, the Rack says why for a few seconds and the knob goes back.
  - **The knob jumps back by itself?** That track's automation is on Read (in Cubase, the **R** button is lit): Cubase
    plays its automation and moves the knob back. The Rack tells you. Switch Read off, or switch on Write (**W**) to
    record your move.
  - **Move a module** (new in Beta 33): drag its row in the Signal Chain up or down (the rows you can move have six
    dots on the right). Voxology lets you move Tone EQ, Dynamic EQ, De-Esser, Rider, Compressor and Saturation;
    Mixology Link (and Mixology on the Full Mix) EQ, Compressor, Multiband, Transients, Tone Balance, Loudness,
    Harmonics, Analog, Clipper and Width. The rest stay where they must be (Voxology's tuning and cleanup first, the
    space and the Output last; Mixology's Gate first, Final Touch, Space and the Limiter last), and Masterology keeps
    its mastering order. The sound dips for a split second while the module changes place. **RESET ORDER** (under the
    rows) puts back the plug-in's own order; **UNDO** takes a move back. The order is saved with your project (and in
    Voxology's MY CHAINS). Common moves: the EQ after the compressor (it shapes the squeezed sound), the De-Esser after
    the compressor (it catches the "s" sounds the compressor brought up), Saturation before the compressor (warmer, the
    compressor evens it out). The plug-ins' own windows keep their usual layout.
- **The top bar's tools** (on the RACK page, for the track you picked):
  - **UNDO / REDO** (the curved arrows): the Rack's own changes, one at a time (a drag, a click, a switch, a fix, a
    whole A / B flip or BYPASS). Your DAW's undo doesn't cover plug-in knobs; this does, for what you changed in the
    Rack (up to 60 steps, while the Rack's page is open).
  - **A / B**: two versions of this track's settings (every knob and switch the Rack shows for it). Click **B** and it
    starts as a copy of A; change things, then click **A** or **B** to flip: the Rack sends just the differences. Each
    flip is one UNDO step.
  - **BYPASS**: this track's Sonicology plug-ins off (each one's own bypass: Voxology's, Mixology Link's processing,
    Masterology's), to hear before and after. Click it again, or leave the Rack, and they come back on. Honey Tune
    keeps playing what it tuned (it has no bypass of its own). For a fair comparison on a vocal, switch on Voxology's
    MATCH first (Voxology's processed sound is often louder).
- **Rack Coach** (right): **How they work together** (green: fine, blue: good to know, red: fix it, for example two
  compressors on one vocal, Pitch and Honey Tune both tuning, two Masterologys, or Mixology's Limiter before
  Masterology), the chain overview, and what the picked module is for. Many red lines come with **one-click fixes**
  (for example "Turn Mixology's Compressor off" or "Turn Voxology's Compressor off"): click one and the plug-in that
  owns that module switches it off; **UNDO** in the message switches it back on.
- **Gain staging** (in the Rack Coach, for the track you picked): each plug-in's level going in and coming out (peaks,
  live) and how much it adds. It warns when one makes the track much louder (louder sounds better by itself, so
  compare at the same level: Voxology's MATCH does it for you) or peaks close to 0 dB. Masterology is meant to make
  the mix louder, so only its peaks count.
  - **Track fader**: the track's fader in your DAW, as Mixology's DAW bridge reads it (so only with Mixology on the
    master and its bridge connected). Turn it like any knob in the Rack (drag, mouse wheel, double-click for 0 dB,
    UNDO); Mixology moves the fader, and its History has the move. It moves when the track is among the channels the
    DAW shows Mixology right now (Mixology's Tracks page); for another, the Rack says so.
- **SAVE** (on Voxology's row in the Signal Chain): keeps this vocal's whole Voxology setup in Voxology's **MY
  CHAINS**, named after the track and the time ("Lead Vox 17 Nov 22.41"), to use on your next song.
- **Insert order** (in the Rack Coach): Mixology Link belongs in the last insert slot, after Voxology, so Mixology
  hears the finished vocal. Your DAW doesn't tell the plug-ins their order, so the Rack listens: while the vocal plays,
  it compares how the Link's input moves with Voxology's input and output. When the Link plainly hears the vocal before
  Voxology, a red line says so. It needs several seconds of singing and a Voxology that changes the vocal (its
  compressor or Rider working); otherwise it says nothing rather than guess.
- **The bottom bar:** IN and OUT of the picked plug-in, and the mix's loudness (from Mixology, or what reaches
  Masterology). A dash means nothing has measured it yet.

**The MODULES page:** every module in the suite as a card: search, filter by kind (vocal, mixing, dynamics, space,
mastering...), what it's for, and where it plays in your project (click to jump to it on the RACK page). When the
module is off on the track you picked, **TURN ON HERE** switches it on there; **UNDO** in the message switches it back
off.

**The SESSION page:** every track in your project on one screen, each with what plays on it: one pill per module,
grouped by plug-in (dim pills are off), and how many things on it are worth fixing. Click a pill to open that module on
the RACK page.

**WHAT TO FIX FIRST** (the SESSION page's right side): one list for the whole project, worst first, numbered. It puts
together Mixology's setup check (things no mixing move fixes, such as a vocal without Mixology Link or two tracks with
one name), what the plug-ins do together that works against you (two reverbs on one vocal, two tuners...), Mixology's
**Mix Assistant** points from **Analyze Mix** (a buried vocal, a kick and 808 that clash, mud...; Mixology 0.39 or newer
on your master channel), and a Link in the wrong insert slot. Each point names its tracks: click a track to open it on
the RACK page, **COACH** to let the Coach build that track, or a one-click fix where there is one. "In Mixology:
Balance" (or Clean Up, Polish, Vocal Pocket) names the smart tool that fixes it. Points a tool already fixed since
Mixology listened come last, ticked. Until Analyze Mix has listened the list says so, with the Rack's own points.

**GUIDED MIX** (new in Beta 35; the button at the top of the SESSION page): your first mix, one step at a time. The
steps take the left column while it runs (on the COACH page, in place of the signal chain): **check the setup** (fix
the red points in WHAT TO FIX FIRST), **let Mixology hear the mix** (ANALYZE MIX from the guide: play the busiest part
of the song; FINISH once it has heard enough), **what to fix first** (read the list), then **the Coach on each track**
(vocals first, then bass, drums, the beat and the rest: ANALYZE & BUILD, PREVIEW, then KEEP PLAN or BACK TO YOURS),
**the master**, and **finished** (what you kept and skipped). NEXT and the arrow go forward and back, SKIP leaves a
track as it is, and you can click any step. Close it with the X and **GO ON WITH GUIDED MIX** picks up where you were
(while the Rack stays in the same plug-in). Pro? Just don't press it: nothing changes unless you start it.

**The COACH page:** the Coach builds a track's whole chain for you, shows you why, and shows the result before you take
it. It works through the plug-in that owns the track: a **vocal with Voxology** (0.64 or newer, not in BEAT mode)
through Voxology's Auto-Edit (below), **any other track with Mixology Link** through Mixology (see "The Coach on a
Mixology track"), and **the master** through Masterology's Auto-Master (see "The Coach on the master").

For a vocal:
1. **AUTO RACK SETUP:** pick the **STYLE** and **INTENSITY** to aim for (the same choices as Voxology's Auto-Edit; a
   reference you picked in Voxology counts too). Press **ANALYZE & BUILD** and play the song: Voxology listens to about
   12 seconds of singing, works out every module, then plays your take through the plan and measures it again.
   Nothing changes your sound yet.
2. **ANALYSIS RESULTS:** your take's tone (blue) against what Auto-Edit aims for (the dashed line), and **what stands
   out** (red: worth fixing, amber: good to know): mud, harshness, sibilance, not enough air, an uneven level, noise.
3. **RECOMMENDED CHAIN:** the modules the plan uses, in signal order. Click one: **WHY I BUILT THIS RACK** (right)
   lights up its settings and the reason for each.
4. **BEFORE vs PROPOSED** and **RESULTS:** measured on your own take, before and through the plan (for example "Mud
   +3.4 → +0.8 dB"). No guesses.
5. **APPLY TO TRACK** sets every module as planned, in one step: **UNDO** puts back what you had (and the plan can be
   applied again). **SAVE CHAIN** keeps the result in Voxology's My Chains; **TWEAK MANUALLY** opens the RACK page.
   **ADJUST FIRST** (right) says which knobs to try first if you want it a little different.

Auto-Edit in Voxology's own window still works as before (it applies straight away).

**The Coach on a Mixology track** (a beat, drums, bass, keys, any track with Mixology Link; Mixology 0.36 or newer on
your master channel): **ANALYZE & BUILD** runs Mixology's AUTO rules on all five pages at once (EQ, Dynamics, Space,
Tone, Stereo), so each fix goes on the page that suits it and nothing is done twice. It works from what Analyze Mix
heard; when Mixology hasn't heard the track play, the Coach listens to it first: play a part where it plays (about 8
seconds of it). The page shows the track's **ROLE**, the **STYLE** and how long Mixology **HEARD** it; **what stands
out** (mud, a dull top, harshness, boom, an uneven level, a dry or narrow track...); the Link's modules the plan uses,
each setting with its reason ("EQ: Flat → −3.0 dB at 315 Hz: 250 - 500 Hz is 7.9 dB over its mids"); and the track's
tone now and with the plan's EQ and Tone Balance (from those filters' own curves). **APPLY TO TRACK** sets it all as
one step in Mixology's History; **UNDO** takes it back.

**The Coach on the master** (pick **Master** in the Rack; Masterology 0.41 or newer on your master channel): the Coach
works out the whole master through Masterology's **Auto-Master**, without changing anything. Pick the **GENRE**,
**INTENSITY** and **TARGET** (how loud: Streaming, Loud release or Club; the same choices as Auto-Master; a reference
loaded in Masterology's Match ref counts too), press **ANALYZE & BUILD** and play the song. Masterology listens to the
whole song if you let it (best), or press **BUILD NOW** once it has heard 12 seconds; **STOP** stops listening. It
then plays the loudest part of your mix through the plan and measures it again. The page shows **what stands out**
against your genre's masters (too much low end, not enough low mids, too much air, quieter than the target, peaks at
0 dB...), the modules the plan turns on with each setting's reason ("Maximizer: Drive +23.9 dB: lands this part at
−9.0 LUFS, your Loud target"), your mix's tone and the master's, and the **RESULTS** measured on your mix (loudness,
true peak, punch, stereo bass, each tone band against the aim). **APPLY TO MASTER** sets it all as one step in
Masterology's UNDO; **UNDO** takes it back. Auto-Master in Masterology's own window still works as before.

**After APPLY:** press **ANALYZE AGAIN** whenever you like. The Coach compares its plan with the settings the plug-in has
now (and, for a vocal, measures your take through them): each module already set as planned says **Already set**, and
when nothing is left to change it says so and the button reads **NOTHING TO CHANGE** (it no longer offers the same plan
again).

**PREVIEW (hear it before you apply it):** when a plan is ready, press **PREVIEW**: the plan plays on the track (or the
master), but nothing is kept yet and nothing goes into UNDO or Mixology's History. While the song plays, flip
**PLAN / YOURS** to compare. The louder of the two is turned down to match the other, so you judge the sound, not the
volume; the bottom bar says by how much (on a Mixology track it's an estimate from the plan's EQ and Tone Balance;
Voxology and Masterology measure it). **KEEP PLAN** applies it, as APPLY does (one UNDO step); **BACK TO YOURS** puts
your settings back. If no Rack shows the track for a few seconds, the preview ends by itself and your settings come
back. Saving the project during a preview keeps your settings in Voxology and Masterology; on a Mixology track, press
KEEP PLAN or BACK TO YOURS before you save.

**Light or dark:** click the spinning cube at the top left. All three plug-ins remember your choice.

**Good to know**
- Honey Tune has no RACK button: it shows up in the Rack above Voxology on the track it tunes.
- Mixology Link has a RACK button too (top right of its window): the Rack opens on the Link's track.
- The Rack costs nothing while it's closed: the plug-ins send their details only while a Rack is open.
- **Locked for a moment:** while Voxology's Auto-Edit or Masterology's Auto-Master listens or works, the Rack can't
  change that plug-in (a lock and the reason show under its knobs). It can again as soon as it has finished.
- **Mixology's padlock** stops Mixology's automatic moves (Auto Mix, AUTO), not your own: you can still change a
  padlocked track's Link from the Rack, as on Mixology's own pages.
- **Mixology's processing off on a track:** switching a module on in the Rack also switches the processing on, unless
  other modules would start with it; then the Rack asks you to do it in Mixology.
- **Honey Tune:** Snap to Note, Keep Drift and Keep Vibrato are its settings for all its clips (as in its window), so a
  change from the Rack re-tunes every clip. A drag is applied once, where you let go. Key and Scale stay Honey Tune's
  own choice.

## Performance (big sessions)

Mixology is built for 40+ tracks. Measured with 48 tracks, each with Mixology Link, and Mixology on the Stereo Out
(the CPU check, run on every build; one core of a cloud machine, 48 kHz, 256-sample buffer):

| Setup | All 48 tracks + Mixology | Per track |
| --- | --- | --- |
| As inserted (every module off) | about 7 % of one core | 0.13 % |
| Typical after Auto Mix (EQ + compressor on every track, two reverbs) | about 17 % of one core | 0.34 % |
| Every module on every track (no real mix does this) | about 2 cores | 4.3 % |

Cubase spreads the tracks over all your CPU's cores, so a typical session uses a small part of one. The Links'
analysis (Analyze Mix's ears) adds about 3 % of a core in the background.

What costs the most, per track: Multiband, Space (reverb / delay), Harmonics, Clip Control and Analog Touch (up to
about 1 % of a core each). EQ, Tone Balance, Loudness, Final Touch and Stereo are nearly free. Space with three
effects at once costs about three effects (up to about 4.5 % of a core for three reverb types on one track).

If Cubase crackles or the performance meter peaks:
- While mixing, use a bigger buffer (Studio > Studio Setup > your audio device > Control Panel: 256 or 512 samples). Small buffers (64)
  are for recording.
- Keep ASIO-Guard on (Studio > Studio Setup > VST Audio System): it lets Cubase process tracks ahead on all cores.
- One reverb on an FX channel (with Sends) instead of Space on every track, and layers only where a track needs
  them.
- Mixology's window draws moving meters and pictures: close it when you don't need it.

## Troubleshooting

- **"Can't find the virtual MIDI ports"**: loopMIDI isn't running, or the port names differ. Names must
  contain `Mixology to Cubase` and `Cubase to Mixology`. Then press **Reconnect**.
- **"Waiting for the Mixology Bridge script"**: the script isn't active in Cubase. Check the MIDI Remote tab
  (step 4 above). After copying the script, restart Cubase or use **Reload Scripts** in the MIDI Remote
  Manager.
- **The script disappears after restarting Cubase**: a known Cubase issue with some script surfaces. Add it
  again with **+** in the MIDI Remote tab.
- **FL Studio: "Waiting for the Mixology Bridge script"**: in Options > MIDI settings, check that the Input
  `Mixology to Cubase` is enabled with Controller type **Mixology Bridge**, and that it and the Output
  `Cubase to Mixology` have the **same Port number** (200). "Mixology Bridge" missing from the Controller type list:
  the script isn't in `Settings\Hardware\Mixology Bridge` (run the installer again), then restart FL Studio.
- **FL Studio: an insert is missing from the Tracks page**: Mixology only shows inserts in use. Rename it or put an
  effect on it (Mixology Link counts), then press Refresh.
- **Ableton Live: MixologyBridge isn't in the Control Surface list**: the folder must be
  `User Library/Remote Scripts/MixologyBridge` (run the installer again), then restart Live.
- **Logic: the Bridge tab keeps waiting**: check Logic Pro > Control Surfaces > Setup has a Mackie Control with
  Output `Cubase to Mixology` and Input `Mixology to Cubase` (set the output first). Then press **Reconnect**.
- **Cakewalk: the Bridge tab keeps waiting**: both ports must be ticked in Preferences > MIDI > Devices (Inputs and
  Outputs), and the Mackie Control must use them (MIDI > Control Surfaces). Open a project: Cakewalk's Mackie Control
  only talks while one is loaded. Then press **Reconnect**.
- **Logic / Cakewalk: a strip shows a short name ("LdVcl")**: Mixology has no Mixology Link with a name that fits it,
  or two of your tracks fit it. Insert Mixology Link on the track, or rename one of the two.
- **Mac: the two Mixology ports aren't in your DAW's MIDI list**: Mixology makes them while it runs: press play once
  (or open Mixology's window), then open the DAW's MIDI or control surface settings again. Don't restart the DAW for
  them: the ports go away with it. Prefer fixed ports? Make two IAC Driver buses (Audio MIDI Setup > IAC Driver) named
  exactly `Mixology to Cubase` and `Cubase to Mixology`: Mixology uses those.
- **Two projects open in your DAW**: Mixology keeps each project's History, advice, padlocks and roles apart and
  shows the one that plays. It hears every open project's Mixology Links, though: a track called the same in both
  counts as two tracks with one name (the Mix Assistant says so). Close the project you're done with.
- **Connected, but no channels on the Tracks page**: press **Refresh** in Settings > Bridge. If
  the slots stay empty, check that the script says v3 or later, then **Copy log** and send it.
- **"That strip now shows ..."**: the bank or the track order changed between your click and the move. Nothing
  was moved; just try again on the strip as it is now.
- **A strip has no meter**: insert Mixology Link on that track. If the Link is there but the chain icon is amber,
  another track has the same name: rename one.
- **The Link window says "Track name not reported"**: tell us (Cubase normally passes the name on).
- **Analyze Mix says "No Mixology Link found"**: insert Mixology Link on your tracks first. Both plug-ins must be
  from the same download (an older Link can't talk to a newer Mixology). After an update, copy **both**
  .vst3 folders again and restart Cubase.
- **Analyze Mix waits at "Press play in Cubase"**: it only listens while the song plays.
- **A stereo track shows "Stereo" under its pan knob (Cubase)**: it uses Cubase's Stereo Combined Panner. Cubase only tells
  Mixology the panner's left edge (a full-width track would read "L100"), so Mixology never pans those tracks:
  pan them in Cubase.
- **Strange notes on an instrument track**: untick "In 'All MIDI Inputs'" for both Mixology ports (setup step 3).
- **A processing page says "its Mixology Link isn't answering"**: the track or its Link was removed. Pick
  another target.
- **A track isn't in the processing dropdown**: it has no Mixology Link, or its Link is from an older download
  (copy both .vst3 folders again).
- **A strip says "No pan"**: Cubase doesn't pan that channel: its output is mono (for example a mono group the track
  plays through), so it sits in the middle whatever its pan says. Cubase still reports such a channel as "L100".
  Mixology learns this the first time you (or Auto Mix) turn its pan, remembers it with the project, never moves
  that pan again, and counts the track as centred. To pan it, make the group / output stereo in Cubase; as soon as
  Cubase reports a real pan for it, Mixology pans it again.
- **A strip reads "L100" but you hear it in the middle**: turn its pan knob in Mixology once: it changes to "No pan"
  (see above). This needs the Cubase script v4 or later (Settings > Cubase Bridge shows the version; the log says
  when a newer one came with the download).
- **"Your mix arrives in mono"** (Mix Assistant): click it. In Cubase's MixConsole, the small button at the bottom of
  each channel shows one circle for mono, two linked circles for stereo: click the named group's button (playback
  stopped) to make it stereo.
- **The Stereo page says the mix is mono**: left and right are the same at the Stereo Out (usually a mono group on
  the way), so Width can't change anything there.
- **A track sounds 5 ms late**: its Limiter is on and Cubase's delay compensation is switched off (Constrain
  Delay Compensation). Switch that off again, or the Limiter.
- **Space: I hear nothing from the FX channel**: the tracks need a **Send** to that FX channel in Cubase (MixConsole,
  Sends), turned up. Mixology can't make sends for you.
- **Space: the dry vocal is twice as loud / phasey**: the FX channel's Link is set to **On this track** (it passes
  the sent vocal through). Set **USED AS** to FX channel (100 % wet).
- **Space: ducking does nothing**: the track it ducks under needs Mixology Link (and must be playing); AMOUNT must
  be above Off.
- **Space: ON doesn't add a fourth effect**: three play at once at most. Switch one off (ON on a lit effect), then
  add the other.
- **Space: the track sounds washed out**: two reverb types are on together (say Hall + Room), or the MIXes add up
  too high. Keep one reverb, or lower each MIX.
- **Space: the delay doesn't follow the tempo**: it follows Cubase's tempo while the song plays (120 BPM until it
  has heard one).
- **No VOX tag on a vocal with Voxology**: update all three to matching versions (Voxology 0.52, Masterology 0.29.3).
  Voxology's bottom bar says what's missing (ADD LINK, RENAME TRACK...). The tag follows the track's name, so
  Voxology and the Tracks page must see the same name (rename the track in Cubase if two tracks share one).
- **The Master page doesn't show Masterology**: update Masterology to 0.29.3 or newer, and put it in the same project
  (after Mixology on the Stereo Out). It appears a moment after Masterology is inserted.
- **Auto Mix sounds awful / faders I didn't ask for moved**: probably faders that move together in your DAW (Cubase:
  Q-Link left on with several channels selected, for example after adding Mixology Link to many tracks at once).
  Mixology now stops and puts the faders back by itself and says so ("Faders are linked"); switch Q-Link off (or
  click one channel so only it is selected) and run Auto Mix again. With an older Mixology: Undo, or Restore on the
  Tracks page, then switch Q-Link off.
- **Stereo Architect doesn't spread my doubles**: the list says why. "Sing at different times" or "not the same line":
  Mixology heard them as different parts. "Didn't hear them sing together": play the part of the song where both
  play, then Analyze Mix again. Doubles that are loose on purpose may not count as doubles: pan them yourself, or put
  L / R in their names. **Two parts got panned left and right by an older Mixology**: open Stereo Architect again: a
  vocal part that sings on its own goes back to the middle (untick it if you like it where it is).
- **After "Make room for Masterology" the mix is much quieter**: that is the room. Masterology brings the level back:
  run Auto-Master in Masterology (again, if it already ran). Undo (or the History) takes it back. If one part of
  the song suddenly sticks out after making room with an older Mixology (it moved every fader that played while
  Analyze Mix listened, and left the others where they were), undo that step, then make room again: now it is one
  gain on the whole mix.
- **Send us the log**: Settings > Bridge > **Copy log**, then paste it into the chat.
