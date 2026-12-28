# How well Bark bands (Essentia) predict Mixology's 1/3-octave view and Masterology's 7 bands, on songs measured both ways.
import sys, math
import numpy as np
sys.path.insert(0, "/tmp/claude-0/s/718909840628/scratchpad/abtool")
from thirds import thirds, band_hz
S = "/tmp/claude-0/s/718909840628/scratchpad"
ess = {l.split("\t")[0]: [float(x) for x in l.rstrip("\n").split("\t")[1:28]] for l in open(S + "/val/ess.tsv")}
dire = {l.split("\t")[0]: [float(x) for x in l.rstrip("\n").split("\t")[1].split(",")] for l in open(S + "/val/direct.tsv")}
mast = {l.split("\t")[0]: [float(x) for x in l.rstrip("\n").split("\t")[1].strip(",").split(",")] for l in open(S + "/val/master.tsv")}
exec(open(S + "/abtool/report.py").read().split("# ---- Masterology's 7 bands")[1].split("MASTER = ")[0].replace("bands from Bark energies (mean power per Hz, +4.5 dB/oct, lined up on bands 1-5) -------------", ""), globals()) if False else None
EDGES = [0,50,100,150,200,300,400,510,630,770,920,1080,1270,1480,1720,2000,2320,2700,3150,3700,4400,5300,6400,7700,9500,12000,15500,20500,27000]
MEDGES = [20.0, 65.0, 180.0, 600.0, 1600.0, 3500.0, 8000.0, 20000.0]
def master_bands(e):
    out = []
    for j in range(7):
        lo, hi = MEDGES[j], MEDGES[j+1]; s = 0.0
        for k in range(27):
            ov = min(hi, EDGES[k+1]) - max(lo, EDGES[k])
            if ov > 0: s += e[k] * ov / (EDGES[k+1] - EDGES[k])
        out.append(10 * math.log10(s / (hi - lo)) + 4.5 * math.log2(math.sqrt(lo * hi) / 1000.0))
    ref = sum(out[1:6]) / 5
    return [v - ref for v in out]
names = [n for n in ess if n in dire and n in mast]
D = np.array([[a - b for a, b in zip(thirds(ess[n]), dire[n])] for n in names])
print(len(names), "songs. Mixology view, Bark-converted minus direct, per 1/3-octave band: mean / spread (sd)")
for b in range(3, 30):
    print(f"{band_hz(b):7.0f} Hz  {D[:, b].mean():6.2f}  {D[:, b].std():5.2f}")
M = np.array([[a - b for a, b in zip(master_bands(ess[n]), mast[n])] for n in names])
print("Masterology bands, Bark-converted minus exact: mean / sd")
for j, nm in enumerate(["LowEnd", "Bass", "LowMid", "Mid", "UpMid", "Pres", "Air"]): print(f"{nm:7s} {M[:, j].mean():6.2f} {M[:, j].std():5.2f}")
