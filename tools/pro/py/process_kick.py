# MoisesDB, one song at a time: the kick, snare, hi-hat, percussion and bass tracks and the whole mix added up from the
# stems, measured with kick_measure (as Mixology Link hears tracks), audio deleted. Only the numbers are kept.
# argv: tool dir (this folder), kick_measure binary, url file, meta.json, work dir, results tsv, song ids...
import sys, os, json, struct, subprocess, time
import numpy as np
sys.path.insert(0, sys.argv[1]); from httpzip import open_zip
_, tooldir, binary, urlf, metaf, work, outf, *ids = sys.argv
meta = json.load(open(metaf))
def decode(b):
    assert b[:4] == b"RIFF" and b[8:12] == b"WAVE", "not wav"
    p, fmt, data = 12, None, None
    while p + 8 <= len(b):
        cid, sz = b[p:p+4], struct.unpack("<I", b[p+4:p+8])[0]
        if cid == b"fmt ": fmt = struct.unpack("<HHIIHH", b[p+8:p+24])
        if cid == b"data": data = b[p+8:p+8+sz]; break
        p += 8 + sz + (sz & 1)
    tag, ch, sr, _, _, bits = fmt
    if bits == 16: x = np.frombuffer(data[:len(data)//2*2], "<i2").astype(np.float32) / 32768.0
    elif bits == 24:
        a = np.frombuffer(data[:len(data)//3*3], np.uint8).reshape(-1, 3)
        x = ((a[:, 0].astype(np.int32) | (a[:, 1].astype(np.int32) << 8) | (a[:, 2].astype(np.int32) << 16)) << 8 >> 8).astype(np.float32) / 8388608.0
    elif bits == 32 and tag == 3: x = np.frombuffer(data[:len(data)//4*4], "<f4").astype(np.float32)
    else: x = np.frombuffer(data[:len(data)//4*4], "<i4").astype(np.float32) / 2147483648.0
    x = x[: len(x) // ch * ch].reshape(-1, ch)
    if ch == 1: x = np.repeat(x, 2, axis=1)
    return sr, x[:, :2]
def write(path, sr, x):
    x = np.ascontiguousarray(x, dtype="<f4")
    with open(path, "wb") as f:
        n = x.size * 4
        f.write(b"RIFF" + struct.pack("<I", 36 + n) + b"WAVEfmt " + struct.pack("<IHHIIHH", 16, 3, 2, sr, sr * 8, 8, 32) + b"data" + struct.pack("<I", n))
        f.write(x.tobytes())
ROLE = lambda stem, tt: ("kick" if tt == "kick_drum" else "snare" if tt == "snare_drum" else "hats" if tt == "hi_hat" else None) if stem == "drums" \
       else "perc" if stem == "percussion" else "bass" if stem == "bass" else None
z = open_zip(open(urlf).read().strip(), buf=4 << 20)
byname = {i.filename: i for i in z.infolist()}
os.makedirs(work, exist_ok=True)
for sid in ids:
    t0 = time.time(); d = meta[sid]; acc = {}; sr0 = None
    def add(k, x):
        a = acc.get(k)
        if a is None: acc[k] = x.copy(); return
        if len(x) > len(a): a = np.vstack([a, np.zeros((len(x) - len(a), 2), np.float32)]); acc[k] = a
        a[: len(x)] += x
    for s in d["stems"]:
        for t in s["tracks"]:
            name = f"moisesdb/moisesdb_v0.1/{sid}/{s['stemName']}/{t['id']}.{t.get('extension', 'wav')}"
            if name not in byname: continue
            sr, x = decode(z.read(byname[name])); sr0 = sr0 or sr
            add("mix", x)
            r = ROLE(s["stemName"], t["trackType"])
            if r: add(r, x)
    n = len(acc["mix"])
    for k, x in acc.items():
        if len(x) < n: x = np.vstack([x, np.zeros((n - len(x), 2), np.float32)])
        write(f"{work}/{sid}.{k}.wav", sr0, x)
    out = subprocess.run([binary, work, sid], capture_output=True, text=True).stdout.strip()
    for k in acc: os.remove(f"{work}/{sid}.{k}.wav")
    with open(outf, "a") as f: f.write(d["genre"] + "\t" + out + "\n")
    print(f"{sid} {d['genre']} {time.time()-t0:.0f}s", file=sys.stderr, flush=True)
