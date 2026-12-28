# Builds Mixology's pro tone targets from the measurements (see claude/RESUME-HERE.md, "Pro targets research"):
#   dsp/src/ProTone.cpp and plugin/ui/protone.js (the same numbers; tests/test_analysis.cpp checks they match).
# Each curve: dB per 1/3-octave band (MixAnalysis bandHz 0..30), as Mixology's tone view shows a mix (+1.5 dB/oct tilt,
# lined up on its 40 Hz - 16 kHz average).
#
# Where the numbers come from:
#  - AcousticBrainz (Essentia Bark bands of released recordings, Discogs genre / style labels; lossless or MP3 >= 160
#    kbps, lossless only above 10 kHz): each song turned into the 1/3-octave view, median per group;
#  - corrected per band by how far the Bark -> 1/3-octave conversion reads from a direct measurement of the same songs
#    (MUSDB18 mixes; for the bass-heavy genres, MoisesDB rap / electronic, whose 808s and subs sit differently);
#  - lightly smoothed (1/3-octave neighbours 1/4, 1/2, 1/4), lined up again, rounded to 0.1 dB.
#  Styles with a clear Discogs match and >= 40 songs get their own measured curve; the others get their genre's curve
#  plus their own character from the old hand-set shape (bass / scoop / air vs the genre's average style), as before.
#  Genres without data borrow (marked in the tables): Worship <- Pop, Afro <- Hip Hop + Pop.
#
# Usage: python3 make_tables.py <scratch dir> <Mixology repo>
import sys, math, re, json, glob, statistics as st
import numpy as np
S, REPO = sys.argv[1], sys.argv[2]
EDGES = np.array([0,50,100,150,200,300,400,510,630,770,920,1080,1270,1480,1720,2000,2320,2700,3150,3700,4400,5300,6400,7700,9500,12000,15500,20500,27000], float)
def band_hz(b): return 1000.0 * 2 ** ((b - 17) / 3.0)
HZ = np.array([band_hz(b) for b in range(31)]); LF = np.log2(HZ / 1000.0)
M = np.zeros((27, 31))   # Bark band k -> 1/3-octave band b: share of Bark energy (spread evenly over its Hz)
for b in range(31):
    lo, hi = HZ[b] / 2 ** (1/6), HZ[b] * 2 ** (1/6)
    for k in range(27):
        ov = min(hi, EDGES[k+1]) - max(lo, EDGES[k])
        if ov > 0: M[k, b] = ov / (EDGES[k+1] - EDGES[k])
def thirds(bark):   # bark: (n, 27) energies -> (n, 31) tilted, lined up
    e = np.maximum(bark @ M, 1e-30)
    d = 10 * np.log10(e) + 1.5 * LF
    return d - d[:, 3:30].mean(axis=1, keepdims=True)
def align(c): return c - c[3:30].mean()

# ---- bias of the conversion: converted minus direct, mean per band --------------------------------------------
def rows_tsv(p): return [l.rstrip("\n").split("\t") for l in open(p)]
ess = {r[0]: [float(x) for x in r[1:28]] for r in rows_tsv(S + "/val/ess.tsv")}
dire = {r[0]: [float(x) for x in r[1].split(",")] for r in rows_tsv(S + "/val/direct.tsv")}
k = [n for n in ess if n in dire]
bias_musdb = (thirds(np.array([ess[n] for n in k])) - np.array([dire[n] for n in k])).mean(axis=0)
mo = [r for f in glob.glob(S + "/moises/ess_results*.tsv") for r in rows_tsv(f) if len(r) >= 14 and r[12]]
def mo_bias(genres):
    rs = [r for r in mo if r[1] in genres]
    if len(rs) < 10: return None, len(rs)
    bark = np.array([[float(x) for x in r[12].split(",")] for r in rs]); d = np.array([[float(x) for x in r[11].split(",")] for r in rs])
    return (thirds(bark) - d).mean(axis=0), len(rs)
