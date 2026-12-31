# Mixology: resume here (updated 2026-11-18, v0.34.0; the Sonicology Rack: Betas 18 - 26 built)

Read this first in a new chat. Code: github.com/DK7602/Mixology, branch `claude/mixology`.
Sister projects (same user, same template): Masterology (mastering), Voxology (vocals, + Honey Tune).
NAMING: the mastering plug-in Polisher was renamed MASTEROLOGY (vendor "Masterology Audio", user 2026-10-13). Always call
it Masterology in Mixology's text / UI / docs. Its repo is still github.com/DK7602/polisher and its internal code names
still say "polisher". New logo (chrome crown over red/blue waveforms + MASTEROLOGY): plugin/ui/assets/logo.webp on
branch claude/eloquent-einstein-sscadx of that repo. Mixology's LoudnessMeter / KWeighting / TruePeakDetector / Biquad
are copied from it (namespace renamed to mixology).
Plan: docs/PLAN.md (milestones M0-M6). Manual: docs/MANUAL.md (built into the plug-in, ? button).

## The user
Same person as Voxology / Masterology: Cubase ARTIST 14 on Windows, makes hip-hop / trap / G-funk, mixing
novice. Wants plain language, momentum ("you make the best choice"), honest status, short replies.
Tests in Cubase and by screen recording. LOVES the approved mockup look: keep layout, colours, knobs, the
beaker logo exactly; fix spelling / wrong labels / fake track names (user said so). Light mode = click the
logo: same layout + accents, white background and white knobs.

## Source material
Handoff zip from ChatGPT (mockups 01-24, spec, manual draft). Mockups are AI concept art: the look is the
spec, numbers / labels in them are not. Art cut out by tools/art/extract_assets.py from the zip's Images
folder (logo from image 12, wordmark from image 12, gears from 12, Space scenes from 13 + 17-22). If the user
sends higher-resolution art, re-run it.

## Architecture (decided)
- Mixology (main plug-in) on the Stereo Out: big UI, analysis hub, owns the Cubase bridge.
- Mixology Link (M2+): small plug-in per track: meters + Trim now, analysis in M3, later that track's EQ /
  dynamics / tone / stereo; on an FX channel: Space. Track name / colour via VST3 channel context (JUCE
  updateTrackProperties). It is a SEPARATE library from Mixology, so a static singleton (Voxology's UnmaskLink
  trick) can't work: they share a named memory block (dsp SharedBlock + LinkRegistry).
- Bridge: Cubase MIDI Remote script (bridge/cubase/Mixology/Bridge/Mixology_Bridge.js, ES5) <-> two loopMIDI
  ports ("Mixology to Cubase", "Cubase to Mixology") <-> BridgeHub in the plug-in (opens the ports itself,
  only after the editor first opens, so scans / pluginval never touch MIDI). No tray app (fallback if
  Cubase/Windows blocks a plug-in from opening the ports).
- Protocol: dsp/include/mixology/BridgeProtocol.h (SysEx F0 7D 4D 58 01 ...). JS mirrors it (LAYOUT table).
  Bump kProtocolVersion + PROTOCOL_VERSION together.

## NOW: Sonicology Rack, stage 2 (started 2026-11-16, while the user checks stage 1 / Beta 15 in Cubase)
- User asked to start stage 2 before signing off stage 1. Build order agreed: (1) the plumbing (requests from a Rack
  view to the plug-in that owns a module), (2) each plug-in publishes its controls (keys, ranges), (3) knobs and on /
  off working in the Rack, (4) BYPASS, UNDO / REDO, A/B, SAVE CHAIN, (5) Link's RACK button, insert-order warning,
  TURN ON HERE. Steps 3 - 5 go in a Beta 16 after the user signs off stage 1.
- Step 1 BUILT in Mixology (2026-11-16): RackLink.h / .cpp layout 2 (requests, lock, generation; see RACK-PLAN.md
  "Stage 2"), tests "Rack requests: ..." (6 new; 23 [rack] cases, all 248 pass; ASan / UBSan / TSan clean here).
  Copied to Voxology (0be9176; all 192 tests pass) and Masterology (4ef385c; [rack] tests pass, its full suite left to
  CI): the three shared files are identical in all three repos again. No plug-in code changed (Unit only gained
  fields with defaults). add_repo for Voxology / polisher went through once the user asked for it in the chat.
- Step 2 BUILT (2026-11-16) in all three: knobs carry `key` (the plug-in's parameter id) + `steps`, modules
  `switchable`; each plug-in's RackUnit has fromKnob() (and Voxology / Masterology switchOf()); Honey Tune rackSet().
  See RACK-PLAN.md "Stage 2". Mixology 249 tests pass; Voxology / Masterology [rack] pass. Next: step 3 (the plug-ins
  serve requests: Publisher::serve + apply via fromKnob / switchOf, JUCE gestures; rack.js turns knobs; the
  padlock reaching the Links; the Rack turns Mixology's processing on when a module is switched on while it's off).
- Step 3 BUILT (2026-11-16): the Rack's knobs turn and its ON / OFF pills switch, in all three plug-ins + Honey Tune;
  versions Mixology 0.27.0, Voxology 0.56.0, Masterology 0.32.0 (all three must be these or newer: RackLink layout
  2), manuals' Rack sections (+ Masterology's Claude Docs copy), README rows. New shared file plugin/RackHost.h (in
  sonicology.yml's list). Tested: engine tests in all three, the browser preview (Playwright: drag, choice click,
  switch, refusal toast, lock), each plug-in's changed files compiled against JUCE 8.0.15 (+ ARA SDK for Honey
  Tune) here; NOT in a DAW yet. Goes in Beta 16 once the user signs off stage 1 (Beta 15) and says build.
  Next after that: step 4 (BYPASS, UNDO / REDO, A/B, SAVE CHAIN), step 5 (Link's RACK button, insert order, TURN ON HERE).
- 2026-11-17: user signed off stage 1 (Beta 15 checked in Cubase, "good"). One UI fix: the Signal Chain's glass
  honeycomb is now the background the rows sit on (was a strip under the list); plug-in names and the fold button
  on a solid backing (rack.css / rack.js, all three). Also: the glass honeycomb (Signal Chain + Chain
  Flow) in the light view too (was the pearl one). Beta 16: Sonicology suite run 43990412113 (label "Beta 16",
  version 0.16.0; Mixology b1aed43, Voxology 069b3de, Masterology ee88f76); the first try (43990172789) was cancelled
  to take the light-view fix. Run 43990412113 ALL GREEN (shared files match, 6 builds, both installers,
  auval passed). Next: the user tries the Rack's knobs / switches in Cubase. Installer Read Me's "NEW IN
  THIS BETA" is about changing settings from the Rack.
- 2026-11-17, Beta 16 feedback (2 videos): Cubase froze and went (its window ~1 - 2 updates a second, sound cutting
  out now and then) WHILE A RACK WAS OPEN (not with Masterology's own page). Measured: our C++ is cheap (viewJson
  < 2 ms, a Link's full publish 17 us, serve 0.4 us; the page as in Beta 15). CAUSE: JUCE's native-function result
  path (WebBrowserComponent emitEvent: JSON::toString, then String::replace ("\\", "\\\\")) is QUADRATIC in the
  number of backslashes; getRack returned the view as a JSON *string*, every quote escaped: 10 KB 83 ms, 40 KB
  1.4 s, 70 KB 4.1 s of the DAW's window thread, ~7 times a second. Beta 15 had it too (Beta 14's "so slow" also);
  Beta 16's knob fields made the text bigger. FIX (Mixology 0.27.1, Voxology 0.56.1, Masterology 0.32.1): the
  editors' resource providers serve the view as the file rack-data/<track>.json (rack::host::viewResource in
  plugin/RackHost.h; the track in the PATH because JUCE on macOS gives the provider the path without the query);
  rack.js reads it (opts.dataFile) and falls back to getRack only if the file can't be read. Tested: preview +
  a local server (reads rack-data/master.json, no getRack; 404 -> getRack), editors compiled against JUCE.
  WATCH OUT: never return long text (JSON strings) from a native function in these plug-ins; return a var object
  (few backslashes) or serve a file. Rarely called ones still do (Auto-Edit / Auto-Master reports, reference info).
  Beta 17: Sonicology suite run 44008335747 (label "Beta 17", version 0.17.0; Mixology d2422a1, Voxology 4b4814f,
  Masterology c9c9a4a): ALL GREEN, both installers. Next: the user checks Cubase stays smooth with the Rack open.
- 2026-11-17: user: Beta 17 WORKED (no freeze). Asked for a full audit, Rack improvements, and a study of Rackaholic
  (YouTube's "#1 vocal plug-in of 2026"). Written: docs/rack/AUDIT-2026-11-17.md (findings A1 - A12, ranked Rack
  ideas, Rackaholic vs Sonicology, proposed Betas 18 - 22). Nothing built yet: WAIT for the user's go / order.
- 2026-11-17: user: "go, use the new order" (AUDIT doc section 4: 18 audit fixes + quick wins; 19 Voxology's sound
  gaps (listen to what's removed, Air, FET / opto); 20 BYPASS / A/B / UNDO / SAVE CHAIN + the fader; 21 bigger EQ +
  reverb / delay character; 22 gain staging, session overview, step 5; 23+ shoot-out, separation, reorder, Coach).
  BETA 18 BUILT (Mixology 0.28.0, Voxology 0.57.0, Masterology 0.33.0; RackLink layout 3):
  - RackLink: viewers (kMaxViewers 4: Link::view(now, track) says which track a Rack shows; shows(now, hash, role));
    plug-ins send details only for the shown track and run a 25 Hz timer only while shown; Publisher refreshes at
    once after serve applied anything; Change::reset (setDefault; Honey Tune rackReset); together() lines carry
    `fixes` (unit, gen, module, on, label); toJson ends with "otherLayouts" (Link::otherLayouts: another layout's
    block in this machine's shared memory = a plug-in from another beta).
  - RackHost.h: viewBase64 (getRack's fallback as base64: no escaping), jsonObject (report natives return objects:
    Voxology / Masterology app.js jsonText() turns them back into text), RackWindow (the editor grows to ~85 % of the
    screen height while the Rack is open; BACK restores; Masterology doesn't save that size).
  - rack.js: fromBase64Json, double-click reset, wheel nudge (0.01, Shift 0.002; stepped: one option; one gesture
    ended after 400 ms), live value text while dragging (poll 80 ms while turning), snap-back toast (automation R),
    fix buttons + UNDO toast, old-beta Coach line, Honey Tune note. Mock: ?old=1, ?auto=1, reset.
  - Tested: Mixology 255 cases pass; Voxology [rack],[manual] + Masterology [rack] pass (full suites run too, see
    git log); Playwright (scratchpad b18.js: wheel, Shift wheel, double-click, stepped wheel, drag text, fixes +
    UNDO, old-beta line, snap-back toast, base64) + the old rack_test.js; editors / processors / Honey Tune compiled
    against JUCE 8.0.15 here. NOT in a DAW yet. Next: trigger Beta 18; then Beta 19 (Voxology sound gaps).
  Beta 18: Sonicology suite run 44175015421 (label "Beta 18", 0.18.0; Mixology 0f11e3e, Voxology d2e49b5, Masterology
  e85b93a pinned by SHA). Attempt 1: the two Mac builds sat queued 15 min and were cancelled (never started);
  re-run of the failed jobs (attempt 2) picked up Mac runners. Lesson: pin the other repos by SHA (voxology_ref /
  masterology_ref take one) so later pushes can't leak into a build.
- 2026-11-17: the user (away): "keep building, once you finish a version move on to the next". BETA 19 BUILT: Voxology
  0.58.0 (LISTEN, Air, FET / Opto: details in Voxology's RESUME-HERE); here only the shared rack.js catalog text and
  the installer Read Me (Mixology / Masterology versions unchanged). Beta 20's work (Rack UNDO / REDO, A / B, BYPASS via
  Change::power) was parked in a copy while Beta 19 shipped.
  Beta 19: Sonicology suite run 44183363105 (label "Beta 19", 0.19.0; Mixology 7b72bc7, Voxology 861c70f, Masterology
  ec183f7 by SHA): attempt 1's last Mac build cancelled in the queue, attempt 2 ALL GREEN, both installers.
  Then sonicology.yml: max-parallel 3, the Mac builds after the Windows ones (one Mac at a time here; a Mac job
  that waits 15 min for one is cancelled). Beta 20: run 44188238494 (0.20.0; Mixology 434420b = Beta 20 + that
  workflow change, Voxology 4ed10e9, Masterology d078f7c).
- BETA 20 BUILT (Mixology 0.29.0, Voxology 0.59.0, Masterology 0.34.0): the Rack's top bar tools (as the concept):
  A / B, BYPASS, UNDO / REDO, on the RACK page for a track with something turnable. rack.js: rememberChange() records
  each applied change (drag / wheel / click / reset / switch / fix) with before / after; replay() sends the before or
  after values (applyItems: a pause every 12 so no queue overflows); A / B: snapshot() of every value with a key and
  every switchable module of the track's units, flipAB() sends the differences (one batch, one undo step); BYPASS:
  Change::power (RackLink, shared) to each unit but Honey Tune; close() brings bypassed units back. Plug-ins: power =
  Voxology "bypass", Mixology / Link chainOn, Masterology "bypass"; Honey Tune refuses. WATCH OUT: rack.js already
  had a remember(data) (meter history): the new one is rememberChange (a same-name function silently replaced it).
  Deferred to Beta 22: the track's fader in the Rack, SAVE CHAIN (see the AUDIT plan). Tests: [rack] power request
  test; Playwright scratchpad b20.js (undo / redo, A / B with a switch, BYPASS tags, narrow fit) + rack_test.js +
  b18.js; plug-in files compiled against JUCE.
- BETA 21 BUILT (Voxology 0.60.0; Mixology / Masterology only the shared rack.js catalog text): Voxology's Reverb Type
  and Delay Character (details: Voxology's RESUME-HERE). The bigger EQ moved to Beta 22 (AUDIT plan rows renumbered:
  22 EQ, 23 gain staging / overview / step 5 / fader / SAVE CHAIN, 24+ the rest). Mac builds: GitHub runs one Mac job
  at a time here and cancels one that waited 15 min: expect to re-run a suite run's failed (cancelled) Mac job.
- BETA 22 BUILT (Mixology 0.30.0): EQ Dynamic. Control `eq_dyn` (proc::eqDyn, 0..100 %, the first one AFTER the space
  layers: earlier indices never move; LinkRegistry has 192 slots; procspec.js regenerated with tools/procspec --write).
  ProcChain::eqDynamic: per band (bells and shelves; cuts untouched) a detector (HP / LP around the band), its level
  (5 ms up / 80 ms down) against its ~1.5 s level; 1 - 7 dB over -> 0..1 of the gain in use (glided per 32 samples);
  gain = control x (1 - dyn + dyn x use); the band's filter redesigned (designBand's new gainDb) when it moves 0.05 dB.
  0 % = the static path bit for bit; back from Dynamic restores the static design. EQ page: a Dynamic chip on the
  graph's top-right corner (Off / 35 / 65 / 100 %; the toolbar had no room: it pushed into AUTO). Rack: a Dynamic
  value after the bands; summary "Dynamic N % · ...". Test: "Processing EQ Dynamic" (steady > -2.5 dB, burst < -5 dB
  at 100 %, half at 50 %, cuts unchanged, 0 % = static). Built in a worktree (/tmp/claude-0/mix22, branch b22-eq)
  while Betas 20 / 21 waited for their builds.
- BETA 23 BUILT (Mixology 0.31.0, Voxology 0.61.0, Masterology 0.35.0; only the shared rack.js / rack.css changed):
  the SESSION page (third button after RACK / MODULES: sessionPage(), one row per track, its units' modules as pills
  (data-sr="goto" opens the module on the RACK page), the Coach's warning count), GAIN STAGING in the Rack Coach
  (gainLane / gainIo / gainDelta / gainNote: each unit's inDb / outDb, peaks; updateGain() keeps it live; warns for
  peaks over -1 dBFS (Masterology: its Ceiling) or a jump over 6 dB, not on Masterology), TURN ON HERE on a MODULES
  card's detail when the picked track has that module off (turnOnHere(); a state request, rememberChange, toast with
  UNDO). Tested: Playwright scratchpad b23.js (gain rows, session rows, pill -> RACK page, turn on + UNDO, light,
  1280 fit). Moved to Beta 24 (each needs new messages between the plug-ins): the track's fader, SAVE CHAIN, the
  Link's RACK button, the insert-order check.
- BETA 24 BUILT (Mixology 0.32.0, Voxology 0.62.0, Masterology 0.36.0): (1) the track's fader in the Rack: shared
  RackLink `Link::shownTracks()` (the tracks open views show, from the viewer slots, no layout change); the Mixology
  that owns the bridge (on the master, bridge enabled) publishes a "mix.faders" module with one value per shown track
  (name "Fader", key "fader.<decimal hash>", norm = the bridge's fader position, text "-3.2 dB"), publishing at the
  full rate while any track is shown (its own modules stay brief unless the Full Mix is shown); viewJson keeps that
  module's values in a track view. rack.js pulls it out of the modules (pullFaders, trackFader) and draws a knob in
  GAIN STAGING (drag / wheel / double-click / UNDO through the usual knob code; the label "Track Fader"). Requests:
  PluginProcessor::publishRack serves module "mix.faders" through BridgeHub::rackFaderMove (command "fader" +
  "faderEnd", reset = "setDb" 0): only for a track in the bridge's current bank, else a refusal that says so.
  (2) SAVE CHAIN: `rack::Change::save` (module "save", control "", value 1, always a set); Voxology's applyRack saves a
  My Chain "<track> <d Mon HH.MM>" (rack.js's toast computes the same name); Mixology / Link / Masterology / Honey
  Tune refuse ("Only Voxology saves chains from the Rack."). (3) Mixology Link's RACK button (link.html #lrack, link.js,
  LinkEditor: getRack / rackRequest / rackAnswer / rackWindow / rack theme natives, rack-data files via
  rack::host::viewResource ("link", its track hash), webp / json types; the window goes 16:10 at about 85 % of the
  screen while the Rack is open and back after). Link's UI data now carries rack.js / rack.css / rack art (~1.5 MB).
  rack.js HOSTS.link = "Link" (BACK TO LINK). Tests: [rack] "SAVE CHAIN reaches the owner as one Change::save", "the
  tracks open views show ... and the faders in a track's view"; Playwright scratchpad b24.js (fader drag / undo /
  double-click, refused fader, SAVE toast) and linkrack.js (the Link's button, BACK TO LINK); plug-in files compiled
  against JUCE. Moved to 25: the insert-order check (no dependable signal: levels would guess).
- BETA 25 BUILT (Mixology 0.33.0, Voxology 0.63.0, Masterology 0.37.0): (1) the insert-order check, rack.js only:
  watchOrder() (called from poll) keeps, for the track the Rack shows, up to 50 distinct publishes of [Voxology in,
  Voxology out, Link in] while the vocal plays (Voxology in > -50 dBFS; not Beat mode); with 30+: each series minus
  its own mean (Trim / gain don't count); shaped = mean |vout - vin| (Voxology's reshaping), likeIn / likeOut = the
  Link's distance to each; verdict "before" when shaped >= 1.2 dB and likeIn < half likeOut and < 0.6 x shaped,
  "after" when likeOut < half likeIn; ten "before" in a row raise the warning (orderLine, a red Coach line), ten
  "after" clear it. Preview: rack_mock ?order=1 (Chorus Vox's Link before); scratchpad b25.js (warns after ~6 s,
  never on Lead Vox or without ?order). (2) Voxology's Output PEAKS (details: Voxology's RESUME-HERE).
- BUILDS (2026-11-17, the user away): Beta 20 run 44188238494 GREEN (attempt 2: its Mixology Mac build was cancelled in
  the Mac queue and re-run). Betas 21 - 25 then went out as ONE installer, "Beta 25" (version 0.25.0): run 44195754708
  (Mixology afd7c93, Voxology 940c43bf023e2497cfffb31056c62b029ae54352, Masterology
  3170a3a941a7004e6070138aed78c1a1ad71f00f by SHA). Why one: this account gets one Mac at a time, so each suite run
  takes ~45 min of Mac time; five separate installers would have taken ~4 hours, and Beta 25's Read Me lists 21 - 25.
  sonicology.yml since 1e22db4: `build` = the three Windows builds, `build-mac` = the three Macs with max-parallel 1.
  Betas 22 - 25 were built in a worktree (/tmp/claude-0/mix22) and fast-forwarded onto claude/mixology.
- 2026-11-18: Beta 25 installer run 44195754708 GREEN (Windows + macOS; the Macs one at a time, none cancelled). CI fixes:
  Voxology's new test used M_PI (MSVC); Masterology's Windows CI hadn't built its headless plug-in tests since Beta 17
  (shared RackHost.h named WebBrowserComponent with JUCE_WEB_BROWSER=0): viewResource is now `#if JUCE_WEB_BROWSER`
  (19f0c93 here, the same file in all three). Mixology CI green at 19f0c93. The leftover branch claude/mixology-beta22
  (= afd7c93) couldn't be deleted from the session (the push was refused): the user can delete it on GitHub.
- 2026-11-18: user on Beta 25: "track fader worked, haven't found any bugs yet". Asked what's next; picked the Coach
  (stage 3), vocals first, in 2 - 3 betas.
- BETA 26 BUILT (Mixology 0.34.0, Voxology 0.64.0, Masterology 0.38.0): the Coach for vocals, the Rack's COACH page.
  Shared RackLink layout 4 (`Unit::report`: JSON text <= kReportBytes 8192, with the details only, dropped whole when
  too long; `Change::coach` with control plan / apply / undo; 2 new [rack] tests). Voxology builds the plan
  (`vox/CoachPlan.h`, `AutoEditController::startPlan / applyPlan`, `coachReport`; details: Voxology's RESUME-HERE).
  rack.js: coachPage / coachBar (setup: STYLE / INTENSITY turn aeStyle / aeIntensity, REFERENCE shown; ANALYZE &
  BUILD; the tone graph with HTML labels and issue tags; RECOMMENDED CHAIN strip (click a hex = its WHY lit on the
  right); BEFORE vs PROPOSED; RESULTS bars; APPLY TO TRACK / UNDO / SAVE CHAIN / TWEAK MANUALLY in the bottom bar).
  Narrow stage (< 1440 wide): SOURCE left out. Mock: rack_mock simulates listening -> working -> ready (?coach=ready).
  Tests: scratchpad b26.js (idle -> listening -> ready -> applied -> undone, style / intensity, why, no-Voxology),
  b18 - b25, rack_test, linkrack all pass; Mixology 260 tests pass. Next Coach betas (Mixology tracks, Masterology
  master) only after the user's feedback.
- Beta 26 installer: Sonicology suite run 44228949569 (label "Beta 26", version 0.26.0; Mixology b816f42, Voxology
  8bc26329022ae949d4e9b0bdf51405d8ec0f065e, Masterology 7118eb9e855b819a756b8aa1e0404d390a922cb3 by SHA).
  GREEN (all 8 jobs, Macs one at a time, none cancelled). Mixology CI (44228930603) and Voxology CI green; Masterology's
  Windows CI failed one plug-in test once (see Masterology's RESUME-HERE: intermittent, Windows only).
- 2026-11-18, user on Beta 26: "works: coach, analyze, and undo. One thing: when it analyzed, the song cut out a couple
  of times. Fix that and move on to the next step."
- BETA 27 BUILT (Mixology 0.35.0, Voxology 0.65.0, Masterology 0.39.0): the cut-outs. Not reproducible here (no DAW);
  looked for every cause: Voxology's audio thread takes no lock and (new test) never allocates; the analysis job was
  already 1 thread at Priority::low; its work: autoEdit ~10 s of one core per 14 s take, + the Coach's render ~1 s,
  1.3 GB in 252 big allocations. Fixes: (1) vox/Pace.h: the analysis rests 8 ms after every 20 ms of work (ticks in the
  long loops: longest stretch 2.7 s -> ~0.1 s), in every AutoEditController job (Auto-Edit, Coach, Auto Analyze,
  reference); same decisions (test). (2) rack.js: signature() on COACH / MODULES / SESSION took every unit's knob texts,
  and Masterology's Dynamics publishes live GR as text, so a playing song recomputed those pages' HTML ~6x a second
  (render() then found no change: HTML only, but wasted work on the GUI thread); now state / summary / lock only; on the
  RACK page a read-only knob's text and arc change in place (updateLive, data-vi). Mock: Masterology Dynamics readings
  move (SHOWN_ONLY). Scratchpad renders.js / live27.js. Honest status to the user: likely cause, not proven in Cubase.
  Not done: Honey Tune's AI pitch check runs 8 normal-priority threads while it analyses clips (could do the same).
- Beta 27 installer: Sonicology suite run 44247042823 (label "Beta 27", version 0.27.0; Mixology b25855a, Voxology
  e9d3ad125b77db62ae9e6ad50054a21528245648, Masterology 5dc6af7c58a280511a38f950a7c346cfecfaf641 by SHA).
  User away ("continue with steps until done, I will test in the morning"): next Beta 28 = the Coach for Mixology's
  tracks, then Beta 29 = the Coach for Masterology's master.
- BETA 28 BUILT (Mixology 0.36.0, Voxology 0.66.0, Masterology 0.40.0): the Coach for Mixology's tracks. Details in
  docs/rack/RACK-PLAN.md stage 3 ("Built ... Mixology's tracks"). Tests: tests/test_track_coach.cpp (every page at once,
  nothing twice, nothing left after applying; refusals; planJson valid / sized / tone curves; a hidden [.print]),
  test_rack_link (viewJson keeps the report for its track). Preview: rack_mock ?mixcoach=ready, Kick listens 3 s first
  (preview.html now passes getRack its track); scratchpad b28.js. BridgeHub's Coach code has no unit test (like AUTO's)
  and has never run in a DAW: the plan / JSON halves are tested, the wiring (trackListen, History, Links) is AUTO's own.
- Beta 28 installer: Sonicology suite run 44250741145 (label "Beta 28", version 0.28.0; Mixology 055d87c, Voxology
  cb92fd4, Masterology 0dc43fb). ALL GREEN (8 jobs).
- BETA 29 BUILT (Mixology 0.37.0, Voxology 0.67.0, Masterology 0.41.0): the Coach for the master. Details in
  docs/rack/RACK-PLAN.md stage 3 ("Built ... the master"). Masterology does the work (MasterCoach.h / .cpp,
  AutoMasterController plan mode, ScopedPace); shared RackLink: Change::coach passes a unit's lock (BUILD NOW and STOP
  while the Coach's own listen locks it; Voxology now refuses Coach steps while Auto-Edit runs from its own window and
  has "cancel"). rack.js: kind "master" (GENRE / INTENSITY / TARGET, BUILD NOW, RESULTS with units) and STOP for every
  Coach. Tests: polisher test_master_coach.cpp (plan JSON, paced = same decisions, [.print]) and a plug-in test
  through the real Rack link ("Coach (the master): ANALYZE & BUILD plans without changing anything; ..."): listen,
  BUILD NOW, plan with nothing changed, APPLY = one UNDO step, UNDO, STOP, busy guard. test_rack_link: a coach step
  goes through a lock, a knob doesn't. Preview: rack_mock ?mastercoach=ready; scratchpad b29.js.
  Found while testing: JUCE's JSON::toString puts a space after each colon (the Rack parses it, so no harm).
- Beta 29 installer: Sonicology suite run 44255805219 (label "Beta 29", version 0.29.0; Mixology 7490f19, Voxology
  59a42ba7f84dc59b4cc6b07e4e1341181f8d0011, Masterology fe67acfbd76ddd35c6e3e563caa164f16fae6456 by SHA). Stage 3
  (the Coach) is done: vocals, tracks, master. Next (when the user says): a project view of what to fix first.
  ALL GREEN (8 jobs). CI on the Beta 29 commits: Mixology green; Masterology Windows (engine + plug-in tests,
  pluginval) and UI smoke green, ASan job still running at 07:58; Voxology's ASan job had failed on Beta 28 (a
  test-only bug in Beta 27's test_realtime.cpp: the no-throw new wasn't replaced; fixed in Voxology 751fa99, see its
  RESUME-HERE), re-run in progress. The installers are unaffected (test code only).
  08:29: both green (Masterology run 44255774936 all jobs incl. ASan; Voxology run 44259562701 with the fix). All CI
  green on all three repos. Waiting for the user's Beta 29 test in Cubase.
- 2026-11-18, user on Beta 29: "works, no cut-outs. What's next?" + (1) Coach ANALYZE on backup vocals gave the same
  feedback 3 times even after APPLY; (2) remove the cube from the RACK buttons (the word fills them); (3) Mixology: the
  manual into Settings, remove its button, RACK uses the space; then move on to the next step.
- BETA 30 BUILT (Mixology 0.38.0, Voxology 0.67.0 -> 0.68.0, Masterology 0.42.0): (1) cause: Auto-Edit (and Auto-Master)
  decide from the input as it comes in, so after APPLY the same take gives the same plan. Now the job also compares the
  plan with the settings now (Voxology: VoxParams::forEachValue ids, Masterology: autoanalyze::chainValues ids; a switch
  / choice that differs, a knob > 2 % of its range away) and Voxology renders the take through the current settings
  (vox::coach::Now: issues and "before" measured through them). JSON: "same" per module, "changes", "upToDate",
  "beforeNow". rack.js: NOTHING TO CHANGE (APPLY disabled), "Already set" on modules, badges. Tests: Voxology
  test_coach (Now), Masterology test_master_coach + the plug-in test (APPLY, ANALYZE AGAIN -> upToDate, 0 changes).
  Mixology's own Coach already re-plans from the settings now (tested in Beta 28). (2)/(3): RACK is a word in
  Mixology (124 px tab where the cube and ? were), Mixology Link, Voxology (chip, 76 px), Masterology (pill, 62 px);
  Settings has a Manual chip (opens the manual sheet). Preview checks: scratchpad heads.js / link30.js (pages served
  from disk via Playwright's router; JUCE's bridge from /tmp/claude-0/juce) and b30coach.js.
  Next (user said "move on to next step"): the Rack's project view of what to fix first (RACK-PLAN stage 3, "Next").
- Beta 30 installer dispatched (label "Beta 30", version 0.30.0; Mixology 45a0009, Voxology 40d0e72e3d18..., Masterology
  9119bd249ee0...). Masterology manual's Claude Docs copy: rev 183.
- BETA 31 BUILT (Mixology 0.39.0, Voxology 0.69.0, Masterology 0.43.0): WHAT TO FIX FIRST on the Rack's SESSION page
  (stage 3's last item; details in RACK-PLAN "Built ... the project view"). New C++: BridgeHub::fixReport (Mixology
  only), published as the master Mixology's report when a Rack shows the Full Mix (PluginProcessor::publishRack);
  compiled against JUCE here (scratchpad c28.sh), no unit test (BridgeHub has none). Preview: rack_mock FIX_REPORT
  (?fix=none: not analyzed), scratchpad b31.js. Stage 3 (the Coach) is done; next is the user's pick.
- Beta 30's installer run (44325675350) was cancelled on purpose: Beta 31 contains all of it. Beta 31 installer: run
  44327493199 (label "Beta 31", version 0.31.0; Mixology 80e965c, Voxology 5c0623c6ce5b..., Masterology c462189701d7...).
  Masterology manual's Claude Docs copy: rev 184.
- 2026-11-18, user: "what do you recommend we do next?" -> recommended (1) a Beta 31 Cubase checklist
  (docs/rack/BETA31_TEST.md, sent) + a code review of Betas 26 - 31 with fixes, (2) PREVIEW for the Coach. User: "yes do
  one and two".
- BETA 32 BUILT (Mixology 0.40.0, Voxology 0.70.0, Masterology 0.44.0): PREVIEW (RACK-PLAN "Built ... PREVIEW") and
  the review's fixes. Mixology: BridgeHub preview / flip / keep / back (CoachState::yours, previewPlay / previewEnd,
  coachSeen from publishRack, renewed / ended in timerCallback), LinkRegistry layout 7 (previewDb / previewMs; test
  in test_link), the Link's previewGain after its meters (not offline), mix::coach::loudnessGapDb (test_track_coach).
  Review fixes: resetProject clears the Coach; CoachState::rev (the Rack redraws an identical plan), a stale APPLIED
  after History's UNDO reads "ready", APPLY refused during Analyze Mix, track names cut to 120 in fixReport,
  "upToDate" in TrackCoach's JSON, locale-free num(). Shared rack.js: mixOwner() (the Mixology with faders / a report),
  coachAsks() (a shown track can ask Mixology's Coach while it reports another), redraw() after every Coach answer.
  Known limit: on a Mixology track a save during PREVIEW saves what plays (the Link keeps its own state); the manual
  says to KEEP or go BACK first. Preview: rack_mock previewStep, scratchpad b32.js.
- Beta 31 installer (run 44327493199) and Mixology's CI on 80e965c: green (15:26). Beta 32 pushed (Mixology 7ab511b,
  Voxology da6679e, Masterology ad74cb8); installer run 44339024476 (label "Beta 32", version 0.32.0). Local tests:
  Mixology all 264 cases, Masterology ctest 315/315 (+ the plug-in test), Voxology 221/222 (the one was test_manual
  on a binary built before the version bump; passes rebuilt). Masterology manual's Claude Docs copy: rev 185.
  Beta 31 CI: Voxology 5c0623c (run 44327466470) and Masterology c462189 (run 44327474517) green too: all of Beta 31
  is green.
