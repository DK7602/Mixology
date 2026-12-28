# Pro tone per Mixology genre / style from AcousticBrainz (Essentia Bark bands of real releases, Discogs labels), against
# Mixology's style targets (MixAnalysis::targetDb, bass / scoop / air) and Masterology's genreTargetCurve (7 bands).
# Each song: Bark energies in dB vs its own 510 Hz - 2 kHz; median per group. Quality: lossless or MP3 >= 160 kbps.
import sys, math, re, json, statistics as st
import numpy as np
S = "/tmp/claude-0/s/718909840628/scratchpad"
EDGES = np.array([0,50,100,150,200,300,400,510,630,770,920,1080,1270,1480,1720,2000,2320,2700,3150,3700,4400,5300,6400,7700,9500,12000,15500,20500,27000], float)
MID = slice(7, 15)
labels = {}
for line in open(S + "/ab/discogs-train.tsv"):
    f = line.rstrip("\n").split("\t")
    if f[0] != "recordingmbid": labels[f[0]] = set(g for g in f[2:] if g)
prof, rg = {}, {}
for p in ("features.tsv", "features2.tsv"):
    for line in open(S + "/ab/" + p):
        f = line.rstrip("\n").split("\t")
        if f[0] not in labels or len(f) < 39: continue
        try: br = float(f[-1])
        except: br = 0
        if not (f[-2] == "1" or br >= 160000): continue
        b = np.array([float(x) for x in f[1:28]])
        ref = b[MID].sum()
        if ref <= 0: continue
        prof[f[0]] = 10 * np.log10(np.maximum(b, 1e-20) / ref)
        try: rg[f[0]] = float(f[33])
        except: pass
song = open(S + "/don/don_row.tsv").readline().rstrip("\n").split("\t")
sb = np.array([float(x) for x in song[1:28]]); song_p = 10 * np.log10(np.maximum(sb, 1e-20) / sb[MID].sum())

# ---- Mixology's target, carried into Bark bands ------------------------------------------------------------------
def band_hz(b): return 1000.0 * 2 ** ((b - 17) / 3.0)
HZ = np.array([band_hz(b) for b in range(31)])
OV = np.zeros((31, 27))             # share of each 1/3-octave band's energy that falls in each Bark band
for b in range(31):
    lo, hi = HZ[b] / 2 ** (1/6), HZ[b] * 2 ** (1/6)
    for k in range(27):
        ov = min(hi, EDGES[k+1]) - max(lo, EDGES[k])
        if ov > 0: OV[b, k] = ov / (hi - lo)
LF = np.log2(HZ / 1000.0)
G_BASS = np.exp(-np.log2(HZ / 55.0) ** 2 / 2.2); G_SCOOP = -np.exp(-np.log2(HZ / 350.0) ** 2 / 1.2); G_AIR = np.clip((LF - 2.0) / 3.0, 0, 1)
def model_bark(bass, scoop, air):
    bass, scoop, air = np.atleast_1d(bass), np.atleast_1d(scoop), np.atleast_1d(air)
    t = 2.0 + np.outer(bass, G_BASS) + np.outer(scoop, G_SCOOP) + np.outer(air, G_AIR) - 0.6 * LF   # shown (tilted) curve
    e3 = 10 ** ((t - 1.5 * LF) / 10)                                                                 # energy per 1/3 octave
    eb = e3 @ OV
    return 10 * np.log10(eb / eb[:, MID].sum(axis=1, keepdims=True))
FIT = np.arange(1, 26)              # 50 Hz - 15.5 kHz
W = 3 * np.log2(EDGES[FIT + 1] / EDGES[FIT])   # weight = how many 1/3 octaves the Bark band covers (as Mixology counts)
grid = np.array([(b, s, a) for b in np.arange(0, 9.01, 0.25) for s in np.arange(-2, 5.01, 0.25) for a in np.arange(-5, 6.01, 0.25)])
GM = model_bark(grid[:, 0], grid[:, 1], grid[:, 2])
def err(model_rows, target):
    d = model_rows[:, FIT] - target[FIT]
    d = d - (d * W).sum(axis=1, keepdims=True) / W.sum()      # only the shape counts
    return np.sqrt((d * d * W).sum(axis=1) / W.sum())
def fit(target):
    e = err(GM, target); i = int(np.argmin(e))
    return grid[i], e[i]

# ---- Masterology's 7 bands from Bark energies (mean power per Hz, +4.5 dB/oct, lined up on bands 1-5) -------------
MEDGES = [20.0, 65.0, 180.0, 600.0, 1600.0, 3500.0, 8000.0, 20000.0]
def master_bands(p):
    e = 10 ** (p / 10); out = []
    for j in range(7):
        lo, hi = MEDGES[j], MEDGES[j+1]; s = 0.0
        for k in range(27):
            ov = min(hi, EDGES[k+1]) - max(lo, EDGES[k])
            if ov > 0: s += e[k] * ov / (EDGES[k+1] - EDGES[k])
        out.append(10 * math.log10(s / (hi - lo)) + 4.5 * math.log2(math.sqrt(lo * hi) / 1000.0))
    ref = sum(out[1:6]) / 5
    return [v - ref for v in out]