bias_bassy, n_bassy = mo_bias(("rap", "electronic"))
bias_pop, n_pop = mo_bias(("pop",))
general = bias_musdb if bias_pop is None else (bias_musdb * len(k) + bias_pop * n_pop) / (len(k) + n_pop)
if bias_bassy is None: bias_bassy = general
# MUSDB18's audio is AAC (cut off around 16 kHz): from 12.7 kHz up, only the lossless MoisesDB songs count.
lossless_bias, _ = mo_bias(("rap", "electronic", "pop"))
if lossless_bias is not None: general[28:] = lossless_bias[28:]
BASSY = {"hiphop", "trap", "rnb", "electronic", "afro"}
DIRECT = np.array([[float(x) for x in r[11].split(",")] for r in mo])   # lossless (MoisesDB) only, see above
TOP_STEP = float(np.median(DIRECT[:, 30] - DIRECT[:, 29]))   # 16 -> 20 kHz in directly measured mixes

# ---- AcousticBrainz rows ---------------------------------------------------------------------------------------
labels = {}
for line in open(S + "/ab/discogs-train.tsv"):
    f = line.rstrip("\n").split("\t")
    if f[0] != "recordingmbid": labels[f[0]] = frozenset(g for g in f[2:] if g)
keys, barks, lossless = [], [], []
for p in ("features.tsv", "features2.tsv"):
    for line in open(S + "/ab/" + p):
        f = line.rstrip("\n").split("\t")
        if f[0] not in labels or len(f) < 39: continue
        try: br = float(f[-1])
        except ValueError: br = 0
        ll = f[-2] == "1"
        if not (ll or br >= 160000): continue
        b = [float(x) for x in f[1:28]]
        if sum(b[7:15]) <= 0: continue
        keys.append(f[0]); barks.append(b); lossless.append(ll)
V = thirds(np.array(barks)); LL = np.array(lossless); BARK = np.array(barks)
LAB = [labels[x] for x in keys]
YEARS = {}
for line in open(S + "/ab/years.tsv"):
    f = line.rstrip("\n").split("\t")
    if len(f) == 2 and len(f[0]) == 36 and re.fullmatch(r"(19[5-9]\d|20[0-2]\d)", f[1]): YEARS[f[0]] = int(f[1])
YR = np.array([YEARS.get(x, 0) for x in keys])
MODERN, MIN_N = 2000, 40
print(f"{int((YR > 0).sum())} songs with a year, {int((YR >= MODERN).sum())} from {MODERN} on", file=sys.stderr)
def pick(test):
    """The group's songs: from 2000 on when at least MIN_N, else all (and how it chose)."""
    idx = np.array([i for i, g in enumerate(LAB) if test(g)], dtype=int)
    new = idx[YR[idx] >= MODERN] if len(idx) else idx
    return (new, f"{len(new)} releases from {MODERN} on") if len(new) >= MIN_N else (idx, f"{len(idx)} releases, all years")
print(len(keys), "songs;", int(LL.sum()), "lossless", file=sys.stderr)
def anyl(*ls): return lambda g: any(l in g for l in ls)
def genre_is(name, *notl): return lambda g: name in g and not any(n in g for n in notl)
def curve(test, bassy):
    idx, how = pick(test)
    c = np.median(V[idx], axis=0)
    li = idx[LL[idx]]
    if len(li) >= 40: c[27:] = np.median(V[li][:, 27:], axis=0)   # above 10 kHz: lossless only (MP3s roll off up there)
    c = c - (bias_bassy if bassy else general)
    c[30] = c[29] + TOP_STEP
    s = c.copy()
    for b in range(1, 29): s[b] = 0.25 * c[b-1] + 0.5 * c[b] + 0.25 * c[b+1]
    s[29] = (c[28] + 2 * c[29]) / 3; s[30] = s[29] + TOP_STEP
    return align(s), len(idx), how

