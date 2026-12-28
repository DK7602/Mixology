# Reads an AcousticBrainz MediaEval features tar (stdin, already decompressed) and writes one compact row per recording:
# mbid, barkbands mean (27, energy), energy bands low / middle_low / middle_high / high (mean), average_loudness,
# loudness_ebu128 integrated + range, dynamic_complexity, spectral_centroid mean. Only numbers are kept.
import sys, tarfile, json
out = open(sys.argv[1], "a")
n = 0
with tarfile.open(fileobj=sys.stdin.buffer, mode="r|*") as tf:
    for m in tf:
        if not m.isfile() or not m.name.endswith(".json"):
            continue
        try:
            d = json.load(tf.extractfile(m))
            ll = d["lowlevel"]
            bark = ll["barkbands"]["mean"]
            eb = [ll["spectral_energyband_" + k]["mean"] for k in ("low", "middle_low", "middle_high", "high")]
            ebu = ll.get("loudness_ebu128", {})
            row = [m.name.rsplit("/", 1)[-1].split(".")[0].split("-")[0:5]]
            mbid = "-".join(row[0])
            ap = d.get("metadata", {}).get("audio_properties", {})
            vals = [*bark, *eb, ll.get("average_loudness", ""), ap.get("replay_gain", ""), ll.get("dynamic_complexity", ""),
                    ll["spectral_centroid"]["mean"], ap.get("codec", ""), int(bool(ap.get("lossless", False))), ap.get("bit_rate", "")]
            out.write(mbid + "\t" + "\t".join(str(v) for v in vals) + "\n")
            n += 1
            if n % 20000 == 0:
                out.flush(); print(n, file=sys.stderr, flush=True)
        except Exception as e:
            continue
print("done", n, file=sys.stderr)
