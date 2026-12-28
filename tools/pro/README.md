# Pro targets research tools

Measure pro songs the way the plug-ins measure a mix, keeping only the numbers (never the audio). Results and the
story so far are in `claude/RESUME-HERE.md`, "Pro targets research". Paths inside the scripts point at a scratch folder:
change them before running again.

C++ tools (built by hand against the engine libraries: `g++ -std=c++20 -O2 -I dsp/include -I <polisher>/dsp/include
<tool>.cpp libmixology_dsp.a libpolisher_dsp.a`):

- `measure_vocal.cpp`: vocal vs beat as Mixology's Analyze Mix measures it, and Masterology's vocal-in-master level
  (`<name>.0.wav` mix, `<name>.4.wav` vocal stem, float WAV). Used on MUSDB18.
- `measure_vocal_lead.cpp`: the same with the lead vocal on its own too (`<name>.5.wav`). Used on MoisesDB.
- `mix_tone.cpp`: a mix's 1/3-octave tone as Mixology's tone view shows it (tilted 1.5 dB/oct, lined up 40 Hz - 16 kHz).
- `master_tone.cpp`: a mix's 7 tone bands as Masterology's Auto-Master measures them (analyseMix bandDb).
- `kick_measure.cpp`: the kick and the 808 / bass as Mixology Link hears tracks (low-end overlap, crest, click, the
  bass's audible part, kick vs mix, each instrument's loudness against the kick). Used on MoisesDB's kick / bass stems.

Python (`py/`):

- `httpzip.py`, `process.py`: read MoisesDB's zip straight from its download link with range requests, one song at a
  time: add the stems up (mix, all vocals, lead vocal), run the C++ tools, delete the audio. The link is personal and
  expires after 7 days: never commit it.
- `process_kick.py`: the same, adding up the kick, snare, hi-hat, percussion and bass tracks for kick_measure.
- `make_tables.py`: Mixology's ProTone.cpp / protone.js and Masterology's genre curves from the measurements.
- `ab_extract.py`: AcousticBrainz MediaEval feature chunks (Zenodo 2553414, CC0) -> one row of numbers per recording
  (Bark bands, loudness, codec / bit rate).
- `ab_song.py`: one song through Essentia's MusicExtractor (the analysis AcousticBrainz ran), for like-for-like checks.
- `thirds.py`, `report.py`, `view.py`: Bark bands -> Mixology's 1/3-octave view and Masterology's 7 bands; medians per
  Discogs genre / style; fits of Mixology's bass / scoop / air; what Mixology's tone view would say about pro songs.
- `validate.py`: the Bark conversion against direct measurement on the same songs (MUSDB18 mixes).