GENRES = {
  "hiphop": ("Hip hop releases (Discogs), not R&B", genre_is("hip hop", "hip hop---rnb/swing")),
  "trap": ("Discogs Trap + Crunk", anyl("hip hop---trap", "hip hop---crunk")),
  "rnb": ("Contemporary R&B, RnB/Swing, Neo Soul", anyl("funk / soul---contemporary r&b", "hip hop---rnb/swing", "funk / soul---neo soul")),
  "pop": ("Pop (not rock or hip hop)", genre_is("pop", "rock", "hip hop")),
  "rock": ("Rock", genre_is("rock")),
  "country": ("Country", anyl("folk, world, & country---country")),
  "gospel": ("Gospel", anyl("funk / soul---gospel", "folk, world, & country---gospel")),
  "electronic": ("Electronic dance styles", anyl("electronic---house", "electronic---deep house", "electronic---tech house", "electronic---electro house",
                 "electronic---progressive house", "electronic---trance", "electronic---techno", "electronic---drum n bass", "electronic---jungle", "electronic---dubstep")),
  "latin": ("Latin", genre_is("latin")),
  "jazz": ("Jazz, Blues", anyl("jazz", "blues")),
  "folk": ("Folk", anyl("folk, world, & country---folk")),
  "cinematic": ("Score, Soundtrack", anyl("stage & screen---score", "stage & screen---soundtrack")),
}
STYLE_DATA = {
  "hiphop.boombap": ("Boom Bap, Jazzy, Hardcore Hip-Hop", anyl("hip hop---boom bap", "hip hop---jazzy hip-hop", "hip hop---hardcore hip-hop")),
  "hiphop.westcoast": ("Gangsta", anyl("hip hop---gangsta")),
  "hiphop.oldschool": ("Electro (hip hop)", anyl("hip hop---electro")),
  "hiphop.poprap": ("Pop Rap", anyl("hip hop---pop rap")),
  "rnb.90s": ("RnB/Swing", anyl("hip hop---rnb/swing")),
  "rnb.neosoul": ("Neo Soul", anyl("funk / soul---neo soul")),
  "rnb.smooth": ("Contemporary R&B", anyl("funk / soul---contemporary r&b")),
  "rnb.soul": ("Soul", anyl("funk / soul---soul")),
  "rnb.funk": ("Funk", anyl("funk / soul---funk")),
  "pop.synth": ("Synth-pop", anyl("electronic---synth-pop")),
  "pop.indie": ("Indie Pop", anyl("pop---indie pop")),
  "pop.ballad": ("Ballad", anyl("pop---ballad")),
  "pop.dance": ("Dance-pop, Europop, Eurodance", anyl("electronic---dance-pop", "pop---europop", "electronic---eurodance")),
  "rock.classic": ("Classic Rock", anyl("rock---classic rock")), "rock.hard": ("Hard Rock", anyl("rock---hard rock")),
  "rock.alternative": ("Alternative Rock", anyl("rock---alternative rock")), "rock.indie": ("Indie Rock", anyl("rock---indie rock")),
  "rock.punk": ("Punk, Pop Punk", anyl("rock---punk", "rock---pop punk")), "rock.grunge": ("Grunge", anyl("rock---grunge")),
  "rock.metal": ("Heavy Metal", anyl("rock---heavy metal")), "rock.modernmetal": ("Nu Metal, Metalcore", anyl("rock---nu metal", "rock---metalcore")),
  "rock.soft": ("Soft Rock", anyl("rock---soft rock")), "rock.blues": ("Blues Rock", anyl("rock---blues rock")),
  "country.classic": ("Honky Tonk", anyl("folk, world, & country---honky tonk")), "country.bluegrass": ("Bluegrass", anyl("folk, world, & country---bluegrass")),
  "country.southern": ("Southern Rock", anyl("rock---southern rock")), "country.americana": ("Country Rock", anyl("rock---country rock")),
  "electronic.house": ("House, Deep House, Tech House", anyl("electronic---house", "electronic---deep house", "electronic---tech house")),
  "electronic.edm": ("Electro House, Progressive House, Trance", anyl("electronic---electro house", "electronic---progressive house", "electronic---trance")),
  "electronic.techno": ("Techno", anyl("electronic---techno")), "electronic.dnb": ("Drum n Bass, Jungle", anyl("electronic---drum n bass", "electronic---jungle")),
  "electronic.dubstep": ("Dubstep", anyl("electronic---dubstep")), "electronic.ambient": ("Ambient", anyl("electronic---ambient")),
  "latin.reggaeton": ("Reggaeton", anyl("latin---reggaeton")), "latin.salsa": ("Salsa", anyl("latin---salsa")),
  "afro.reggae": ("Reggae, Roots Reggae", anyl("reggae---roots reggae", "reggae---reggae")), "afro.dancehall": ("Dancehall, Ragga", anyl("reggae---dancehall", "reggae---ragga")),
  "jazz.jazz": ("Jazz", anyl("jazz")), "jazz.smooth": ("Smooth Jazz", anyl("jazz---smooth jazz")), "jazz.blues": ("Blues", anyl("blues")),
  "folk.songwriter": ("Folk, Folk Rock", anyl("folk, world, & country---folk", "rock---folk rock")), "folk.folk": ("Folk", anyl("folk, world, & country---folk")),
  "cinematic.score": ("Score", anyl("stage & screen---score")), "cinematic.orchestral": ("Classical", anyl("classical---classical", "classical---romantic")),
}
STYLES = {}   # key -> (bass, scoop, air) from Masterology's copy of the style table (the same values as mixstyles.js)
for line in open(REPO + "/../polisher/dsp/include/polisher/MixHandoff.h"):
    m = re.match(r'\s*\{ "([a-z]+\.[a-z0-9]+)", "[^"]+", ([-\d.]+), ([-\d.]+), ([-\d.]+),', line)
    if m: STYLES[m.group(1)] = tuple(float(m.group(i)) for i in (2, 3, 4))