- 16:28 Beta 32 installer run 44339024476: Windows installer GREEN (all Windows builds, shared files match). Both macOS
  builds were cancelled before getting a runner (no steps ran: the macOS queue, not the code); failed jobs re-run.
  CI: Mixology 7ab511b green; Voxology da6679e Windows green, ASan running; Masterology ad74cb8 UI smoke green,
  Windows tests and ASan running.
- 17:15: CI on all three Beta 32 commits GREEN (Voxology 44339010780, Masterology 44339164990 incl. ASan + plug-in
  tests). Suite re-run 1: Masterology (macOS) green; Mixology (macOS) cancelled again after 15 min without a macOS
  runner (no steps), so the macOS installer was skipped. Re-run 2 queued (17:15). The Windows installer is unaffected.
- 17:55: re-run 2 failed the same way: "The job was not acquired by Runner of type hosted even after multiple
  attempts" + GitHub's notice "Due to capacity constraints, jobs targeting macOS arm64 runners may experience longer
  queue times" (also an "Internal server error" annotation). Not our code: build-mac uses os: macos-15 (arm64, no
  timeout set) as in every earlier beta, which got runners (Beta 31's macOS jobs fine). reuse_run can't build only
  one part (it skips all builds). Re-run 3 queued 17:55. If GitHub's macOS queue stays stuck, an option for the user:
  macos-15-intel / macos-14 for the build-mac matrix (not changed: ask first). User told how to download the Windows
  installer (Artifacts: Sonicology-Windows, direct link .../runs/44339024476/artifacts/14442019921).
- 18:41: re-run 3 (attempt 4) failed the same way (Mixology (macOS) never got a macOS runner; no Sonicology-macOS
  artifact). Stopped re-running. Offered the user: switch build-mac / macos to another GitHub Mac type (needs their OK).
- 2026-11-18 evening: user asked "Are we ready to do the next step?" -> recommended testing Beta 32 first, then three
  options (blind shoot-out, a chain you can reorder, AI separation). User: "im not at home so start with 2. we can do
  1. when im home". The macOS installer of Beta 32 never got a GitHub macOS runner (3 tries); offered to switch the
  Mac build to another runner type (no answer yet: don't change the workflow without an OK).
- BETA 33 BUILT (Mixology 0.41.0, Voxology 0.71.0, Masterology 0.45.0): a chain you can reorder (RACK-PLAN "Built ... a
  chain you can reorder"). Tests: test_rack_link (flags through the shared memory, Change::order to the owner),
  Voxology test_chain [order] (helpers, another order sounds different, any block size, render, a move while playing:
  no step bigger than the vocal's own, then the new order) + test_rack_unit, Mixology test_proc [order] (EQ +12 dB vs a
  4:1 compressor: -15.5 vs -6.5 dB; a move while playing; idle switches at once) + test_rack_unit. Preview: rack_mock
  MOVABLE / orders; scratchpad b33.js (drag, click still picks, UNDO / REDO, RESET ORDER, a fixed row doesn't move).
  Known: LISTEN's take-out timing assumes Saturation after the listened module (a few samples off otherwise: monitoring
  only); the plug-ins' own windows keep their fixed layout. Masterology manual's Claude Docs copy: rev 186.
- Beta 33 pushed (Mixology fca4d93, Voxology 34be9da, Masterology 9982248); installer run 44383920227 (label "Beta 33",
  version 0.33.0). Local tests: Mixology 267/267 cases, Masterology ctest 316/316, Voxology 226/227 (the one: test_manual
  on a binary built before the version bump; passes rebuilt).
- 20:30: Beta 33 installer run 44383920227 ALL GREEN: Windows (artifact Sonicology-Windows, id 14465956823) and, this
  time, macOS too (Sonicology-macOS, id 14466818895: the macOS runners were free again). CI: Mixology fca4d93 green,
  Voxology 34be9da green (incl. ASan); Masterology 9982248 still running (no failure so far).
- 2026-11-20, user on Beta 33 (video + screenshot): (1) moving a module showed "moved" but the row went back: the
  shared link clamped every request value to 0..1 (a knob's), so a new place became 1 (the module landed 2nd). Fixed in
  Link::request and take() (Change::order keeps 0 .. kMaxModules - 1); test_rack_link now sends 4.4 and 99; rack_mock
  clamps like the real link (b33.js would have caught it). (2) BACK TO MIXOLOGY cut off in a 1154 px window (stage
  1280): narrow header says "BACK" (title has the whole), less padding (scratchpad hdr33.js checks 1000 - 1700 px).
  (3) "Turn the Link's Space off" confused them (it's Mixology's): every warning / fix now says "Mixology's Compressor /
  Space". (4) Lead vox: ANALYZE, APPLY, ANALYZE AGAIN on the same section still suggested changes: the comparison counted
  a knob more than 2 % of its range away as a change (half a dB on an EQ); now closeEnough (1.5 dB, dBTP 0.25, 15 % Hz,
  25 % ms, 8 points of a %, else 5 % of the range) in Voxology's and Masterology's Coach. Not reproduced here (needs
  the plug-in in a host): ask for a screenshot of what it lists if it still happens.
- BETA 34 BUILT (Mixology 0.41.1, Voxology 0.71.1, Masterology 0.45.1): those four fixes. Masterology manual's Claude Docs copy: rev 188.
  Pushed Mixology e5d59b5, Voxology ee2d37c, Masterology 569f8d5; installer run 44759903301 (label "Beta 34", 0.34.0).
- 2026-11-20: user: "whats next?" -> recommended: test Beta 34, the blind shoot-out when home, GUIDED MIX now, AI separation
  later. User: "yes start the guided first mix"; then asked for a Settings switch to turn it off for pros, then took it
  back ("nevermind ... a GUIDED MIX button on the SESSION page"): no setting; it only runs when pressed.
- BETA 35 BUILT (Mixology 0.42.0, Voxology 0.72.0, Masterology 0.46.0): GUIDED MIX (RACK-PLAN "Built ... GUIDED MIX").
  rack.js: guideSteps / guidePanel / guideNow / guideObserve / guideSig, clicks guide-*; BridgeHub::startAnalyzeMix
  (the Overview's "analyze" uses it too), rackCoach mixanalyze / mixfinish / mixcancel, fixReport hearing / enough /
  playing. Preview: rack_mock mixListen (Analyze Mix from the Rack, "20 s" in 4 s); scratchpad b35.js walks it all
  (start, setup, ANALYZE MIX, FINISH, the Coach on Lead Vox with PREVIEW / KEEP, close and GO ON, skips, master, done).
  Installer: run 44765676092 ("Beta 35", version 0.35.0; Mixology d4ca518, Voxology 91825a1, Masterology cdf9d51). GREEN
  (16:12 UTC, Windows and Mac). Told the user; they asked how the blind shoot-out works (explained; waits for home).
  Beta 34 (run 44759903301) finished all green (Windows and Mac). Its Build & Test: Mixology green; Voxology and
  Masterology cancelled at 15:40 by the Beta 35 push (the newer run replaces it), so Beta 35's CI covers them.
- CHANGED in step 3 (told the user): the padlock does NOT lock the Rack's hand (it only stops Mixology's automatic
  moves, as on Mixology's own pages); it will guard the Coach in stage 3. (Was: "Decided in step 1: the padlock
  locks the Rack's hand too".) The lock is per unit, a text the owner publishes ("Auto-Edit is listening to the
  vocal."), checked by the sender and again by the owner.

## NOW: Sonicology Rack, stage 1 (planned 2026-11-14; steps 1 - 3 built 2026-11-15: the look, the shared link, every plug-in publishes; next: step 4, wire the view)
- Plan: docs/rack/RACK-PLAN.md (all stages; stage 1 in detail, build order with approval gates, open questions).
- Step 1 (2026-11-15): plugin/ui/rack.js + rack.css + plugin/ui/rack/ (art, font; tools/rack/make_art.py), preview at
  tools/rack/preview.html with tools/rack/rack_mock.js. Screenshots sent: the Rack in each window size, the Modules page,
  and the RACK button mock-ups (Voxology beside MY CHAINS, Mixology an icon tab after PRESETS, Masterology a pill before
  the gear; injected in the preview only: the plug-ins' screens are unchanged until step 4). Step 2 (2026-11-15): RackLink.h / .cpp + tests/test_rack_link.cpp, the same in all three repos (shared-files job);
  6 tests pass in all three (Release; Mixology also ASan / UBSan). Light view (click the cube), glows, darker blues,
  EQ graph and honeycomb as the concept, all approved by the user along the way. Step 3 done: Mixology and every Link publish (RackUnit.h, rack::Publisher, linkcheck
  checks); Voxology (vox/RackUnit.h), Honey Tune (one entry per track it tunes) and Masterology (polisher/RackUnit.h)
  too, tested in each repo. Next, step 4: getRack() in each plug-in (units + together + toJson), the RACK buttons, rack.js /
  rack.css / art copied to Voxology and Masterology (add them to the shared-files job), theme saved via onTheme.
  Step 4 progress (2026-11-16): shared rack::overview / rack::viewJson (RackLink, tested); Mixology done: the RACK icon
  tab after PRESETS (index.html, styles.css: 4 icon tabs), getRack / getRackTheme / setRackTheme native functions
  (MixWebEditor.cpp; the theme file Sonicology/rack-theme.txt in the user's app-data folder, shared by all three),
  ui/rack/*.webp + *.ttf served flat, mock.js answers the Rack in the browser preview (with tools/rack/rack_mock.js).
  Voxology (RACK pill beside MY CHAINS, 8854824) and Masterology (RACK pill before the gear, cbcdada; its header row is
  full now: the logo gives up a little width) done; rack.js / rack.css / ui/rack/* are in sonicology.yml's
  shared-files list (Mixology is the master copy). Step 4 CI green in all three (2026-11-16).
  Step 5 (2026-11-16): "Sonicology Rack: your whole suite in one view" section in all three manuals (Mixology: before
  Performance, plus a row in "What works"), versions Mixology 0.26.0 / Voxology 0.55.0 / Masterology 0.31.0, README
  rows, the installer Read Me's "NEW IN THIS BETA: THE SONICOLOGY RACK"; Masterology's Claude Docs copy updated.
  Beta 14 suite installers: run 43876865629 (label "Beta 14", version 0.14.0; Mixology 0.26.0 d6d2325, Voxology
  0.55.0 37e32f5, Masterology 0.31.0 f4cbeac): all green, both installers built (Sonicology-Windows,
  Sonicology-macOS; auval passed). Build & Test green: Mixology 43876712535, Voxology 43876723862; Masterology
  43876733835 green on Windows + UI smoke (its ASan job ran on after). Next: the user checks the Rack in Cubase.
  Beta 14 feedback (2026-11-16, screenshot + 2 videos): (1) light view's liquid glass looked flat; (2) knobs appeared /
  disappeared; (3) "the rack is ssooooooo slow". Fixed in Mixology 0.26.1 / Voxology 0.55.1 / Masterology 0.31.1:
  - Speed + knobs: rack.js rebuilt the whole view (every knob) on every poll; clicks landed on elements that had been
    replaced. Now render() builds 5 parts (frame, header, page, footer, menu) and only rewrites a part whose HTML
    changed; a signature (picked track detailed, the rest keys + states) skips re-renders when only meters move; live
    values / meters / EQ graph update in place; a render waits while the mouse is down. getRack(track) asks only for
    the shown track's details (rack::viewJson's detailTrack: "fullmix", "master" or "t<hash>"; others come brief
    and the view keeps their last details). Measured at 6x CPU throttle in the preview: clicks landed 1/6 -> 6/6.
  - Knobs vanishing / Pitch flipping ON <-> RESTS: the DAW's window thread stalls (plug-in timers) pushed units past
    kAliveMs; now kAliveMs 6000, kViewerMs 5000 (RackLink.h), Voxology's honey link kAliveMs 8000, kHoneyHoldMs 10000.
  - Light liquid glass: make_art.py glass_light(): keeps the liquid's colour, softer glints, blue-tinted body, alpha
    only where the dark art has liquid; .sr-light .sr-liquid drop-shadow.
  Beta 15 built 2026-11-16: Mixology's Sonicology suite run 43896548580 (label "Beta 15", version 0.15.0; Mixology
  0.26.1 89c9c01, Voxology 0.55.1 d32231c, Masterology 0.31.1 6f9ab1e), all green, both installers. Build & Test:
  Mixology 43896414539 green; Voxology 43896452035 and Masterology 43896463325 green on Windows (+ UI smoke), their
  ASan jobs ran on after. Next: the user checks the Rack again in Cubase.
  The look: docs/rack/concepts/*.png (the user's picked concept art); the user's art files: docs/rack/art/*.png
  (received 2026-11-14; the plan says what each becomes).
- Decided: the Rack is a VIEW inside all three plug-ins (a RACK button on each current screen, the only change to the
  locked looks), not a fourth plug-in. Stage 1 = see everything (every Sonicology plug-in's modules per track, how they
  work together); stage 2 = quick controls; stage 3 = the Coach (runs Auto-Edit / AUTO / Auto-Master, measured numbers).
- Also verified in Cubase (Beta 13): Voxology's Pitch rests with Honey Tune, Honey Tune's Auto key "F Minor", wobbly
  notes steady with NOTE DRIFT + NOTE VIBRATO at 0. Still open from Beta 13: the mud point re-check, an Auto Mix list
  screenshot (Beta 12's three fixes).

## v0.25.2: mud that Clean Up couldn't finish (2026-11-06, session "Mixology audit")
- User's Rock - Indie song stayed 5.7 dB over the style in 200 - 500 Hz after Auto Mix (carriers: 'Chorus Vox',
  'Verse Vox', 'Guitar - Verses'; NOT the bass). Clean Up's mud dips were 1.5 - 4 dB on the top 3 and never went deeper,
  so Auto Mix had nothing left and the point said "worth fixing" for ever. Agreed fix (user said go):
  - heard with its mud dip and still muddy: deeper by step = clamp(dev * 0.4, 1, 2) dB at the same frequency, up to
    kMaxMudDb 6 (instruments) / kMaxMudVocalDb 4 (vox, adlibs); a dip made since counts as done.
  - 5 carriers instead of 3 when dev >= 4 dB.
  - all at the limit: a plan note says what's left, Plan::atLimit["mud"] (only when no dips proposed) -> BridgeHub
    DonePoint::limit -> suggestion "limit" -> Overview card "Mixology has done what it can: click for the rest", the
    sheet's label "Mixology has done what it can" + a "What's left." card (sheets.js). mock.js has such a mud point.
  - Test "Plans: Clean Up's mud dips go deeper while the mix stays muddy, then say what's left". 233 ctest.
- Same day: Honey Tune audit in Voxology (the user's wobbly chorus vocal: "nothing helped"; double tuning with Voxology's
  Pitch, a key that didn't reach Honey Tune, moving notes keeps their wobble): Voxology 0.54.0, see its notes.
- v0.25.2 CI green: run 42228520314 (69de8c2). Beta 13 suite installers: run 42238119394, label "Beta 13", version 0.13.0
  (Mixology 0.25.2, Voxology 0.54.0, Masterology 0.30.1), both installers in attempt 1.

## v0.25.1: the user's Auto Mix screenshots (2026-11-05, session "Mixology audit")
- NOW -> NEW ran into WHY in the tool sheets (a dip's "-2.0 dB at 1.59 kHz -> -6.0 dB at 1.59 kHz" was nowrap): it
  wraps after the arrow now (tools.js), checked in the browser preview (no cell past its column).
- The NOW side of a dip showed the NEW frequency: Change::fromHz (planToVar "fromHz") is the dip's own frequency.
- BUG (since Vocal Pocket existed): a pocket dip moved the band of biggest overlap, so the next Auto Mix moved the dip
  there, taking the old cut away (sometimes shallower: -6 -> -4), back and forth between runs. A pocket dip already in
  1.5 - 4.3 kHz now stays at its frequency and only gets deeper; Clean Up's mud dips stay at theirs too. Tests in
  "Plans: Vocal Pocket and the dip it heard" (fail on the old planner).
- Make Room came back after every Auto Mix (offered at > -5, aims -6: 1 dB of slack). Once room is made (Final
  Output <= -0.5 and on), it is offered only past -3 dBTP into Masterology (kRoomAgainDb), saying the mix got louder
  since. The Mix Assistant's headroom point counts room on Final Output as done also after a new Analyze Mix
  (Analyze Mix hears the mix before Final Output, so its peaks stay hot). Test in the room-for-Masterology case.
- Tone wording: a top / low end under its mids read "-0.7 dB over its mids": now "only 0.7 dB under its mids:
  bright for guitars" (overUnder).
- The user is fine with Auto Mix keeping its tick list (only the page AUTO buttons apply straight away).
- v0.25.1 CI green: run 42080478948 (957a7f1). Beta 12 suite installers: run 42080488068, label "Beta 12", version
  0.12.0 (Mixology 0.25.1, Voxology 0.53.0, Masterology 0.30.1), both installers in attempt 1.

## v0.25.0: per-track AUTO buttons and the Beat role (2026-11-05, session "Mixology audit")
- Agreed with the user (2026-11-05) after they tested 0.23's fixes in Cubase. One AUTO button on the EQ, Dynamics,
  Space, Tone and Stereo pages (plugin/ui/autobtn.js; drawn like the page's ON button). Only the track picked on the
  page (Full Mix picked: refused, "Auto Mix does the whole mix"), only that page's controls, applied straight away as
  ONE History step ("AUTO EQ on 'Keys'"), one plain line + an Undo text button (autoUndo: History undo when it's the
  newest step, else puts back only controls still at AUTO's values, as a new step). Never on Master; Tone = Tone
  Balance only (warmth / presence / air); Dynamics never the Limiter; Stereo never pans; Space may set the FX return
  for a lead vocal (as Polish). Space's AUTO sits in the Effect EQ panel's top row (the centre row is full).
- ONE ENGINE: mix::makeTrackPlan (page, hash, report, channels, mix) and Polish / Auto Mix share the per-track rules
  (MixPlanner.cpp), so AUTO then Auto Mix (or the reverse) finds nothing more. Moves start from the track as Analyze
  Mix heard it and count other controls doing the same job since (EQ vs Tone Balance vs Assist EQ). Voxology's EQ /
  compression / reverb / delay on a vocal are left alone. Rules per role x page: see the manual's "AUTO on a page"
  and Polish sections (low cuts by role, box / mud / harsh / dull, compressor / transient / gate / multiband, rooms /
  plates / halls by genre, Tone Balance tilt, low-end to the middle, narrow tracks widened). Thresholds tuned on
  synthetic spectra only: watch real sessions. Polish / Auto Mix now propose many more instrument changes (incl.
  rooms, plates, halls): it's a tick list, but expect feedback.
- LISTENING: when Analyze Mix heard the track < 4 s (or there is none), AUTO listens while the song plays (8 s of the
  track, gives up after 90 s, press again to stop, refuses while Analyze Mix runs), merges only that track's report
  (+ vocals / name partners as context: mergeTrack) and applies. Kept per project after the advice data (older
  versions skip it); dropped once a later Analyze Mix hears the track.
- BEAT ROLE: Role::beat appended after other (kRoleCount 13; saved by key). By name ("Beat", "Instrumental", "Trap
  Beat"; tests/role_names.txt) and by sound (broadband, plays most of the song); a Voxology in Beat mode gives it
  (roleFrom "voxology") unless the user set a role. Balance: the vocal against the beat; Stereo Architect centres it,
  never pairs; Clean Up never cuts its lows; Vocal Pocket may dip it.
- Masterology hears AUTO's changes through autoMixKey (History version + every Link's processing): MixInfo::changing.
  Listening changes nothing in the key.
- Hub: bridgeCommand "auto" {page, hash} -> {auto: {seq, state (idle / listening / applied / nothing / refused /
  stopped / undone), page, hash, name, line, step, heard, need, playing}}, "autoUndo" {value: step}; getState().auto.
- Tests: tests/test_auto.cpp (every page x role, idempotence both ways, Voxology, refusals, beat role, listen merge);
  232 ctest under ASan. BridgeHub's AUTO code has no unit test and has never run in a DAW.
- v0.25.0 CI green: run 42055330176 (8a10b11). Beta 11 suite installers: run 42055344974, label "Beta 11", version
  0.11.0 (Mixology 0.25.0, Voxology 0.53.0, Masterology 0.30.1); its macOS installer job got no runner for 15 min
  and was cancelled: "re-run failed jobs" packed it (attempt 2), but GitHub's page for attempt 2 lists only that
  attempt's artifact, so the user saw only the Mac installer. Fixed by a repack-only run (reuse_run 42055344974):
  run 42071697620 = Beta 11 with BOTH installers on one page (give the user this one). Next time a Mac installer
  job is cancelled, repack with reuse_run instead of re-running the failed job.

## v0.23.0: Make Room, doubles by ear, linked faders (2026-10-30, session "Mixology audit")
- User (video, Cubase): Make Room made the mix too quiet and the chorus vocals loud; "Vox Chorus 1" / "Vox Chorus 2"
  (different parts, not doubles) were panned L / R; Q-Link left on made Auto Mix sound awful.
- MAKE ROOM: was every fader that played while Analyze Mix listened (the chorus tracks, silent then, were left out ->
  louder than the rest by the whole amount). Now planRoom (MixPlanner.cpp): ONE Full Mix change, Final Touch on (width
  100, air 0, glue 0 if it was off) + fin_out, applied / undone like Polish's Full Mix changes (History). Peak = max(
  analysis peak, new meter peakBeforeFinal = Mixology's output true peak since play with fin_out taken out) + the plan's
  level shift; offered when the peak into Masterology > -5, aims -6. Not offered (note why): Mixology not on the master
  (trackName via looksLikeMaster; empty = yes), processing off with other modules on. fin_out range -12..+12 -> -24..+12
  with Curve::zeroMid (0 dB at 12 o'clock, top half unchanged; lower-half host automation now plays deeper). Quieter by
  design until Masterology's Auto-Master runs again (the text says so).
- DOUBLES: Report::pairs (PairCheck, MixAnalysis): per name pair, overlap (both / either) and envelope correlation
  while both play (best of +-1 moment). Double = both played >= 2 s, together >= 2 s, overlap >= 0.65, alike >= 0.3.
  Verdicts: not heard together / apart / unlike / together. Only "together" (or L / R in the names) spreads, in Stereo
  Architect, Auto Mix and Polish's lead choice; a vocal part whose partners sing at other times counts as a lead part
  and is centred (undoes the old bad pans); one note per unconfirmed pair (max 3 + "N more"). pairName moved to
  MixAnalysis.h. Links now measure on a shared 200 ms grid of link::nowMs (LinkProcessor::useTimeSlice) and Mixology
  takes its moments halfway between (PluginProcessor timer): Mixology + Link go together, Analyze Mix again.
- LINKED FADERS (BridgeSession, so Cubase / FL / Live / Mackie Control alike): a channel Mixology didn't write moves
  within 0.3 s of a write to another, by the same amount (0.15 dB or 10 % in dB, or 0.003 / 8 % in travel, >= 0.5 dB);
  two matches within 8 s, or one + a 1.5 dB test move (probeStep) that the other follows. Channels moving on their own
  around then (hand, automation Read) don't count. A plan stops, its moves go back (put-back plan, nothing left to
  undo for faders), linkedFaders() -> getState "linked" -> pop-up FADERS ARE LINKED once (command linkedSeen) with the
  new daws.js phrase linkedFaders (copied to Voxology / Masterology, byte-identical). Known gap: Mackie Control with
  exactly two linked channels both written in the same instant. Not yet tried in real Cubase / Logic.
- Tests: 216 engine tests; FakeCubase / FakeMcuHost linked faders; bridge-sim Node (real Cubase script) and FL / Live
  Python sims.
- Later suite installers (built from the "Mixology part 2" chat on 2026-11-03, recorded here 2026-11-05):
  Beta 9 = run 41644064103, version 0.9.0 (Mixology 0.24.0, Voxology 0.53.0, Masterology 0.30.0);
  Beta 10 = run 41649725017, version 0.10.0 (the same with Masterology 0.30.1, the HD logo). Beta 10 is the latest:
  no code changed in any of the three after it (as of 2026-11-05). The user tested 0.23's fixes in Cubase: good.
- v0.23.0 CI green: run 41109557346 (c0ec1b6). Beta 8 suite installers: run 41112154839, label "Beta 8", version 0.8.0
  (Mixology 0.23.0, Voxology 0.52.1 + daws.js 0c82e95, Masterology 0.29.6 + daws.js 8fb7b74; shared-files job passed).
- MAC RUNNERS: on 2026-10-30 evening GitHub cancelled every macos-14 job instantly (no runner, no log; run 41109593837,
  twice). sonicology.yml and build.yml now use macos-15 (aa7ec37); the plug-ins still target macOS 11, universal (CMake).
  Voxology's and Masterology's build.yml still say macos-14 for their optional Mac builds: switch them if they fail too.

## v0.22.0: Space layers (2026-10-18, session "Mixology audit")
- User: "I can only add one Space effect... I tried phaser and hall and it only allows one at a time." Agreed design:
  up to 3 effects per track, ON adds / removes, the look unchanged.
- 7 new switches at the END of the control list (rev_on, dly_on, cho_on, pha_on, hall_on, room_on, spx_on: 143 -> 150;
  registry room for 192). One shared rule (proc::spaceLayers / spaceEffects, JS copy generated into procspec.js,
  test space_layers_rule_in_sync): the switches that are on, at most 3 (first in chain order); none on -> spType alone
  (legacy states bit-identical); spOn stays the power switch.
- Order: Chorus -> Phaser in series (each blended by its Mix), then Delay / Reverb / Hall / Room / Special FX in
  parallel on that, each at its Mix; dry = product of (1 - mix); Effect EQ + Ducking per effect wet. Each effect
  fades 60 ms on / off (tails don't ring on). FX channel: only effect sound at LEVEL; a lone Chorus / Phaser there now
  sends only its own sound (before: half the dry sound came back too - the one sound change for old projects).
- Page: ON on another effect adds it, a 4th -> toast "Up to 3 effects at once: switch one off first", two reverb types
  -> stacking tip; the Link window shows "Chorus + Delay". Polish / Auto Mix name every effect, count only reverb
  types for the Voxology-reverb warnings, propose with all 7 switches set. Saved advice from older versions loads.
- CPU (48 Links, cloud VM): Space off 0.13 % / track; one effect 0.8-0.9 %; Phaser + Hall 1.5-2.3 %; three 2.5-4.4 %.
- Mixology and Mixology Link must be updated together (control count changed).
- Beta 7 suite installers (2026-10-30): run 41044275423, label "Beta 7", version 0.7.0 = Beta 6 with Masterology 0.29.6
  (its style pill says "Choose Style" until a style is picked, no longer "Trap / Hip-Hop"). Mixology / Voxology unchanged.
- Beta 6 suite installers (2026-10-30, from Masterology's "Masterology Auto Edit" thread): run 40996902871, label "Beta 6",
  version 0.6.0 = Beta 5 with Masterology 0.29.5 (it opened at its 800 x 450 minimum every time; now 1440 x 810, as large
  as fits on smaller screens). Mixology 0.22.0 and Voxology 0.52.1 unchanged.
- v0.22.0 CI green: run 39103836805 (e7ef1ef). Beta 5 suite installers: run 39103844494 (Mixology 0.22.0, Voxology 0.52.1,
  Masterology 0.29.4; the shared-files job passed, auval PASS on all five AUs with Apple's success line).
- Before it: Beta 4 suite installers = run 39098727832 (Mixology 0.21.1, Voxology 0.52.1, Masterology 0.29.4; all
  CI green: Mixology 39093367699, Voxology 39093370258, Masterology 39098724843). Beta 4's first run 39093988262 had
  a Masterology UI bug (the FROM MIXOLOGY 'not this mix' note was dropped by the frame check): don't use it.

## v0.21.1: with the Masterology audit (2026-10-18, session "Mixology audit")
- Released with Masterology 0.29.4 and Voxology 0.52.1. SuiteLink.h (layout stays 4) gains suite::Presence and
  suite::dawFromHost (from Masterology's shell fixes): Mixology joins the link at prepareToPlay and leaves at
  releaseResources (an inactive project neither shares nor takes the style / DAW nor publishes the hand-off), syncs
  again 500 ms after joining; "Found: <DAW>" is a fresh pick (pickDaw); followLiveChoice in setStateInformation (a
  preset follows the project's style); the DAW also from JUCE's host name. Tests in test_suite.cpp.
- HAND-OFF checks use Masterology's target / ceiling (peaks under -3 dBTP or 2 dB under its ceiling; flagged when > 3
  dB louder than its target); a bypassed Mixology publishes no readings (lastAudioMs > 2 s); with two Masterologys the
  one that hears music is shown; "No Masterology playing" when it's missing or bypassed (Masterology releases its slot
  after 8 s bypassed).
- JUCE's index.js served with its private class method renamed (macOS 11 / Safari 14 couldn't parse it: no UI there).
- daws.js: realtimeExport. Suite workflow: a "Shared files match" job first, auval needs "AU VALIDATION SUCCEEDED",
  installers delete an old Polisher.vst3 / .component.

## v0.21.0: suite link 4, with the Voxology audit (2026-10-17, session "Mixology audit")
- Released together with Voxology 0.52.0 and Masterology 0.29.3 (kLayout 4: older ones don't see these).
- SuiteLink layout 4 (Mixology is the master copy; same files in all three): VocalSlot gets Mixology's answer
  (VocalAck: matched / noLink / noName / sharedName / notVocal / beatTrack + bits balancesLevel, heard + vocalDb /
  targetDb), tied to that claim of the slot (generation) and that track name (hash), alive 2 s. KeySlot: the beat key
  (Voxology BEAT mode -> Honey Tune + every Voxology; was a process environment variable, not thread-safe on macOS).
  lockStyle has the release fence after its CAS. Tests in test_suite.cpp.
- BridgeHub::updateSuite answers every vocal; suiteTick() runs it at 4 Hz from the owner's feedAnalysis while the hub
  isn't enabled (no editor opened yet / no bridge). Two Voxologys on one track: beat only if both, max recorded peak.
- MixPlanner: fix-first says press AUTO-EDIT in Voxology again after lowering the clip gain; Polish notes Voxology's
  Tone EQ (VocalInfo eq flag).
- CI: auval for Mixology + Link in build.yml's Mac job; sonicology.yml checks all five AUs (continue-on-error);
  build-pkg.sh restores the executable bit on Contents/MacOS (GitHub zips drop it).

## v0.20.0: the full audit (2026-10-17, session "Mixology audit")
- User: "run a full audit on Mixology: bugs, misses, how it works with Voxology and Masterology, top-tier
  improvements; update the Sonicology suite and the Mixology download. Then the same for Voxology and Masterology."
- Six parallel reviews (engine, bridges vs real DAW docs, audio thread, hub/editor, UI in Playwright, suite +
  installers), each finding checked in the code before fixing. Two helpers fixed the audio code and the UI in
  worktrees (merged).
- Engine: TrackAnalyzer FFT size scales with the rate (4096 <= 50 kHz, 8192 <= 100 kHz, 16384 above; AudioRing
  16384), bins split over the bands they overlap (20 / 31.5 Hz were always empty at 48 k; at 96 k low bands empty ->
  tone off by 6 - 20 dB). Stereo Architect predict(): Link balance is BEFORE the panner (bal = balance + pan(to)); a
  mono L100 synth was mirrored to R100. Polish isFxReturn(): spRoute on, role fx, or an FX-like name with role
  other ("Space Pad" became a 100 % wet return; same rule in pages_process.js). Report.mixMoments: tone needs >= 5
  heard mix moments. lowCutTopBand(role): keys / synths rumble = below 45 Hz (Clean Up cuts 50). FaderLaw::toDb
  shifts outside the learned points like toNormalised. Analysis::load count(11). Polish skips shared names.
- Hub: PROJECTS. Each Mixology saves attribute "project" (hex id; old projects: FNV of their saved strings, empty ->
  own id). Hub activeProject + parked map (protectedLock): loadProject applies when active (or a fresh instance's own
  id), else parks; saveProject returns live / parked / unknown (processor keeps projectCopy). updateProjects (0.5 s):
  rule 1 = an instance with another id processing audio while the active project does -> adopt (same project), merge
  its parked state fill-empty; rule 2 = active quiet > 1.5 s and another plays -> switchProject (park live, resetProject,
  apply parked). Audio only (a window opened while stopped may be a 2nd Mixology of the same project). Last instance
  of the active project gone -> switch to the most recent other, or reset. Known gaps: two copies of the SAME project
  open share an id; a .vstpreset with another project's session can merge it fill-empty; Links of both projects are
  heard (setup point "setup-other-project").
- Hub: registerInstance / unregisterInstance (replaces setMixProcessing): owner = active project's instance on a
  master-named track (looksLikeMaster), else the oldest; promoted when removed. Analyze Mix fed by the owner
  processor's timer (feedAnalysis, 5 Hz, hub enabled), not the editors. Bridge: enable() at prepare in cubase / fl /
  ableton / logic / cakewalk (detected host); setDaw(detectedDaw unless other); no ports in studioone / reaper /
  bitwig (dawHasBridge); faderLaw per DAW (lawKey: "faderLaw" for cubase, "faderLaw.<daw>"). Done points: level points
  need movable faders and a fader change. Loudness statistics reset on play start (wasPlaying). Hand-off tone + Full
  Mix EQ / Tone Balance response; monoMix from monoWatch. Presets file re-read on mtime change, write errors reported.
  History packed when it rests 1.5 s / every 10 s / at save. Combined Panner check Cubase only. sessionDirty after
  load. analyzeFinish only while listening; hearingReference cleared when unsoloed / disconnected.
- Bridges: Python core target() looks the slot up in the mixer NOW (a deleted / moved track's move went to its
  neighbour); FL solo = FL mutes the others: adapter keeps pre-solo mutes while any_solo; FL pickup arg fallback;
  FL transport.isRecording / Live Automation Arm + record -> writing (ACK automation); FL supportedDevices header.
  Simulator: core race checks, FL's solo, recording scenarios (226 checks).
- Audio (helper): Shimmer feedback loop high-passed at 120 Hz, scaled by FdnReverb::resonance() at Shift 0,
  soft-limited inside the loop, modules reset on non-finite output (long-run test of every effect at max feedback);
  constant 60 s tail (Chain::kTailSeconds; reportedTail / tailChanged / tailTold gone); limiter toggle crossfades
  late and on-time sound over the 20 ms fade (latency still only while on); processBlockBypassed delays by the latency
  told (latencyTold) in both plug-ins; delay lines "forget" instead of memset (Space on / type change 12 - 15 us);
  LoudnessMeter ignores non-finite energy, binFor clamps; silenceNonFinite() at block start (both plug-ins), meters and
  Assist EQ guard themselves; ensureSpace / prepare share a mutex; reset() = flag, chain reset next block.
- UI (helper): esc() for every DAW / engine string in innerHTML (a track name could run script), .menu z-index 150,
  closed sheets stay closed (stillOpen), saved processing target restored, DAW pick propagates, clicks not lost to
  re-renders, DAW-correct texts (Logic / Cakewalk in the lists, no hard-coded Cubase), dropdown toggles, refusal
  shown, Link Trim gestures for wheel / keys, wheelSteps() (trackpad), graph leak, version in About, aria roles.
- Docs / installers: Mixology-Windows ships FL + Live scripts, INSTALL.txt for every DAW (Mac paths, quarantine),
  no Standalone; Inno: spare scripts in {app}\Bridge scripts, loopMIDI text, UninstallDelete __pycache__; Read Me /
  manual: Mac ports (no restart), min suite versions 0.50 / 0.13 / 0.29, separate-process hosts, Live 11 wording.
- For the Voxology / Masterology passes (need all three, suite kLayout bump): Mixology acknowledges matched vocals
  (Voxology's "MIXOLOGY ✓" can be false when the host gives no track name), track colour in VocalInfo, a pid-less
  presence block (plug-ins in separate processes), Masterology never writes MasterInfo.inputPeakDbtp, MixInfo
  shortTermLufs unused, VocalInfo eq flag (Polish still adds vocal EQ), SuiteLink choice seqlock needs a release fence
  after the CAS lock (SuiteLink.cpp ~418 / 466: copy to all three).
- CI green: Build & Test run 39057234750 (8522820; Windows build, tests, Link check, CPU check, pluginval 10 + VST3
  validator, ASan engine + simulators). Sonicology suite run 39057269833 (label "Beta 2", version 0.2.0; Mixology
  0.20.0 with Voxology 0.51.0 / Masterology 0.29.2, Windows + macOS). Downloads for the user: that run's
  Sonicology-Windows (installer) and run 39057234750's Mixology-Windows. Waiting for the DAW tests.
- Not done (ideas): McuBridge trusts its own sent values as read-back (Logic / Cakewalk), Mackie knobs in Pan mode
  check, Live snapshot per flush, analysis aware of pans and song sections, integrated LUFS / true peak from the
  meter for the report.

## v0.17.0 - v0.19.1 (2026-10-16 / 17, other threads; see git log)
- 0.17.0 Sonicology: company name in all three, macOS build (Mixology makes its own MIDI ports), suite installers
  (installer/, .github/workflows/sonicology.yml; input reuse_run repacks an earlier run's plug-ins).
- 0.18.0 FL Studio and Ableton Live bridges: bridge/common/mixology_bridge_core.py (copied into both, ctest checks
  the copies) + adapters; tools/bridge-sim/run_py.py.
- 0.19.0 Logic Pro and Cakewalk: Mixology is their Mackie Control (dsp McuBridge, tests/test_mcu.cpp, FakeMcuHost).
- 0.19.1 two tracks with one name: setup point, plans leave them alone.

## v0.16.1: Vocal Pocket and advice from an older project (2026-10-16)
- User on 0.16.0: OPEN VOCAL POCKET from "Instruments cover the vocal's words" ('Hats - Verse') opened Vocal Pocket
  with "the dips are in since Mixology listened" and no changes. Then: "that may have been from previous load, i re
  ran auto edit and the vocal suggestion disappeared" (a fresh listen heard the hats with their dip: point gone).
- Cause: the advice came back from a 0.15 project (no Assist EQ in the advice block): assistAtAnalysisKnown false ->
  heardDip 0 -> the old -2 dB @ 5 kHz dip counted as "made since". Fix: a dip counts only inside 1.5 - 4.3 kHz and
  within half an octave of the band (dipCounts); unknown = heard with the Assist EQ there now; the hub guesses
  assistAtAnalysis from the Links when such advice loads (assistGuessed, guessAssistAtAnalysis also in the 2 Hz
  timer for late Links), so a dip made after opening counts as new. Tests: older-advice sections; the test helper
  channel() now says Mixology heard it with no Assist EQ (assistAtAnalysisKnown = link).
- CI green: run 38912851645 (e481646). Download for the user: that run's Mixology-Windows.

## v0.16.0: the Mix Assistant knows what's fixed (2026-10-16)
- User (screenshots: point "Instruments cover the vocal's words" on 'Hats - Verse', Vocal Pocket "Nothing to change:
  nothing covers the vocal", the Link's Assist EQ "Pocket -2.0 dB at 5.0 kHz"): "if the fix is made and there are no
  auto edit options shouldn't the notification disappear?" + (1) every suggested edit links to its tool page.
- Cause: planPocket picked the dip band in 18..24 (1.25 - 5 kHz) by the biggest vocal / track overlap: bright hats got
  5 kHz, outside the advice's 1.6 - 4 kHz (kPresFrom 19..kPresTo 23), so the masking stayed; and its "already
  there" check (pocketDb <= -d) then said nothing to do. Fix: kPocketFrom 19..kPocketTo 23; ChannelNow
  assistAtAnalysis(Known) (hub AtAnalysis.assist / assistAtAnalysis from snapshotNow, saved at the END of the advice
  block, older blocks end before it); heardDip (dip Mixology heard within half an octave) -> wanted = heardDip - d
  (max kMaxPocketDb 6, else a note "still covers the vocal with a 6 dB pocket dip"); already there = current <=
  wanted + 0.25 at a near frequency (summary "the dips are in since Mixology listened ..."). Test "Vocal Pocket and
  the dip it heard".
- Done points: hub toolForPoint(id) (vocal-low / -high / kick-quiet / headroom -> balance, vocal-pocket -> pocket, mud /
  highpass -> clean, harsh / low-wide -> polish); updateDonePoints() in the timer at 2 Hz: makePlan per tool, a point
  is done when its tool's plan has no changes (headroom: no headroom offer) and changedSinceAnalysis(tracks, any fader
  for Balance) says something changed (fader > 0.3 dB, Assist EQ, processing); doneVersion in stateVersion. State:
  suggestions[].tool, .done, .doneWhat. UI: done points last with a tick ("Done since Mixology listened: play the song
  to check it"); the point's sheet: header "Done: play the song to check", green box with what changed, and OPEN
  <TOOL> › (openToolSheet) under HOW for every point with a tool. mock.js: vocal-pocket / highpass have tools,
  applying pocket dips marks it done.
- CI green: run 38908149286 (555c12a). Download for the user: that run's Mixology-Windows. Waiting for the Cubase test
  (0.15.0's per-track vocal test is in the same build).

## v0.15.0: your ears per vocal track (2026-10-16)
- User tested v0.14.0: "worked" (sent the vocal point after reopening). Asked: on the vocal point, click one of its
  tracks (it highlights) and use Too quiet / Sounds right / Too loud per track, not just for the whole vocal.
- Engine: MixAnalysis measures each lead vocal track on its own (moments where it is active, its energy vs the same
  beat estimate as the whole vocal, median, >= 5 moments): TrackReport.hasVocalRatio / vocalRatio / vocalTarget /
  vocalOwn. TrackSettings.vocalOffset (dB on top of the style's level, like the global offset). With any own setting
  the vocal point is per track (vocal-low "'X' may be buried" / "Some vocals..." / "The vocal..."; vocal-high the same;
  vocal-ok "Vocal levels fit your settings"; text per track; tracks = every vocal); without one it is unchanged.
  Balance (planBalance): Member {e, track, extra, why}; per track err = its aim - (its ratio + moved since - rest
  shift); the vocal group moves by the average split with the band as before, each member's extra = err - average;
  Group::eAfter() for the loudness / headroom sums; changes per member (move = group + extra). Test: "your ears per
  vocal track" (both right: nothing moves; verse +2.5: verse +2.5 against the band, hook 0; a far track gets its card).
- Hub: vocalTaste {value, hash} (hash != 0): trackSettings[hash].vocalOffset = its ratio + step - style target
  ("style" resets it); saved as the 7th field of the track settings lines. analysisState tracks[]: vocalRatio,
  vocalTarget, vocalOwn.
- UI (sheets.js openSuggestion(app, sg, {track})): vocal points with 2+ measured vocal tracks show "Set it for: All
  vocals | each track" (chips, .on = cyan glow), a line for the picked track, the taste buttons for it, "Follow the whole
  vocal" when it has its own; after a press the point opens again (fresh report, same track). tools.js names tracks
  with their own setting. mock.js: Lead Vox and Adlibs measured, B.vocalOwn.
- CI green: run 38897680771 (37dd13b). Download for the user: that run's Mixology-Windows. Waiting for the Cubase test.

## v0.14.0: Mixology opens as you left it (2026-10-16)
- PASSED in Cubase (user: "worked").
- User: "the record edits for a track disappear in mixology once closed and re opened ... is there any way for project
  edits to save in history and mixology opens the same as it closed?" (The page / style / module tabs already came back
  via the ui state; lost were the hub's in-memory History, the advice and the restore points.) Also asked (answered, no
  change): do the three bog down the system? (numbers from the CPU check; REC mode, Masterology off while recording,
  bigger buffer, close windows).
- dsp Pack.h (Writer / Reader, little-endian, bounds-checked; centi / deci / unit / unit8 quantizers). History::save
  (newest steps up to kMaxSavedChanges 20000 changes) / load (slot -1 + generation 0 on every change: unnamed Links were
  that session's; ids must grow, undone steps a suffix). Analysis::save / load ("MXA1": style, music bus, track table,
  moments; frame = silent flag + rms / peak / correlation / balance, then bands to 0.1 dB and side shares to 1/255,
  loudness, width). BridgeSession::saveRestorePoints / loadRestorePoints (only into an empty list, logs "Restore points
  from the project"), note() (public log line). AssistRestore::save / load. Tests: History round trip + cap + damaged
  blocks, Analysis round trip gives the same suggestions (levels within 0.06 dB), restore points come back and Restore
  works, Assist restore round trip.
- Hub: sessionState() / setSessionState() (processor attribute "session"): "MXS1;h:<b64 zlib History>;a:<advice>;r:
  <restore points + Assist>"; each part re-packed only when its key changes (history.version, adviceSerial, hash of the
  restore bytes), every 0.5 s in the timer, and on the message thread at save. The advice part (adviceBlock: analysis,
  analyzedMs, report.unheard, fadersAtAnalysis, procAtAnalysis, mixProcAtAnalysis) isn't re-packed while Analyze Mix
  listens again. Load (applyPendingSession, timer after the track settings and prefs): each part only into an empty
  hub (another open project may share it); loadAdvice re-evaluates with today's roles (Voxology's arrive later:
  updateSuite re-evaluates), analyzeState done, autoListen.start(autoStyle or the report's), adviceFromProject. Auto
  Analyze's first check clears it (autoUpdatedMs = checked when the advice still held). Track settings apply now also
  re-evaluates. Fixed: Cancel on a new Analyze Mix kept its partial moments behind the old advice (adviceAnalysis).
- State: analysis.analyzed / fromProject; history.fromProject (newest step id that came back). UI: Mix Assistant "Last
  session (Oct 15, 9:12 PM):"; History: dates for other days (two lines), divider EARLIER SESSIONS (SAVED WITH THE
  PROJECT), footer says it's saved. mock.js: ?reopened (yesterday's advice), the first two demo steps from yesterday.
- Size: ~100 bytes per track per moment before zlib (noisy data barely compresses): ~0.9 MB base64 for 60 s on 30
  tracks, ~1.8 MB for a 2-minute Auto Analyze window. Manual says about 1 MB (up to about 2).
- CI green: run 38848023906 (137d5ab; Windows build, tests, pluginval 10 + VST3 validator, ASan). Download for the
  user: that run's Mixology-Windows (Voxology 0.50.1 / Masterology 0.29.1 unchanged). Waiting for the Cubase test.

## v0.13.1 + Voxology 0.50.1 + Masterology 0.29.1: Cakewalk (BandLab) in the DAW list (2026-10-15)
- User: "add bandlab to the DAWs list". BandLab's web studio can't host VST3 (said so); added key "cakewalk" (Cakewalk by
  BandLab, Sonar): daws.js DAWS + words for every phrase that has per-DAW words, dawFromHostPath ("cakewalk" in the path
  or a file starting "sonar"), dawName, test. No layout change (a key: older builds show it as Other DAW).
- CI green: Mixology run 38806344079 (a179c15; v0.13.0 was 38802526718), Voxology run 38806349818 (832610a; 0.50.0's
  run was cancelled by it), Masterology run 38806354435 (6c75144; 0.29.0 was 38802562687). Download for the user: those
  runs' Windows artifacts, install all three together.

## v0.13.0: your DAW for the trio + "fix this first" (2026-10-15) + Voxology 0.50.0 + Masterology 0.29.0
- User sent Voxology's TOO HOT / CLIPPED RECORDING cards next to Auto Mix (+2.1 dB on the vocal): "are these reports
  conflicting?" Answer: no (Voxology = the recording's peaks before any plug-in, Mixology = the balance after the fader);
  fix clip gain first, then Auto Mix. Asked: (1) Auto Mix should say so ("yes"), (2) a DAW line in each plug-in's settings,
  DAW-specific instructions and fixes in Learn, a change in one updates the rest.
- suite link kLayout 3: Choice {style, daw}, ChoiceSlot x2, shareChoice/readChoice/leaveChoice (shareStyle etc. wrap
  them), SharedChoice(from, Choice) (SongStyle = SharedChoice), dawFromHostPath(path) / dawName(key) (JUCE
  PluginHostType::getHostPath()); VocalInfo flags recordedHot / recordedClipped + recordedPeakDb + clippedSpots. Tests:
  "the DAW is a second shared choice...", "the DAW is found from the host program" (copied to the sisters' test_suite).
- plugin/ui/daws.js (THE SAME FILE IN ALL THREE): DAWS (cubase incl. Nuendo, studioone, fl, ableton, reaper, bitwig,
  logic, other) + phrasebook P; say(daw, phrase), dawName(daw) ("your DAW" for other), fillDaw(text, daw) replaces
  {daw} / {daw:phrase}. A phrase may give only cubase + other (the rest fall back to other). tools/dawcheck/dawcheck.mjs
  (ctest daw_words): every phrase has words for every DAW, no tokens inside phrases, every token in dsp/ + plugin/ exists.
- Mixology: processor daw (SharedChoice, stateLock): setUnpicked(detected) at start, pickDaw(key, "" = back to found),
  synced in syncStyle(), "daw" attribute only when picked; native pickDaw; frame.daw {key, picked, from, detected}.
  app.js: app.daw / dawPicked / dawDetected; withDaw() fills every native function result and frame.bridge (deep, strings
  only); a DAW change re-fetches getBridgeState and emits "daw"; toast when picked in another plug-in. Settings: dawRow at
  the top (select "Found: X" + every DAW; the note says moving faders needs Cubase). Engine text tokens: MixAnalysis,
  MixPlanner, SetupCheck (mono group fix, Mixology on a mono channel, vocals without a Link), BridgeHub (noFaderLink, play,
  history / reference refusals). UI: Overview (press play, the Not-connected card becomes "<DAW>: you set the faders" in
  other DAWs), Tracks cover (other DAWs: this page moves Cubase's faders, use <mixer>), Stereo / Master / process pages.
  The Cubase Bridge's own texts stay Cubase (it only exists there). Fixed: the headroom advice no longer says to use the
  Stereo Out fader (it comes after Mixology and Masterology; same fix in Masterology's tips and manual).
- FIX THIS FIRST: MixPlanner Plan.first (planToVar "first"), filled for autoMix / balance / polish / pocket from
  ChannelNow.voxology.recordedHot / recordedClipped (hub fillVoxology from the suite VocalInfo); tools.js shows an orange
  box above the toolbar. Voxology publishes it from its last Auto-Edit report (peak > 0 dB, >= 3 clipped spots).
- Voxology 0.50: DAW pick in the bottom bar (#daw-select; meters narrowed to fit), tip() / para() / list() / note
  parsers fill tokens; AutoEdit.cpp / AutoAnalyze.cpp tokens. Masterology 0.29: Settings popover DAW row, para / tip /
  item fill; AutoMaster.cpp tokens; manual + live Claude Docs copy.

## v0.12.0: one song style for the trio (2026-10-15) + Voxology 0.49.0 + Masterology 0.28.0
- CI green: Mixology run 38761860225 (c59d288), Voxology run 38762282646 (aebbed0), Masterology run 38767985381
  (68cc864; the first run's UI smoke failed: it stepped genres with the arrows, now picks styles in the picker).
  Download for the user: each run's -Windows artifact. Install all three together.
- User: v0.11.0 Auto Analyze "it worked". Asked for one style list for the trio (Mixology's), a pop-up picker in each,
  a change in one changes all; then "yes go ahead, do it here". This session attached DK7602/voxology and
  DK7602/polisher (push). Clones: /home/user/voxology (branch claude/upbeat-faraday-iyzicv), /home/user/polisher
  (claude/eloquent-einstein-sscadx). Other threads work on those too ("Voxology Auto Analyze" v0.48, "Masterology
  Auto Edit" v0.27 = its Auto Analyze): fetch + rebase before pushing; Masterology's became 0.28.0 on top of theirs.
- Bulk python edits in the sister repos were refused by the permission check: use Edit / cp there.
- suite/SuiteLink.h/.cpp (master here, copied to both): kLayout 2; StyleSlot {seq taken by CAS, heartbeatMs, holder,
  pickedAt, from, key, name}; Link::shareStyle(mine, id, now) (newer pickedAt or no live holder -> mine goes in;
  holding the same refreshes), readStyle, leaveStyle(id) (lapses at once if id refreshed last); wallMs();
  SongStyle {pick (pickedAt = max(wallMs, previous + 1)), setUnpicked, sync -> true when adopted, save/restore
  "key|name|pickedAt|from", leave}. tests/test_suite.cpp "the song's style" (same case in the sisters' test_suite).
- plugin/ui/mixstyles.js marked THE SAME FILE IN ALL THREE; copied to both sisters' plugin/ui.
- Mixology: the processor owns the style (songStyle under stateLock, "songStyle" attribute; projects from before:
  the UI state's preset with pickedAt 1 = picked, older than any new pick); syncStyle() every 0.4 s (timer), on
  adoption ++styleVersion; leave() in the destructor; publishHandoff uses it. Native pickStyle(key, name, byYou):
  byYou false (UI start) only fills an empty style (setUnpicked). frame.songStyle {key, version}: app.js follows a
  version change (setStyle(key, "suite") + toast after the first 5 s). setStyle(key, how) "you"/"suite"/"start".
- Masterology 0.28: genre pill shows the style (genre small above), click = picker (.style-picker, stp-* classes),
  arrows step styles of the genre; processor pickStyle / sync -> amGenre = genreForMixStyle; MasterInfo.genreName =
  style name; plug-in test. Manual (+ live Claude Docs copy) updated.
- Voxology 0.49: SONG chip next to STYLE + #song-picker; vox/SongStyle.h vocalStyleFor (test: all 75 keys);
  suggests aeStyle unless vocalStyleMine (arrows set it; old projects count as mine) or Beat mode.

## v0.11.1: Auto Analyze stays on after reopening (2026-10-15)
- User: v0.11.0 "it worked". Asked: (1) one style list + picker for the trio, synced (discussing, PLAN "Proposed - One
  style list for the trio"); (2) all three keep Auto Analyze on across sessions (they had to re-analyze after reopening).
- Fix: autoTick also runs in Analyze::idle; with autoAnalyze on, no report and the style known (UI sends command
  autoStyle {value: style} from setStyle, at start and on every change) it listens from scratch; the first play asks
  ONE bridge.scanAllChannels (autoScanAsked) when channelOrder() is empty; the first check sets report + analyzeState
  done. A style change restarts autoListen; adviceChanged also true when the style key differs. UI: the switch shows
  when auto is on even without a report (bottom 12 px then), card "Auto Analyze is on".
- Voxology / Masterology: this session can READ them (public, anonymous clones in /home/user/dk7602/) but add_repo push
  was refused, so nothing pushed there. Voxology's Auto Analyze is its own thread (not built); Masterology has none yet.

## v0.11.0: Auto Analyze + the logo centred (2026-10-15, session "Mixology part 2")
- CI green: run 38739894769 (ec91d91). v0.11.1: run 38750265763 green. Download for the user: that run's Mixology-Windows.
- User tested v0.10.0: "Everything works" (History, the v0.9.2 fixes). One to watch: a vocal preset sounded like a
  small change (probably subtle on purpose). Said YES to Auto Analyze, and asked to centre the logo (beaker was right
  of centre, squashing the right waveform) keeping its size.
- Logo: plugin/ui/assets/logo.png cropped to x 32..384 of the old 384 px art (mirror-symmetry centre x=208), 18 px
  fade both ends; shown at the old scale (main 292 px wide, Link 118 px), box unchanged. extract_assets.py matches.
- dsp AutoAnalyze.h/.cpp (tests in test_analysis.cpp): AutoAnalyze.add(moment, mixKey) -> added / restarted / check.
  One version of the mix per window: restarts when mixKey changes, a fader moves > 0.25 dB, or the set of playing
  tracks changes (and when the 120 s window is full). Checks at 20 s, then every 15 s. adviceChanged(shown, fresh):
  suggestion (id, kind) set, track set, vocal ratio >= 1 dB, mix loudness >= 1 LU, reference heard.
- Hub: autoAnalyze (prefs "autoAnalyze=1", saved with the project), command autoAnalyze {value: bool},
  state.analysis.auto {on, pause ""|stopped|quiet|busy|off, seconds, checked, updated (epoch ms)}. analysisTick ->
  autoTick when analyzeState done. autoMixKey = FNV of history.version, applyVersion, every Link's proc values +
  Assist EQ, the Full Mix's proc. Snapshot (faders, procs, mix proc) at the window start; on a changed report:
  report, analysis = the window, useSnapshot (so Polish / plans / role re-evaluation match the new advice). Busy
  (plan applying, scanning, reference listening) resets the window. finishAnalysis refactored: unheardNow(),
  snapshotNow(), useSnapshot(), applyMusicBus(Analysis&, faders).
- UI: AUTO ANALYZE small-btn with lamp (green, pulsing while listening) above Your tracks / Live view, shown once a
  report exists; subtitle "Auto Analyze, updated 1:02 PM:". mock.js simulates it. Preview: copy JUCE's
  native/javascript/*.js into plugin/ui/juce/ (gitignored), serve plugin/ui over http.

## v0.10.0: the History (undo history, M6) (2026-10-15)
- CI green: run 38733518002 (e77b6ac; v0.9.2 was 38730406192). Download for the user: that run's Mixology-Windows.
- The conversation continues in a NEW session titled "Mixology part 2" (the user asked for it after v0.10.0).
- User: "please fix these items, then continue with undo history". Also asked about Auto Analyze: answered with a
  proposal (docs/PLAN.md "Proposed - Auto Analyze"), NOT built: wait for the user's go.
- dsp History.h/.cpp (tests/test_history.cpp): Change {what fader|pan|mute|solo|trim|proc|assist|duck, hash, fullMix,
  track, slot/generation (Links without a name), index, before/after, before/afterPos (exact fader positions),
  listBefore/After (duck)}; Step {id, time (wall clock s), what, group, changes, undone, pending}. record() merges into
  the newest step with the same group within 2.5 s (first 'before' kept), drops no-op changes and empty steps, drops
  the undone steps (new branch); pending steps (a bridge plan) get their faders via amend(). moveTo(id) (0 = start):
  back = later steps reversed newest first, forward = undone steps oldest first, one change per value (first before,
  last after); undone steps are always a suffix. describe()/summary() plain words (Unicode minus, arrow).
- Hub (BridgeHub): `history`; recordHistory() for the editor. Recorded: strip commands (setDb, minusInf, nudge, fader
  drag with exact position, pan, mute, solo, trim; group "<kind>:<hash>"), restore (from the restore point) and
  restoreAll (restore points that isChanged, before from knownFaders), Assist EQ restore (restoreAssist(..., &changes)),
  applyCurrentPlan (assist, procs, duck now; faders/pans via PendingPlan {serial, step, targets} -> finishPendingPlans()
  on the plan's serial, using planProgress().undo as before + targets as after), undoLastApply ("Undo X", same way).
  Commands: history -> {history}, historyTo (id), historyUndo, historyRedo -> moveHistory: refuses while bridge/plan
  busy, reverts the history if Cubase isn't connected and faders are needed; playHistory: faders/pans/mute/solo as ONE
  bridge plan (checkFrom / checkPan: moved-in-Cubase-since stays), procs on Links (by hash, else slot/generation) or
  mixProc, assist merged per Link (+ eqRestore.noteSet), trim, duck. Clears lastApply and presetUndo (the single-step
  undos would undo something else). getState.history {version, count, canUndo, canRedo, undoWhat, redoWhat, busy};
  stateVersion includes history.version().
- Editor (MixWebEditor): procSet records (group "proc:<key>:<page>", what "<Page> on '<track>'"), presetApply /
  presetUndo ("Preset 'X' on 'T'" / "Undo preset ..."), spaceDuck ("Space ducking on 'T'"). recordProc() diffs values.
- UI: header icon tab #tab-history (icon "history"; #tabs grid now 8 x 1fr, 1.15fr, 3 x 58px), sheets.js
  openHistory: UNDO / REDO with names, newest-first cards (time, what, summary, NOW / GO BACK HERE / REDO TO HERE,
  click for the change lines), "The start" with UNDO EVERYTHING; re-renders on bridge history.version. mock.js has 4
  demo steps (H, hList, hMove).
- Not saved with the project (lasts while Cubase is open, 200 steps); Cubase-side moves aren't recorded.
- Nudges (mouse wheel) record from BridgeSession::movingToDb(slot) (the active setDb move's target), as nudgeDb adds
  up, so the step's 'after' matches where the fader lands (else going back would see 'moved since').

## v0.9.2: fixes from the user's presets test (2026-10-15)
- User confirmed: scroll bar works; the mono Beat warning (setup check) was detected.
- Presets "For:" select was EMPTY on Windows: presetList looped over `*makeProcTargets().getArray()`, a pointer into a
  temporary var destroyed before the loop ran (dangling, UB; worked by luck elsewhere). Now kept in a local. Also
  `select option { background: var(--well); color: var(--text) }` so the native list is readable.
- Mix Assistant listed 18 "channels without Mixology Link", mostly OLD names from before the user renamed tracks:
  BridgeSession's `faders` (knownFaders) map, keyed by name hash, never forgot a name. Now, when a full read sees every
  page (scanAdvance commits channelOrder), entries the read didn't see are erased. Test: renamed in view, renamed on
  another page, deleted.
- Roles from names were substring regexes: "verse"/"hook" -> vocal made "Keys - Verse", "Bass - Verses" mics; "rap"
  hit "Trap", "sing" hit "Rising", "double" made "Double Bass" ad-libs. Now WHOLE WORDS (nameWords: lower case,
  non-alphanumerics -> space, split camelCase and letter/digit), priority: FX return words (verb, delay, echo, plate,
  hall, fx) > ad-lib words > vocal words (+ a vocal-part word like double/backing/harmony -> adlibs) > instruments
  (kick, snare, hats, perc, bass, keys, guitar, synth, in that order) > vocal-part words alone (adlibs) > FX sound words
  (transition, riser...) > song parts alone (verse, hook -> vox). Same rules in roleFromName (C++) and guessRole
  (roles.js), both checked against tests/role_names.txt (77 names; tools/rolecheck/rolecheck.js in ctest when node is
  there). ADD a line there for any name the user reports.

## v0.9.1: Tracks page scroll bar (2026-10-15)
- User (mid-presets): "On the tracks page, when there are multiple tracks and scrolling is needed lets replace the scroll
  arrows with a scroll bar". The MIDI Remote has no "go to channel N": only reset / next / previous (12) / shift (1).
- BridgeSession: the fader scan records every page's channels in slot order, each once (recordPage; a last page Cubase
  might show overlapping adds only the new ones), committed to channelOrder / channelTitles when the scan saw every
  page. viewOffset(): slot 0's position, -1 when the channels in view don't follow the order (stale). showChannel(first):
  clamps to [0, total - slots], queues reset + next x round(first / slots) + shifts either way (scan.jump, spaced like
  the scan's way back), then checks where it landed after 0.25 s and finishes with single shifts (twice at most): a host
  whose last bank stops short still lands. Tests: order + jumps; FakeCubase.fullLastBank.
- Hub: commands bankTo (offset) and readChannels (scanAllChannels); state viewOffset, channelNames.
- UI: the bank arrows are gone; a 360 px gold scroll bar + "13-24 of 41": drag (sends on release), click (centred),
  wheel (one channel per notch, sent after 250 ms). Reads the channels by itself once (Tracks page shown, never read,
  at most once a minute); stale order -> read again when touched.
- CI green: run 38678861735 (6ec7878), with v0.9.0 presets (its first run failed on Windows: test_presets.cpp lacked
  #include <algorithm>; GCC got it indirectly).

## v0.9.0: presets (2026-10-15)
- User: "Go for it" (presets after the CPU check). Decided: processing presets (not whole-mix snapshots; those belong
  with the undo history). PRESETS tab now opens the Presets sheet; the header style name (and a "Mix style" button in
  the sheet) opens the old genre / style picker (sheets.js openStyles, was openPresets).
- dsp Presets.h/.cpp (tests/test_presets.cpp): Preset {name, about, kind track|fx|mix, roles "a,b", factory, values
  id->value}; factory() 17 presets (11 track by role, 3 FX returns, 3 mix bus) with every id real and every value
  in range (test); valuesOf = defaults + values (sanitised); forTarget keeps the target's sp_route unless kind fx
  (then route 1); capture = only non-default values; serialise / parse text ("Mixology presets 1", [preset] blocks,
  key=value, to_chars / from_chars, unknown ids skipped); cleanName (one line, <= 60 chars, UTF-8 safe).
- Hub: user presets in "Mixology Presets.txt" beside the settings file (lazy load, sorted, replace by name);
  one-step undo per target key (rememberPresetUndo / takePresetUndo / presetUndoName); voxologyCompresses(hash).
- Editor natives: presetList(key) {target {key, ok, name, kind, role, voxology}, targets, factory, mine (each with
  suits), undo}, presetApply(key, name, factory), presetSave(key, name) (refuses factory names), presetDelete(name),
  presetUndo(key). Links get requestProc for changed controls only; the Full Mix setProc. suits: same kind for mix /
  fx; tracks by role; a compressor preset never suits a vocal Voxology compresses.
- Sheet: For: <select> (also selects the processing pages' target), UNDO bar, FOR '<track>' list, MY PRESETS (save row:
  name + SAVE '<TRACK>' AS A PRESET; REPLACE? / SURE? confirmations), MIXOLOGY PRESETS by kind. Cards need position:
  relative in the sheet (.card is absolute by default).

## v0.8.2: the CPU check (2026-10-15)
- User: "can we go ahead with the CPU check?" (hasn't tried the setup check's mono Beat test yet; will).
- tools/cpucheck (built with MIX_BUILD_LINKCHECK, runs in CI with --strict --modules): N real Link VST3s + Mixology,
  music-like audio per track, a playing PlayHead. Audio cost measured as fast as possible on one thread (mean and the
  99.9th percentile per block, per Link, Mixology), three setups (off / typical: EQ + comp everywhere, Space on 2 /
  everything on), then real-time on an audio thread while the message loop runs: message-thread and other-thread CPU
  (process CPU minus both). Budgets on the mean only (off <= 15 %, typical <= 35 % of one core; message <= 15 %, other
  <= 25 %): the worst blocks were random clusters (VM preemption), not periodic. CPU_DUMP=<file> writes per-block times.
- Local (4-core cloud VM, 48 kHz, 256): off 6.9 % (0.13 % per Link), typical 18 % (0.37 %), all on 210 % (4.4 %);
  Mixology 0.4 - 0.6 %; message thread 2.7 %, analysis thread 3.5 %. At 64-sample blocks: off 0.26 % per Link (about
  2.4 us fixed per block per Link, mostly the VST3 wrapper). Per module per Link: Multiband 1.0, Space 1.0, Harmonics
  0.9, Clip 0.7, Analog 0.7, Limiter 0.4, Comp 0.2, Transient 0.2, Gate 0.1, Stereo 0.1, EQ / Tone / Loudness / Final ~0.
- Fix: the idle chain (every module off) 3.6 -> 1.3 us per block: setValues returns early when the values are
  unchanged (lastInput), idle() measures the peak once (in = out), the limiter's feed ring wraps without %.
- Windows CI (run 38673842830, bbc82d1, green): off 7.2 % (0.14 % per Link), typical 17.0 % (0.34 %), all on 158 %; worst
  (99.9 %) 11 / 25 % (a calmer machine than the VM). Per module: Space 0.8, Multiband 0.7, Harmonics 0.55, Limiter 0.5,
  Clip 0.5, Analog 0.47, Comp 0.19, Transient 0.19.
- Not measured: Mixology's hub / web view with the window open (needs WebView2; headless can't).
- MANUAL: Performance section (numbers, heaviest modules, buffer / ASIO-Guard / one FX reverb / close the window).
  CI package ships docs/M6_TEST.md now (it still shipped M5_TEST).

## v0.8.1: the setup check (2026-10-15)
- User's round 1 so far: "yes Vox tag worked" (VOX tags OK in Cubase). While testing, they hit by hand: (1) "New Lilly 2025"
  mix mono at the Stereo Out because the "Beat" group was MONO (MixConsole bottom row: one circle = mono, two linked =
  stereo; the instruments are stereo instrument tracks into Beat); fixed by switching Beat to stereo; (2) Lead Vox 1 / 1.5
  / 2 had Voxology but no Mixology Link. User: "you decide what is most valuable" -> the setup check.
- dsp SetupCheck.h/.cpp (framework-free, tests/test_setup.cpp): MonoWatch fed every analysis tick (5 Hz, only while the
  editor is open: the editor drives analysisTick): expected mix side share = sum(track energy after fader x max(own width,
  panWidth(pan) for mono Links whose pan works)) / mix energy; judged only when expected >= 0.03; a moment is mono when mix
  width <= 0.002 and correlation >= 0.998; monoFold = 27 of the last 30 judged moments mono (window 150). issues(Context):
  setup-mono-mixology (Mixology's own output has 1 channel), setup-mono-group (names busCandidates[0]), setup-vocal-link.
- Hub updateSetup(): busCandidates = marked music group, Voxology BEAT-mode channels, report.groupHints, Link-less channels
  named group/grp/bus/beat/instrumental/music/submix/stem(s); vocalsWithoutLink = suite vocals (Vocal mode) with no Link of
  that name. getState "setup" (suggestion objects); setupVersion in stateVersion.
- CI green: run 38669271873 (82c6794).
- UI: Mix Assistant cards at the top (both views; action-first hint), Tracks hint bar "⚠ title · What to do" (opens the
  suggestion sheet), Stereo page note names the group. Preview: index.html?setup shows the demo issues (mock SETUP).

## M6 round 1 (v0.8.0): the suite link, BUILT, waiting for the Cubase test (docs/M6_TEST.md)
- User: "will mixology communicate with voxology and masterology?" then "yes go ahead with M6"; approved changing the
  other two repos. Voxology 0.47.0 (repo DK7602/voxology, branch claude/upbeat-faraday-iyzicv) and Masterology 0.26.0
  (repo DK7602/polisher, branch claude/eloquent-einstein-sscadx) were changed and pushed in the same session.
- dsp/include/suite/SuiteLink.h + dsp/src/SuiteLink.cpp: THE SAME FILES in all three repos (this copy is the master;
  copy changes over, bump kLayout when the memory layout changes). One named block per process,
  "VoxMixMasterSuite.v1.<pid>" (Windows CreateFileMappingA "Local\...", POSIX shm never unlinked, private fallback).
  vocals[64] (Voxology), mix (Mixology), masters[4] (Masterology). Seqlocks; heartbeat kAliveMs 2 s; claim publishes an
  empty record (version 0 = readers skip); a stale slot is taken over by CAS on its heartbeat; publish* returns false
  when the slot is no longer yours (claim again). VocalInfo::Style = Voxology's aeStyle + 1 (Trap Lead ... Natural
  Singer); flags incl. beat (BEAT mode).
- Hub: updateSuite() at 4 Hz in the timer (only after enable(), i.e. once the window opened): suiteVocals by name hash
  (merged when two Voxologys share a channel; kept 5 s after the last heartbeat), suiteMasters. voxRole: Voxology
  (Vocal mode) = vox, or adlibs when roleFromName says so. Role order: yours > Voxology > report > name.
  settingsForAnalysis() adds TrackSettings.fromVoxology (never saved) -> roleFrom "voxology". A role change re-evaluates.
  getState slot.voxology {beat, on, style, comp, compDb, deEsser, reverb, delay, eq, pitch, doubler, version}.
- Planner: ChannelNow.voxology {on, compressor, reverb, delay, eq, compressionDb}; Polish skips the vocal compressor,
  the lead reverb (also on the FX channel; warns when Voxology's reverb + an FX reverb), the ad-lib delay; the generic
  "another plug-in" reverb note only when the lead has no Voxology. toneAgainstStyle(Report) shared with the hand-off.
- Plug-in: publishHandoff() every 4th tick of its 10 Hz timer when it is the hub's mix owner: style key / name parsed from
  its UI state (app.js stores "preset" and "presetName"), true peak, integrated / short-term LUFS, limited (Limiter on),
  hub.handoffTone() (analysed, monoMix, tone) when the report is for the same style, version JucePlugin_VersionCode.
- UI: Tracks strip gold VOX / BEAT tag (top 91 px, under the icon) + tooltip; sheets role "(Voxology)"; Master page rsub
  "Masterology: −9 LUFS · −1.0 dBTP" (title: goal, genre), 4th check (Masterology on / open it), the limiter check is
  real now (frame.master.limOn).
- Tests: test_suite.cpp (5), Polish with Voxology, the tone hand-off, role from Voxology (test_analysis). linkcheck
  reads the real plug-in's hand-off; optional args 3 / 4 = Voxology.vst3 / Masterology.vst3 (local: all three real
  plug-ins pass: vocal + compressor + reverb seen, Masterology's goal and target change seen, both gone on removal).
- Next in M6: presets, undo history, CPU check with 40+ tracks (code signing later).
- CI green: v0.8.0 run 38652688272 (0464022), follow-up run 38656779141. Voxology 0.47.0 run 38655919112 (a226824). Masterology 0.26.0 run 38657259925.

## v0.7.1 (user's round 3 test, 2026-10-14: "L100 bug fixed. it all seemed to work correctly")
- Polish put the vocal reverb on the FX channel "100 % in the mix: too much": a plate comes out ~5 dB under its
  input and an FX channel had no return level. New control sp_level (appended, -30..+6 dB, default 0): FX route
  output = wet * level; the Space page shows LEVEL instead of MIX on FX route (knobDefs, re-render on route change,
  presets ignore MIX there). Polish: new FX reverb level = reverbUnderVocal(style) (urban -20, gospel/worship/
  cinematic/jazz -14, else -17) - (send heard on the FX channel at analysis while its effect was off, else 0 dB +
  wetGainDb(type) (plate -5, hall -6, room -7...)); an existing FX effect (route FX, on at analysis) gets a level-only
  change when its measured return (fx loudness - lead loudness) is > 3 dB off the target (absolute from the level at
  analysis). Note "already sounds balanced" when the vocal needs no EQ.
- EQ page gear icon sized 26 px (WebView2 drew it larger than its button). New icons: snare (drum + sticks) for the
  snare role; drums (kick + tom + two cymbals) via roles.js roleIcon() for perc-role tracks named drum / kit /
  machine (Tracks strips, tool sheets, Your tracks).
- The random stress test bound is 1e5 (six +12 dB EQ boosts on one frequency are legal); the silence check stays.
- User asked: "will mixology communicate with voxology and masterology?" -> M6 (Suite): needs code in both other
  repos (Voxology, github.com/DK7602/polisher = Masterology) publishing to a shared suite block.

## Milestone 5 round 3 status (v0.7.0): TESTED ("it all seemed to work correctly", 2026-10-14)
User (2026-10-14): "will auto edit ever automatically set the eq, space, etc.?" + "lets fix that and move forward".
- MixAnalysis TrackReport + levelRange (P90 - P10 of ~1 s averaged pre-fader rms over active moments) and loudPeak
  (P90 of pre-fader frame peaks).
- MixPlanner Tool::polish ("polish", "Polish"; Auto Mix includes it). ChannelNow + hasProc / proc / procAtAnalysis
  (known?) / duck; MixNow {now, atAnalysis} for the Full Mix. Change + proc (id, value list), fullMix, setDuck/duck,
  fromText/toText; kinds eq / comp / width / space / tone. planPolish: vox clarity = tilted(2-5 k) - tilted(200-800)
  (< -2.5 -> +presence 3.5 kHz bell, > 5 -> narrow dip at the loudest 2.5-5 k band), air gap tilted(8-12.5 k) -
  presence < -7 -> 10 kHz shelf; kick box (315-500 vs 50-100 untilted > -8) -> dip; comp when levelRange >= 8 (vocal,
  3:1, thr loudPeak-6, 8/90 ms, +2) / >= 7 (bass, 4:1, thr loudPeak-5, 25/150), skipped if comp on; kick/bass stereo
  lowWidth > .12 -> st_low 0; lead vocal reverb: FX-like Link (name regex or sp_route) -> Space there (route FX, duck
  6 dB under the lead) + note to add a Send, else on-track plate 12 % (gospel/worship/cinematic: hall); ad-libs
  ping-pong 1/8 15 % (urban/pop styles); Full Mix Tone Balance when mix vs style target > 2.5 dB (half the gap, max
  2). EQ band choice: a band already doing that job (same shape, < 0.4 oct) gets adjusted (absolute = value at
  analysis + correction), else the preferred band if flat, else another flat one. tests/test_polish.cpp (8 cases).
- Hub: procAtAnalysis snapshot (every unique Link + Full Mix via MixProcessing get/set the processor registers),
  channelsNow fillProc, planToVar fromText/toText/fullMix, applyCurrentPlan: requestProc / mixProc.set + requestDuck,
  LastApply.procs (before values, duck before), undo newest-first.
- UI: Overview tool list 7 buttons (90 px), POLISH (star); tools.js kinds + texts; Master page Glue (fin_glue),
  Tilt (tb_warmth / tb_air around their centre), Width (fin_width), Trim (fin_out) via procSet("mix"), frame.master.

## v0.6.1: the Electric guitars' "L100" (user, 2026-10-14, after round 2: "everything else seems to work")
User set the 4 Electric pans to C in Mixology, ran Auto Mix, they read L100 again (heard centred). Cause: no panner
(mono tracks into a mono group); the script's bound control (panVar) echoed the value Mixology sent, so the pan watch
saw it "land"; Cubase's own value (0 = "L100") came back on the next bank report. Fix: BridgeSession.panWrites +
notePanReport(): a channel reported at exactly 0 (kHardLeft) >= 1.2 s after Mixology wrote it elsewhere -> noPan
(markNoPan, log "... reported it back at hard left"); a noPan channel reported > 0 -> forgotten (Cubase pans it after
all). noPanList / setNoPanList / noPanVersion; the hub keeps it in TrackSettings.noPan (6th field of the saved track
settings) -> saved with the project. Script v4 (bridge::kLatestScriptVersion): pan only from route 1 (channel host
value) unless route 1 never reported a pan (hostPanRoute fallback); older scripts get a log hint. Tests: bridge test
with FakeCubase.echoPanWrites, bridge-sim scenario "no panner" (fails on v3, passes on v4), session_cli "noPan".
User also asked: "will auto edit ever automatically set the eq, space, etc.?" -> yes: M5 round 3 (next).

## Milestone 5 round 2 status (v0.6.0): TESTED ("everything else seems to work", 2026-10-14)
User (2026-10-14): "ok I think its ready for the next milestone" (after the round-1 fixes; no round-1 retest report).
- dsp SpaceFx (framework-free): DelayLine (pow2, linear frac read; read(d) = d samples before the latest), FdnReverb
  (8 lines 31.3-73.9 ms x size, Hadamard, per-line gain 10^(-3 len/RT60), one-pole damping in the loop, LFO
  modulation, 4 input all-pass diffusers, early-reflection taps, freeze = no input + ~no decay), StereoDelay
  (LP/HP in the loop, ping-pong cross-feed, glided time), Chorus (3 voices), Phaser (6 all-pass stages, feedback),
  PitchShifter (two Hann taps, 50 ms window).
- ProcParams: Space appended after stHighX (41 ids: sp_on/type/route, sp_lowcut/highcut, duck_amount, rev_*, dly_*,
  cho_*, pha_*, hall_*, room_*, spx_* + spx_mode); Module::space (key "space"); Meters + spaceWet (dBFS) + duck (dB)
  = 15 floats. Units "s" / "st" in ProcHost valueText.
- ProcChain: order ... final, SPACE, limit. SpaceBank (all engines, ~MBs) made by ensureSpace() on the MESSAGE
  thread (Link / Mixology timers when sp_on; prepareToPlay too), published by an atomic pointer; until then a track
  passes, an FX route outputs silence. Plate size .85, Hall 1+1.2 size + early, Room .25+.55 size with early/late,
  Special size 1.9 (shimmer: last chunk's wet pitched into the tail; drift: more modulation; swell: envelope restarts
  on new notes; freeze: 40 s RT, input x.25), Delay from setHost bpm (120 fallback). 60 ms crossfade on type change.
  Wet: low/high cut (12 dB/oct), ducking (key dB -> want = amount * clamp((keyDb+50)/18), attack 15 / release 300 ms),
  soft clip > 0.8. Route FX = wet only, else dry + mix*(wet - dry). tailSecondsFor(). 8 [space] tests (RT60 slope,
  delay timing / ping-pong / tempo, chorus/phaser mix, ducking, shimmer octave, swell, freeze bounded, type switch,
  not-ready). The random stress test now runs with Space made and checks "goes quiet after", bound 2000.
- Registry layout 6: keyLevel/keyMs (each Link's audio thread, every block: pre-chain peak env, 60 ms release; stale
  after kKeyMs 250 = 0), duckRequest (seqlock, Mixology -> Link), duckNow (Link -> Mixology), findSlots(hashes, self).
  LinkInfo.duck. Link: setDuck() saves "duck" (hex hashes) as a property of its APVTS state, resolves slots ~3x/s,
  audio thread takes max keyLevel of those slots -> chain.setHost(bpm, key). getTailLengthSeconds = ProcHost
  reportedTail(): 0 off, 30 s on, infinity for Freeze; timer calls updateHostDisplay(latencyChanged) when that
  changes (Cubase may suspend a plug-in after its tail; restarts it, so only on on/off/freeze). Mixology main: same
  ensureSpace / tail / setHost(bpm, -1), meterDefault(13) = -100.
- Editor: frame.proc on the space page too; procTargets entries + spaceType, spaceRoute, hash, role (hub.trackRole),
  duck; meters.space / meters.duck; native spaceDuck(key, [hashes]). Link window strip: "Reverb (FX, 100 % wet)" chip
  + "ducks under X".
- UI pages_process.js buildSpace: tracks-only target select (placeholder "Pick a track"), one effect per track: list =
  view; ON switches this effect on (or replaces the other type); knob / preset / mode moves switch Space on with the
  viewed type only when Space is off; a new track jumps to the effect it uses (proc.loadedKey). USED AS select;
  FX-like names (/^fx\s*\d|verb|delay|echo|return|aux|send|space/) get route FX on first switch-on. Presets per
  effect (values arrays), "Custom" when none matches. EFFECT EQ (sp_lowcut / sp_highcut). DUCKING: Nothing / All vocals
  / each track (hashes), AMOUNT, live bar. Scene: setActive(level) — still picture (4 fps redraw, no motion) unless
  this effect is used on the target (level from the wet meter) or on another track (0.7). Lamps = this target only.
- Checks: 113 ctest (ASan clean); linkcheck: tail 30 s, reverb rings on after the input (-17 dBFS), Space meter, FX
  reverb ducks 21 dB under the Kick and comes back (0.0 dB), duck list saved with the project, Freeze = infinite
  tail, Space off = 0, Mixology's tail too.

## Milestone 5 round 1 status (v0.5.0): TESTED (test 1 fixes below)
User (2026-10-14): "Ok, lets move on to the next milestone" (after M4 worked: Auto Mix + Balance "did great").
M5 split in rounds: 1 = EQ / Dynamics / Tone / Stereo processing (this), 2 = Space on FX-channel Links + ducking,
3 = Master finishing + Auto Mix proposing EQ / dynamics.
- dsp ProcParams: ONE table of 100 controls (id, name, kind number/toggle/choice, range, default, log curve, step,
  unit, choices); enum Id order = registry index = procspec.js order. Never reorder released ids; add at the end.
  Modules (audio order): gate, eq, comp, multi, trans, tone(balance), loud, harm, analog, clip, stereo(width),
  final, limit; UI module keys via moduleKey(); every module's on-switch defaults OFF (chain_on defaults ON).
  Meters struct (13 floats: in/out peaks, comp, multi x3, trans signed, gate, limit, clip, glue) + running bits.
- dsp ProcDsp: RBJ design() (same formulas as the UI's JS), Filter2, LR4, Ballistics, Compressor, AutoComp
  (threshold from 2 s average level + 4 - depth*amount, ratio 1 + span*amount, 60 % auto makeup; amount 0 = unity),
  TransientShaper (fast/slow envelope differences), Gate (3 dB hysteresis, hold) / 2:1 expander, HalfbandIir
  (HIIR polyphase design; up: both paths get x, down: path0 <- in1, path1 <- in0, 0.5 * sum) + Oversampler (12/6/4
  coefs, tbw .025/.12/.18; 1x-8x), LookaheadLimiter (fixed latency = ceil(5 ms) + 12 TP lag; sliding min over look+1,
  release, box average, gain delayed by maxLook - look; true peak via TruePeakDetector; final clamp; feed() keeps its
  delay line fresh while off).
- dsp ProcChain: 32-sample chunks in double; params glide 30 ms (log for log params); module presence w fades 20 ms
  (dry/wet blend; limiter blends its gain); all off -> early return, buffer untouched (bit-exact). EQ modes:
  Smooth = Q*0.6 + 12 dB/oct cuts, Natural = bell Q*clamp(.45+|g|*.09,.5,1.6). Multiband: LR4 tree + all-pass on
  the low band. Stereo: side in 3 LR4 bands, mid through the same all-passes (so 100 % = phase only, L/R relation
  kept). Harmonic: pre/post tilt shelves (exact inverses) around 2x OS tanh odd/even + DC blocker. latencyFor().
  CPU (48 k, O2): each module 0.4-1.7 % of a core; EQ + comp ~1.5 %.
- Registry layout 5 (kProcSlots 192): procCount, procNow[], per-control procRequestSeq/procRequest (value then
  bump; Link learnProcRequests() right after claim, takeProcRequests() at 30 Hz), procMeters (audio thread per
  meter window), procRunning, sampleRate, latency. LinkInfo.hasProcessing/procRunning/sampleRate/latency.
- plugin/ProcHost.h (shared by both plug-ins): addParameters (AudioParameterFloat/Bool/Choice, log skew centre
  sqrt(min*max), value texts), Raw (lock-free read), set() (gesture + notify). Link params version hint 3, Mixology 1.
- Link: chain after Trim + Assist EQ; timer 10 -> 30 Hz; applies requests as host params; setLatencySamples when
  the limiter switches; window 600x536 with PROCESSING strip (chips, live = green) + On/Off (chain_on).
- Mixology: same chain on the Stereo Out ("mix" target). analysisRing BEFORE the chain (Analyze Mix / routing by ear
  hear the sum of the tracks), meters/spectrum/scope AFTER. Params saved as an APVTS child of MixologyState.
  monoListen atomic (Mono Check): never saved, off on setPage != stereo and in the editor's destructor.
- Editor: native procTarget(key), procSet(key, {id: v}), setMonoListen; keys "mix" | "link:<slot>:<gen>"; frame.proc
  (values, meters, sr, channels, latencyMs, track spectrum (31 bands -> 120 pts, mix units), track corr) on
  eq/dynamics/tone/stereo pages; frame.procTargets every 15 frames; frame.mono.
- UI: proc.js (shared target by NAME in store "procTarget", 30 ms batched sends, 800 ms hold against echoes,
  auto-on when a module's knob moves, reset(mod), powerButton, targetSelect, JS eqBand() = engine's designBand()).
  procspec.js GENERATED by tools/procspec (ctest procspec_in_sync fails when stale: run
  build-tests/tests/procspec plugin/ui/procspec.js --write). moduleList lamps (green on, pulsing live). Knob.dragging.
  Space + Master keep "Preview" until rounds 2 / 3.
- CI green: 38647328889 (v0.7.1: FX level, icons), 38636805323 (M5 round 3 + No pan fix, v0.7.0), 38586762221 (M5 round 2: Space, v0.6.0), 38573237129 (M5 test-1 fixes; Link check now also hosts Mixology.vst3), 38515529754 (HD animated Space scenes), 38514069047 (M5 round 1 + Overview quick knobs = Full Mix EQ band gains, frame.mixEq on the overview).
- Space pictures (user, 2026-10-14: "keep them but increase the resolution ... come alive and animate with the
  beat"): HD scenes = Real-ESRGAN x4plus upscale of the mockup crops (tools/art/upscale_scenes.py, CPU torch in a
  venv, ~1 min each) -> plugin/ui/assets/scene_*.webp 2876x996 (~2.3 MB total; the small .jpg are gone).
  plugin/ui/space_scene.js: canvas scene (cover fit), highlights layer (bright pixels, blurred) added on each
  beat with the effect's decay / pre-delay, per-effect motion (reverb floor ripples + dust, delay echo arches
  down the tunnel at Time with Feedback / Ping-Pong, chorus strip shimmer + light sweep, phaser swirl rings + side
  waves, hall light wave + chandelier sparkle, room kick / snare glow, special colour pulse + orbits + rising
  particles), 40 fps cap, only while the Space page shows (app.js onHide). Beat: PluginProcessor.beat (bpm, ppq,
  bar start, numerator, whenMs from the playhead) -> frame.beat on the space page (ppq extrapolated to now);
  without a host tempo it follows level hits. Today it moves while the song plays; in round 2 it should come alive
  only while that effect is used on an FX channel (the user's wording: "when a Space feature is used in a mix").
- Checks: 14 [proc] tests + registry proc test (105 ctest total, ASan clean); linkcheck: 107 params exposed, EQ
  request -> +6.00 dB, limiter latency 252 samples at 48 k, off again bit-exact; pluginval 10 local (Linux) passed
  for both plug-ins.

### M5 user test 1 (2026-10-14, video) and the fixes
- Power buttons dead with a real (100 ms+) click: proc.js redrew the button's innerHTML on every 30 Hz frame, so the
  pressed element was gone at mouseup (Chromium drops the click). Fixed: built once, text/class updated only on
  change. Same guard for the Tracks padlock and the Analyze button. Playwright test with 160 ms clicks: old code fails,
  new passes.
- Tone "did nothing", Stereo "no difference": linkcheck now hosts the real Mixology.vst3 (2nd arg, CI too): Warmth +6
  -> +5.80 dB at 60 Hz, Width 200 % -> side +6.02 dB, state round trip. The user's mix is MONO at the Stereo Out, so
  width on Full Mix can't work: Stereo page says so (corr > 0.985).
- Guitars "L100" (mono Links, heard in both ears): channels without a working pan (mono track into a mono group).
  BridgeSession watches every pan write (setPan, plans; kPanLandSeconds 1.2): Cubase not following -> noPan set,
  log line, checkWritable refuses pan, plans skip it; hub slot "noPan" -> strip shows "No pan"; channelsNow
  panUnknown. Global "mixMono" (report.monoMix) dims pans with a tooltip.
- Auto Mix 7 -> Undo -> 3: undo steps' fromDb now = the target as Cubase can take it (capped at +6, -inf), test added;
  hub "plan" refuses while bridge.applying() (a list opened mid-undo saw half-moved faders).
- Space: delay echoes travel the whole tunnel in perspective (4 beats of echoes, faint ones kept >= 22 %), hall wave
  expands to the far corner each beat and lights the hall's own lamps in its ring, Special FX crystal turns a
  20-60 deg step per beat (spinPatch: round feathered patch), beams, shock waves (Feedback), sparks, bar flash.

## Milestone 4 status (v0.4.0): TESTED by the user, follow-ups done (docs/M4_TEST.md)
User asked (2026-10-13): "Once fixed move forward with M4?" after the M3 test video + a Duck Under list cut off.
- M3 follow-ups done first: vocal level vs the WHOLE mix (mix loudness minus vocals, so a printed Beat without a
  Link counts) with per-genre targets (vocalTargetFor: rock -1, cinematic -2, electronic/jazz 0, trap/afro +0.5,
  pop/country/rnb/folk +1.5, else +1); left/right balance (TrackAnalyzer balanceDb, registry layout 3) and the
  "lean-left/right" suggestion; "electric" -> guitar (C++ + JS); Overview role curves smoothed; dropdown menus
  (ui.js fitMenu) open upward / scroll when long (the Duck Under list was cut off).
- BridgeSession plans: applyPlan(what, steps) with PlanStep {hash, setVolume db | exact position, checkFrom fromDb
  (skip if moved > 0.3 dB since the plan), setPan, setMute, setSolo}. Walk = the scan machinery (Scan.plan):
  in-place round on the current bank, then reset + next pages, waiting for each page's closed-loop moves
  (kPlanSettleSeconds 3) before banking, then back to the original first channel. PlanProgress {done, skipped,
  notes, message, undo (exact positions before), serial}. restoreAll uses a plan when a changed channel is outside
  the bank; isChanged() for out-of-view channels compares with knownFaders (now with volume/pan/texts).
  session_cli: "plan <now> name|db|pan;..." and "undo <now>"; bridge-sim scenario on 30 channels.
- Mixology Link: Assist EQ (dsp AssistEq: HP 12 dB/oct, mud bell Q1, pocket bell Q1.2; bit-exact when neutral,
  30 ms glide, low cut parks at 10 Hz). Params lowcut (0 = Off, <20 Off), mudfreq, mudgain, pocketfreq, pocketgain.
  Registry layout 4: assistNow[5] + assistRequestSeq (odd/even seqlock) + assistRequest[5]; kNoRequestSeen so a
  Link in a reused slot never applies an old request (trim too). Link window 600x470 with an ASSIST EQ strip
  (text, curve, Clear). linkcheck: -6.00 dB on the tone, cleared = bit exact.
- MixPlanner (dsp): makePlan(Tool, Report, ChannelNow[]) -> Plan {changes {hash, name, role, kind level|pan|
  lowcut|mud|pocket, from, to, wanted, big, hz, why}, notes, summary}. Balance: role groups (energy sums), genre
  weights vs kick (weightsFor), median-anchored, only |dev| > 2.5 moves (to within 1 dB); vocal vs rest from
  report.vocalRatio, split half/half (locks shift it; fader top +6 handed to the rest); ad-libs vs vocal; headroom
  shift so predicted peak <= -6 dBTP (never up); 6 dB cap per Apply (wanted vs to). Unheard channels (no Link)
  = one group from report.unheardLoudness, riding with the rest. Stereo: centre kick/bass (>5), snare (>25), lead
  (>15); pairName() pairs ("(D)", L/R, Dbl, numbers; role other needs an explicit tag); a pair with one side
  already out keeps it and mirrors the other; vocal doubles only spread when 2+; lean fix by trying mirror /
  half / centre on heavy-side tracks with the report's measured mixBalance as bias. Clean Up: low cut on rumble
  tracks + vocals with >= 3 % below 100 Hz (role table), mud dips when mix-target 200-500 Hz > 2.5 dB on the top
  3 carriers (bass only if nothing else). Pocket: maskDb > -6 -> 2/3/4 dB at the band of most overlap.
- Report additions: vocalRatio/vocalTarget, track maskDb / rumble / reference, unheardLoudness, mixWidth,
  ReferenceReport (TrackSettings.reference, saved as 4th field in "tracks" state): bands lined up like mixBands,
  5 regions with text, loudnessDiff, widthDiff.
- Hub: commands plan(tool) -> {plan with id}, planApply {id, picked, allowBig} (faders/pans -> bridge plan;
  EQ -> requestAssist from the Link's current assist), planUndo (bridge undo from PlanProgress.undo + previous
  assist), setReference {hash, value}, refListen "ref"|"mix" (unmute+solo / unsolo+mute through a plan; Trim
  matched = trimNow - loudnessDiff). state.apply {active, what, done, total, message, notes, serial, canUndo,
  undoWhat, hearingReference}.
- UI: tools.js (openToolSheet, openReferenceSheet, hookTools); Overview buttons live; sheet() exported from
  sheets.js and resets body styles. mock.js simulates plans / apply / undo / reference.
- Tests: 77 Catch2 (incl. plans, reference, Assist EQ, registry assist), bridge-sim 19 scenarios / 183 checks,
  linkcheck all pass, pluginval 10 both plug-ins (Linux), ASan/UBSan clean.
- Open: does a muted track's insert still get audio in Cubase (reference via its Link)? Ducking (sidechain) waits
  for M5. Calibrate genre weights / thresholds from the user's results.

### M4 user test 1 (2026-10-13, Rock - Punk / Pop Punk song, video + MP3 of the raw mix) and the fixes
- User: Balance raised the vocal ("vocals way louder than music"), Auto Mix "lowered everything but the vocals,
  sounded worse", Clean Up / Pocket "nothing to change but my vocals are too loud", Undo needed close/reopen,
  steps 7, 8, 10 worked, muted tracks still show in the analyzer (Links hear muted tracks: confirmed).
- MP3 analysis (demucs htdemucs in a scratch venv): vocal vs rest median -6.4 LU (Mixology said -8.2), vocal vs mix
  -9.1 LU, mix -7.5 LUFS, +6.4 dBTP. So the measurement was right; the user's taste differs from the genre
  target (Gerdes & Siedenburg 2023: commercial rock ~0 dB, pop/country/rap positive). The export is exactly dual
  mono (L == R) although Cubase reported the four Electric tracks at L100, and Mixology saw no lean: likely
  stereo tracks with the Combined Panner (bridge pan = one side) or a mono export. Asked the user.
- Fixes: vocal taste ("Too quiet / Right / Too loud", hub vocalTaste -> Style.vocalOffset + vocalFromYou via
  Analysis::setVocalOffset, saved in the processor state "prefs"); vocal-low is "info" unless the user set a
  taste; Balance: vocal step max 4 dB, loudness-neutral top-up (>= 1 dB, not past fader tops, not around locked
  groups), headroom separate (Plan.headroomDb / headroom list, UI tick, hub adds it to every playing fader);
  one-track drum kit (perc without kick/snare/hats) weighs like the kick; Stereo Architect refuses when the pans'
  expected lean differs > 6 dB from the measured mix balance (Combined Panner note); BridgeSession tracks mute /
  solo per channel (isAudible); hub skips muted / soloed-out Links in analysisTick and roleCurves (reference
  kept); Undo re-plans the sheet when done; the wrong "protected" note when the vocal goes down is gone.
- User confirmed (2026-10-13): the Electric tracks are centred in Cubase. So the bridge's "L100" was the Stereo
  Combined Panner's left edge (MIDI Remote mPan reports only that). Now: a paired stereo Link + pan value 0 ->
  slot.stereoPanner (strip shows "Stereo", knob refuses with a toast) and ChannelNow.panUnknown (Stereo Architect
  counts it centred and never moves it). Limitation: a narrowed Combined Panner (e.g. L50 / R50) reads "L50".

### M4 user test 2 (2026-10-14): Auto Mix + Balance applied, then reopened: same moves again
- Screens: guitars 0 -> -12 -> (proposed) -18, Drum Machine to +6 (fader top), vocals +3.1, Beat -3.1. Mixdown MP3:
  -6.7 LUFS, +8.9 dBTP; BOTH exports exactly dual mono (L == R): export setting or the Stereo Out (asked).
- Causes and fixes: plans used the stale report -> ChannelNow.faderAtAnalysis (hub snapshot at finishAnalysis),
  planner corrects group energies, vocal ratio, mix peak and masking by the fader moves since; vocal correction in
  one go (no 4 dB steps: reopening found another step); instrument balance skipped when unlinked channels carry
  > 25 % of the linked instruments' energy (the Beat): the guitars were judged against the Drum Machine alone;
  Stereo Architect pans mono tracks only (ChannelNow.channels from the Link); plan steps check each field (volume /
  pan) separately and undo steps only revert a field still where the plan put it (checkFrom / checkPan).
- User: the guitars "moved to L100", "I moved them to center and it moved them back": the strip showed the Combined
  Panner's left edge (L100) and Cubase kept reporting it; the knob never writes by itself (Knob.set doesn't notify).
  The "Stereo" label needs the newest build (asked which one they ran).

### Music group (2026-10-14): the user's "Beat" is a GROUP of all non-vocal tracks (for Voxology's beat detect)
- So Beat was double counted (an "unheard" channel = extra music) and moved on top of its own member tracks.
- TrackSettings.musicBus (5th field of "tracks" state), hub command setMusicBus {hash, value} (one per project),
  strip menu item "Music group" (gold "glue" icon). Analysis::setMusicBus(present, faderDb at analysis): adds the
  group fader to every non-vocal / non-adlib / non-fx track (viaMusicBus) in loudness, bands, vocal ratio, masking,
  unheard residual; the group never counts as unheard (and is excluded if it has a Link). Planner: Lookup.musicBus;
  groups viaBus when the group fader can move: the vocal step and the loudness top-up move the group fader (one
  change) instead of every instrument; instruments only move for their balance against each other; headroom
  moves the group + top-level channels; group fader moves since analysis correct the instruments' levels.
- The unheard advice now suggests "Music group" for a channel the other tracks play through.
- Auto-detection (user: "I may not always name it Beat"): MixAnalysis sets Report.groupHints when the Links explain
  the mix in > 80 % of the playing moments (residual < 10 %): those unheard channels aren't counted as music
  (no unheardLoudness) and the "group-hint" suggestion + Plan.groupHints (Balance / Auto Mix) ask "Do your
  instruments play through it?" -> setMusicBus { name } (hub resolves the name via knownFaders). Routing itself
  isn't available to MIDI Remote scripts, so the user confirms.
- User: "It should be able to determine groupings and not count them as redundancies." -> routing by ear in
  MixAnalysis::evaluate: weighted least squares (relative error) of the Stereo Out band energies (bands 3-29,
  within 40 dB of the moment's top) as Gv * vocals + Gi * instruments (Link bands + track faders). Accepted when
  the median error < 1.5 dB and < 10 % of points have > 3 dB unexplained (a printed beat fails this). Then
  Report.routingFromSound, vocalPathDb, musicPathDb: every track's loudness / bands, the vocal ratio, masking and
  the unheard residual include the path (group faders / group compression / pan law), groups are groupHints, never
  music. The manual music group then only decides WHICH fader carries the music's moves (optional question).
- User test 3 (2026-10-14): Auto Mix + Balance "did great", "Too loud" made the lyrics much better. Remaining:
  Electric tracks (MONO Links) read L100 though heard in both ears, Stereo Architect offered L100 -> R100.
  Both exports were exactly L == R: the mix is mono at the Stereo Out, most likely Beat is a MONO group (asked).
  Fix: Report.monoMix (mix width < 0.002 and correlation > 0.998 on average) -> "mono-mix" advice (names stereo
  tracks that arrive in mono) and Stereo Architect leaves pans alone; pan-vs-mix sanity threshold 6 -> 3 dB.
- Restore now covers the Assist EQ (user agreed): dsp AssistRestore (first "before" per track, last "set"; decide():
  restore / keptYours when changed since / none; same() tolerant to parameter steps). Hub: noteSet on planApply,
  noteUndo on planUndo, restoreAll + strip restore request the old EQ (protected skipped, Link missing keeps the
  point), forget clears; changedCount = unique channels with fader or EQ changes (+ changedFaders / changedEq for
  the tooltip); slot.changed includes EQ. Session-only like the fader restore points.

## Milestone 3 status (v0.3.0): BUILT, tested by the user (video): worked; follow-ups done in M4
- dsp: Fft (radix-2), TrackAnalyzer (4096-pt, mid/side in one complex FFT, 31 ISO 1/3-oct bands re full-scale
  sine, sideShare, K-weighted loudness, rms, peak, corr, width), AudioRing, MixAnalysis (Moment = mix frame +
  TrackSamples {hash, name, faderDb, frame}; evaluate(settings, unheard) -> Report: roles you > name (same regexes
  as JS guessRole) > sound, stats, suggestions: short, unheard, vocal-low/high/ok (family targets: urban/pop +1,
  band/acoustic -1, tol 3), kick-bass (shared 40-160 Hz > 50 %), kick-quiet, mud / harsh / bass-light|heavy /
  dull|bright vs style target (mix bands tilted +1.5 dB/oct, normalised), vocal-pocket (1.6-4 kHz within 6 dB of
  the vocal), highpass (>20 % below 100 Hz), low-wide, phase, quiet, hot, headroom, fine).
- Registry layout v2 (name MixologyLink.v2.<pid>): per-slot analysis frame under its own seqlock + playing flag +
  song sample. Link: AudioRing after Trim, juce::TimeSliceThread per library (SharedResourcePointer), 200 ms.
- BridgeSession: knownFaders (hash -> title, dB) from every report; scanAllChannels(): reset, page with next
  every 0.5 s until a short/empty/repeated page, then back (reset, next x page, shiftRight x slot, 80 ms apart);
  writes refused while scanning. Simulated with the real script (30 channels).
- Hub: commands analyze {value: style}, analyzeFinish, analyzeCancel, setRole {hash, value: key|""},
  setExcluded; analysisTick(mixFrame, playing) from the editor every 6th frame (5 Hz); auto-finish at 60 s;
  state.analysis {state idle|reading|listening|done, seconds, enough, max, playing, heard, report}; slots get
  role / roleSet / excluded; roleCurves() for the Overview (6 groups x 31 bands, analyzer units). Track settings
  saved in the processor state ("tracks": hash<TAB>role<TAB>excluded).
- UI: roles.js (ROLES, ROLE_ORDER, GROUPS, guessRole), popupMenu() in ui.js, listening panel over the analyzer,
  Mix Assistant report cards (+ Your tracks / Live view), openSuggestion + openTracksSheet in sheets.js, strip icon
  role menu. mock.js simulates the whole flow.
- Tests: 56 Catch2 cases (analysis: bands, sums, LF spread, width, silence, rates; roles, clash / no clash,
  vocal level, masking, rumble + wide lows, mud / harsh, headroom / short / unheard / excluded, calm), bridge-sim
  18 scenarios / 169 checks, linkcheck + analysis checks.

## Milestone 2 status (v0.2.0): PASSED in Cubase Artist 14 (user, 2026-10-13)
- Tracks page: all 12 strips write. Every command carries ChannelRef {slot, name hash} = what the strip showed;
  BridgeSession refuses if the slot now holds another channel, the script re-checks slot + hash on arrival.
  No lock / pause any more. Per-slot closed-loop dB moves (latest wins), wheel nudges add up (nudge from the active
  target), drags = exact positions, logged once when Cubase confirms the last one.
- Padlock = PROTECT (gold): session refuses all writes to that name hash; saved in Mixology's plug-in state
  ("protected" attribute: "hash<TAB>title" lines). R automation: allowed, warned once per channel; W: refused.
- Restore points per channel (keyed by name hash, ambiguous if the name repeats in the bank -> restore refused).
  restoreChannel / restoreAll (outside-bank + skipped counts), forgetRestorePoints ("Keep the mix as it is now").
  Session lifetime only (not saved with the project yet).
- Log: "Fader moved in Cubase" only for real Cubase-side moves (reports within 0.6 s of our own write = echo),
  once per settled value, never for channels with R on, not for the first report after (re)connect / bank.
- Mixology Link (link/, VST3 "Mixology Link", code Mxk1): Trim param (-24..+24, smoothed), TrackMeter (50 ms peaks,
  momentary / short-term, no true peak = cheap), identity from updateTrackProperties (VST3 channel context), 10 Hz
  timer: heartbeat, trim requests -> setValueNotifyingHost. Web window 600x400 (link.html/css/js; shares styles.css,
  ui.js, fonts, logo, wordmark through its own binary data). Theme follows Mixology's settings file (read-only).
- Shared registry: dsp LinkRegistry (layout v1, 256 slots, seqlock identity, atomics) in a SharedBlock named
  "MixologyLink.v1.<pid>" (Windows CreateFileMapping Local\, POSIX shm_open). Each library has its own handle
  (processRegistry()). Main: BridgeHub::updateLinks at 30 Hz: heartbeat, matchLinks (name hash; colour only to break
  ties, both ways), reportMatch back to each Link (its window shows Paired / two tracks share the name).
  Strip meters = Link peak + fader dB (post-fader, like Cubase's meters).
- Checks: 37 Catch2 cases (bridge + link + TrackMeter), bridge-sim 17 scenarios / 161 checks (script v3 unchanged),
  tools/linkcheck (MIX_BUILD_LINKCHECK=ON): hosts 2 real Link VST3s + reads them from another module: 22 checks
  (Linux local pass; CI runs it on Windows). pluginval strictness 10 SUCCESS for Mixology Link (Linux).
- Open questions for the user: Link shows the real track name / colour in Cubase Artist 14? Remote moves in
  Edit > History? R automation + play after a move?
- Mix styles (user request 2026-10-13: "rock, country, more pop, gospel, worship, all genres", pick a genre then a
  style in a pop-up): plugin/ui/mixstyles.js = 14 genres / 75 styles (bass, scoop, air targets + one-line about).
  Header arrows step within the genre; name click / PRESETS tab -> genre grid -> style pop-up (#style-pop).
  Saved as "genre.style" key in the UI state ("preset"); old numeric index migrated (LEGACY list). Milestone 4 must
  add level / pan / width targets per style.
- Light look uses the user's own chrome title art (plugin/ui/assets/wordmark_light.png, from their upload 2026-10-13,
  already transparent; trimmed to 1200 x 154). app.js / link.js swap the <img> src with the theme. Dark keeps wordmark.png.
- User M2 test (2026-10-13): "everything worked" except B.3: the type-in box wrapped under the number, behind the
  pan knob (fixed: it replaces the number in place). Their screenshot also showed the -24 / -36 / -48 scale marks
  piled up: the FaderLaw had learned mid-move pairs (new position + old text, Cubase reports them while a fader
  moves). Fix: BridgeSession learns a pair only after 0.25 s without a newer report on that slot (kLearnSettle);
  setDb refinement uses its own readbacks (shifted curve, then secant) instead of learning them; saved curves
  without "faderLawFormat" 2 are dropped once; the strip scale skips a mark closer than 18 px to the previous one.
  Test: "a fast Cubase-side drag with lagging text doesn't bend the fader curve" (fails with the old learning).
- User answers (M2): Link shows the real track name + colour in Artist 14 (VST3 channel context works). Edit History
  stays empty after Mixology's moves (so Restore is the only undo for them). R + volume automation: user didn't know
  automation yet; explained, optional 2-minute test offered (step E16 of M1 still unanswered).
- CI gotcha: MSVC has no M_PI (test_link.cpp failed the first M2 run).

## Milestone 1 status: PASSED in Cubase Artist 14.0.41 (script v3, 2026-10-13)
User ran M1_TEST 1-22: all worked (Set dB exact, drag, pan, M/S, Cubase->Mixology, rename / reorder / bank pause,
W refused, Restore, window reopen, Reload Scripts -> "Lost contact" then reconnected and resumed, mono / stereo /
group / FX / instrument). Not reported: step 16 (R + playback) and 18 (History). Log noise found in the real log:
"Fader moved in Cubase" repeated with the same value and after Mixology drags -> fixed in M2.
M1 design notes (superseded by M2 where noted):
- Safety: writes only to the LOCKED slot; each write carries name hash + Cubase channel-ID hash
  (getUniqueIDString, else getRuntimeID); script refuses on mismatch / empty / automation-write.
  Rename / reorder / bank / hide -> PAUSE until re-lock; reconnect resumes only if same slot+name+id.
  Restore point taken before the first write. dB moves closed-loop on Cubase's display text (exact 2-decimal
  match, else within 0.05 dB, max 6 steps); FaderLaw learns (position, dB) pairs, saved in
  %APPDATA%/Mixology/Mixology.settings. Drags send exact positions (latest wins), logged once at the end.
- Script: 12-slot mixer bank zone, excludes inputs/outputs (Stereo Out never in bank); v2 dropped followVisibility.
  Values + display text are flushed together in mOnIdle (API 1.1+) so pairs always match; also flushed after
  each incoming message. Titles deduplicated (Cubase repeats them).
- UNVERIFIED in real Cubase (M1_TEST.md asks): mute/solo via default value binding; bank via
  makeActionBinding + setProcessValue(1) then 0; display text format; whether channel IDs follow channels;
  whether remote moves land in MixConsole History; whether a plug-in can open loopMIDI ports while Cubase
  has them (loopMIDI is multi-client, expected OK).
- Tests: 24 Catch2 cases (tests/test_bridge.cpp vs FakeCubase) + tools/bridge-sim/run.js (11 scenarios, 65
  checks: the real JS script in Node with a fake MIDI Remote API <-> real C++ session via session_cli),
  both in CI (ASan/UBSan job). pluginval strictness 10 SUCCESS locally (Linux).

## UI notes
- Design canvas 1440 x 1080 (mockups are 4:3), editor default 1152 x 864, resizable 720-2160 wide, fixed aspect.
- Knobs are code-drawn (SVG arc + CSS body): dark = black metal, light = white ceramic, both gold edge;
  bipolar knobs light red below centre, orange above; blue = the rest of the travel.
- Preview pages (EQ, Dynamics, Space, Tone controls, Stereo widths, Master knobs) show a "Preview" tag and
  start at the mockup's values. When their DSP lands (M5) they must start NEUTRAL (flat / off).
- Analyzer spectrum: Masterology's 4.5 dB/oct tilt; a balanced mix reads about -40 -> displayed with +40 offset.
- Browser preview: see README (mock.js simulates audio + a 14-channel Cubase project).
- Screenshots: Playwright with /opt/pw-browsers/chromium_headless_shell-*/chrome-linux/headless_shell.

## First Cubase test (2026-10-13, user, Cubase Artist 14, script v1)
loopMIDI + script + plug-in connected fine ("Connected to Cubase (script v1)", pings OK) but ALL 12 slots empty:
Cubase never delivered channel titles to channel.mOnTitleChange (the dump logged no slots). Script v2: no
setFollowVisibility (Steinberg's examples never call it), titles / values / text read from BOTH the channel host
values and the bound custom value variables (surface side = the route Steinberg's examples use), every callback
guarded, and each dump logs a diagnostics block ("calls: titles a/b ..." = channel route / control route,
idle count, mapping, errors). Log text is split into <= 56-char pieces (protocol text limit 63 bytes).
Simulator models routes 'channel' / 'control' / 'both' (tools/bridge-sim). Waiting for the v2 log.

## Crash on project open (2026-10-13) -> script v3
User: Cubase 14.0.41 crashed opening the "Sample Snagger" project (another project opened fine). Two minidumps
(analysed with rust-minidump's minidump-stackwalk 0.27): both EXCEPTION_ACCESS_VIOLATION_READ at address 0, same
instruction Cubase14.exe+0x2cade33 (`cmp byte [r12+r8],0`, rdi=-1: a strlen on a NULL char*), main thread, ~17 s
after start (project load). Mixology.vst3 NOT loaded in the first dump, loaded but not on the stack in the second.
The JS engine's identifier tables show script v1 (first) and v2 (second) were loaded; both call
getUniqueIDString(). Hypothesis (not proven): Cubase returns a NULL ID string for some channel type in that project
(it has a Cubase 14 Drum Track: 'Drum Machine' tab) and crashes converting it. Script v3 makes NO channel-ID calls
(protocol field kept, always 0; identity = name hash + slot). Simulator asserts idCalls === 0. If v3 still crashes,
next suspects: the 12-channel bank on that project's channel types, action bindings to mResetBank/mShift*.
CONFIRMED by the user: with script v3 both crashing projects (Sample Snagger, Test) open and close fine. Never call
getUniqueIDString / getRuntimeID during load again; if channel IDs are wanted later, test them on demand only.
FIRST WORKING CUBASE CONNECTION (script v3, Sample Snagger project): 3 channels named, faders 0.0, pans C. Diagnostics
"calls: titles 36/12, volume 27/3, text 27/12" = BOTH routes fire in Cubase Artist 14.0.41, so v1's empty bank was
caused by setFollowVisibility(true) (don't use it). Titles > 63 bytes arrive truncated (hash is of the full name; the
plug-in compares truncated title + hash consistently). Next: user runs M1_TEST steps 3+ (Set dB, drag, pan, M/S).
Other MIDI Remote scripts on the user's machine: Arturia KeyLab Essential 61 mk3, Novation Launchkey mk4 49, Akai
APC40 mkII / MPK249, Korg nanoKONTROL; MIDI ports appear via Windows MIDI Services ("I|Windows MIDI|Mixology to Cubase").

## CI
Restore with Assist EQ green run: 38508823383 (mono mix included). Routing by ear green run: 38498631172. Music group green run: 38496765368. M4 fixes green run: 38483054140. M4 green run: 38476297775 (77 tests on Windows, Link check with Assist EQ, pluginval 10 + validator, both plug-ins).
M3 green run: 38461991599 (57 tests on Windows, Link check with analysis, pluginval 10 + validator, both plug-ins).
M2 green run: 38444281357 (Windows build, unit tests, Link cross-library check on Windows, pluginval 10 +
VST3 validator for BOTH plug-ins). Artifact Mixology-Windows has VST3/Mixology.vst3 + VST3/Mixology Link.vst3.
Every push: engine + bridge simulator under ASan/UBSan (Linux), Windows build + tests + package + pluginval 10 +
Steinberg VST3 validator. First green run: 38407455828 (v0.1.0). Gotcha fixed there: getProgramName must not be
empty (validator: "Program 000 has no name").
Download: Actions -> latest green run -> artifact "Mixology-Windows" (VST3, Standalone, Cubase MIDI Remote/Mixology,
MANUAL.md, M1_TEST.md, INSTALL.txt).

## Next
1. User runs docs/M5_TEST.md (copy BOTH VST3s: registry layout 5) and reports. Fix what they hear.
2. M5 round 2: Space on an FX channel's Link (reverb, delay, chorus, phaser, hall, room, special FX) + its EQ +
   ducking under the vocal (vocal Link publishes an envelope; FX Link reads it from the registry).
3. M5 round 3: Master page finishing (glue, tilt, width, trim on Mixology), Auto Mix proposing EQ / dynamics.
   Open question from M4: is the user's Beat a mono group (one meter in MixConsole)? Maybe: restore points saved
   with the project.

## v0.24.0 No plug-in feedback loop (2026-11-03, with Voxology 0.53.0 and Masterology 0.30.0)
- User worry: the three Auto Analyzes chasing each other. Only real loop found: Balance / Auto Mix split a vocal fix
  half on the music faders, which feed Voxology's side-chain post-fader -> Voxology's "beat louder / quieter" card
  (Output) -> Mixology again. Voxology 0.53 now leaves the level to Mixology when the ack is matched + (balancesLevel |
  heard). Mixology: BridgeHub::handoffChanging sets suite::MixInfo::changing (bit 3; layout stays 4) while a plan
  applies and for kChangeSettleMs = 4 s after autoMixKey() changes; Masterology's Auto Analyze pauses ("mixology"),
  drops its edits and listens afresh. Test: "Suite: Mixology tells Masterology while it changes the mix".
- 2026-11-20: user: shoot-out "a while" off (they think Voxology beats their old chain); asked to start AI separation.
  STEP 1 done (feasibility): Voxology docs/ai-cleanup/STEP1.md. Off-the-shelf AI hurts singing; waiting for the
  user's pick for step 2 (train it on singing via a Kaggle GPU, or improve the classic Room).
  STEP 2 done (retrained on singing + the user's packs, Kaggle GPU): Voxology docs/ai-cleanup/STEP2.md. Male singer /
  female rap pass; female singer / male chant not yet. Waiting for the user's pick for step 3 (Voxology's RESUME-HERE
  has the details).
  ROUND 2 (2026-11-21): chant + noisy female singer fixed; clean female held notes still cut. Waiting for the user.
  Root cause found (dead top end on dark clean notes; sudden noise changes) + a proven plug-in safety net; round 3
  proposed (Voxology STEP2.md). Waiting for the user.
  ROUND 3 (2026-11-21, user said go): with the plug-in safety net it loses no notes on any clean take or the user's
  takes, 5 % at worst (female singer after real noise drops away). The candidate for building into Voxology's Cleanup,
  only if the user says so. Waiting for the user.
  STEP 3 BUILT (user: "Yes, build it into Voxology"; Auto-Edit uses it): Voxology 0.73.0, Cleanup's Mode Classic / AI
  (Voxology docs/ai-cleanup/STEP3.md). Fresh-eyes review fixed; also an older classic-reducer bug (no noise learned for
  ~5 s after the DAW stopped). All 239 Voxology engine tests pass locally. BETA 36 installer: run 44925218071 ("Beta 36",
  0.36.0; Mixology 88a2a89, Voxology c52e350, Masterology claude/eloquent-einstein-sscadx = cdf9d51). Mixology and
  Masterology unchanged since Beta 35. GREEN (16:59 UTC, Windows and Mac); Voxology CI for c52e350: Windows green (tests,
  pluginval 10, VST3 validator) and ASan + UBSan green (17:28). Told the user.
  BETA 37 (user: Beta 36 sounds good, but the audio cut out twice while Mixology re-analysed the mix; they don't know
  if Beta 35 did it, or if it's Cubase): Voxology 0.73.1 (7d100da) makes the AI lighter (nothing on digital silence,
  AI background passes rest half the time). Cause of the cut-outs not proven. Installer run 44938605290 ("Beta 37",
  0.37.0; Mixology eb0ac06, Masterology cdf9d51): GREEN (19:25 UTC); Voxology CI for 7d100da green (19:28). Told the
  user; waiting for their Beta 37 test (Cubase F12 meter, Mode Classic comparison, buffer 512/1024).
  2026-11-22, user on Beta 37: "i re analyzed and no cut out" (Mixology's Analyze Mix, AI on). Waiting for the user.
  HONEY TUNE AUDIT 3 + NEW LOOK (2026-11-22, Voxology 0.74.0 = 174eef5; details: Voxology docs/honey-audit/PLAN.md
  and its RESUME-HERE): waveform notes, black pitch line, cream marble, playback / edit bugs fixed, smarter Snap,
  right-click menu, play / loop from the editor. BETA 38 installer: run 44993753339 (#49, "Beta 38", 0.38.0; Voxology
  2dbd9c1 = 0.74.0 + the NaN hang fix; the first run 44993480766 was cancelled for it; Mixology and Masterology
  unchanged since Beta 37): GREEN (06:51 UTC). Told the user.
  BETA 39 (Voxology 0.75.0 = 8f25b60: the engine review's sound fixes, measured - a moved note's attack / release move
  with it, loudness kept, stereo through one shifter, legato not split - and several notes at once; PLAN.md "Beta 39"):
  installer run 44997984577 (#50, "Beta 39", 0.39.0; Mixology and Masterology unchanged): GREEN (07:49 UTC).
  Voxology Build & Test for 8f25b60: Windows (tests + pluginval) green; ASan + UBSan green (08:08). Told the user.
  BETA 40 (Voxology 0.76.0 = 9ea433f: split / join notes (Alt + double-click, J), hear a note while stopped (check in
  Cubase: no ARA host here), consonants move whole with their note, high / breathy voices in the right octave; PLAN.md
  "Beta 40"): installer run 45034761075 (#51, "Beta 40", 0.40.0; Mixology and Masterology unchanged): GREEN (15:12 UTC).
  Voxology Build & Test for 9ea433f: Windows (tests + pluginval) green; ASan + UBSan green (15:32). Told the user.
  BETA 41 (Voxology 0.77.0 = 025d7c7: note level and mute (Ctrl + drag, M), notes to check (amber dot, N / D), time
  moves on the beat (Alt free), your own key notes and the tuning (Auto = the beat's, from Voxology), the ? opens Honey
  Tune's quick start and keys table, moved notes at their new pitch from the start (first 40 ms 49 / 43 / 25 -> 19 / 22
  / 11 c); PLAN.md "Beta 41"): installer run 45063604245 (#52, "Beta 41", 0.41.0; Mixology and Masterology
  unchanged): GREEN (20:21 UTC). Voxology Build & Test for 025d7c7: Windows (tests + pluginval) green;
  ASan + UBSan green (20:52). Told the user.
- Beta 42 (2026-12-10, the user's go): Voxology 0.78.0 (aa60956), Saturation's Drive bends 10 dB lower so it bites on a
  vocal at a normal recording level; older projects keep the older scale (Voxology's RESUME-HERE has the details).
  Installer run 48567904300 (#53, "Beta 42", 0.42.0; Mixology and Masterology unchanged): GREEN. Voxology Build & Test
  48567893351 for aa60956: Windows (tests + pluginval) and ASan + UBSan green. Told the user.
- Beta 43 (2026-12-11): Voxology 0.78.1 (81aa812), Reverb's Type as a 2 x 2 grid (it ran under the Decay knob).
  Installer run 48719597063 (#54, "Beta 43", 0.43.0; Mixology and Masterology unchanged): GREEN. Voxology Build & Test
  48719598553 for 81aa812: Windows (tests + pluginval) and ASan + UBSan green.
- Beta 44 (2026-12-11, the user's go): Voxology 0.79.0 (339e5b4), Throw catches line ends with only a breath between
  lines (Voxology's RESUME-HERE). Installer run 48831505978 (#55, "Beta 44", 0.44.0): Windows installer GREEN (artifact
  16550540546); Mixology (macOS) was cancelled (GitHub: no macOS runner acquired, capacity); the re-run of the failed
  jobs passed: whole run GREEN, macOS installer artifact 16554310182. Voxology Build & Test 48831498225 for 339e5b4:
  Windows and ASan + UBSan green.
- v0.42.1 (2026-12-12, user's screenshot: "there needs to be minimize option for the big info box i cant read the
  edits"): Auto Mix / Balance / Polish / Vocal Pocket's FIX THIS FIRST (plan.first, tools.js) folds to one line
  (HIDE / SHOW; folded by itself when there are several points; firstFolded kept while Mixology is open): "Recorded
  too hot: 'A', 'B'... Lower their clip gain first." (else each point's first clause). Preview: ?hotvox. The user's
  four vocal tracks reach +7.8 to +11.1 dB coming in (told them to lower clip gain first).
- Beta 45 (2026-12-12): Mixology 0.42.1 (5e2b8be) + Voxology 0.79.0. Installer run 48986077936 (#56, "Beta 45",
  0.45.0): GREEN (Windows artifact 16622366195, macOS 16622627834). Mixology Build & Test 48986077491 green.
- v0.43.0 (2026-12-12, with Voxology 0.80.0, the user: "yes build the Voxology input knob fix"): FIX THIS FIRST's
  FIX IT button (tools.js; only when the points are "recorded too hot") -> BridgeHub command "fixHot": a Rack request
  (Change::coach, control "fixinput") to every Voxology unit (role not beat, version >= 0.80) on the rack link;
  Voxology's fixInput() turns Input down to about -6 dB peaks with vox::withInput (gate / Rider / Compressor /
  Saturation moved: the same sound), or does nothing when the vocal isn't too hot. Voxology then reports the vocal
  no longer too hot (recordedPeakDb + Input). Older Voxology: "install the new Beta, or lower each clip gain".
- Beta 46 (2026-12-12): Mixology 0.43.0 (f7a34dc) + Voxology 0.80.0 (12e1444). Installer run 49011289230 (#57,
  "Beta 46", 0.46.0): Windows installer GREEN (artifact 16632363417); Mixology (macOS) cancelled again (GitHub: no
  macOS runner); the re-run passed: whole run GREEN, macOS installer artifact 16634572478. Build & Test all green
  (Windows + sanitizers): Mixology 49011284796, Voxology 49011281448.
- Pro targets research (2026-12-28, the user: "I need them to Master, mix, and set vox based on pro songs not mine";
  "yes start with the research collections"). Where the targets come from today: Voxology = pro (143 MUSDB18 vocal
  stems, built-in pro references); Masterology's tone curve = commercial masters (Pestana et al., AES 2013); Masterology's
  vocal-in-master norm genreVocalLevelDb = the user's own 13 songs (trap / R&B -3.0); Mixology's vocalTarget() per genre
  (hip hop +1.0, trap +0.5, pop +1.5, rock -1.0) and the mixstyles.js tone curves = hand-set estimates.
  Measured MUSDB18-7 (sigsep v0.4.0, 144 songs x 7 s, mostly rock / pop / indie, CC-BY; scratch only, measurements only)
  with tools/pro/measure_vocal.cpp (Mixology's own TrackAnalyzer: 85 ms moments, K-weighted, vocal while it sings
  (> -70 and within 25 dB of its max), beat = mix - vocal stem, median; and Masterology's measureStemLevels on the mix):
  vocal vs beat median -2.8 dB (middle 60 % -5.3 .. -0.7, middle 80 % -6.1 .. -0.1); vocal in master median -6.4
  (middle 60 % -7.9 .. -4.6). Both ~3-4 dB lower than the suite aims. MUSDB vocal stems include backing vocals (a lead
  alone sits a little lower). Rap in MUSDB: Little Chicago's Finest - My Own -2.7 / -7.9, Tim Taler - Stalker -2.0 /
  -6.7 (PR - Oh No / Happy Daze: 7 s excerpts with little vocal). Not changed yet: hip-hop / trap numbers need rap data
  (MoisesDB: 17 rap songs with stems; needs the user to fill music.ai/research's form again for a new 7-day link).
  Next: MoisesDB rap measured the same way -> Mixology vocalTarget (hip hop / trap / R&B), Masterology genreVocalLevelDb;
  then the user's bought pro songs (style tone curves: 808 / sub, mud, presence, loudness).
  - Round 2 (same day; tools and how to rerun in tools/pro/README.md). Nothing in the plug-ins changed yet: findings
    presented, waiting for the user's go-ahead.
    - MoisesDB (240 songs with stems, research licence; the user's personal 7-day link, never committed): read straight
      from the zip with range requests, stems added up per song, measured, audio deleted. Vocal vs beat (all vocals,
      Mixology's measure) / vocal in master (Masterology's): rap n=17 -1.9 (20-80 % -4.0 .. -0.1) / -5.9 (-7.6 .. -4.5);
      pop n=38 -1.8 / -6.6; singer-songwriter n=22 -3.3 / -7.1; electronic n=14 -3.9 / -10.5 (first 92 songs; the rest
      were still running). Lead vocal alone sits ~0.3-0.5 dB lower than all vocals (rap -2.2). So, with MUSDB (-2.8 /
      -6.4): the suite's vocal aims (Mixology hip hop +1.0, trap +0.5, pop +1.5; Masterology trap / R&B -3.0) are ~3 dB
      louder than pro songs in every genre measured.
    - AcousticBrainz (MediaEval Discogs labels; feature chunks train-01 + train-23 = 368k recordings, 228k with labels,
      lossless or MP3 >= 160 kbps kept): median Bark-band tone per Discogs genre / style (hip hop n=12357, trap + crunk
      225, R&B 2103, pop 15318, rock 104155, electronic 48341, country 3547, gospel 410, latin 3152, reggae / afro 4828,
      jazz / blues 23050, folk 4940, score 7575). Bark -> Mixology's view checked against direct measurement on 141 MUSDB
      mixes: bias < 1.5 dB from 50 Hz up (39 Hz band -8 dB: Bark's 0-50 Hz band can't place the deep sub), so the low end
      is judged from direct measurements (MUSDB, MoisesDB) and from Bark like-for-like (the user's song through Essentia).
    - Tone finding (direct, no conversion: MUSDB 144 mixes, MoisesDB rap / pop / songwriter / electronic): Mixology's
      style targets are far from pro mixes. In Mixology's own tone view (lined up 40 Hz - 16 kHz) pro rap reads
      39 Hz -7, 50 Hz -5, 62 Hz -1, 99 Hz +1.4, 250 Hz +0.5, 400 Hz-2.5 kHz +1.5 .. +2, 10 kHz 0, 16 kHz -5; hiphop.modern's
      target reads +5.5, +5.7, +5.4, +3.9, -0.5, -1.1 .. -1.7, -2.0, -2.0 (trap.hard808 +7 down low). So the target asks
      for ~10-12 dB more deep sub (40-50 Hz) and ~3 dB less mids / presence than pros: fed a pro song, Analyze Mix would
      say "low end is light" (40-125 Hz ~-5), and often "muddy" / "harsh". The bass / scoop / air curve family can't fit
      pros (best fits hit the grid's edges): pros are roughly flat 100 Hz - 5 kHz in this view and fall off above 10 kHz.
    - The user's song (Don 2026 Mastered V1) vs pro rap, direct: ~+9 dB at 40 Hz (deep sub you feel, not hear; it eats
      the master's loudness), -1 .. -2 dB at 80-100 Hz (the audible punch), +1.5 .. +2 dB at 250-630 Hz (mud), -2.5 ..
      -4.5 dB at 1-2.5 kHz (presence / clarity). Matches what they heard (less clear, bass not as loud). Essentia
      like-for-like vs AcousticBrainz hip hop agrees (low-mid +1.8, presence -2.1).
    - Masterology's 7-band genre curves (Bark -> bands validated: bias <= 0.6 dB, Low End spread 3.7 dB) vs pros:
      trap / hip hop pros Low End -6 (curve -5: about right), Bass +0.9 (curve 2.0), Presence -1.0 (-2.5), Air -4.2 / trap
      -2.1 (-7.0: the curve aims ~3-5 dB darker on top than pros). Pop / rock close except Bass (pros -1 .. -0.8 vs
      +1.5 / +1.0) and Air. The user's master measured exactly: Low End +0.3 vs the curve's -5 (why Auto-Master left
      that much sub: not checked yet).
    - Plan put to the user: Mixology targets from measured pro curves per genre (styles as small moves on top), vocal
      aims from MUSDB + MoisesDB; Masterology genre curves and vocal norm from pros; borrowed genres labelled
      (worship -> pop; modern afrobeats / amapiano -> rap + pop until real data).
  - Round 3 (the user: "Yes fix the targets"): built. Mixology 0.44.0 + Masterology 0.47.0 (Voxology unchanged: its
    vocal-over-beat target was already pro, -2.1 dB from MUSDB, matching MoisesDB rap -1.9).
    - Mixology tone: dsp/src/ProTone.cpp + plugin/ui/protone.js, both written by tools/pro/py/make_tables.py (run:
      python3 tools/pro/py/make_tables.py <scratch> <Mixology>; needs the scratch measurements: ab/features*.tsv,
      ab/years.tsv, ab/discogs-train.tsv, val/*.tsv, moises/*results*.tsv; not committed, rebuildable with the tools).
      AcousticBrainz releases from 2000 on (release year from each file's tags: originaldate, else date) when >= 40,
      per Discogs genre / style; Bark -> 1/3 octave per song, median, minus the conversion's bias per band (MUSDB18 +
      MoisesDB pop; for hip hop / trap / R&B / electronic / afro the MoisesDB rap + electronic songs, n=31, whose subs
      sit differently; from 12.7 kHz up lossless MoisesDB only: MUSDB18 is AAC and stops at ~16 kHz), smoothed 1/4 1/2
      1/4, lined up. 20 kHz band = 16 kHz + the direct 16 -> 20 kHz step (-10.7). 55 of 75 styles have their own
      measured curve (sources listed in ProTone.cpp); the rest = genre curve + (old shape(style) - old shape(genre's
      average style)). Worship = Pop, Afro = (Hip Hop + Pop) / 2, marked "borrowed". Analysis::targetDb reads them
      (style, else genre + character, else the old formula for an unknown key); the Tone page's red line uses
      proToneDb (clamped to the graph like the mix line). MixPlanner / toneAgainstStyle / Auto Mix all go through
      targetDb, so nothing else changed.
    - Mixology vocal: vocalTarget rap / pop / R&B / trap / gospel / worship / latin / afro -2.0, country / folk / jazz /
      cinematic -2.5, rock -3.0, electronic -4.0 (were +0.5 ... +1.5, rock -1, cinematic -2).
    - Checks (scratch abtool/check_advice.py): against the new targets the median MoisesDB rap / pop / rock and MUSDB
      mixes get no tone advice (the old ones said bass-light -5 .. -8, harsh, muddy); MoisesDB electronic vs House still
      "muddy / dull" (indie electronic, not club) and songwriter vs Folk "bright" (+3.8: AB's folk releases are darker
      than MoisesDB's songwriter mixes). The user's Don 2026 V1: Hip Hop Modern lows +0.4 mud +2.2 (no advice), Trap
      Hard 808 mud +3.3 ("muddy"); its extra ~+9 dB at 40 Hz averages out against -1..-2 at 80-100 Hz in the 40-125 Hz
      check (a separate deep-sub check was judged too uncertain below 50 Hz to add).
    - Tests (test_analysis.cpp [protone]): MoisesDB rap / rock / pop medians (direct, lossless) read balanced for 8
      styles; a mix built to the old hiphop.modern curve reads bass-heavy; every style in mixstyles.js has a curve and
      protone.js matches ProTone.cpp; vocal targets. 271 / 271 + 279 ctest pass locally.
    - Masterology: genreTargetCurve from the same releases as analyseMix measures them (7 bands, Bark per Hz, bias from
      MUSDB val + MoisesDB): trap / hip-hop {-4.6, 0.5, -0.2, 0.8, 0.0, -1.0, -3.8} (was {-5, 2, 0.5, 0, -0.5, -2.5, -7}),
      R&B, pop, EDM, rock, acoustic (folk + country + jazz averaged) in AutoMaster.cpp; genreVocalLevelDb trap / R&B -6.0
      (was -3.0 from the user's 13 songs), pop -6.5, EDM -10.5, rock -7.0, acoustic -7.0. test_stemeq's rule checks moved
      with it. Manual "Where the genre targets come from" (+ Claude Docs copy).
    - Beta 47 (2026-12-28): Mixology 0.44.0 (5183e54, Build & Test green) + Masterology 0.47.0 (64bd934) + Voxology
      0.80.0. Installer run 52384457666 (#58, "Beta 47", 0.47.0): Windows installer GREEN (artifact 18088825960); macOS
      jobs still running / Voxology macOS cancelled (GitHub runners, as Beta 46).
    - The user's newer master of the same song (V14, shared by the user; made with Beta 46, old targets), measured:
      -10.5 LUFS (V1 -8.7; ReplayGain inside the middle half of 2010+ hip hop releases). Against the new
      hiphop.modern / trap.hard808 targets: deep sub 40-63 +0.9 / -0.2 (V1 +1.6 / +0.5: fixed), punch 80-125 -1.9 / -1.5
      (V1 -0.8), low mids 200-500 +2.8 / +3.8 (630 Hz +3.4 over the pros: the mud), 1-2.5 kHz -0.9 (V1 -2.7: better),
      8-16 kHz -2.5 / -3.9 (V1 +0.1: darker; the old Masterology Air target -7 aimed there). Vocal in master
      (measureStemLevels) -5.0 (V1 -6.6; pro rap -5.9, middle half -7.4 .. -5.0): fine with the new -6 norm.
  - Round 4 (the user: "yes build the split check"): Mixology 0.45.0. Analyze Mix's tone section: when 40-125 Hz on
    average is inside +/- 3 dB of the style, the halves are judged apart: "sub-heavy" (40-63 Hz > +4 dB and > 3 dB over
    80-125 Hz; warn > +6), "punch-light" (80-125 Hz < -3; warn < -5), "punch-heavy" (> +3.5; warn > +5.5). No "sub-light"
    (released songs often have little deep sub). Steps name the kick / bass / beat tracks. Thresholds from the spread
    of the 17 MoisesDB rap songs vs the new hiphop.modern target (sub -11 .. +1.2, punch -5.3 .. +2.5; the ones with
    punch < -3 are all caught by the whole bass-light check instead): none of them trips the new checks; nor do the
    user's V1 (sub +1.6, punch -0.8) and V14 (+0.9, -1.9): their low end is inside the pro range. Test: "deep sub and
    punch are judged apart". Manual: Analyze Mix's "Tone against your style" bullet.
  - Round 5 (the user: "The 808 and kick need more punch. What would detect that?" -> "yes build the punch check"):
    Mixology 0.46.0. MoisesDB kick / snare / hi-hat / percussion / bass tracks of 58 songs (17 rap, 34 pop, 7 electronic)
    measured as Mixology Link hears tracks (tools/pro/kick_measure.cpp, py/process_kick.py; activeIn = > -70 and
    within 25 dB of the track's loudest). Rap (n=17) median [P10 .. P90]: kick/bass low-end overlap 0.60 [0.43 .. 0.70],
    kick vs bass low end +4.6 dB [0.2 .. 8.9], kick crest (peak - RMS per moment) 7.4 [6.3 .. 9.5], bass 80-250 vs 40-63
    Hz +6.5 [-9.9 .. 11.9], kick vs mix (K-weighted, while it hits) -5.1 [-7.8 .. -2.6], bass vs kick loudness -5.5
    [-9.7 .. -1.3] (deep-808 songs -1.3 / -3.6 / -7.0), snare -2.7, hats -12.5, perc -11.2. Pop + electronic (n=41):
    overlap 0.58 [0.49 .. 0.77], crest 9.1 [8.1 .. 9.9], kick vs mix -7.2 [-11.0 .. -4.5], bass 80-250 vs 40-63 +6.1
    [-4.5 .. 13.2], bass vs kick -2.3 [-6.8 .. 2.1], hats -19.3. Changes: kick-bass warns at overlap > 0.75 (was 0.5:
    3 in 4 released songs tripped it), kick-quiet at < -6 (was -12), new kick-low (< -8 rap / -11 pop+el), kick-soft
    (crest < 6.0 / 7.5), bass-deep (< -10 / -5), only for genres with measured songs; Balance bass weight hip hop /
    R&B / afro / latin -5.5 (was +1: Balance turned 808s up over the kick), trap -4, pop / electronic -2.5 (was -1).
    Snare / hats / perc weights not changed yet (hats -9 vs released -12.5 rap / -19 pop: a later round). Tests:
    [punch] (pro-like kick and 808 quiet, each check fires, genre ranges, overlap like released songs is no fight);
    Balance tests' 808 moved to k808AtBalance (-6.8 dB fader) so they still test the vocal moves. 274 + 282 pass.
    - CI: Mixology 0.45.0 (2f11271) and 0.46.0 (d3a9360) Build & Test green; Masterology 0.47.0 (64bd934) green incl.
      ASan + UBSan. Beta 48 (run 52390193243, 0.48.0, Mixology 0.45.0): Windows GREEN (artifact 18088359530), then
      cancelled for Beta 49. Beta 49 (run 52396243877, #60, "Beta 49", 0.49.0: Mixology 0.46.0 + Masterology 0.47.0 +
      Voxology 0.80.0): Windows installer GREEN (artifact 18092253067); macOS jobs still running at the time of writing.
  - Round 6 (2026-12-29, the user in Cubase with Beta 49): (a) the phase card "A track is out of phase" ('Choir- Verse')
    meant nothing to them: "why cant I get better instructions or a auto fix?" -> "Build the FIX IT". (b) "its on west
    coast hip hop and it hasnt recommedned any changes for the kick or 808". (c) Balance screenshot: "when i apply the
    suggestions are staying in place as if i didnt hit apply"; it showed 17 changes, the vocal aimed at "your setting
    -8.7 dB" (vocal -7.5, the band +4.6 for the same loudness).
    Mixology 0.47.0:
    - proc::stFlip ("st_flip", Flip Right Side, toggle) appended after eqDyn (kProcSlots 192, no layout bump; an older
      Link's procCount is lower, so readProc fails for it: update the whole suite together). ProcChain::stereo flips the
      right side before the M/S width. Stereo page: a chip under the correlation meter (tracks only, stereo). Rack:
      "Flip Right" value. procspec.js in step.
    - Phase card in plain words ("'X' cancels itself in mono", what / why / FIX IT / MONO CHECK / widener). FIX IT
      (sheets.js) -> bridgeCommand "fixPhase" {tracks}: BridgeHub builds a one-change plan per track (stOn 1, stFlip
      toggled from what the Link has), applyCurrentPlan: History + planUndo. Mock knows it.
    - (b): the 808-vs-kick level lived only inside Balance, so nothing said it. New point "bass-loud" (> +3 dB over
      Balance's aim, warn > +6; removes "kick-quiet") / "bass-quiet" (< -4.5): kick and bass track loudness vs
      instrumentAimDb (new in MixPlanner.h); toolForPoint maps bass-loud / bass-quiet / kick-low -> balance. Whether
      their kick and 808 are on their own Linked tracks with the right roles is not known yet (asked).
    - (c): the vocal setting is an offset from the style's vocal level; v0.44 lowered those 2 - 4 dB, so an offset set
      before (pressing "Too loud" against the old +1 dB) now stacked: the user's aim read -8.7. Prefs now save
      vocalTargets=2; prefs without it get offset += vocalTargetBefore044 - vocalTargetFor (hip hop +3) for the
      whole vocal and every per-track offset. (Someone who set it in Beta 47-49, 0.44-0.46, gets moved too: those were
      out for under a day.) The Balance window after Apply now marks each applied row "✓ <new value> done" and says to
      play the song ~20 s before opening it again (the rows used to stay exactly as before Apply).
    - Tests: [phase] card text, [proc] flip (L = -R -> full in mono, each side as loud), [punch] 808 vs kick
      (old +1.3 dB 808 = warn, k808AtBalance = none, -6 dB = bass-quiet, aims). 276 + 285 pass; plug-in compiled on
      Linux against JUCE (apt: libasound2-dev libcurl4-openssl-dev libfreetype-dev libx11/xcomposite/xcursor/xext/
      xinerama/xrandr/xrender-dev libgl-dev libgtk-3-dev libwebkit2gtk-4.1-dev; build dir scratch mix-plug).
  - Round 7 (2026-12-29, the user with a "The bass punch is light" card: "all of these kind of suggestions should have
    auto fixes! yes the 808 is on its own track"). Mixology 0.48.0:
    - mix::makeFixPlan (id, report, channels, mix) / hasFix (id) in MixPlanner: a Plan (tool polish, title "Fix it: <card
      title>") with only that point's changes. mud / highpass: Clean Up's "mud" / "lowcut" changes; low-wide: Polish's
      changes that touch stLow; dull / bright / bass-light / bass-heavy / harsh: Full Mix Tone Balance knob,
      base - clamp(diff * 0.6, +-3) rounded to 0.5, clamp +-6 (needs mix.known); phase: stOn 1 + stFlip toggled;
      kick-low: kick fader min(4, -8 - kickVsMixDb + 1) (else +2); kick-quiet / bass-loud / bass-quiet: bass faders
      clamp(aim - gap, +-6) (movedSince counted); kick-soft: transient shaper on the kick (attack +30); bass-deep:
      Harmonics on the bass (drive 35, mix 40); punch-light / punch-heavy: bell 100 Hz Q 0.9 +-clamp(0.6 x dev, 1..3);
      sub-heavy: low shelf 50 Hz -clamp(0.6 x dev, 1.5..4); kick-bass: -2.5 dB bell Q 1.4 at the kick's loudest band
      (bands 4-8) on the bass tracks. EQ ones go through eqFix (pickBand: a free band, never one in use) on the bass
      tracks with a Link, else the kick tracks. No change -> summary says why.
    - Report gained kickMeasured / kickVsMixDb / kickCrestDb (set in section 3) for the fader and shaper amounts.
    - BridgeHub: "fixPoint" {id} (and "fixPhase", same path with id "phase") -> makeFixPlan -> applyCurrentPlan with
      every change picked (History + planUndo); each suggestion carries fix: hasFix (id). sheets.js: one generic FIX IT
      on any card with fix && !done (replaces the phase-only one); DONE + the info in green. Mock knows fixPoint.
    - Tests: [fixit] (46 assertions). 278 + 285 pass; plug-in + Link compiled on Linux.
    - Same day the user asked whether the EQ should have more than 6 points (wanted 70, 100 and 120 Hz). Answer: every
      band goes 20 Hz - 20 kHz and any shape, so move bands; 70/100/120 are within one octave, one bell ~95 Hz Q ~0.8
      covers it. Not adding bands (locked look; param layout).
    - Beta 51 (run 52416626986, Mixology 0.48.0 at 8f43bd9): Windows installer artifact 18102545576 green; Beta 50 (0.47) cancelled. CI green on 8f43bd9.
  - Round 8 (2026-12-29, the user with Beta 51, video of Auto Mix: "Im struggling to trust mixology. I applied these
    changes and the music almost disappeared and the vocals were all you could really hear. I still dont notice the
    808s and the kick isnt any more punchy"). The plan: '808' -0.9 -> -6.9, 'Bass' +4.3 -> -1.7, 'Bass Accent' +2.7 ->
    -3.4 (all "limited" at 6 dB; "the bass / 808 sit 9.6 dB louder against the rest of the band"), keys / synths /
    percussion +2.2, vocals 'Option 2' / 'Option 2.1' -2.2 (vocal +4.6 vs aim +0.2). Drums = one track 'Drums
    Transition Groove Grabber' (perc, whole kit) at the top of its fader (+6), so it couldn't come up: the bass took
    all of it. No kick track of its own (the kick checks can't reach it). Cause: 0.46's bass weight (-5.5 vs the kick,
    17 MoisesDB rap songs, mostly bass guitar) with no check against the whole mix's tone (their V14 bounce: low end
    fine, punch -1.5 .. -1.9).
    Mixology 0.49.0:
    - lowEndAfter (report, moves per TrackReport*): the mix's 40 - 125 Hz and 80 - 125 Hz vs the style after fader
      moves, predicted from t.bands x activity (Linked tracks; unlinked taken as unchanged), lined up like the tone
      check (minus the mean change over bands 3 - 29). lowEndAllows: steps the bass move toward 0 by 0.5 until a cut
      keeps low >= min(now, -0.5) and punch >= min(now, -1.0), a raise low <= max(now, 1.5), punch <= max(now, 2.0).
    - planBalance step 1b: the bass group's step-1 move goes through lowEndAllows (since + every other group's
      move); held back -> note ("read X dB loud ... the whole mix's low end is where released ... songs have it: turning
      them down would thin out the beat ... the drums (or the other instruments) are what's quiet") and its why cleared
      or marked "only part of the way". Group::offDb keeps step 1's deviation for the note.
    - Whole kit on one track weighs +2.0 (was 0): kick + snare (-2.7) + hats (-12.5) ~ +2 dB over the kick alone.
      Headroom test value -15.7 -> -16.2 because of it.
    - makeFixPlan kick-quiet / bass-loud / bass-quiet: the bass move goes through lowEndAllows; the rest of a cut
      raises the kick (min 4 dB) with a note.
    - Analysis 808-vs-kick: dev > 3 with deviation(3, 8) <= +1 -> same id "bass-loud", title "The kick is quiet next to
      the 808 / bass", icon kick, steps "Press FIX IT: the kick comes up (up to 4 dB) ...".
    - Tests: "Plans: Balance doesn't thin out the beat ..." (the user's layout; without the guard the 808s drop 4.4 dB
      more than the band, with it < 1.5; a heavy low end (+5.6) still cuts them) and "Analyze Mix: an 808 loud against
      a quiet kick ... raises the kick" (FIX IT: kick +4, 808 untouched). 280 pass.
    - Told the user: undo that Auto Mix in the History; their kick lives inside the drum track, so kick checks can't
      reach it (a separate kick track with Link + role kick would let them).
    - Beta 52 (run 52545000887, Mixology 0.49.0 at 914dfaf, Masterology 0.47.0): Windows installer artifact 18155267100
      green; CI green on 914dfaf. macOS: Voxology cancelled by GitHub again, the rest queued.
  - Round 9 (same day): Masterology's red "HEADS UP: your mix peaks at +0.1 dBTP before Masterology" card ("Why
    wouldnt Masterology fix that?"; their Stereo Out meter read -1.5, after Masterology). Masterology 0.48.0 (c776aa1):
    calm GOOD TO KNOW, NEED "No. Your master is fine." (tip() is blue only for answers starting "No"; "Not for the
    master" showed red), steps for exporting the unmastered mix only. Not in Beta 52: rides the next beta. Their Stereo
    Out Pre section shows Low-Cut 150 Hz (on/off unknown): asked them to check it, it would gut the 808 and kick.
    - The user: the Stereo Out's Low-Cut is OFF (not the cause). Left: their drums on one track at +6, kick inside it.
  - Round 10 (2026-12-29): the user sent "Don 2026 Mastered V14.wav" (same file as before, md5 bc56e0ba) and "Don 2026
    REMASTER.wav" (after some Mixology FIX ITs + Masterology; they skipped some "because they still make the vocals too
    loud and the music too quiet"). Measured with scratch protool mixbands / punch / stems / ffmpeg ebur128, vs the
    hiphop.westcoast curve (V14 -> REMASTER): low mids 200-400 +3.0 -> +1.8 (less mud), presence 2.5-4k -1.2 -> +1.0
    (clearer), air 8-16k -3.3 -> -3.7 (still dull), punch 80-125 -1.3 -> -2.3 (worse), deep sub +0.5 -> +0.9, low crest
    8.0 -> 7.6, subVsBass 2.5 -> 3.3, stems (vs the mix) vocals -5.0 -> -5.4, drums -11.7 -> -13.2, bass -2.9 -> -2.5,
    other -9.8 -> -10.0; -10.4 -> -10.7 LUFS. Told them: clearer and less muddy yes; kick / 808 punch no (drums 1.5 dB
    down, 100-160 Hz down 1-2 dB); vocal in the master -5.4 vs released hip hop about -6 (right, the beat lost weight);
    raise the drums' Trim, press "Too loud" in Balance if the vocal still sits too high for them.
  - Round 11 (2026-12-29): "why didnt mixology catch the drums being too quiet? also should i turn up the trim on the
    808 thos are undetectable?", "why cant i hear the 808s on speakers?", "where do i find harmonics?". Answers: the
    kick / 808 checks all needed a kick on its own track (theirs is inside 'Drums Transition Groove Grabber', perc,
    fader +6); Balance did want the drums +2.2 but the fader was at the top, so it was a note under LEFT AS IT IS. No
    808 Trim: their low end is sub-heavy vs released songs (sub +0.9, punch -2.3), deep sub doesn't play on small
    speakers; Harmonics: TONE tab -> target box (top right) -> the 808 -> HARMONIC -> power on, Drive 35, Even/Odd
    70/30, Tone 0, Mix 40 (what the bass-deep FIX IT sets).
    Mixology 0.50.0:
    - MixAnalysis section 3: kits = perc tracks named drum / drums / kit / drumkit / drumloop when no kick / snare /
      hats track counts. "drums-low" (icon kick): median (kit K-loudness + fader + bus - mix loudness) over moments
      the kit plays < norms.kickVsMix + 2.2 (released rap kick + snare -2.7 + hats -12.5 + perc -11.2 = kick + 2.2 dB):
      rap -5.8, pop / electronic -8.8; warn 3 dB further. Report kitHashes, kitMeasured, kitVsMixDb, kitAimDb.
      bassAudible is measured without a kick too (own loop over moments) and bass-deep is emitted after the kick block,
      its first step "Press FIX IT: Harmonics on ...".
    - MixPlanner: trimRest (plan, ch, name, role, rest, why): what a fader's +6 dB top keeps back -> Change kind
      "trim" (from / to = the Link's Trim, fromText / toText "Trim +x dB"), else a note. Used by planBalance and the
      FIX IT fader moves. makeFixPlan "drums-low": the kit tracks up min(4, aim - level + 1) minus what they moved
      since (movedSince now adds trimDb - trimAtAnalysis). hasFix and toolForPoint (balance) know it.
    - ChannelNow trimKnown / trimDb / hasTrimAtAnalysis / trimAtAnalysis; BridgeHub fills them (AtAnalysis.trims ->
      trimsAtAnalysis, this session only, not saved). applyCurrentPlan: kind "trim" -> registry.requestTrim + History
      HWhat::trim; LastApply.trims for planUndo. tools.js KIND_LABEL trim: "Trim".
    - Tests: [fixit] "the drums on one track, quiet in the mix ..." (drums-low said, bass-deep without a kick, FIX IT a
      Trim row not a fader, nothing more once the Trim moved, Balance's Trim row); bass-deep step wording.
    - Beta 53 (run 52606433131, Mixology 0.50.0 at e0066c7 + Masterology 0.48.0): Windows installer artifact 18179929465 green; CI green on e0066c7. macOS: Voxology cancelled by GitHub again. The user switched Harmonics on for the 808 (it was off).
  - Round 12 (2026-12-29): "Does mixology make autofix suggestions for eq, stereo, harmonics, effects? I think it should
    for all of them, do you?" -> told them EQ / stereo / effects / dynamics are covered (page AUTO, Auto Mix / Polish,
    smart tools, FIX IT), Harmonics only via the 808 card, Clip Control / Analog Touch never (taste: no measurement asks
    for them) -> "yes add harmonics to auto". Mixology 0.51.0: toneRules' bass branch (the Tone page's AUTO, Polish,
    Auto Mix share it) switches Harmonic on (bassHarmonics: Drive 35, Even/Odd 70, Tone 0, Mix 40) when bassAudibleDb
    (t.bands 80 - 250 vs 40 - 63 Hz) < bassAudibleNorm (-10; pop / electronic -5); Harmonic on already -> a note. The
    bass-deep FIX IT uses the same change and skips basses above the norm. test_auto: bass808() (a pure 50 Hz sine) now
    gets Harmonics; the "fits" 808 is real808() (+ harmonics at 100 / 150 Hz); onPage / the Tone rule test allow harm_
    on a bass only. Manual "AUTO on a page" updated.
    - Beta 54 (run 52619240019, Mixology 0.51.0 at 9c861f0 + Masterology 0.48.0): Windows installer artifact 18185448572 green; CI green on 9c861f0.
  - Round 13 (2026-12-30): the user sent the newest bounce (0c219ec4-Don_2026_REMASTER.mp3, 320 kbps): "In my car the
    bass was loud, vocals loud, couldn't hear music. I followed mixologies suggestions and I like v14 better". Measured
    (V14 / first REMASTER / newest): -10.4 / -10.7 / -11.3 LUFS, PLR 8.9 / 9.1 / 10.3; stems vs the mix vocals -5.0 /
    -5.4 / -4.45 (released hip hop about -6), drums -11.7 / -13.2 / -11.0, bass -2.9 / -2.5 / -3.1, other (keys,
    synths, strings, pads) -9.8 / -10.0 / -11.2; vs West Coast: low mids +3.0 / +1.8 / +2.9, presence -1.2 / +1.0 /
    -1.0, punch -1.3 / -2.3 / -2.0, deep sub +0.5 / +0.9 / -0.2. Their ears are right: vocal up, music bed down 1.4 dB,
    mud back. Cause: Balance aims for their saved setting (+0.2 vs the band: 2.2 dB over released West Coast songs),
    which the 0.47 carry-over kept from the old (too loud) targets. Told them: start again from V14, press "Use the
    style's level" in Balance. Mixology 0.51.1: the vocal line shows the setting against released songs' level
    (styleVocalTarget to the UI), and "Use the style's level" also clears per-track vocal settings.
    - Then: "Oh it needs to disregard my old saved settings. Those were based on old versions and levels. Would you
      recommend using the style as default for now and then I can change as I go from here?" -> yes. Mixology 0.52.0:
      prefs without vocalTargets=3 clear vocalOffset / vocalFromYou and every trackSettings vocalOffset once (cachePrefs
      now writes vocalTargets=3); the 0.47 carry-over and vocalTargetBefore044 removed. (Assumes the track settings
      arrive in the same tick as the prefs or before, as the carry-over did.)
    - Then: "But what about it lowering the music and bringing the mud back?" Told them: the music bed drop came with
      the old vocal aim (and the vocal pocket dips thin the music a little); the mud (+2.9 vs +1.8 in the first
      REMASTER) most likely from the 808 Harmonics (its notes copied at 100 - 300 Hz). Not certain without their
      settings. Mixology's mud card fires above +2.5 (200 - 500 Hz), its FIX IT = Clean Up's mud cuts. Advice: V14 +
      style level + Harmonics Mix 25 % + the mud FIX IT, then a new bounce to measure.
    - Beta 55 (run 52664143871, Mixology 0.52.0 at 12e933b + Masterology 0.48.0): Windows installer artifact 18205902030 green; CI green on 12e933b.
  - Round 14 (2026-12-30): History screenshots (Beta 55): Auto Mix 09:01 (undone), 09:02, Balance 09:03, FIX ITs (drums
    0.8 -> 4.8, mud), Auto Mix 09:05, Polish, Clean Up, Auto Mix 09:06. Each Auto Mix: every instrument and the groups
    'Beat' (and 'Marty Jones') down 2.7 - 4.6 dB, vocals up 2.6 - 3.2 dB; over the session 808 -5.5 -> -15.3, Beat -6 ->
    -15.8, 'Vox- Verse Rap' 1.5 -> 6.0. "it just keeps suggesting auto mixes that turn down the music ... whittling the
    song down to all vocals". Cause (most likely): MixAnalysis's vocal ratio takes the beat as max(Links of the others,
    Stereo Out loudness - vocals); their Stereo Out runs Key Compass and Koolaid Man BEFORE Mixology, so the Stereo Out
    reads louder than the Links add up to and the excess grows with every vocal raise; routing by ear (gv / gi fit) must
    have failed (non-linear?). Group channels without own sound moved with the band (unheard group 100). Asked the user:
    what Koolaid Man does, what 'Marty Jones' / 'Yeah, Come On' are.
    Mixology 0.53.0 (the guard, whatever the cause): Plan.vocalCheck / vocalBefore / vocalExpected (planBalance, moves
    >= 3 dB); BridgeHub levelCheck armed on a whole-plan apply, checked on the first fresh measurement (autoListenStartMs
    or analyzeStartMs after appliedMs) with mix::levelChangeLanded (within 3 dB, or >= half the way); not landed ->
    vocalUnsure (saved: prefs vocalUnsure=1; Analysis::setVocalUnsure next to every setVocalOffset): "vocal-unsure" card
    (FIX IT resets), planBalance skips step 2 and moves no unheard channel. Root-cause fix waits for their answers.
    - Beta 56 (run 52769267869, Mixology 0.53.0 at 115f81e + Masterology 0.48.0): Windows installer artifact 18248089452 green; CI green on 115f81e. Waiting on the user: what Koolaid Man does, what 'Marty Jones' / 'Yeah, Come On' are.
  - Round 15 (2026-12-30), the user's answers: 'Marty Jones' and 'Yeah, Come On' are one-shot VOCAL tracks (with delay)
    without a Link (Mixology took them for groups / music and moved 'Marty Jones' with the band); 'Beat' is the group
    every instrument plays through (for Voxology's key detection; fader -6 at V14); Koolaid Man (github DK7602/
    Koolaid-Man, the user's beat-drop / transition plug-in, read-only clone /home/user/dk7602/koolaid-man) sits before
    Mixology on the Stereo Out: with SYNC TO SESSION / PREVIEW it replaces the song inside its transitions with its
    render of an earlier capture ("everywhere else the DAW's own audio goes through untouched", processMain): in those
    bars Mixology hears audio that doesn't follow the faders. Key Compass only detects the key (pass-through).
    Advice given: Mixology to the first insert slot on the Stereo Out (above Key Compass / Koolaid Man; Masterology
    stays last), Mixology Link on 'Marty Jones' and 'Yeah, Come On' with role Ad-libs, 'Beat' marked as the music
    group (Balance's "Yes: 'Beat'" or Tracks page -> Music group), then from V14: Analyze Mix, one Auto Mix.
    - Koolaid Man checked in its code (processMain / processLive / DropRenderer): outside its transition zones the audio
      passes untouched (no latency reported, live pads idle = pass-through); inside a zone with SYNC / PREVIEW on it
      REPLACES the song with its render (default "Replace Track Audio In The Zone"; or "Layer On Top"), made from the
      audio it captured earlier and true-peak limited (truePeakGain) where its effects would clip; its own play button
      adds the render on top; LAUNCH plays a transition live. Told the user, and why Mixology didn't ask about Beat:
      group hints only when the Link-less channels add no sound of their own; this time the Stereo Out held more than
      the Links (Koolaid's zones, the two Link-less vocals), so Beat / Marty Jones / Yeah, Come On read as extra music
      (and moved with the band). Set Beat by hand: Tracks page, its role icon -> "Music group".
    - Correction (the user: "I thought koolaid man updated transitions as the song changed"): yes, FOLLOW MY MIX
      (Koolaid Man manual): each time the song plays it compares bar by bar with its copy, takes in changed bars and
      re-renders the transitions on them in the background; so the zones lag one play-through behind a change (the
      pass Auto Analyze listens to right after an Auto Mix). Its own manual also says: before the mastering plug-ins.
      Beat: no Link (a group with a Link double counts its instruments); the Music group marking needs none.
  - Round 16 (2026-12-30): after the reorder (Mixology first), Auto Mix from V14 said "the vocal sits too far on top"
    and wanted the band +1.5 dB (the right direction now: matches the measured bounces) but moved each instrument AND
    'Beat' +1.5 (the user had set Beat's role to "Beat (whole)", which means a printed beat; Beat has no Link). Told
    them: close it, Tracks page -> Beat's icon -> "Music group", reopen. Mixology 0.54.0: the unheard group is held
    (not moved by the vocal step or the loudness top-up, a note) when instrument tracks have Links and no music bus is
    marked; Plan.groupHints falls back to r.unheard so the question shows; tools.js asks "has no Mixology Link. Do your
    instruments play through it (a group, like Voxology's Beat group)?". Test fails without the fix.
  - Round 17 (2026-12-30): Beat marked as the music group, re-analyzed: Balance wants "the music group" (Beat) 0.0 ->
    -4.4, vocals +0.6, Pad +3.3 ("The vocal sits low: -7.0 dB ... usually -2.0"); 'Marty Jones' now has a Link (ad-libs).
    Beat was -6.0 in the Auto Mix before the marking, so the Auto Mix after it most likely raised Beat ~6 dB (the
    window shows "Undo Auto Mix"). Suspicion: the instruments SEND a copy to Beat for Voxology (Beat also reaching the
    Stereo Out) instead of playing through it; then the music-group assumption (its fader on every instrument) is wrong
    by its fader (-6). That also fits Beat reading as "music of its own" before. Asked: Undo Auto Mix, don't apply, mute
    Beat and say whether the music disappears completely. Mixology 0.54.1: levelChangeLanded fails a > 1.5x overshoot.
  - Round 18 (2026-12-30): "the beat track is only to inform voxology of the key. why would it be used for mixing?";
    mute test: music still played, "no difference in music when i muted unmuted": Beat doesn't reach the Stereo Out
    at all (the instruments don't play through it). So the music-group advice was wrong for them: told them Music group
    off, "Leave out of Analyze Mix" on, Beat unmuted (Voxology hears it), then Analyze Mix + Auto Mix. Mixology 0.54.2:
    unheardNow skips Voxology BEAT-mode channels (their key feed), so they are never counted / moved / offered as the
    music group without a Link (voxRole still gives a Linked one Role::beat).
    - Beta 58 (run 52851633054, Mixology 0.54.2 at 19df551 + Masterology 0.48.0): Windows installer artifact
      18287704086 green; CI green on 19df551 (Beta 57, run 52847654975, was cancelled while queued). Voxology (macOS) was
      cancelled in this run (no failed step; macOS parts were still queued / running when Windows finished).
      The user set Beat to "Leave out of Analyze Mix". Waiting on: Analyze Mix + one Auto Mix (screenshot) or a bounce.
  - Round 19 (2026-12-31): video (Beta 58 era): Auto Mix "19 changes ... the percussion / bass / keys / synths -7.0 dB"
    (-6 limited on every music fader, vocals +2.4): "The vocal sits low: -12.0 dB against the rest while it sings,
    West Coast usually -2.0". The user applied it (music "barely heard"), undid it; the fresh list said -7.6. An
    earlier Auto Mix ~5 min before was kept. Faders now: 808 -3.3, Bass +1.9, Bass Accent 0, Choir -2.9, Drums
    Transition Groove Grabber +6.0, Keys GL +1.8, Keys Lead -0.8, Low Accents -7.2, Rhythm -0.8, Pad +2.2, Strings Acc
    -1.4, Strings Lead +3.0; Option 2 +0.7, Option 2.1 -2.2, Vox Chorus Rap (D) -2.4, Vox Verse Rap +1.5.
    Their audio in the video (Masterology measureStemLevels, protool/stems): after the undo vocals -4.7 dB against the
    mix (~ -2.9 against the rest; V14 was -5.0): Mixology's -12 was ~9 dB wrong. Cause found in simulation: when
    routing by ear fails (a Link-less effect return wobbling), sound that comes with the vocal (vocal group fader,
    processing after the Link, reverb / delay returns) was all counted as beat (bE = max(Links, mix - vocals)): a
    vocal 7 dB over the beat read 10 dB under. Mixology 0.55.0: beat gain from vocal-rest moments (sum mix / sum
    instrument Links, >= 20 moments), the vocal's gain = slope of (mix - beatGain*b - adlibs) against the vocal's
    Link energy over sung moments (ratio of sums when the vocal level barely varies), the intercept ("alongside")
    stays with the beat; each moment's extra is shared in proportion. Old -9.7 vs true +7.2 -> +5.6; Link-less keys
    still exact. Only when routing by ear didn't settle it; otherwise unchanged (292/292 ctest).
    Told the user: not chasing its tail but mis-measuring; keep the undo; press nothing else until 0.55.
    - Beta 59 (run 52879987928, Mixology 0.55.0 at e58e15f + Masterology 0.48.0): Windows installer artifact
      18294488846 green; CI green on e58e15f. macOS parts of Mixology / Masterology still queued when Windows finished.
      Waiting on: the user's Analyze Mix + Auto Mix screenshot on Beta 59 (expect small vocal moves only).
  - Round 20 (2026-12-31): bounce from Beta 59 edits (Don_2026_REMASTER.mp3, 320k, scratch b59/): -11.0 LUFS, peak -0.7.
    Stems vs mix (protool/stems; V14 / prev newest / B59): vocals -5.0 / -4.45 / -3.75, drums -11.7 / -11.0 / -10.2,
    bass -2.9 / -3.1 / -4.35, other -9.8 / -11.2 / -9.4. Vs West Coast (V14 / B59): deep sub +0.5 / -2.1, punch
    80-125 -1.3 / -2.3, low mids +3.0 / +2.2, mids 500-800 +3.0 / +2.9, presence -1.2 / -0.3, air -2.0 / -0.9.
    Punch: PLR 8.9 / 10.2, lowCrest 8.0 / 8.6, subVsBass 2.5 / 0.8 (808 Harmonics). Told the user: clearer, punchier,
    music back, drums best yet; vocal the most forward (about pro level, ~1 dB over V14); deep sub 2 dB under pro;
    500-800 Hz +3 in every version (boxy) not yet caught by anything.
  - Round 21 (2026-12-31): "yes add the boxiness check with auto fix". Mixology 0.56.0: Analyze Mix point "boxy"
    (500 - 800 Hz, bands 14 - 16, > 2.5 dB over the style; the user's bounces were ~+3.0: V14 per band 500 +3.3,
    630 +3.4, 800 +2.2; B59 +3.6 / +3.4 / +1.9), carriers = instruments only (no kick / bass / fx / vocals), a vocal
    share note. FIX IT / Polish / Auto Mix / EQ AUTO: eqRules 3b wide bell Q 1.0 at the mix's worst band, -1.5..-3 dB.
    Tests: "[fixit] a boxy mix (500 - 800 Hz) ..." (293/293 ctest).
    - Beta 60 (run 52914950253, Mixology 0.56.0 at 40013e0 + Masterology 0.48.0): Windows installer artifact
      18308989534 green; CI green on 40013e0. Masterology (macOS) still queued when Windows finished.
      Waiting on: the user's boxy point / FIX IT / Auto Mix result on Beta 60.
  - Round 22 (2026-12-31): "Does Voxology have these checks?" Yes, on the vocal alone (Auto-Edit's Tone EQ against 143 pro
    vocals: Mud 150-800 Hz up to -6, Nasal 500 Hz-2 kHz up to -5; Dynamic EQ boom / mud / honk / harsh; De-Esser), not
    in the mix. "yes build the Voxology fix": Mixology 0.57.0 + Voxology 0.81.0. Boxy mix mostly the vocal ->
    Change "voxbox" -> Rack coach request "boxcut:<hz>:<db>" (Voxology vox::boxCut: a band within half an octave goes
    deeper, else a free band moves there, Nasal first from 630 Hz; Mud cap -6, Nasal -5; EQ off with settings: refused)
    and "boxundo" (only if the band is still as the cut left it). Mixology History What::voxEq. Tests both repos.
    - Beta 61 (run 52979745783, Mixology 0.57.0 at 248b20d + Voxology 0.81.0 at 02d93ac + Masterology 0.48.0): all jobs
      green, macOS too. Windows installer 18337375815, macOS installer 18338720529. CI green on both repos.
      Waiting on: the user's boxy point / FIX IT result on Beta 61.
  - Round 23 (2026-12-31): bounce on Beta 61 from V14, Auto Mix + Auto-Master (Don_2026_REMASTER_V.2.mp3, scratch b61/):
    -9.6 LUFS, LRA 3.5, peak -0.6. Stems vs mix (V14 / B59 / B61): vocals -5.0 / -3.75 / -6.9, drums -11.7 / -10.2 /
    -10.2, bass -2.9 / -4.35 / -2.25, other -9.8 / -9.4 / -9.8. Vs West Coast (V14 / B59 / B61): deep sub +0.5 / -2.1 /
    +1.5, punch -1.3 / -2.3 / -0.3, low mids +3.0 / +2.2 / +1.8, boxy 500-800 +3.0 / +2.9 / +1.0, body 1-2k -0.5 / 0.0 /
    -1.1, presence -1.2 / -0.3 / 0.0, air -2.0 / -0.9 / -1.6. PLR 8.9 / 10.2 / 8.9. Tone the best yet (boxy fixed), but
    the vocal is the most tucked (~ -5.9 against the rest, West Coast -2.0): Auto Mix may now read the vocal HIGH
    (v0.55's slope: if the beat's path from vocal-rest moments is off and the beat swells with the vocal in hooks, the
    leftover grows with the vocal). Idea if confirmed: regress the leftover on the vocal AND the instruments' Links.
    Asked the user for the vocal card / Auto Mix screenshot from this session.
  - Round 24 (2026-12-31): the user: B61 vocals clear and bass good in a Jeep (Bluetooth and aux). Also: Masterology's
    Stem EQ Vocals was at +8.5 dB (they turned it to +6). Stem EQ is -12..+12 dB on what StemNet hears as vocal;
    Auto-Master only suggests (current + up to 3 dB, measured on renderStemEq (input, s.stem): no stacking bug), so it
    was pressed up over several sessions. IMPORTANT: my bounce / video measurements are after Masterology, Mixology hears
    before it. Round 19's "Mixology misread the vocal by 9 dB" was confounded: with +8.5 on the vocal stem, the
    post-master -2.9 against the rest is about -10 before the master, close to Mixology's -12 then. So the old reading
    may have been right and the clash was two plug-ins lifting the same vocal (Auto Mix's -6 dB on the band + Stem EQ
    +8.5). B61 (stem +6, if set before the bounce): ~ -12 against the rest before the master. If v0.55 now reads that
    as fitting, v0.55 over-credits the vocal for this project: check the Auto Mix list the user is sending; revert or
    tighten v0.55 (regress on vocal AND instrument Links) if so. Advice: one place sets the vocal level (the mix),
    Stem EQ Vocals near 0 (at most +-2) on new songs.
  - Round 25 (2026-12-31): Masterology screenshot: Stem EQ Vocals +4.0, Bass +4.0, Other +2.0 (Keep Loudness on); the
    Auto-Master report says "Vocals try +6.0 dB ... model hears your vocal at -2.3 dB, usually -6.0, so yours sits
    louder than usual": written when the knob was at +8.5 (8.5 - 2.5 = 6.0, a cut), shown after the user moved it to 4
    (now reads like a raise). Masterology fix to offer: word it "down to / up to (from X)" and mark it out of date once
    the knob moves. Mixology History video (10:56 - 11:05): Auto Mix (vocals +2.2, music -2.3), Polish / FIX IT box dips
    (+ Voxology box cut on 'Vox- Chorus Rap' at 10:58:53, 11:02:33 and 11:05:09: 3 x -2 dB, Voxology caps -5), FIX IT
    drums-low twice (Drums Verse Groove Grabber Trim +1.5 -> +5.5, faders to +6), then Balance 11:03:14 drums 6.0 -> 1.3
    and music +2.6, then Auto Mix 11:04:06 music -6 (limited) and vocals +1 (undone; re-run without faders). Two
    Mixology loops: (1) planBalance doesn't know r.kitAimDb (drums-low floor) and pulls the kit under it; (2) the
    Voxology box cut repeats once Auto Analyze has heard it (boxCutSince only blocks until the next listen): cap the
    total per vocal (~3 dB). The Auto Mix vocal move (+7 relative) matches a quiet vocal before the master (Stem EQ
    lifts it after), so v0.55 doesn't look broken. Offered: fix both loops + the Masterology note.
    - The user: they didn't move the Stem EQ knob: Masterology's Auto Analyze suggested it and they tapped "try it"
      (AutoMasterController::takeFresh puts r.stemSuggestion into the fresh values), before bouncing V.2. So Masterology
      walked its own vocal boost down (8.5 -> 6 -> 4: it hears the vocal loud in the master) while Mixology, before
      the master, hears it quiet and raises it: two controllers on one vocal level. Proposed: with Mixology right
      before Masterology (placement verdict + analysed hand-off), Masterology stops suggesting vocal stem moves and
      offers Stem EQ back to 0 instead; plus the two Mixology loops and the stale / ambiguous "try +6.0 dB" note.
  - Round 26 (2026-12-31): "yes fix all of it": Mixology 0.58.0 (Balance's drums floor, step 1c; box cut cap 3 dB per
    vocal from the History) + Masterology 0.49.0 (mixologySetsVocal: no vocal stem moves with Mixology right before,
    Vocals offered back to 0; "down to / up to X (from Y)"; report stemAt, stale Stem EQ advice hidden). Claude Docs
    copy updated (rev 194).
    - Beta 62 (run 53015422513, Mixology 0.58.0 at 48a84ed + Voxology 0.81.0 at 02d93ac + Masterology 0.49.0 at
      9936580): all jobs green. Windows installer 18350403583, macOS installer 18351699121. CI green on Mixology and
      Masterology. Told the user: V.2 stays as is (the update is for future songs); on the next run apply Masterology's
      "Vocals back to 0", then Auto Mix, then Auto-Master. The user asked "is V.2 a pro mix now?": within ~2 dB of the
      West Coast average on every range, -9.6 LUFS, PLR 8.9; vocal on the tucked side; suggested Match ref + other
      systems + fresh ears.
