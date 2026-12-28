# One MoisesDB song at a time: pull its stems out of the remote zip, add them up (mix, all vocals, lead vocal), measure
# with Mixology's and Masterology's own code, keep only the numbers, delete the audio.
# argv: tooldir, url file, meta.json, work dir, results tsv, song ids...
import sys, os, json, struct, subprocess, time, shutil
import numpy as np
sys.path.insert(0, sys.argv[1]); from httpzip import open_zip
tool, urlf, metaf, work, outf = sys.argv[1:6]
ids = sys.argv[6:]
meta = json.load(open(metaf))
P = os.path.dirname(tool.rstrip("/")) + "/protool/"
def decode(b):
    assert b[:4] == b"RIFF" and b[8:12] == b"WAVE", "not wav"
    p, fmt, data = 12, None, None
    while p + 8 <= len(b):
        cid, sz = b[p:p+4], struct.unpack("<I", b[p+4:p+8])[0]
        if cid == b"fmt ": fmt = struct.unpack("<HHIIHH", b[p+8:p+24])
        if cid == b"data": data = b[p+8:p+8+sz]; break
        p += 8 + sz + (sz & 1)
    tag, ch, sr, _, _, bits = fmt
    # (MoisesDB stems are all 24-bit PCM; WAVE_FORMAT_EXTENSIBLE float is not handled)
    if bits == 16: x = np.frombuffer(data[:len(data)//2*2], "<i2").astype(np.float32) / 32768.0
    elif bits == 24:
        a = np.frombuffer(data[:len(data)//3*3], np.uint8).reshape(-1, 3)
        x = ((a[:, 0].astype(np.int32) | (a[:, 1].astype(np.int32) << 8) | (a[:, 2].astype(np.int32) << 16)) << 8 >> 8).astype(np.float32) / 8388608.0
    elif bits == 32 and tag == 3: x = np.frombuffer(data[:len(data)//4*4], "<f4").astype(np.float32)
    elif bits == 32: x = np.frombuffer(data[:len(data)//4*4], "<i4").astype(np.float32) / 2147483648.0
    else: raise ValueError(f"bits {bits}")
    x = x[: len(x) // ch * ch].reshape(-1, ch)
    if ch == 1: x = np.repeat(x, 2, axis=1)
    return sr, x[:, :2], (tag, ch, sr, bits)
def write(path, sr, x):
    x = np.ascontiguousarray(x, dtype="<f4")
    with open(path, "wb") as f:
        n = x.size * 4
        f.write(b"RIFF" + struct.pack("<I", 36 + n) + b"WAVEfmt " + struct.pack("<IHHIIHH", 16, 3, 2, sr, sr * 8, 8, 32) + b"data" + struct.pack("<I", n))
        f.write(x.tobytes())
url = open(urlf).read().strip()
z = open_zip(url, buf=4 << 20)
byname = {i.filename: i for i in z.infolist()}
for sid in ids:
    t0 = time.time()
    d = meta[sid]
    acc = {"mix": None, "voc": None, "lead": None}; sr0 = None; fmts = set(); nbytes = 0
    def add(k, x):
        a = acc[k]
        if a is None: acc[k] = x.copy(); return
        if len(x) > len(a): a = np.vstack([a, np.zeros((len(x) - len(a), 2), np.float32)]); acc[k] = a
        a[: len(x)] += x
    for s in d["stems"]:
        for t in s["tracks"]:
            name = f"moisesdb/moisesdb_v0.1/{sid}/{s['stemName']}/{t['id']}.{t.get('extension', 'wav')}"
            if name not in byname: print("missing", name, file=sys.stderr); continue
            b = z.read(byname[name]); nbytes += byname[name].compress_size
            sr, x, f = decode(b); fmts.add(f)
            if sr0 is None: sr0 = sr
            assert sr == sr0, "rate mismatch"
            add("mix", x)
            if s["stemName"] == "vocals":
                add("voc", x)
                if t["trackType"].startswith("lead_"): add("lead", x)
    os.makedirs(work, exist_ok=True)
    row = [sid, d["genre"], d["artist"].strip(), d["song"]]
    if acc["voc"] is None:
        row += ["novocal"]
    else:
        n = len(acc["mix"])
        for k in ("voc", "lead"):
            if acc[k] is None: acc[k] = np.zeros((n, 2), np.float32)
            if len(acc[k]) < n: acc[k] = np.vstack([acc[k], np.zeros((n - len(acc[k]), 2), np.float32)])
        peak = float(np.abs(acc["mix"]).max())
        write(f"{work}/{sid}.0.wav", sr0, acc["mix"]); write(f"{work}/{sid}.4.wav", sr0, acc["voc"]); write(f"{work}/{sid}.5.wav", sr0, acc["lead"])
        m = subprocess.run([P + "measure_vocal_lead", work, sid], capture_output=True, text=True).stdout.strip().split("\t")
        tone = subprocess.run([P + "mix_tone", f"{work}/{sid}.0.wav"], capture_output=True, text=True).stdout.split()
        row += m[1:] + [f"{peak:.3f}", f"{n / sr0:.0f}", ",".join(tone[1::2])]
        for k in (0, 4, 5): os.remove(f"{work}/{sid}.{k}.wav")
    with open(outf, "a") as f: f.write("\t".join(str(v) for v in row) + "\n")
    print(f"{sid} {d['genre']} {nbytes/1e6:.0f}MB {time.time()-t0:.0f}s {sorted(fmts)}", file=sys.stderr, flush=True)