js_keys = []
for line in open(REPO + "/plugin/ui/mixstyles.js"):
    m = re.match(r'\s*g\("([a-z]+)"', line)
    if m: genre = m.group(1)
    m = re.match(r'\s*\["([a-z0-9]+)", "[^"]+", ([-\d.]+), ([-\d.]+), ([-\d.]+),', line)
    if m:
        js_keys.append(genre + "." + m.group(1))
        assert STYLES.get(js_keys[-1]) == tuple(float(m.group(i)) for i in (2, 3, 4)), js_keys[-1]
assert sorted(js_keys) == sorted(STYLES), "mixstyles.js and MixHandoff.h list different styles"
def shape(bass, scoop, air):
    return bass * np.exp(-np.log2(HZ / 55.0) ** 2 / 2.2) - scoop * np.exp(-np.log2(HZ / 350.0) ** 2 / 1.2) + air * np.clip((LF - 2.0) / 3.0, 0, 1)
gen_out, sty_out = {}, {}
for g, (src, test) in GENRES.items():
    c, n, how = curve(test, g in BASSY); gen_out[g] = (c, f"measured: {src}, {how}")
gen_out["worship"] = (gen_out["pop"][0].copy(), "borrowed from Pop (no worship data yet)")
gen_out["afro"] = (align((gen_out["hiphop"][0] + gen_out["pop"][0]) / 2), "borrowed: Hip Hop and Pop averaged (no Afrobeats / Amapiano data yet)")
anchor = {}
for g in gen_out:
    vals = [v for k2, v in STYLES.items() if k2.startswith(g + ".")]
    anchor[g] = tuple(float(np.mean([v[i] for v in vals])) for i in range(3))
for key in js_keys:
    g = key.split(".")[0]
    if key in STYLE_DATA:
        c, n, how = curve(STYLE_DATA[key][1], g in BASSY)
        if n >= MIN_N: sty_out[key] = (c, f"measured: {STYLE_DATA[key][0]}, {how}"); continue
    c = align(gen_out[g][0] + shape(*STYLES[key]) - shape(*anchor[g]))
    sty_out[key] = (c, "genre curve + this style's character")
r1 = lambda c: [round(float(v), 1) for v in c]

# ---- write ------------------------------------------------------------------------------------------------------
def arr_cpp(c): return "{ " + ", ".join(f"{v:.1f}f" for v in r1(c)) + " }"
cpp = ["// GENERATED by tools/pro/py/make_tables.py from the pro measurements (claude/RESUME-HERE.md, \"Pro targets research\").",
       "// Don't edit by hand: change the script and run it again. The same numbers are in plugin/ui/protone.js.",
       "#include \"mixology/ProTone.h\"", "", "namespace mixology::mix", "{", "    namespace", "    {",
       "        const ProToneGenre kGenres[] = {"]