MASTER = {"trapHipHop": [-5.0, 2.0, 0.5, 0.0, -0.5, -2.5, -7.0], "rnb": [-7.0, 1.8, 0.8, 0.0, -0.6, -2.5, -7.0],
          "pop": [-9.0, 1.5, 0.8, 0.0, -0.4, -2.0, -6.5], "edm": [-6.0, 2.0, 0.3, 0.0, -0.4, -2.0, -6.0],
          "rock": [-11.0, 1.0, 1.0, 0.0, 0.0, -2.0, -7.5], "acoustic": [-13.0, 0.5, 1.2, 0.0, -0.4, -2.5, -8.0]}

# ---- groups -----------------------------------------------------------------------------------------------------
def anyl(*ls): return lambda g: any(l in g for l in ls)
def genre_is(name, *notl): return lambda g: name in g and not any(n in g for n in notl)
STYLES = {}
for line in open("/home/user/polisher/dsp/include/polisher/MixHandoff.h"):
    m = re.match(r'\s*\{ "([a-z]+)\.([a-z0-9]+)", "([^"]+)", ([-\d.]+), ([-\d.]+), ([-\d.]+), (\d)', line)
    if m: STYLES[m.group(1) + "." + m.group(2)] = (m.group(3), float(m.group(4)), float(m.group(5)), float(m.group(6)), int(m.group(7)))
GENRES = {   # Mixology genre: (pro group label, test, Masterology genre)
  "hiphop": ("Hip hop (all)", genre_is("hip hop"), "trapHipHop"),
  "trap": ("Trap (Discogs 'Trap') + Crunk", anyl("hip hop---trap", "hip hop---crunk"), "trapHipHop"),
  "rnb": ("Contemporary R&B, RnB/Swing, Neo soul", anyl("funk / soul---contemporary r&b", "hip hop---rnb/swing", "funk / soul---neo soul"), "rnb"),
  "pop": ("Pop (not rock / hip hop)", genre_is("pop", "rock", "hip hop"), "pop"),
  "rock": ("Rock", genre_is("rock"), "rock"),
  "country": ("Country", anyl("folk, world, & country---country"), "pop"),
  "gospel": ("Gospel", anyl("funk / soul---gospel", "folk, world, & country---gospel"), "rnb"),
  "worship": ("(no data: borrow Pop)", None, "pop"),
  "electronic": ("Electronic (not hip hop)", genre_is("electronic", "hip hop"), "edm"),
  "latin": ("Latin", genre_is("latin"), "pop"),
  "afro": ("Reggae, Dancehall, Afrobeat, African", anyl("reggae", "funk / soul---afrobeat", "folk, world, & country---african"), "pop"),
  "jazz": ("Jazz, Blues", anyl("jazz", "blues"), "acoustic"),
  "folk": ("Folk", anyl("folk, world, & country---folk"), "acoustic"),
  "cinematic": ("Score, Soundtrack", anyl("stage & screen---score", "stage & screen---soundtrack"), "acoustic"),
}
SUB = {
  "hiphop.boombap": anyl("hip hop---boom bap", "hip hop---jazzy hip-hop", "hip hop---hardcore hip-hop"),
  "hiphop.westcoast": anyl("hip hop---gangsta"), "hiphop.oldschool": anyl("hip hop---electro"),
  "hiphop.lofi": anyl("hip hop---instrumental"), "hiphop.poprap": anyl("hip hop---pop rap"),
  "rnb.90s": anyl("hip hop---rnb/swing"), "rnb.neosoul": anyl("funk / soul---neo soul"), "rnb.smooth": anyl("funk / soul---contemporary r&b"),
  "rnb.soul": anyl("funk / soul---soul"), "rnb.funk": anyl("funk / soul---funk"),
  "pop.synth": anyl("electronic---synth-pop"), "pop.indie": anyl("pop---indie pop"), "pop.ballad": anyl("pop---ballad"),
  "pop.dance": anyl("electronic---dance-pop", "pop---europop", "electronic---eurodance"),
  "rock.classic": anyl("rock---classic rock"), "rock.hard": anyl("rock---hard rock"), "rock.alternative": anyl("rock---alternative rock"),
  "rock.indie": anyl("rock---indie rock"), "rock.punk": anyl("rock---punk", "rock---pop punk"), "rock.grunge": anyl("rock---grunge"),
  "rock.metal": anyl("rock---heavy metal"), "rock.modernmetal": anyl("rock---nu metal", "rock---metalcore"), "rock.soft": anyl("rock---soft rock"),
  "rock.blues": anyl("rock---blues rock"),
  "country.classic": anyl("folk, world, & country---honky tonk"), "country.bluegrass": anyl("folk, world, & country---bluegrass"),
  "country.southern": anyl("rock---southern rock"), "country.americana": anyl("rock---country rock"),
  "electronic.house": anyl("electronic---house", "electronic---deep house", "electronic---tech house"),
  "electronic.edm": anyl("electronic---electro house", "electronic---progressive house", "electronic---trance"),
  "electronic.techno": anyl("electronic---techno"), "electronic.dnb": anyl("electronic---drum n bass", "electronic---jungle"),
  "electronic.dubstep": anyl("electronic---dubstep"), "electronic.ambient": anyl("electronic---ambient"),
  "latin.reggaeton": anyl("latin---reggaeton"), "latin.salsa": anyl("latin---salsa"),
  "afro.reggae": anyl("reggae---roots reggae", "reggae---reggae"), "afro.dancehall": anyl("reggae---dancehall", "reggae---ragga"),
  "afro.afrobeats": anyl("funk / soul---afrobeat", "jazz---afrobeat", "folk, world, & country---african"),
  "jazz.smooth": anyl("jazz---smooth jazz"), "jazz.blues": anyl("blues"), "jazz.jazz": anyl("jazz"),
  "folk.songwriter": anyl("folk, world, & country---folk", "rock---folk rock"), "folk.indiefolk": anyl("rock---folk rock"),
  "cinematic.score": anyl("stage & screen---score"), "cinematic.orchestral": anyl("classical---classical", "classical---romantic"),
}
def members(test): return [k for k in prof if test(labels[k])]
def med(keys): return np.median(np.array([prof[k] for k in keys]), axis=0)
def region(p, a, b): return 10 * math.log10(sum(10 ** (p[i] / 10) for i in range(a, b)))
def regions(p): return [region(p, 1, 2), region(p, 2, 4), region(p, 4, 7), region(p, 15, 21), region(p, 21, 25)]
out = {"genres": {}, "styles": {}}
print("Bark regions (dB vs 510 Hz-2 kHz): sub 50-100 | bass 100-200 | low-mid 200-510 | presence 2-5.3k | air 5.3-12k")
sf = fit(song_p)
print(f"{'YOUR SONG':40s} {'':>6s}  " + "  ".join(f"{v:6.1f}" for v in regions(song_p)) + f"   fit b/s/a {sf[0][0]:.2f}/{sf[0][1]:.2f}/{sf[0][2]:.2f}")
print("\nGENRES: pro median, best Mixology bass/scoop/air, and how far today's styles are from it (shape RMS dB)")
for g, (lab, test, mg) in GENRES.items():
    if test is None: print(f"{g:11s} {lab}"); continue
    ks = members(test); p = med(ks); (b, s, a), e = fit(p)
    cur = [(k, v) for k, v in STYLES.items() if k.startswith(g + ".")]
    avg = np.mean([[v[1], v[2], v[3]] for _, v in cur], axis=0)
    ecur = err(model_bark(*avg), p)[0]
    mb = master_bands(p)
    out["genres"][g] = {"label": lab, "n": len(ks), "regions": regions(p), "fit": [b, s, a], "fit_rms": e, "current_avg": list(avg),
                        "current_rms": ecur, "master": mb, "master_now": MASTER[mg], "master_genre": mg,
                        "replaygain": st.median([rg[k] for k in ks if k in rg]), "bark": list(p)}
    print(f"{g:11s} {lab[:28]:28s} n={len(ks):5d}  " + "  ".join(f"{v:6.1f}" for v in regions(p))
          + f"   fit {b:.2f}/{s:.2f}/{a:.2f} (rms {e:.2f})   today avg {avg[0]:.2f}/{avg[1]:.2f}/{avg[2]:.2f} (rms {ecur:.2f})   RG {out['genres'][g]['replaygain']:.1f}")
