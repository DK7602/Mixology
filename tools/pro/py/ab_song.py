# The user's song through Essentia's MusicExtractor (the analysis AcousticBrainz ran): barkbands mean, energy bands,
# replay gain, average loudness. Prints one row in features.tsv's column order (mbid "song").
import sys, essentia, essentia.standard as es
essentia.log.warningActive = False
pool, frames = es.MusicExtractor(lowlevelStats=["mean"], rhythmStats=["mean"], tonalStats=["mean"])(sys.argv[1])
bark = list(pool["lowlevel.barkbands.mean"])
eb = [pool["lowlevel.spectral_energyband_" + k + ".mean"] for k in ("low", "middle_low", "middle_high", "high")]
vals = [*bark, *eb, pool["lowlevel.average_loudness"], pool["metadata.audio_properties.replay_gain"], pool["lowlevel.dynamic_complexity"],
        pool["lowlevel.spectral_centroid.mean"], "wav", 1, 0]
print("song\t" + "\t".join(str(v) for v in vals))
print("integrated LUFS", pool["lowlevel.loudness_ebu128.integrated"] if "lowlevel.loudness_ebu128.integrated" in pool.descriptorNames() else "n/a", file=sys.stderr)