for g, (c, src) in gen_out.items():
    b, s, a = anchor[g]
    cpp.append(f"            {{ \"{g}\", \"{src}\", {b:.3f}, {s:.3f}, {a:.3f},\n              {arr_cpp(c)} }},")
cpp += ["        };", "        const ProToneCurve kStyles[] = {"]
for k2, (c, src) in sty_out.items():
    cpp.append(f"            {{ \"{k2}\", \"{src}\",\n              {arr_cpp(c)} }},")
cpp += ["        };", "    }", "",
        "    const ProToneGenre* proToneGenre (const std::string& key) noexcept",
        "    {", "        for (const auto& g : kGenres) if (key == g.key) return &g;", "        return nullptr;", "    }",
        "    const ProToneCurve* proToneStyle (const std::string& key) noexcept",
        "    {", "        for (const auto& s : kStyles) if (key == s.key) return &s;", "        return nullptr;", "    }",
        "    std::vector<const ProToneCurve*> proToneStyles()", "    {", "        std::vector<const ProToneCurve*> v;",
        "        for (const auto& s : kStyles) v.push_back (&s);", "        return v;", "    }", "}", ""]
open(REPO + "/dsp/src/ProTone.cpp", "w").write("\n".join(cpp))
js = ["// GENERATED by tools/pro/py/make_tables.py from the pro measurements (claude/RESUME-HERE.md, \"Pro targets research\").",
      "// Don't edit by hand: change the script and run it again. The same numbers are in dsp/src/ProTone.cpp (tests check).",
      "// The tone a style aims for, measured on released songs: dB per 1/3-octave band (20 Hz - 20 kHz, 31 bands), as",
      "// the Tone page shows a mix (+1.5 dB/oct tilt, lined up on its 40 Hz - 16 kHz average).", "",
      "export const PRO_GENRES = {"]
for g, (c, src) in gen_out.items():
    js.append(f"  {g}: {{ anchor: [{anchor[g][0]:.3f}, {anchor[g][1]:.3f}, {anchor[g][2]:.3f}], db: {json.dumps(r1(c))} }},")
js += ["};", "", "export const PRO_STYLES = {"]
for k2, (c, src) in sty_out.items():
    js.append(f"  \"{k2}\": {json.dumps(r1(c))},")
js += ["};", "",
       "const bandHz = (b) => 1000 * Math.pow(2, (b - 17) / 3);",
       "// The old hand-set shape: a style's own character on top of its genre's measured curve (styles without their own).",
       "const shape = (bass, scoop, air, f) => bass * Math.exp(-Math.pow(Math.log2(f / 55), 2) / 2.2) - scoop * Math.exp(-Math.pow(Math.log2(f / 350), 2) / 1.2)",
       "  + air * Math.min(Math.max((Math.log2(f / 1000) - 2) / 3, 0), 1);",
       "function curveAt(db, f) {",
       "  const x = Math.min(Math.max(17 + 3 * Math.log2(f / 1000), 0), 30), i = Math.min(Math.floor(x), 29), t = x - i;",
       "  return db[i] + (db[i + 1] - db[i]) * t;",
       "}",
       "/** The style's target at f Hz (Analysis::targetDb in C++): its measured curve, else its genre's plus its character. */",
       "export function proToneDb(style, f) {",
       "  const own = PRO_STYLES[style.key];",
       "  if (own) return curveAt(own, f);",
       "  const g = PRO_GENRES[String(style.key || \"\").split(\".\")[0]];",
       "  if (g) return curveAt(g.db, f) + shape(style.bass, style.scoop, style.air, f) - shape(g.anchor[0], g.anchor[1], g.anchor[2], f);",
       "  return 2 + shape(style.bass, style.scoop, style.air, f) - 0.6 * Math.log2(f / 1000);",
       "}", ""]
open(REPO + "/plugin/ui/protone.js", "w").write("\n".join(js))
summary = {"bias_musdb": r1(bias_musdb), "bias_general": r1(general), "bias_bassy": r1(bias_bassy), "n_bassy": n_bassy, "n_pop": n_pop,
           "genres": {g: [src] + r1(c) for g, (c, src) in gen_out.items()}, "styles": {k2: [src] + r1(c) for k2, (c, src) in sty_out.items()}}