print("\nSTYLES with their own data (n >= 40)")
for k, test in SUB.items():
    ks = members(test)
    if len(ks) < 40: print(f"{k:22s} n={len(ks)} (too few)"); continue
    p = med(ks); (b, s, a), e = fit(p); v = STYLES[k]
    ecur = err(model_bark(v[1], v[2], v[3]), p)[0]
    out["styles"][k] = {"n": len(ks), "fit": [b, s, a], "fit_rms": e, "current": [v[1], v[2], v[3]], "current_rms": ecur, "regions": regions(p)}
    print(f"{k:22s} n={len(ks):5d}  " + "  ".join(f"{x:6.1f}" for x in regions(p)) + f"   fit {b:.2f}/{s:.2f}/{a:.2f} (rms {e:.2f})   today {v[1]:.1f}/{v[2]:.1f}/{v[3]:.1f} (rms {ecur:.2f})")
print("\nMASTEROLOGY bands (Low End, Bass, LowMid, Mid, UpMid, Presence, Air): pro (approx from Bark) vs today's curve")
print(f"{'YOUR SONG (approx)':24s} " + " ".join(f"{v:6.1f}" for v in master_bands(song_p)))
for g, d in out["genres"].items():
    print(f"{g:11s}{d['master_genre']:>12s}  pro " + " ".join(f"{v:6.1f}" for v in d["master"]) + "   now " + " ".join(f"{v:6.1f}" for v in d["master_now"]))
json.dump(out, open(S + "/ab/report.json", "w"), indent=1)
