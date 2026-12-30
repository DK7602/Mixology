// Browser preview only. Inside the plug-in, JUCE provides window.__JUCE__ before this runs and this
// file does nothing. Opened in a normal browser it simulates the plug-in: a playing mix, a Cubase project
// of 14 channels (12 in view) you can move, protect and restore, and Mixology Link on some of them.
(function () {
  if (typeof window.__JUCE__ !== "undefined") return;

  const send = (id, obj) => setTimeout(() => window.__JUCE__.backend.emitByBackend(id, JSON.stringify(obj)), 0);

  // --- fake Cubase -----------------------------------------------------------------------------
  const lawDb = (n) => (n <= 0 ? -1000 : 6 + 20 * Math.log10(Math.pow(n, 2.7) * (1 + 0.15 * (1 - n))));
  const toNorm = (db) => { let lo = 0, hi = 1; for (let i = 0; i < 40; i++) { const m = (lo + hi) / 2; if (lawDb(m) < db) lo = m; else hi = m; } return (lo + hi) / 2; };
  const text = (n) => { const d = lawDb(n); return d < -96 ? "-oo" : d.toFixed(2); };
  const panText = (p) => { const v = Math.round((p - 0.5) * 200); return v === 0 ? "C" : (v < 0 ? "L" : "R") + Math.abs(v); };
  const hashOf = (str) => { let h = 2166136261; for (const c of new TextEncoder().encode(str)) { h ^= c; h = Math.imul(h, 16777619) >>> 0; } return h & 0x0FFFFFFF; };
  const chans = [
    ["Kick", -3, 0.5, "#d23b3b", 1], ["Snare", -6, 0.5, "#3bbf6b", 1], ["Hats", -9.5, 0.62, "#d24fa0", 1], ["Perc", -12, 0.38, "#3ab3d6", 0],
    ["808", -4.5, 0.5, "#d6b23a", 1], ["Keys", -11, 0.42, "#3a8ed6", 1], ["Synth", -8, 0.58, "#3a6fd6", 0], ["Guitar", -10.5, 0.35, "#8f4fd6", 0],
    ["Lead Vox", -2, 0.5, "#4fd66b", 1], ["FX", -14, 0.7, "#d6d23a", 0], ["Adlibs", -7.5, 0.6, "#d68a3a", 1], ["Vox Double", -13, 0.3, "#6bd64f", 0],
    ["Pad", -16, 0.5, "#5a7bd6", 0], ["Riser", -18, 0.5, "#c7c7c7", 0], ["FX 1-Vox Verb", -12, 0.5, "#9a6bd6", 1],
  ].map(([name, db, pan, colour, link]) => ({ name, hash: hashOf(name), volume: toNorm(db), pan, mute: false, solo: false, read: name === "FX", write: false, colour, link: !!link, trim: 0, protected: name === "Lead Vox" }));
  const MOCK_DAW = { key: location.hash.slice(1) || "cubase", picked: !!location.hash, from: 3, detected: "cubase" };   // #fl, #ableton, #studioone...
  const B = { vocalOwn: {}, offset: 0, lastMove: "", log: [], version: 1, restore: {}, an: { state: "idle", seconds: 0, playing: true, report: null, auto: { on: false, pause: "", seconds: 0, checked: 0, updated: 0 } }, settings: {},
    apply: { active: false, what: "", done: 0, total: 0, skipped: 0, message: "", notes: [], serial: 0, canUndo: false, undoWhat: "", hearingReference: false },
    planId: 0, plan: null, undo: null,
    auto: { seq: 0, state: "idle", page: "", hash: 0, name: "", line: "", step: 0, heard: 0, need: 8, playing: true }, autoHeard: false };
  const ROLE_OF = { Kick: "kick", Snare: "snare", Hats: "hats", Perc: "perc", "808": "bass", Keys: "keys", Synth: "synth", Guitar: "guitar", "Lead Vox": "vox", FX: "fx", Adlibs: "adlibs", "Vox Double": "adlibs", Pad: "synth", Riser: "fx" };
  // Voxology on the vocals (M6, the suite link), as the hub reports it.
  const VOXOLOGY = {
    "Lead Vox": { beat: false, on: true, style: "Trap Lead", comp: true, compDb: 4.2, deEsser: true, reverb: true, delay: false, eq: true, pitch: true, doubler: false, version: "0.47.0" },
    Adlibs: { beat: false, on: true, style: "Rap", comp: true, compDb: 3.1, deEsser: true, reverb: false, delay: true, eq: true, pitch: true, doubler: false, version: "0.47.0" },
  };
  // The setup check (open the preview with ?setup to see it): what the hub reports for the user's song with a mono 'Beat'.
  const SETUP_DEMO = /[?&]setup\b/.test(location.search);
  const REOPENED_DEMO = /[?&]reopened\b/.test(location.search);   // the project opened again: yesterday's advice
  const LINKED_DEMO = /[?&]linked\b/.test(location.search);       // Q-Link left on: applying a plan finds faders moving together
  const SETUP = [
    { id: "setup-mono-group", kind: "warn", icon: "mono", title: "Your mix arrives in mono",
      text: "Your tracks play in stereo (for example 'Pop Kit 1' and 'HALion Sonic 01'), but at the Stereo Out left and right are exactly the same: every pan and every stereo sound is folded to the middle on the way. Most likely 'Beat' is a mono group: everything that plays through it comes out in the middle.",
      need: "Yes, unless the song is meant to be mono: width and pans are half of a modern mix.",
      steps: ["In Cubase's MixConsole, find the small button at the bottom of 'Beat' (next to its channel number): one circle = mono, two linked circles = stereo.", "Stop playback and click it once: it switches to stereo.", "Check the other groups and FX channels the tracks play through the same way, and the Stereo Out (Studio > Audio Connections > Outputs: Left and Right both connected).", "Press play: the Stereo page's scope opens up. Then run Analyze Mix again."],
      tracks: ["Beat"] },
    { id: "setup-vocal-link", kind: "warn", icon: "link", title: "3 vocals have no Mixology Link",
      text: "'Lead Vox 1', 'Lead Vox 1.5' and 'Lead Vox 2' have Voxology on them but no Mixology Link, so Mixology can't hear them on their own: Analyze Mix and Auto Mix can't set the vocal level against the beat or polish them.",
      need: "Yes: the vocal is the most important part of the mix.",
      steps: ["In Cubase, add Mixology Link to each of them in the insert slot right under Voxology (after it, still above the fader divider line).", "Several at once: select the channels, hold Shift + Alt and pick Mixology Link in one empty slot (or use Q-Link). Pick a slot that is empty on all of them.", "Then run Analyze Mix again."],
      tracks: ["Lead Vox 1", "Lead Vox 1.5", "Lead Vox 2"] },
  ];
  const roleOf = (c) => (B.settings[c.hash] && B.settings[c.hash].role) || ROLE_OF[c.name] || "other";
  function fakeReport() {
    const linked = chans.filter((c) => c.link);
    const tracks = linked.map((c, i) => ({ hash: c.hash, name: c.name, role: roleOf(c), roleFrom: B.settings[c.hash] && B.settings[c.hash].role ? "you" : VOXOLOGY[c.name] ? "voxology" : i % 4 === 3 ? "sound" : "name",
      excluded: !!(B.settings[c.hash] && B.settings[c.hash].excluded), faderKnown: true, activity: 0.8, loudness: +(lawDb(c.volume) - 12 + (i % 3)).toFixed(1), peak: +(lawDb(c.volume) - 3 + (i === 0 ? 4 : 0)).toFixed(1), width: c.name === "Keys" ? 0.31 : 0.04 }));
    const sg = (id, kind, icon, title, text, need, steps, tracks) => ({ id, kind, icon, title, text, need, steps, tracks });
    const refHash = Object.keys(B.settings).find((h) => B.settings[h].reference);
    const refTrack = refHash && tracks.find((t) => String(t.hash) === String(refHash));
    if (refTrack) { refTrack.excluded = true; refTrack.reference = true; }
    // Two vocal tracks heard on their own (the preview uses Lead Vox and Adlibs), with your ears per track.
    for (const [name, ratio] of [["Lead Vox", -8.2], ["Adlibs", -11.4]]) {
      const t = tracks.find((x) => x.name === name);
      if (!t) continue;
      const own = B.vocalOwn[t.hash];
      Object.assign(t, { vocalRatio: ratio, vocalOwn: own !== undefined, vocalTarget: own !== undefined ? ratio + own : B.vocal != null ? -8.2 + B.vocal : -1 });
    }
    const bandsOf = (tilt) => Array.from({ length: 31 }, (_, b) => +(tilt(b)).toFixed(1));
    const mixBands = bandsOf((b) => 2.5 * Math.exp(-((b - 5) ** 2) / 6) + 1.8 * Math.exp(-((b - 12) ** 2) / 5) - 0.12 * (b - 15) - (b > 26 ? (b - 26) * 1.2 : 0));
    const reference = !refTrack ? { chosen: false } : {
      chosen: true, heard: true, hash: refTrack.hash, name: refTrack.name, loudness: -8.1, loudnessDiff: 4.7, width: 0.34, widthDiff: -0.06,
      bands: bandsOf((b) => 4 * Math.exp(-((b - 4) ** 2) / 5) - 0.1 * (b - 15) + (b > 25 ? 0.6 : 0)),
      regions: [
        { name: "Low end (40 - 125 Hz)", diff: -2.4, text: `Your mix has 2.4 dB less low end than '${refTrack.name}'.` },
        { name: "Low mids (200 - 500 Hz)", diff: 2.9, text: `Your mix has 2.9 dB more low mids than '${refTrack.name}'.` },
        { name: "Mids (630 Hz - 2 kHz)", diff: 0.6, text: `About the same as '${refTrack.name}'.` },
        { name: "Presence (2.5 - 5 kHz)", diff: -0.9, text: `About the same as '${refTrack.name}'.` },
        { name: "Air (8 - 16 kHz)", diff: -3.1, text: `Your mix has 3.1 dB less air than '${refTrack.name}'.` },
      ] };
    return {
      reference, mixWidth: 0.28, hasVocal: true, vocalRatio: -8.2, vocalFromYou: B.vocal != null, vocalTarget: B.vocal != null ? -8.2 + B.vocal : -1, styleVocalTarget: -2,
      seconds: B.an.seconds, style: (window.__mixStyle || "Hip Hop - Modern Clean"), mixLoudness: -12.8, mixPeak: -4.1, mixCorrelation: 0.62,
      unheard: chans.filter((c) => !c.link).map((c) => c.name).slice(0, 4), mixBands, targetBands: [], tracks,
      suggestions: [
        sg("kick-bass", "warn", "kick", "Kick and bass fight for the low end", "When they hit together, 72 % of their low end (40 - 160 Hz) sits in the same place. That makes the bottom muddy and the kick lose its punch.",
          "Yes, for most Hip Hop mixes: a clean low end is what makes it hit on big speakers and in the car.",
          ["Let each own a spot: the kick's punch around 60 - 100 Hz, the 808 / bass below 60 Hz (a small EQ dip in each where the other lives).", "Or duck the 808 for a moment each time the kick hits (sidechain compression on the 808, triggered by the kick)."], ["Kick", "808"]),
        { ...sg("vocal-pocket", "warn", "mic", "Instruments cover the vocal's words", "'Keys' and 'Snare' are nearly as loud as the vocal at 1.6 - 4 kHz while it sings: the range where words are understood.",
          "Yes, if lyrics get lost in busy parts.", ["Dip 'Keys' and 'Snare' 2 - 3 dB around 2 - 3 kHz (a medium EQ bell), or pan them a little off-centre.", "Vocal Pocket (left of the analyzer) makes these dips for you, in each track's Mixology Link."], ["Keys", "Snare"]),
          tool: "pocket", ...(B.pocketDone ? { done: true, doneWhat: "'Keys' Assist EQ, 'Snare' Assist EQ" } : {}) },
        { tool: "clean", fix: true, ...sg("highpass", "info", "lowcut", "Low rumble in tracks that don't need it", "'Adlibs' has a lot of energy in the lowest lows. It adds mud and fights the kick and bass without being heard as part of the sound.",
          "Usually yes: it's free headroom and a cleaner low end.", ["Put a low cut (high-pass) on it: about 80 - 100 Hz for vocals, 60 - 80 Hz for guitars, 40 - 50 Hz for keys and synths."], ["Adlibs"]) },
        { tool: "clean", limit: "Clean Up's mud dips are at their limit on 'Keys' and 'Pad' (vocals 4 dB, instruments 6 dB) and the mix still has 5.7 dB more 200 - 500 Hz than Hip Hop - Modern Clean. The rest is in those tracks' own sound: on a vocal, Voxology's Tone EQ (or a little more distance from the mic next time you record); on an instrument, AUTO on its EQ page, or a little less of it in the mix.",
          ...sg("mud", "warn", "freq", "Muddy low mids (200 - 500 Hz)", "The mix has 5.7 dB more 200 - 500 Hz than Hip Hop - Modern Clean usually does. Too much there sounds boxy and cloudy.",
          "Yes: it clouds everything else.", ["The most in that range: 'Keys' and 'Pad'.", "Dip them 2 - 3 dB around 300 Hz (a wide EQ bell), starting with the ones that aren't bass instruments."], ["Keys", "Pad"]) },
        sg("unheard", "info", "link", "5 channels without Mixology Link", "'Perc', 'Synth', 'Guitar' and 'FX' and 1 more play in your mix, but Mixology can't hear them one by one, so the advice below leaves them out.",
          "Only if those tracks matter for the balance (they usually do).", ["Insert Mixology Link on each of them, after their other plug-ins, then Analyze Mix again."], ["Perc", "Synth", "Guitar", "FX"]),
        Object.keys(B.vocalOwn).length
          ? sg("vocal-ok", "calm", "vox", "Vocal levels fit your settings", tracks.filter((t) => t.vocalRatio !== undefined).map((t) => `'${t.name}' sits ${Math.abs(t.vocalRatio).toFixed(1)} dB under the rest of the mix while it sings; you like it about ${Math.abs(t.vocalTarget).toFixed(1)} dB under it${t.vocalOwn ? " (this track's setting)" : ""}.`).join(" "), "No.", [], ["Lead Vox", "Adlibs"])
          : sg("vocal-ok", "calm", "vox", "Vocal level fits Hip Hop - Modern Clean", "While it sings, the vocal sits +1.4 dB against the rest of the mix.", "No.", [], ["Lead Vox", "Adlibs"]),
      ],
    };
  }
  const t0 = performance.now();
  const stamp = () => { const ms = Math.round(performance.now() - t0); const s = Math.floor(ms / 1000); return `${String(Math.floor(s / 60) % 60).padStart(2, "0")}:${String(s % 60).padStart(2, "0")}.${String(ms % 1000).padStart(3, "0")}`; };
  const log = (t) => { B.log.push(stamp() + "  " + t); if (B.log.length > 200) B.log.shift(); B.version++; };
  log("MIDI ports open (browser preview). Waiting for the Mixology Bridge script in Cubase...");
  log("Connected to Cubase (Mixology Bridge script v3, 12 channels per bank).");
  const inSlot = (i) => chans[B.offset + i];
  const isChanged = (c) => { const r = B.restore[c.hash]; return !!r && (Math.abs(r.v - c.volume) > 1e-4 || Math.abs(r.p - c.pan) > 1e-4 || r.m !== c.mute || r.s !== c.solo); };
  const state = (withLog) => {
    const slots = Array.from({ length: 12 }, (_, i) => {
      const c = inSlot(i);
      if (!c) return { present: false, title: "", hash: 0 };
      const set = B.settings[c.hash] || {};
      return { role: roleOf(c), roleSet: !!set.role, excluded: !!set.excluded, musicBus: !!set.musicBus, present: true, title: c.name, hash: c.hash, hasVolume: true, volume: c.volume, volumeText: text(c.volume), volumeDb: lawDb(c.volume), hasPan: true, pan: c.pan, panText: panText(c.pan),
        mute: c.mute, solo: c.solo, read: c.read, write: c.write, colour: c.colour, protected: c.protected, duplicate: false, changed: isChanged(c),
        linkStatus: c.link ? "matched" : "none", trim: c.trim, linkAudio: true, stereoPanner: c.name === "Keys", voxology: VOXOLOGY[c.name] };
    });
    return {
      enabled: true, link: "connected", portProblem: "", script: 3, via: ["logic", "cakewalk"].includes(MOCK_DAW.key) ? "mcu" : "script", toCubase: "Mixology to Cubase", fromCubase: "Cubase to Mixology", slots,
      changedCount: chans.filter(isChanged).length, restorePoints: Object.keys(B.restore).length, scanning: B.an.state === "reading",
      analysis: { state: B.an.state, seconds: B.an.seconds, enough: 20, max: 60, playing: B.an.playing, heard: chans.filter((c) => c.link).length, report: B.an.report, analyzed: B.an.analyzed || 0, fromProject: !!B.an.fromProject, auto: { ...B.an.auto, seconds: Math.floor(B.an.auto.seconds), pause: !B.an.auto.on ? "off" : B.an.playing ? "" : "stopped" } },
      apply: { ...B.apply },
      linksSeen: chans.filter((c) => c.link).length, linksPaired: slots.filter((s) => s.linkStatus === "matched").length, linksShared: true,
      setup: SETUP_DEMO ? SETUP : [], history: hState(), auto: { ...B.auto },
      channelNames: B.channelsRead ? chans.map((c) => c.name) : [], viewOffset: B.channelsRead ? B.offset : -1,
      lastMove: B.lastMove, lawPoints: 37, marks: [6, 0, -6, -12, -24, -36, -48].map((db) => ({ db, pos: toNorm(db) })),
      logVersion: B.log.length, log: withLog ? B.log.slice() : undefined,
      linked: B.linked && B.linked.serial !== B.linkedSeen ? { ...B.linked } : undefined,
    };
  };
  // The undo history (a few demo steps; going back and forward only flips them here).
  if (REOPENED_DEMO) Object.assign(B.an, { state: "done", report: fakeReport(), analyzed: Date.now() - 26 * 3600 * 1000, fromProject: true });
  const H = { version: 1, steps: [] };
  {
    const t0 = Date.now() - 9 * 60 * 1000;
    const demo = [
      ["Auto Mix", "9 faders, 3 pans and processing on 4 tracks", ["'Kick' fader \u22125.0 \u2192 \u22123.2 dB", "'808' fader \u22126.1 \u2192 \u22124.0 dB", "'Lead Vox' Comp Threshold \u221218.0 dB \u2192 \u221222.0 dB"]],
      ["Preset 'Kick: Punch' on 'Kick'", "'Kick': 9 controls", ["'Kick' EQ on", "'Kick' EQ 1 Gain 0.0 dB \u2192 +3.0 dB"]],
      ["EQ on 'Lead Vox'", "'Lead Vox' EQ 3 Gain +1.0 dB \u2192 +2.5 dB", ["'Lead Vox' EQ 3 Gain +1.0 dB \u2192 +2.5 dB"]],
      ["Fader 'Hats'", "'Hats' fader \u22128.0 \u2192 \u221210.5 dB", ["'Hats' fader \u22128.0 \u2192 \u221210.5 dB"]],
    ];
    // The first two came back with the project (yesterday's session).
    demo.forEach(([what, summary, lines], i) => H.steps.push({ id: i + 1, time: i < 2 ? t0 - 26 * 3600 * 1000 + i * 130000 : t0 + i * 130000, what, summary, lines, undone: false, pending: false }));
  }
  const hCurrent = () => { const done = H.steps.filter((s) => !s.undone); return done.length ? done[done.length - 1].id : 0; };
  const hList = () => ({ steps: H.steps.map((s) => ({ ...s })), current: hCurrent(), version: H.version, busy: false, fromProject: 2 });
  const hState = () => {
    const done = H.steps.filter((s) => !s.undone), undone = H.steps.filter((s) => s.undone);
    return { version: H.version, count: H.steps.length, canUndo: done.length > 0, canRedo: undone.length > 0,
      undoWhat: done.length ? done[done.length - 1].what : "", redoWhat: undone.length ? undone[0].what : "", busy: false };
  };
  // --- AUTO on the processing pages: one track, one page. 'Snare' wasn't heard by Analyze Mix (it listens first). ---
  const NO_SPACE = { rev_on: 0, dly_on: 0, cho_on: 0, pha_on: 0, hall_on: 0, room_on: 0, spx_on: 0 };
  const AUTO = {
    eq: {
      Keys: { line: (st) => `AUTO: cut mud at 315 Hz (-2.5 dB) and opened the top (+2.0 dB air): 'Keys' sounded muddy and dull for ${st}`,
        set: { eq_on: 1, eq2_type: 0, eq2_freq: 315, eq2_q: 1.4, eq2_gain: -2.5, eq6_type: 2, eq6_freq: 10000, eq6_q: 0.7, eq6_gain: 2 } },
      Hats: { line: () => "AUTO: softened a harsh peak at 5 kHz (-3.0 dB): 'Hats' sounded harsh", set: { eq_on: 1, eq4_type: 0, eq4_freq: 5000, eq4_q: 2, eq4_gain: -3 } },
      Adlibs: { line: () => "AUTO: added a low cut at 100 Hz: 'Adlibs' had rumble below 100 Hz", set: { eq_on: 1, eq1_type: 3, eq1_freq: 100, eq1_q: 0.7 } },
      Snare: { line: (st) => `AUTO: brought out its crack (+2.0 dB at 3.5 kHz): 'Snare' sounded dull for ${st}`, set: { eq_on: 1, eq4_type: 0, eq4_freq: 3500, eq4_q: 1, eq4_gain: 2 } },
      "Lead Vox": { nothing: "'Lead Vox': Voxology's Tone EQ shapes this vocal, so Mixology leaves its EQ to Voxology (make tone changes there). Nothing to change." },
    },
    dynamics: {
      "808": { line: () => "AUTO: added a gentle compressor (4:1 from -9.0 dB): '808' swung 9 dB in level", set: { comp_on: 1, comp_thr: -9, comp_ratio: 4, comp_att: 25, comp_rel: 150, comp_makeup: 2, comp_knee: 0 } },
      Keys: { line: () => "AUTO: added a gentle compressor (2.5:1 from -14.0 dB): 'Keys' swung 10 dB in level", set: { comp_on: 1, comp_thr: -14, comp_ratio: 2.5, comp_att: 15, comp_rel: 140, comp_makeup: 1.5, comp_knee: 0 } },
      Kick: { line: () => "AUTO: brought back the front of each hit (Attack +25 %): 'Kick' sounded squashed", set: { trans_on: 1, trans_attack: 25, trans_sustain: 0, trans_speed: 10, trans_out: 0, trans_mix: 100, trans_focus: 0 } },
      Snare: { line: () => "AUTO: added a gate between hits: 'Snare' had noise between its hits", set: { gate_on: 1, gate_mode: 0, gate_thr: -58, gate_range: 18, gate_att: 0.5, gate_hold: 40, gate_rel: 120 } },
      "Lead Vox": { nothing: "'Lead Vox': Voxology compresses it already (about 4 dB lately), so Mixology adds no second compressor. Nothing to change." },
    },
    space: {
      Keys: { line: (st) => `AUTO: gave it a small room (8 % mix): 'Keys' was dry for ${st}`,
        set: Object.assign({}, NO_SPACE, { sp_on: 1, room_on: 1, sp_type: 5, sp_route: 0, sp_lowcut: 250, sp_highcut: 9000, room_pre: 6, room_decay: 0.6, room_size: 40, room_late: 55, room_mix: 8 }) },
      Snare: { line: (st) => `AUTO: gave it a short plate (6 % mix): 'Snare' was dry for ${st}`,
        set: Object.assign({}, NO_SPACE, { sp_on: 1, rev_on: 1, sp_type: 0, sp_route: 0, sp_lowcut: 250, sp_highcut: 9000, rev_pre: 15, rev_decay: 0.9, rev_damp: 7000, rev_width: 100, rev_mix: 6 }) },
      Kick: { nothing: "'Kick': a kick stays dry: reverb blurs its punch and muddies the low end. Nothing to change." },
      "808": { nothing: "'808': the bass / 808 stays dry: reverb on the low end turns it to mud. Nothing to change." },
      Hats: { nothing: "'Hats': hats stay dry: reverb on them washes the groove out. Nothing to change." },
      "Lead Vox": { nothing: "'Lead Vox' has Voxology's reverb: Mixology adds no second reverb. Nothing to change." },
      Adlibs: { nothing: "'Adlibs' has its own Space already (delay): Mixology leaves it. Nothing to change." },
    },
    tone: {
      Keys: { line: (st) => `AUTO: took some boom out (Warmth -1.5 dB): 'Keys' sounded boomy for ${st}`, set: { tb_on: 1, tb_warmth: -1.5, tb_presence: 0, tb_air: 0, tb_glue: 0, tb_punch: 0 } },
      Snare: { nothing: "'Snare' already fits: nothing to change." },
      Kick: { nothing: "'Kick': a kick's tone is its EQ (weight and click) and its Transient: Tone Balance has nothing to add. Nothing to change." },
      "808": { nothing: "'808': a bass's tone is its notes: Tone Balance has nothing to add. Nothing to change." },
      "Lead Vox": { nothing: "'Lead Vox': Voxology's Tone EQ shapes this vocal, so Mixology leaves its tone to Voxology. Nothing to change." },
    },
    stereo: {
      Kick: { line: () => "AUTO: put its low end in the middle: 'Kick' had its lows spread wide", set: { st_on: 1, st_low: 0, st_lowx: 150 } },
      Keys: { line: () => "AUTO: opened it a little wider (125 %): 'Keys' sounded narrow", set: { st_on: 1, st_width: 125, st_low: 80, st_mid: 100, st_high: 100 } },
      "808": { nothing: "'808' is mono: widening can't open it. Use Stereo Architect (Overview) to place it. Nothing to change." },
      "Lead Vox": { nothing: "'Lead Vox' is mono: widening can't open it. Use Stereo Architect (Overview) to place it. Nothing to change." },
    },
  };
  const PAGE_NAMES = { eq: "EQ", dynamics: "Dynamics", space: "Space", tone: "Tone", stereo: "Stereo" };
  const autoUndos = {};
  const autoSet = (fields) => { Object.assign(B.auto, fields); B.auto.seq++; B.version++; return { ok: true, auto: { ...B.auto } }; };
  function autoApply(page, c) {
    const st = window.__mixStyle || "Hip Hop - Modern Clean";
    const a = (AUTO[page] || {})[c.name];
    if (!a || a.nothing) return autoSet({ state: "nothing", line: a ? a.nothing : `'${c.name}' already fits: nothing to change.`, step: 0 });
    const key = "link:" + chans.indexOf(c) + ":1", v = P.values[key], ix = P.spec.PROC_INDEX;
    const before = {};
    for (const id of Object.keys(a.set)) before[id] = v[ix[id]];
    procSet(key, a.set);
    const id = Math.max(0, ...H.steps.map((x) => x.id)) + 1;
    const what = `AUTO ${PAGE_NAMES[page]} on '${c.name}'`;
    H.steps = H.steps.filter((x) => !x.undone);
    H.steps.push({ id, time: Date.now(), what, summary: `'${c.name}': ${Object.keys(a.set).length} controls`, lines: Object.entries(a.set).map(([k, x]) => `'${c.name}' ${k} ${before[k]} \u2192 ${x}`), undone: false, pending: false });
    H.version++;
    autoUndos[id] = { key, before, what, page, hash: c.hash, name: c.name };
    return autoSet({ state: "applied", line: a.line(st), step: id });
  }
  function autoCommand(arg) {
    const page = arg && arg.page, c = chans.find((x) => x.hash === Number(arg && arg.hash) && x.link);
    if (B.auto.state === "listening") {
      const same = B.auto.page === page && B.auto.hash === Number(arg.hash);
      const who = B.auto.name;
      B.auto.state = "idle";
      if (same) return autoSet({ state: "stopped", line: `AUTO stopped listening to '${who}': nothing changed.`, heard: 0 });
    }
    Object.assign(B.auto, { page, hash: c ? c.hash : 0, name: c ? c.name : "", heard: 0, step: 0 });
    if (!c) return autoSet({ state: "refused", line: "Pick a track: AUTO works on one track at a time (Auto Mix on the Overview does the whole mix)." });
    if (!B.an.report) return autoSet({ state: "refused", line: "Press Analyze Mix first and play the song: AUTO works from what it hears." });
    if (c.name === "Snare" && !B.autoHeard) return autoSet({ state: "listening", line: "Play a part where 'Snare' plays: AUTO is listening (0 of 8 s)", playing: B.an.playing !== false });
    return autoApply(page, c);
  }
  function autoTick() {
    if (B.auto.state !== "listening" || B.an.playing === false) return;
    const was = Math.floor(B.auto.heard);
    B.auto.heard += 1 / 30;
    if (Math.floor(B.auto.heard) === was) return;
    B.auto.line = `Play a part where '${B.auto.name}' plays: AUTO is listening (${Math.floor(B.auto.heard)} of 8 s)`;
    B.version++;
    if (B.auto.heard >= 8) { B.autoHeard = true; autoApply(B.auto.page, chans.find((x) => x.hash === B.auto.hash)); }
  }
  function autoUndo(step) {
    const u = autoUndos[step], s = H.steps.find((x) => x.id === step);
    if (!u || !s) return { ok: false, message: "That AUTO isn't in the History any more." };
    if (s.undone) return { ok: false, message: "That AUTO is undone already (History, top bar)." };
    procSet(u.key, u.before);
    const newest = H.steps.filter((x) => !x.undone).pop();
    if (newest && newest.id === step) { s.undone = true; H.version++; }
    else { H.steps.push({ id: Math.max(...H.steps.map((x) => x.id)) + 1, time: Date.now(), what: "Undo " + u.what, summary: "", lines: [], undone: false, pending: false }); H.version++; }
    delete autoUndos[step];
    Object.assign(B.auto, { page: u.page, hash: u.hash, name: u.name, heard: 0 });
    return Object.assign(autoSet({ state: "undone", line: `Undone: ${u.what}. Everything it changed is back.`, step: 0 }), { info: `Undo: ${u.what}.` });
  }

  const hMove = (id) => {
    const at = id === 0 ? 0 : H.steps.findIndex((s) => s.id === id) + 1;
    if (at < 0 || (id !== 0 && at === 0)) return { ok: false, message: "That step isn't there any more." };
    H.steps.forEach((s, i) => { s.undone = i >= at; });
    H.version++;
    B.version++;
    return { ok: true, info: id === 0 ? "Back to the start." : `Back to: ${H.steps[at - 1].what}.`, history: hList() };
  };

  const snap = (c) => { if (!B.restore[c.hash]) { B.restore[c.hash] = { v: c.volume, p: c.pan, m: c.mute, s: c.solo }; log(`Restore point saved for '${c.name}': ${text(c.volume)} dB, pan ${panText(c.pan)}.`); } };
  function command(name, arg) {
    const fail = (message) => ({ ok: false, message });
    const value = arg && typeof arg === "object" ? arg.value : arg;
    if (name === "bank") {
      B.offset = value === 0 ? 0 : value === 1 ? Math.max(0, B.offset - 12) : value === 2 ? Math.min(chans.length - 1, B.offset + 12) : value === 3 ? Math.max(0, B.offset - 1) : Math.min(chans.length - 1, B.offset + 1);
      log("Bank: " + ["reset", "previous bank", "next bank", "shift left", "shift right"][value] + ".");
      return { ok: true };
    }
    if (name === "history") return { ok: true, history: hList() };
    if (name === "auto") return autoCommand(arg);
    if (name === "autoUndo") return autoUndo(Number(value));
    if (name === "historyTo") return hMove(value || 0);
    if (name === "historyUndo") { const done = H.steps.filter((s) => !s.undone); return done.length ? hMove(done.length > 1 ? done[done.length - 2].id : 0) : { ok: false, message: "Nothing to undo." }; }
    if (name === "historyRedo") { const u = H.steps.find((s) => s.undone); return u ? hMove(u.id) : { ok: false, message: "Nothing to redo." }; }
    if (name === "bankTo") { B.offset = Math.max(0, Math.min(Math.max(0, chans.length - 12), Math.round(value))); log(`Bank: showing channel ${B.offset + 1} first.`); return { ok: true }; }
    if (name === "readChannels") { B.channelsRead = true; B.version++; return { ok: true }; }
    if (name === "refresh" || name === "reconnect") { B.version++; return { ok: true }; }
    if (name === "linkedSeen") { B.linkedSeen = value; return { ok: true }; }
    if (name === "copyLog") { try { navigator.clipboard.writeText(B.log.join("\n")); } catch (e) { /* preview */ } return { ok: true }; }
    if (name === "analyze") {
      window.__mixStyle = value && value.name;
      B.an.state = "reading"; B.an.seconds = 0; B.version++;
      setTimeout(() => { B.an.state = "listening"; B.version++; }, 1200);
      return { ok: true };
    }
    if (name === "autoStyle") return { ok: true };
    if (name === "autoAnalyze") { B.an.auto = { on: !!value, pause: "", seconds: 0, checked: 0, updated: 0 }; B.version++; return { ok: true, info: value && !B.an.report ? "Auto Analyze is on: press play and it listens by itself." : undefined }; }
    if (name === "analyzeFinish") { if (B.an.seconds < 1) return fail("Nothing heard yet: press play in Cubase."); B.an.state = "done"; B.an.report = fakeReport(); B.version++; return { ok: true }; }
    if (name === "analyzeCancel") { B.an.state = B.an.report ? "done" : "idle"; B.version++; return { ok: true }; }
    if (name === "plan") {
      const titles = { auto: "Auto Mix", balance: "Balance", clean: "Clean Up", pocket: "Vocal Pocket", stereo: "Stereo Architect", polish: "Polish" };
      const title = titles[value] || "Auto Mix";
      B.planId++;
      if (!B.an.report) return { ok: true, plan: { id: B.planId, tool: value, title, valid: false, summary: `Press Analyze Mix first and play the song for 20 - 60 seconds: ${title} works from what it hears.`, notes: [], changes: [] } };
      const ch = (n) => chans.find((c) => c.name === n);
      const lvl = (n, d, why, big) => { const f = lawDb(ch(n).volume); return { hash: ch(n).hash, name: n, role: roleOf(ch(n)), kind: "level", from: +f.toFixed(1), to: +(f + Math.max(-6, Math.min(6, d))).toFixed(1), wanted: +(f + d).toFixed(1), big: !!big, hz: 0, why }; };
      const pan = (n, to, why) => ({ hash: ch(n).hash, name: n, role: roleOf(ch(n)), kind: "pan", from: Math.round((ch(n).pan - 0.5) * 200), to, wanted: to, big: false, hz: 0, why });
      const eq = (n, kind, from, to, hz, why) => ({ hash: ch(n).hash, name: n, role: roleOf(ch(n)), kind, from, to, wanted: to, big: false, hz, why });
      const proc = (n, kind, fromText, toText, why) => ({ hash: ch(n).hash, name: n, role: roleOf(ch(n)), kind, from: 0, to: 0, wanted: 0, big: false, hz: 0, why, fromText, toText, fullMix: false });
      const parts = {
        balance: [lvl("Hats", -3.4, "the hats sit 4.4 dB louder against the rest of the beat than Hip Hop - Modern Clean usually has"),
          lvl("Kick", -1.5, "makes room for the vocal"), lvl("808", -1.5, "makes room for the vocal"), lvl("Snare", -1.5, "makes room for the vocal"),
          lvl("Adlibs", 1.5, "follows the lead vocal")],
        stereo: [pan("Hats", 15, "the mix leans left by 1.9 dB: this evens it out"), pan("Keys", -45, "pairs with 'Synth' (a double: Mixology heard them play together): one left, one right sounds wide and keeps the middle free for the vocal")],
        clean: [eq("Adlibs", "lowcut", 0, 100, 100, "41% of its energy is below 100 Hz, where it only muddies the kick and bass"),
          eq("Keys", "mud", 0, -2.5, 315, "the mix has 3.6 dB more 200 - 500 Hz than Hip Hop - Modern Clean usually does; this is one of the tracks carrying it")],
        pocket: [eq("Keys", "pocket", 0, -3, 2500, "at 1.6 - 4 kHz it is only 2.1 dB under the vocal while it sings: close enough to cover its words"),
          { ...eq("Snare", "pocket", -2, -4.5, 3150, "at 1.6 - 4 kHz it is only 1.2 dB under the vocal while it sings: close enough to cover its words (with the 2.0 dB dip it already has: a deeper one)"), fromHz: 3150 }],
        polish: [
          proc("Lead Vox", "eq", "Flat", "+2.0 dB at 3.5 kHz", "the vocal is dull: its presence (2 - 5 kHz) is 4.2 dB under its body; a little lift makes every word clear"),
          proc("Lead Vox", "eq", "Flat", "+1.5 dB at 10 kHz (shelf)", "the vocal has little air (8 - 12 kHz is 8.1 dB under its presence): a gentle shelf opens it up"),
          proc("Lead Vox", "comp", "Off", "3:1 from −12.0 dB", "its level swings 10 dB between quiet and loud lines: a compressor (about 4 dB on the loud parts) keeps every word in front"),
          proc("808", "width", "Lows 34 % on the sides", "Lows in the middle", "its low end is spread in stereo: in the middle it hits harder and stays solid in mono and on club systems"),
          proc("FX 1-Vox Verb", "space", "Off", "Vocal Plate, 100 % wet", "the lead vocal's reverb: a vocal plate (1.4 s) on this FX channel, ducking 6 dB under 'Lead Vox' so the words stay clear"),
          proc("Adlibs", "space", "Dry", "Ping-pong 1/8, mix 15 %", "ad-libs that echo left and right on the beat fill the gaps around the lead without covering it"),
          Object.assign(proc("Lead Vox", "tone", "Air +0.0 dB", "Air +1.5 dB", "against Hip Hop - Modern Clean's tone your mix is short of air (3.1 dB): a gentle Tone Balance on the whole mix (before Masterology)"), { name: "Full Mix", role: "other", hash: 0, fullMix: true }),
        ],
      };
      const changes = value === "auto" ? [...parts.balance, ...parts.stereo, ...parts.clean, ...parts.pocket, ...parts.polish] : parts[value] || [];
      const notes = ["'Lead Vox': protected (padlock), so it stays where it is (it would have moved +1.5 dB)."];
      if (value === "auto" || value === "clean" || value === "pocket") notes.push("'Synth' has no Mixology Link Mixology can reach: vocal pocket skipped.");
      if (value === "auto" || value === "polish") notes.push("Send 'Lead Vox' to 'FX 1-Vox Verb' ({daw:sendHow}): Mixology can't add sends.");
      const first = value === "auto" || value === "balance" ? ["Voxology says 'Lead Vox' was recorded too hot (it reaches +0.2 dB coming in, over the top of the meter; 29 spots clipped while it was recorded). Lower its clip gain first, until its loudest words peak around -6 dB. In {daw}: {daw:clipGain}. Then press AUTO-EDIT in Voxology again (its settings follow the level) and let Analyze Mix hear it again (Auto Analyze does it by itself): these moves are worked out from how loud it is now."] : [];
      // ?hotvox: four vocal tracks too hot (the box folds to one line)
      if (first.length && /[?&]hotvox/.test(location.search))
        for (const n of ["Verse Rap (D)", "Chorus Rap", "Chorus Rap (D)"]) first.push(first[0].replace("'Lead Vox'", `'Vox- ${n}'`));
      // Make Room: one gain on the whole mix, the Full Mix's Final Output (what's already there counts).
      const room = P.spec ? (() => { const v = P.values.mix, ix = P.spec.PROC_INDEX; return v[ix.chain_on] > 0.5 && v[ix.fin_on] > 0.5 ? v[ix.fin_out] : 0; })() : 0;
      const roomTo = Math.max(-24, +(-6 - 6.8).toFixed(1)), roomDb = +(roomTo - room).toFixed(1);
      const hd = (value === "auto" || value === "balance") && roomDb <= -0.5 ? { headroomDb: roomDb, headroomFrom: room, headroomTo: roomTo,
        headroomWhy: `Your mix peaks at about ${(6.8 + room).toFixed(1).replace(/^(?!-)/, "+")} dB (after Mixology's own processing). Masterology works best with peaks around -6 (and under -3): Mixology's Final Output on the Full Mix goes ${room ? `from ${room.toFixed(1)} dB ` : ""}to ${roomTo.toFixed(1)} dB, one gain on the whole mix, so every track, FX return and group goes down together and the balance stays exactly as it is${room ? "." : " (Final Touch switches on; its width, air and glue stay neutral)."} The mix plays ${(-roomDb).toFixed(1)} dB quieter until Masterology brings it back: run Auto-Master in Masterology afterwards (again, if it already ran).` }
        : { headroomDb: 0, headroomWhy: "" };
      const busSet = Object.values(B.settings).some((x) => x && x.musicBus);
      B.plan = { ...hd, groupHints: (value === "auto" || value === "balance") && !busSet ? ["Pad"] : [], id: B.planId, tool: value, title, valid: true, summary: `${changes.length} changes for ${window.__mixStyle || "Hip Hop - Modern Clean"}: levels: the hats -3.4 dB, the kick -1.5 dB; pans: 2 tracks; 1 low cut, 1 mud dip; 2 pocket dips.`, notes, first, changes };
      return { ok: true, plan: B.plan };
    }
    if (name === "fixPoint") return { ok: true, info: `Done: the change for '${arg && arg.id}' is in. Play the song for about 20 seconds so Mixology hears it (the point goes when it's fixed); undo it in the History.` };
    if (name === "fixPhase") return { ok: true, info: `Done: ${(arg && arg.tracks || []).map((n) => `'${n}'`).join(" and ")} plays with both sides together now. Check it on the Stereo page with MONO CHECK; undo it in the History if it sounds odd in stereo. Analyze Mix again (or let Auto Analyze hear it) and the point goes.` };
    if (name === "fixHot") return { ok: true, info: "Done: each Voxology whose vocal came in too hot turned its Input down to about -6 dB peaks and moved its gate, Rider, Compressor and Saturation with it, so it sounds the same, only at a normal level. Play the song for about 20 seconds so Mixology hears the new levels, then open this tool again." };
    if (name === "vocalTaste" && arg && arg.hash) {
      if (!B.an.report) return fail("Analyze Mix first (with the vocal singing): then Mixology knows where your vocal sits now.");
      const t = B.an.report.tracks.find((x) => x.hash === arg.hash);
      if (value === "style") delete B.vocalOwn[arg.hash]; else B.vocalOwn[arg.hash] = { right: 0, louder: 2.5, quieter: -2.5 }[value];
      B.an.report = fakeReport();
      B.version++;
      return { ok: true, info: value === "style" ? `'${t.name}' follows the whole vocal's setting again.` : value === "right" ? `Got it: Mixology keeps '${t.name}' where it is (saved with the project).` : `Got it: Balance and Auto Mix now aim for '${t.name}' 2.5 dB ${value === "louder" ? "higher" : "lower"} than now (saved with the project).` };
    }
    if (name === "vocalTaste") {
      if (!B.an.report) return fail("Analyze Mix first (with the vocal singing): then Mixology knows where your vocal sits now.");
      B.vocal = value === "style" ? null : { right: 0, louder: 2.5, quieter: -2.5 }[value];
      B.an.report = fakeReport();
      B.version++;
      return { ok: true, info: value === "style" ? "Mixology aims for the style's usual vocal level again." : value === "right" ? "Got it: Mixology keeps your vocal where it is (saved with the project)." : `Got it: Balance and Auto Mix now aim for the vocal 2.5 dB ${value === "louder" ? "higher" : "lower"} than now (saved with the project).` };
    }
    if (name === "planApply") {
      if (!B.plan || arg.id !== B.plan.id) return fail("That plan is out of date: open it again.");
      const picked = (arg.picked || []).map((i) => B.plan.changes[i]).filter(Boolean);
      if (!picked.length && !arg.headroom) return fail("Tick at least one change.");
      if (picked.some((c) => c.kind === "pocket") && B.an.report) { B.pocketDone = true; B.an.report = fakeReport(); }   // the point is done now
      if (arg.headroom && B.plan.headroomDb < 0) procSet("mix", B.plan.headroomFrom ? { fin_out: B.plan.headroomTo } : { fin_on: 1, fin_width: 100, fin_air: 0, fin_glue: 0, fin_out: B.plan.headroomTo });
      const before = chans.map((c) => ({ c, v: c.volume, p: c.pan }));
      Object.assign(B.apply, { active: true, what: B.plan.title, done: 0, total: new Set(picked.filter((c) => c.kind === "level" || c.kind === "pan").map((c) => c.name)).size, skipped: 0, notes: [], canUndo: false, undoWhat: B.plan.title });
      B.version++;
      let k = 0;
      const tick = setInterval(() => {
        const c = picked[k++];
        if (c) {
          const t = chans.find((x) => x.hash === c.hash);
          if (c.kind === "level") { snap(t); t.volume = toNorm(arg.allowBig ? c.wanted : c.to); }
          if (c.kind === "pan") { snap(t); t.pan = (c.to + 100) / 200; }
          B.apply.done = Math.min(B.apply.total, B.apply.done + 1);
          B.version++;
          return;
        }
        clearInterval(tick);
        if (LINKED_DEMO && picked.some((c) => c.kind === "level")) {   // Kick, Snare and Hats move together: stopped, put back
          for (const u of before) { u.c.volume = u.v; u.c.pan = u.p; }
          B.linked = { serial: ((B.linked && B.linked.serial) || 0) + 1, names: ["Kick", "Snare", "Hats"], stopped: B.plan.title, putBack: 3, puttingBack: false };
          Object.assign(B.apply, { active: false, message: `Put back what ${B.plan.title} had moved (3 channels): faders move together in Cubase.`, serial: B.apply.serial + 1, canUndo: false });
          log("Faders move together in Cubase: 'Kick', 'Snare' and 'Hats' (when Mixology moves one, Cubase moves the others too: linked or selected together).");
          return;
        }
        Object.assign(B.apply, { active: false, message: `${B.plan.title}: changed ${B.apply.total} channels.`, serial: B.apply.serial + 1, canUndo: true });
        B.undo = before;
        log(B.apply.message);
      }, 250);
      return { ok: true, info: `${B.plan.title}: moving channels in Cubase, Assist EQ on tracks.` };
    }
    if (name === "planUndo") {
      if (!B.undo) return fail("Nothing to undo.");
      for (const u of B.undo) { u.c.volume = u.v; u.c.pan = u.p; }
      B.undo = null;
      Object.assign(B.apply, { canUndo: false, message: "Undo done.", serial: B.apply.serial + 1 });
      B.version++;
      return { ok: true, info: "Undoing: everything it changed goes back.", undo: { bridge: false } };
    }
    if (name === "setReference") {
      for (const h of Object.keys(B.settings)) if (B.settings[h]) B.settings[h].reference = false;
      if (value) (B.settings[arg.hash] = B.settings[arg.hash] || {}).reference = true;
      B.apply.hearingReference = false;
      if (B.an.report) B.an.report = fakeReport();
      B.version++;
      return { ok: true };
    }
    if (name === "refListen") {
      if (!B.an.report || !B.an.report.reference.chosen) return fail("Choose your reference song first.");
      B.apply.hearingReference = value === "ref";
      B.version++;
      return { ok: true, info: value === "ref" ? `Playing '${B.an.report.reference.name}' alone, matched to your mix's loudness (its Trim: -4.7 dB).` : "Back to your mix." };
    }
    if (name === "setMusicBus") {
      for (const h of Object.keys(B.settings)) if (B.settings[h]) B.settings[h].musicBus = false;
      const target = arg.hash || (chans.find((c) => c.name === arg.name) || {}).hash;
      if (value && target) (B.settings[target] = B.settings[target] || {}).musicBus = true;
      B.version++;
      return { ok: true, info: value ? "Got it: the music plays through this group. Mixology moves the music on its fader, and never counts it as extra music." : "This channel is no longer the music group." };
    }
    if (name === "setRole" || name === "setExcluded") {
      const set = (B.settings[arg.hash] = B.settings[arg.hash] || {});
      if (name === "setRole") set.role = value || undefined; else set.excluded = !!value;
      if (B.an.report) B.an.report = fakeReport();
      B.version++;
      return { ok: true };
    }
    if (name === "forget") { B.restore = {}; log("Restore points cleared: the mix as it is now is the new starting point."); return { ok: true }; }
    if (name === "restoreAll") {
      let n = 0;
      for (const c of chans) if (isChanged(c) && !c.protected) { const r = B.restore[c.hash]; c.volume = r.v; c.pan = r.p; c.mute = r.m; c.solo = r.s; n++; }
      const msg = n ? `Restored ${n} channel${n === 1 ? "" : "s"}.` : "Everything Mixology changed is already back how it was.";
      log(msg);
      return { ok: true, info: msg };
    }
    const c = inSlot(arg.slot);
    if (!c) return fail("That strip is empty.");
    if (c.hash !== arg.hash) return fail(`That strip now shows '${c.name}' (the bank or the track order changed). Nothing was moved.`);
    if (name === "protect") { c.protected = !!value; log(value ? `Protected '${c.name}': Mixology won't move it.` : `'${c.name}' is no longer protected.`); return { ok: true }; }
    if (name === "faderEnd") { log(`Fader dragged in Mixology: '${c.name}' now shows ${text(c.volume)} dB`); return { ok: true }; }
    if (c.protected) return fail(`'${c.name}' is protected (padlock). Click the padlock to let Mixology move it.`);
    if (c.write) return fail(`'${c.name}' is writing automation (W is on). Switch W off first.`);
    if (name === "restore") { const r = B.restore[c.hash]; if (!r) return fail(`Mixology hasn't changed '${c.name}'.`); c.volume = r.v; c.pan = r.p; c.mute = r.m; c.solo = r.s; B.lastMove = `Restored '${c.name}': Cubase shows ${text(c.volume)} dB`; log(B.lastMove); return { ok: true }; }
    if (name === "trim") { c.trim = value; return { ok: true }; }
    snap(c);
    let warning = "";
    if (c.read && !c.warned) { c.warned = true; warning = `'${c.name}' has automation Read (R) on: if it has volume automation, playback will move the fader back.`; }
    if (name === "setDb" || name === "minusInf") { const db = name === "minusInf" ? -1000 : Math.min(6, value); c.volume = db <= -144 ? 0 : toNorm(db); B.lastMove = `Set '${c.name}' to ${db <= -144 ? "-inf" : (db >= 0 ? "+" : "") + db.toFixed(2)} dB (Cubase shows ${text(c.volume)})`; log(B.lastMove); }
    else if (name === "nudge") { const d = lawDb(c.volume) + value; c.volume = toNorm(d); B.lastMove = `Set '${c.name}' to ${d.toFixed(2)} dB`; }
    else if (name === "fader") { c.volume = Math.max(0, Math.min(1, value)); }
    else if (name === "pan") { c.pan = value; }
    else if (name === "mute") { c.mute = !!value; log(`${value ? "Muting" : "Unmuting"} '${c.name}'.`); }
    else if (name === "solo") { c.solo = !!value; log(`${value ? "Soloing" : "Unsoloing"} '${c.name}'.`); }
    B.version++;
    return { ok: true, warning };
  }

  // --- JUCE backend stand-in ------------------------------------------------------------------
  const demoUi = { page: "overview", values: {} };
  window.__JUCE__ = {
    initialisationData: {
      __juce__platform: [], __juce__registeredGlobalEventIds: [], __juce__sliders: [], __juce__toggles: [], __juce__comboBoxes: [],
      __juce__functions: ["pickDaw", "pickStyle", "bridgeCommand", "getBridgeState", "getSettings", "setSetting", "setUiState", "setPage", "procTarget", "procSet", "setMonoListen", "spaceDuck",
        "presetList", "presetApply", "presetSave", "presetDelete", "presetUndo", "getRack", "getRackTheme", "setRackTheme", "rackRequest", "rackAnswer"],
    },
    postMessage(message) {
      const { eventId, payload } = JSON.parse(message);
      if (eventId !== "__juce__invoke") return;
      const [a, b] = payload.params || [];
      let result = true;
      if (payload.name === "pickDaw") { MOCK_DAW.key = a || "cubase"; MOCK_DAW.picked = !!a; MOCK_DAW.from = 2; }
      else if (payload.name === "bridgeCommand") result = command(a, b);
      else if (payload.name === "getBridgeState") result = state(true);
      else if (payload.name === "getRack") {   // tools/rack/rack_mock.js, when the preview loads it: a whole demo project
        if (window.SonicologyRackMock) { Promise.resolve(window.SonicologyRackMock.getRack()).then((d) => send("__juce__complete", { promiseId: payload.resultId, result: JSON.stringify(d) })); return; }
        result = null;
      }
      else if (payload.name === "rackRequest" || payload.name === "rackAnswer") {   // stage 2, against the same demo project
        const p = payload.params || [];
        const M = window.SonicologyRackMock;
        const call = !M ? Promise.resolve({ ticket: 0, why: "No demo project in this preview." })
          : payload.name === "rackRequest" ? M.request({ unit: p[0], gen: p[1], change: p[2], module: p[3], control: p[4], value: p[5], gesture: p[6] })
          : M.answer(p[0], p[1], p[2]);
        Promise.resolve(call).then((d) => send("__juce__complete", { promiseId: payload.resultId, result: JSON.stringify(d) }));
        return;
      }
      else if (payload.name === "getRackTheme") { try { result = localStorage.getItem("sonicologyRackTheme") || ""; } catch (e) { result = ""; } }
      else if (payload.name === "setRackTheme") { try { localStorage.setItem("sonicologyRackTheme", a); } catch (e) { /* none */ } }
      else if (payload.name === "getSettings") {
        let ui = null; try { ui = localStorage.getItem("mixology-ui"); } catch (e) { /* none */ }
        result = { theme: null, ui: ui || JSON.stringify(demoUi), version: "0.3.0 (preview)" };
      }
      else if (payload.name === "setUiState") { try { localStorage.setItem("mixology-ui", a); } catch (e) { /* none */ } }
      else if (payload.name === "setPage") { page = a; if (page !== "stereo") P.mono = false; }
      else if (payload.name === "procTarget") { P.key = a; P.listIn = 0; }
      else if (payload.name === "procSet") result = procSet(a, b);
      else if (payload.name === "setMonoListen") result = P.mono = !!a;
      else if (payload.name === "spaceDuck") { P.duck[a] = (b || []).map(Number); P.listIn = 0; }
      else if (payload.name.startsWith("preset")) result = presetCall(payload.name, payload.params || []);
      send("__juce__complete", { promiseId: payload.resultId, result });
    },
  };
  let page = "overview";

  // --- fake processing (Milestone 5): Full Mix + the linked tracks, each with every control ----------
  const P = { spec: null, key: "mix", values: {}, listIn: 0, mono: false, duck: {} };
  import("./procspec.js").then((m) => {
    P.spec = m;
    const fresh = () => m.PROC.map((p) => p.def);
    P.values.mix = fresh();
    chans.forEach((c, i) => { if (c.link) P.values["link:" + i + ":1"] = fresh(); });
    const set = (key, id, v) => { if (P.values[key]) P.values[key][m.PROC_INDEX[id]] = v; };
    const vox = "link:" + chans.findIndex((c) => c.name === "Lead Vox") + ":1";
    set(vox, "eq_on", 1); set(vox, "eq1_type", 3); set(vox, "eq1_freq", 90); set(vox, "eq4_gain", 2.5); set(vox, "eq4_freq", 3200);
    set(vox, "comp_on", 1); set(vox, "comp_thr", -24); set(vox, "tb_on", 1); set(vox, "tb_air", 1.5);
    // An FX channel with a plate reverb that ducks under the vocal; a delay on the Adlibs.
    const verb = "link:" + chans.findIndex((c) => c.name === "FX 1-Vox Verb") + ":1";
    set(verb, "sp_on", 1); set(verb, "sp_type", 0); set(verb, "sp_route", 1); set(verb, "rev_decay", 2.2);
    P.duck[verb] = [chans.find((c) => c.name === "Lead Vox").hash];
    const ad = "link:" + chans.findIndex((c) => c.name === "Adlibs") + ":1";
    set(ad, "sp_on", 1); set(ad, "sp_type", 1); set(ad, "dly_time", 4);
  });
  // --- presets (a few of Mixology's own, yours kept in memory) ---------------------------------------
  const FACTORY = [
    ["Lead Vocal: Sit in the Beat", "After Voxology (it already compresses): a low cut, a little less mud, presence and air so the words sit on top of the beat. EQ only.", "track", "vox", { eq_on: 1, eq1_type: 3, eq1_freq: 100, eq4_gain: 1.5, eq4_freq: 3200 }],
    ["Lead Vocal: Clear & Upfront", "For a vocal without Voxology: the same EQ, a bit brighter, plus a 3:1 compressor that keeps every word in front.", "track", "vox", { eq_on: 1, comp_on: 1 }],
    ["Backing Vocals: Soft Bed", "Doubles and harmonies under the lead: less low end and presence, gently compressed, in a short room.", "track", "vox", { eq_on: 1, comp_on: 1, sp_on: 1, sp_type: 5 }],
    ["Ad-libs: Behind & Bouncing", "Thinner than the lead and echoing left and right on the 1/8.", "track", "adlibs", { eq_on: 1, sp_on: 1, sp_type: 1 }],
    ["Kick: Punch", "Weight at 60 Hz, the box at 400 Hz out of the way, a little click on top, a sharper hit.", "track", "kick", { eq_on: 1, trans_on: 1 }],
    ["808: Solid & Mono", "An even 808 under the whole song, its lows in the middle, and harmonics so it still shows on phones.", "track", "bass", { eq_on: 1, comp_on: 1, st_on: 1, harm_on: 1 }],
    ["Keys & Pads: Room for the Vocal", "Clears the low end and dips where the words are (2 - 3 kHz), a bit wider (stereo sounds).", "track", "keys,synth", { eq_on: 1, st_on: 1 }],
    ["FX Return: Vocal Plate", "A short, bright plate for the vocal on an FX channel. Send the vocals to it; LEVEL sets how much comes back.", "fx", "fx", { sp_on: 1, sp_type: 0 }],
    ["Mix Bus: Gentle Glue", "A little bus compression that makes the mix hang together. Nothing else.", "mix", "", { fin_on: 1, fin_glue: 30 }],
    ["Mix Bus: Warm & Wide", "A touch warmer, a touch more air, a bit wider, lightly glued.", "mix", "", { tb_on: 1, fin_on: 1, fin_width: 110 }],
  ].map(([name, about, kind, roles, values]) => ({ name, about, kind, roles, values, factory: true }));
  const MINE = [{ name: "My Lead Vox", about: "", kind: "track", roles: "vox", values: { eq_on: 1, comp_on: 1 }, factory: false }];
  const UNDO = {};
  function presetTarget(key) {
    if (key === "mix") return { key, ok: true, name: "Full Mix", kind: "mix", role: "" };
    const i = Number(String(key).split(":")[1]), c = chans[i];
    if (!c || !P.values[key]) return { key, ok: false, name: "", kind: "track", role: "" };
    const fx = P.spec && P.values[key][P.spec.PROC_INDEX.sp_route] > 0.5;
    return { key, ok: true, name: c.name, kind: fx ? "fx" : "track", role: roleOf(c), voxology: !!(VOXOLOGY[c.name] && VOXOLOGY[c.name].comp) };
  }
  function presetCall(name, [a, b, c]) {
    const msg = (ok, message) => ({ ok, message });
    if (name === "presetList") {
      const t = presetTarget(a);
      const suits = (p) => t.ok && (t.kind === "mix" || p.kind === "mix" ? p.kind === t.kind : t.kind === "fx" || p.kind === "fx" ? p.kind === t.kind
        : !(t.voxology && p.values.comp_on) && !!t.role && p.roles.split(",").includes(t.role));
      const list = (arr) => arr.map((p) => ({ name: p.name, about: p.about, kind: p.kind, roles: p.roles, factory: p.factory, suits: suits(p) }));
      const targets = [{ key: "mix", name: "Full Mix" }].concat(chans.map((ch, i) => (ch.link ? { key: "link:" + i + ":1", name: ch.name } : null)).filter(Boolean));
      return { target: t, targets, factory: list(FACTORY), mine: list(MINE), undo: UNDO[a] ? UNDO[a].name : null };
    }
    if (name === "presetApply") {
      const p = (c ? FACTORY : MINE).find((x) => x.name === b), t = presetTarget(a);
      if (!p || !t.ok || !P.spec) return msg(false, "That preset isn't there any more.");
      UNDO[a] = { name: p.name, before: P.values[a].slice() };
      P.values[a] = P.spec.PROC.map((s) => s.def);
      procSet(a, p.values);
      return msg(true, `Loaded '${p.name}' on '${t.name}'. UNDO puts back what it had.`);
    }
    if (name === "presetUndo") {
      const u = UNDO[a];
      if (!u) return msg(false, "Nothing to undo here.");
      P.values[a] = u.before;
      delete UNDO[a];
      return msg(true, `Back to how it was before '${u.name}'.`);
    }
    if (name === "presetSave") {
      const t = presetTarget(a), n = String(b || "").trim();
      if (!n) return msg(false, "Give it a name first.");
      if (FACTORY.some((p) => p.name === n)) return msg(false, `'${n}' is one of Mixology's presets: pick another name.`);
      const old = MINE.findIndex((p) => p.name === n);
      const p = { name: n, about: "", kind: t.kind, roles: t.role, values: {}, factory: false };
      if (old >= 0) MINE[old] = p; else MINE.push(p);
      MINE.sort((x, y) => x.name.localeCompare(y.name));
      return msg(true, `Saved '${n}' from '${t.name}' (My presets, for every song).`);
    }
    if (name === "presetDelete") { const i = MINE.findIndex((p) => p.name === a); if (i >= 0) MINE.splice(i, 1); return i >= 0; }
    return false;
  }
  function procSet(key, changes) {
    const v = P.values[key];
    if (!v || !P.spec) return 0;
    let n = 0;
    for (const [id, val] of Object.entries(changes || {})) {
      const i = P.spec.PROC_INDEX[id];
      if (i === undefined) continue;
      const sp = P.spec.PROC[i];
      v[i] = Math.min(sp.max, Math.max(sp.min, sp.kind === "number" ? val : Math.round(val)));
      n++;
    }
    return n;
  }
  function procFrame(frame, beat) {
    if (!P.spec || !["eq", "dynamics", "tone", "stereo", "space"].includes(page)) return;
    const { PROC, PROC_INDEX, MODULES, MODULE_ON } = P.spec;
    const keyOf = (i) => "link:" + i + ":1";
    const onList = (v) => MODULES.filter((m) => v[PROC_INDEX[MODULE_ON[m]]] > 0.5);
    if (P.listIn-- <= 0) {
      P.listIn = 15;
      const sp = (v) => ({ spaceType: Math.round(v[PROC_INDEX.sp_type]), spaceTypes: P.spec.spaceLayers((id) => v[PROC_INDEX[id]]), spaceRoute: Math.round(v[PROC_INDEX.sp_route]) });
      frame.procTargets = [Object.assign({ key: "mix", name: "Full Mix", colour: "", channels: 2, on: onList(P.values.mix), running: onList(P.values.mix) }, sp(P.values.mix))]
        .concat(chans.map((c, i) => c.link ? Object.assign({ key: keyOf(i), name: c.name, colour: c.colour, channels: c.name === "Lead Vox" || c.name === "808" ? 1 : 2,
          on: onList(P.values[keyOf(i)]), running: onList(P.values[keyOf(i)]), hash: c.hash, role: roleOf(c), duck: P.duck[keyOf(i)] || [] }, sp(P.values[keyOf(i)])) : null).filter(Boolean));
    }
    const v = P.values[P.key];
    if (!v) { frame.proc = { key: P.key, ok: false }; return; }
    const g = (id) => v[PROC_INDEX[id]];
    const chainOn = g("chain_on") > 0.5, on = (m) => chainOn && g(MODULE_ON[m]) > 0.5;
    const inL = -14 + 9 * beat + (Math.random() - 0.5) * 2, inR = inL - 0.8;
    const comp = on("comp") ? Math.max(0, (inL - g("comp_thr")) * (1 - 1 / g("comp_ratio"))) : 0;
    const out = inL - comp + (on("comp") ? g("comp_makeup") : 0);
    const limit = on("limit") ? Math.max(0, out + g("lim_in") - g("lim_ceil")) : 0;
    const gate = on("gate") && inL < g("gate_thr") ? g("gate_range") : 0;
    const multi = on("multi") ? [g("multi_low"), g("multi_mid"), g("multi_high")].map((a, i) => +(a / 100 * (4 + 3 * beat) * (i === 0 ? 1.2 : 0.8)).toFixed(1)) : [0, 0, 0];
    const spectrum = P.key === "mix" ? undefined : frame.spectrum.map((x, i) => +(x - 6 + 4 * Math.sin(i / 9 + P.key.length)).toFixed(1));
    frame.proc = {
      key: P.key, ok: true, values: v.slice(), sr: 48000, channels: P.key === "mix" ? 2 : 2, latencyMs: on("limit") ? 5.3 : 0, spectrum,
      corr: P.key === "mix" ? undefined : 0.8,
      meters: { inL: +inL.toFixed(1), inR: +inR.toFixed(1), outL: +(out - limit).toFixed(1), outR: +(out - limit - 0.8).toFixed(1), comp: +comp.toFixed(1), multi,
        trans: on("trans") ? +(g("trans_attack") / 100 * 6 * beat).toFixed(1) : 0, gate, limit: +limit.toFixed(1), clip: 0, glue: 0,
        space: on("space") ? +(-24 + 8 * beat + (Math.random() - 0.5) * 2).toFixed(1) : -100,
        duck: on("space") && (P.duck[P.key] || []).length ? +(g("duck_amount") * (0.5 + 0.5 * Math.sin(t * 1.3)) * 0.7).toFixed(1) : 0,
        running: MODULES.filter((m) => on(m)) },
    };
    frame.mono = P.mono;
  }

  // --- fake audio -----------------------------------------------------------------------------
  let t = 0, sentVersion = 0, sentLog = 0, integ = [];
  const shape = (i, n) => {
    const f = 20 * Math.pow(1000, i / (n - 1));
    const lo = f < 35 ? -12 * Math.log2(35 / f) : 0, hi = f > 14000 ? -16 * Math.log2(f / 14000) : 0;
    return -40 + lo + hi + 5 * Math.exp(-Math.pow(Math.log2(f / 60), 2) / 0.6) + 3 * Math.exp(-Math.pow(Math.log2(f / 120), 2) / 0.5)
      + 3 * Math.exp(-Math.pow(Math.log2(f / 450), 2) / 0.4) + 4 * Math.exp(-Math.pow(Math.log2(f / 2000), 2) / 0.5)
      + 2.5 * Math.exp(-Math.pow(Math.log2(f / 5000), 2) / 0.6) + 3.5 * Math.exp(-Math.pow(Math.log2(f / 11000), 2) / 0.5);
  };
  setInterval(() => {
    t += 1 / 30;
    const beat = Math.pow(Math.max(0, Math.sin(t * Math.PI * 2 * 1.2)), 8);
    const hat = Math.pow(Math.max(0, Math.sin(t * Math.PI * 2 * 4.8)), 6);
    const st = -13.5 + 1.2 * Math.sin(t / 5) + 1.5 * beat;
    integ.push(st); if (integ.length > 3000) integ.shift();
    const spectrum = [];
    for (let i = 0; i < 120; i++) spectrum.push(+(shape(i, 120) + (Math.random() - 0.5) * 2.4 + (i < 30 ? 6 * beat : 0) + (i > 90 ? 4 * hat : 0)).toFixed(1));
    const frame = {
      peakL: +(-6.5 + 4.5 * beat + Math.random()).toFixed(1), peakR: +(-7 + 4.5 * beat + Math.random()).toFixed(1),
      momentary: +(st + 1.5 * beat).toFixed(1), shortTerm: +st.toFixed(1), integrated: +(integ.reduce((a, b) => a + b, 0) / integ.length).toFixed(1),
      truePeak: -4.2, sr: 48000, spectrum,
      trackMeters: Array.from({ length: 12 }, (_, i) => {
        const c = inSlot(i); if (!c || !c.link) return null; if (c.mute) return [-100, -100];
        const env = [beat, Math.pow(Math.max(0, Math.sin(t * Math.PI * 2 * 0.6 + 1.6)), 10), hat, hat * 0.7, beat, 0.6, 0.55, 0.5, 0.75 + 0.2 * Math.sin(t * 3), 0.3, 0.45 * (Math.sin(t) > 0), 0.5][i] || 0.4;
        const lvl = -14 + c.trim + lawDb(c.volume) + 12 * env + (Math.random() - 0.5) * 2;   // Link level + fader
        return [lvl, lvl - 1.2 + (c.pan - 0.5) * 6];
      }),
    };
    if (page === "stereo" || page === "master") {
      const dots = [];
      for (let i = 0; i < 512; i++) {
        const m = (Math.random() - 0.5) * 0.9 * (0.4 + beat), s = (Math.random() - 0.5) * 0.35 * (0.5 + hat) * Math.random();
        dots.push(+s.toFixed(3), +m.toFixed(3));
      }
      frame.scope = dots;
      frame.corr = +(0.62 + 0.15 * Math.sin(t / 3)).toFixed(2);
    }
    if ((B.an.state === "done" || B.an.state === "idle") && B.an.auto.on && B.an.playing) {   // Auto Analyze: checks at 20 s, then every 15 s
      const was = Math.floor(B.an.auto.seconds);
      B.an.auto.seconds += 1 / 30;
      const s = Math.floor(B.an.auto.seconds);
      if (s !== was) {
        B.version++;
        if (s >= 20 && (s - 20) % 15 === 0) { B.an.auto.checked = Date.now(); if (s === 20) { B.an.auto.updated = Date.now(); B.an.state = "done"; B.an.report = fakeReport(); } }
      }
    }
    autoTick();
    if (B.an.state === "listening" && B.an.playing) {
      B.an.seconds += 1 / 30;
      if (Math.floor(B.an.seconds * 5) !== Math.floor((B.an.seconds - 1 / 30) * 5)) B.version++;
      if (B.an.seconds >= 60) { B.an.state = "done"; B.an.report = fakeReport(); B.version++; }
    }
    if (page === "overview" && Math.round(t * 30) % 6 === 0) {
      const groups = { kick: 0, bass: 1, snare: 2, hats: 2, perc: 2, vox: 3, adlibs: 3, keys: 4, synth: 4, guitar: 4, beat: 4, fx: 5, other: 5 };
      const centres = [5, 3.5, 22, 18, 19, 16];
      const curves = [null, null, null, null, null, null];
      chans.filter((c) => c.link && !(B.settings[c.hash] && B.settings[c.hash].excluded)).forEach((c, i) => {
        const gi = groups[roleOf(c)];
        const centre = gi === 2 && c.name === "Hats" ? 27 : centres[gi];
        const level = lawDb(c.volume) - 34 + (gi < 2 ? 6 * beat : 0) + (Math.random() - 0.5);
        const curve = Array.from({ length: 31 }, (_, b) => level - 2.2 * Math.pow((b - centre) / 3.2, 2) + 4.5 * Math.log2(Math.pow(2, (b - 17) / 3)) - 6);
        curves[gi] = curves[gi] ? curves[gi].map((v, b) => 10 * Math.log10(Math.pow(10, v / 10) + Math.pow(10, curve[b] / 10))) : curve;
      });
      frame.roleCurves = curves.map((c) => c && c.map((v) => +v.toFixed(1)));
    }
    procFrame(frame, beat);
    frame.daw = { ...MOCK_DAW };   // the DAW: found from the host (here: Cubase), or picked
    if (page === "space") {   // a song at 92 BPM, playing
      const bpm = 92, ppq = (performance.now() / 60000) * bpm;
      frame.beat = { bpm, ppq, bar: Math.floor(ppq / 4) * 4, num: 4, playing: B.an.playing !== false };
    }
    if (page === "master" && P.spec) {
      const v = P.values.mix, ix = P.spec.PROC_INDEX, on = (id) => v[ix.chain_on] > 0.5 && v[ix[id]] > 0.5;
      frame.master = { finOn: on("fin_on"), glue: v[ix.fin_glue], width: v[ix.fin_width], out: v[ix.fin_out], tbOn: on("tb_on"),
        warmth: v[ix.tb_warmth], air: v[ix.tb_air], glueGr: on("fin_on") ? +(v[ix.fin_glue] / 40 * (0.5 + beat)).toFixed(1) : 0,
        limOn: on("lim_on"), masterology: { goal: "Spotify / Apple Music", genre: "Hip-Hop / Trap", target: -14, ceiling: -1, inLufs: -15.2, inPeak: -5.9 } };
    }
    if (page === "overview" && P.spec) {
      const v = P.values.mix, ix = P.spec.PROC_INDEX;
      frame.mixEq = [1, 2, 3, 4, 5, 6].map((b) => v[ix[`eq${b}_gain`]]).concat([v[ix.eq_on] > 0.5]);
    }
    if (B.version !== sentVersion) {
      sentVersion = B.version;
      frame.bridge = state(B.log.length !== sentLog);
      sentLog = B.log.length;
    }
    window.__JUCE__.backend && window.__JUCE__.backend.emitByBackend("mixFrame", JSON.stringify(frame));
  }, 1000 / 30);
})();
