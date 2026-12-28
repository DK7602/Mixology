# Bark band energies (Essentia, AcousticBrainz) -> Mixology's 1/3-octave bands (energy spread evenly over each Bark band's
# Hz), tilted +1.5 dB/oct and lined up on the 40 Hz - 16 kHz average, as MixAnalysis shows a mix against its style.
import math
EDGES = [0,50,100,150,200,300,400,510,630,770,920,1080,1270,1480,1720,2000,2320,2700,3150,3700,4400,5300,6400,7700,9500,12000,15500,20500,27000]
def band_hz(b): return 1000.0 * 2 ** ((b - 17) / 3.0)
def thirds(bark, power=1.0):
    out = []
    for b in range(31):
        lo, hi = band_hz(b) / 2 ** (1/6), band_hz(b) * 2 ** (1/6)
        e = 0.0
        for k in range(27):
            a, z = EDGES[k], EDGES[k + 1]
            ov = min(hi, z) - max(lo, a)
            if ov > 0: e += (bark[k] ** power) * ov / (z - a)
        out.append(10 * math.log10(max(e, 1e-30)) + 1.5 * math.log2(band_hz(b) / 1000.0))
    mean = sum(out[3:30]) / 27.0
    return [v - mean for v in out]