json.dump(summary, open(S + "/ab/tables.json", "w"), indent=0)
print("bias general", " ".join(f"{v:5.1f}" for v in r1(general)), f" top step {TOP_STEP:.1f}", file=sys.stderr)
print("bias bassy ", " ".join(f"{v:5.1f}" for v in r1(bias_bassy)), f"(n={n_bassy})", file=sys.stderr)
for g, (c, src) in gen_out.items(): print(f"{g:11s}", " ".join(f"{v:5.1f}" for v in r1(c)[3:30:2]), src, file=sys.stderr)

# ---- Masterology's genre curves (genreTargetCurve) -----------------------------------------------------------
MEDGES = [20.0, 65.0, 180.0, 600.0, 1600.0, 3500.0, 8000.0, 20000.0]
MM = np.zeros((27, 7))
for j in range(7):
    for k2 in range(27):
        ov = min(MEDGES[j+1], EDGES[k2+1]) - max(MEDGES[j], EDGES[k2])
        if ov > 0: MM[k2, j] = ov / (EDGES[k2+1] - EDGES[k2]) / (MEDGES[j+1] - MEDGES[j])
MTILT = np.array([4.5 * math.log2(math.sqrt(MEDGES[j] * MEDGES[j+1]) / 1000.0) for j in range(7)])
def mbands(bark):
    d = 10 * np.log10(np.maximum(np.asarray(bark) @ MM, 1e-30)) + MTILT
    return d - d[..., 1:6].mean(axis=-1, keepdims=True)
mast = {r[0]: [float(x) for x in r[1].strip(",").split(",")] for r in rows_tsv(S + "/val/master.tsv")}
km = [n for n in ess if n in mast]
mb_musdb = (mbands(np.array([ess[n] for n in km])) - np.array([mast[n] for n in km])).mean(axis=0)
def mo_mbias(genres):
    rs = [r for r in mo if r[1] in genres and len(r) >= 14 and r[13]]
    if len(rs) < 10: return None
    return (mbands(np.array([[float(x) for x in r[12].split(",")] for r in rs])) - np.array([[float(x) for x in r[13].split(",")] for r in rs])).mean(axis=0)
mb_bassy = mo_mbias(("rap", "electronic")); mb_bassy = mb_musdb if mb_bassy is None else mb_bassy
MB = mbands(BARK)
def mcurve(test, bassy):
    idx, how = pick(test)
    c = np.median(MB[idx], axis=0) - (mb_bassy if bassy else mb_musdb)
    return c - c[1:6].mean(), how
MGEN = {
  "trapHipHop": (lambda g: GENRES["hiphop"][1](g) or GENRES["trap"][1](g), True, "Hip hop + Trap / Crunk"),
  "rnb": (GENRES["rnb"][1], True, "R&B"), "pop": (GENRES["pop"][1], False, "Pop"),
  "edm": (GENRES["electronic"][1], True, "Electronic dance styles"), "rock": (GENRES["rock"][1], False, "Rock"),
}
mout = {}
for g, (test, bassy, src) in MGEN.items():
    c, how = mcurve(test, bassy); mout[g] = (c, f"{src}: {how}")
parts = [mcurve(GENRES[x][1], False) for x in ("folk", "country", "jazz")]
ac = np.mean([p[0] for p in parts], axis=0); mout["acoustic"] = (ac - ac[1:6].mean(), "Folk, Country, Jazz / Blues averaged: " + "; ".join(p[1] for p in parts))
print("\nMasterology bias musdb", " ".join(f"{v:5.2f}" for v in mb_musdb), " bassy", " ".join(f"{v:5.2f}" for v in mb_bassy), file=sys.stderr)
for g, (c, src) in mout.items():
    print(f"        case Genre::{g + ':':12s} return {{ " + ", ".join(f"{v:5.1f}" for v in c) + f" }};   // {src}", file=sys.stderr)
summary["masterology"] = {g: [src] + [round(float(v), 1) for v in c] for g, (c, src) in mout.items()}
json.dump(summary, open(S + "/ab/tables.json", "w"), indent=0)
