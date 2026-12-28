# What Mixology's tone view would say about the pro medians: pro (Bark -> 1/3 octave, tilted, lined up) minus the
# style's target (targetDb lined up the same way), per 1/3-octave band. Positive = pros have more there than the target.
import json, math, sys
import numpy as np
sys.path.insert(0, "/tmp/claude-0/s/718909840628/scratchpad/abtool")
from thirds import thirds, band_hz
S = "/tmp/claude-0/s/718909840628/scratchpad"
R = json.load(open(S + "/ab/report.json"))
def target(bass, scoop, air):
    t = []
    for b in range(31):
        hz = band_hz(b); lf = math.log2(hz / 1000)
        t.append(2.0 + bass * math.exp(-math.log2(hz / 55) ** 2 / 2.2) - scoop * math.exp(-math.log2(hz / 350) ** 2 / 1.2) + air * min(max((lf - 2) / 3, 0), 1) - 0.6 * lf)
    m = sum(t[3:30]) / 27
    return [v - m for v in t]
SHOW = [3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29]
print("band Hz       " + " ".join(f"{band_hz(b):6.0f}" for b in SHOW))
don = [float(l.split()[1]) for l in open(S + "/don/don_mixbands.tsv")]
def row(name, v): print(f"{name:13s}" + " ".join(f"{v[b]:6.1f}" for b in SHOW))
for g, style in (("hiphop", (4.0, 1.5, 2.0)), ("trap", (6.0, 2.0, 2.5)), ("rnb", (3.5, 1.0, 1.5)), ("pop", (3.0, 1.5, 3.0)), ("rock", (2.5, 1.0, 1.5)), ("electronic", (4.0, 1.5, 2.5))):
    bark = [10 ** (x / 10) for x in R["genres"][g]["bark"]]
    p = thirds(bark); t = target(*style)
    print(f"--- {g} (style {style})")
    row("pro", p); row("target", t); row("pro-target", [a - b for a, b in zip(p, t)])
    if g == "hiphop": row("YOU (direct)", don); row("YOU-target", [a - b for a, b in zip(don, t)]); row("YOU-pro", [a - b for a, b in zip(don, p)])
