// Pro targets research (claude/RESUME-HERE.md "Pro targets research"): the kick and the 808 / bass in released songs
// with stems, measured the way Analyze Mix hears tracks with Mixology Link (TrackAnalyzer moments, ~85 ms; a track
// counts while it plays: louder than -70 and within 25 dB of its own loudest moment).
// argv[1]: folder, argv[2..]: song names; reads <name>.mix.wav and, when present, <name>.kick / .bass / .snare / .hats /
// .perc .wav (float WAV, stereo). Prints one line per song:
//   name, moments, overlap, kickVsBassLowDb, kickCrestDb, kickClickDb, bassAudibleDb, kickVsMixDb, kickAttackDb,
//   then loudness vs the kick (K-weighted, energy over the moments each plays) for snare, hats, perc, bass.
#include "mixology/TrackAnalyzer.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <vector>

struct Wav { double sr = 44100; std::vector<std::vector<float>> ch; bool ok = false; };
static Wav readWav (const std::string& path)
{
    std::ifstream f (path, std::ios::binary);
    Wav w;
    if (! f.good()) return w;
    std::vector<char> d ((std::istreambuf_iterator<char> (f)), {});
    size_t p = 12; int nch = 2; const char* data = nullptr; size_t len = 0;
    while (p + 8 <= d.size())
    {
        uint32_t sz; std::memcpy (&sz, &d[p + 4], 4);
        if (! std::memcmp (&d[p], "fmt ", 4)) { uint16_t c; uint32_t r; std::memcpy (&c, &d[p + 10], 2); std::memcpy (&r, &d[p + 12], 4); nch = c; w.sr = r; }
        if (! std::memcmp (&d[p], "data", 4)) { data = &d[p + 8]; len = std::min<size_t> (sz, d.size() - p - 8); break; }
        p += 8 + sz + (sz & 1);
    }
    const size_t n = len / 4 / static_cast<size_t> (nch);
    w.ch.assign (2, std::vector<float> (n));
    for (size_t i = 0; i < n; ++i)
        for (int c = 0; c < 2; ++c) std::memcpy (&w.ch[static_cast<size_t> (c)][i], data + (i * static_cast<size_t> (nch) + static_cast<size_t> (std::min (c, nch - 1))) * 4, 4);
    w.ok = n > 0;
    return w;
}
static double toE (double db) { return std::pow (10.0, db / 10.0); }
static double toDb (double e) { return e > 1.0e-14 ? 10.0 * std::log10 (e) : -120.0; }
static double median (std::vector<double> v) { if (v.empty()) return -999.0; std::nth_element (v.begin(), v.begin() + static_cast<long> (v.size() / 2), v.end()); return v[v.size() / 2]; }
static double rangeE (const mixology::AnalysisFrame& f, int a, int b) { double e = 0.0; for (int i = a; i <= b; ++i) e += toE (f.bandDb[static_cast<size_t> (i)]); return e; }

int main (int argc, char** argv)
{
    const char* roles[] = { "kick", "bass", "snare", "hats", "perc" };
    for (int a = 2; a < argc; ++a)
    {
        const std::string base = std::string (argv[1]) + "/" + argv[a];
        const auto mix = readWav (base + ".mix.wav");
        std::map<std::string, Wav> tr;
        for (const char* r : roles) { auto w = readWav (base + "." + r + ".wav"); if (w.ok) tr[r] = std::move (w); }
        if (! mix.ok || ! tr.count ("kick")) { std::printf ("%s\tnokick\n", argv[a]); continue; }
        const int size = mixology::TrackAnalyzer::sizeFor (mix.sr);
        size_t n = mix.ch[0].size();
        for (auto& [k, w] : tr) n = std::min (n, w.ch[0].size());
        std::map<std::string, mixology::TrackAnalyzer> an;
        mixology::TrackAnalyzer mixAn;
        std::map<std::string, std::vector<mixology::AnalysisFrame>> frames;
        std::vector<mixology::AnalysisFrame> mixFrames;
        for (size_t s = 0; s + static_cast<size_t> (size) <= n; s += static_cast<size_t> (size))
        {
            mixFrames.push_back (mixAn.analyse (mix.ch[0].data() + s, mix.ch[1].data() + s, mix.sr));
            for (auto& [k, w] : tr) frames[k].push_back (an[k].analyse (w.ch[0].data() + s, w.ch[1].data() + s, mix.sr));
        }
        // While a track plays (Analyze Mix's activeIn).
        std::map<std::string, std::vector<bool>> on;
        for (auto& [k, fr] : frames)
        {
            double mx = -120.0;
            for (const auto& f : fr) if (! f.silent) mx = std::max (mx, static_cast<double> (f.loudness));
            for (const auto& f : fr) on[k].push_back (! f.silent && f.loudness > -70.0 && f.loudness > mx - 25.0);
        }
        const auto& K = frames["kick"];
        const size_t m = K.size();
        // Kick and bass together: the share of their 40 - 160 Hz that sits in the same bands (MixAnalysis "kick-bass").
        double shareSum = 0.0, kickLowE = 0.0, bassLowE = 0.0; int together = 0;
        if (tr.count ("bass"))
        {
            const auto& B = frames["bass"];
            for (size_t i = 0; i < m; ++i)
            {
                if (! on["kick"][i] || ! on["bass"][i]) continue;
                double shared = 0.0, kT = 0.0, bT = 0.0;
                for (int b = 3; b <= 9; ++b) { const double k = toE (K[i].bandDb[static_cast<size_t> (b)]), bb = toE (B[i].bandDb[static_cast<size_t> (b)]); shared += std::min (k, bb); kT += k; bT += bb; }
                if (std::min (kT, bT) <= 0.0) continue;
                shareSum += shared / std::min (kT, bT); kickLowE += kT; bassLowE += bT; ++together;
            }
        }
        // The kick on its own while it plays: crest (peak vs RMS in the moment), click (2.5 - 5 kHz vs 40 - 160 Hz),
        // its loudness against the whole mix, and its attack (its loudest moment vs the one after: how fast it falls).
        std::vector<double> crest, click, vsMix, attack;
        for (size_t i = 0; i < m; ++i)
        {
            if (! on["kick"][i]) continue;
            crest.push_back (K[i].peakDb - K[i].rmsDb);
            click.push_back (toDb (rangeE (K[i], 21, 24)) - toDb (rangeE (K[i], 3, 9)));
            if (! mixFrames[i].silent) vsMix.push_back (K[i].loudness - mixFrames[i].loudness);
            if (i + 1 < m && K[i].loudness > K[i + 1].loudness && (i == 0 || K[i].loudness >= K[i - 1].loudness)) attack.push_back (K[i].loudness - K[i + 1].loudness);
        }
        // The 808 / bass: its audible part (80 - 250 Hz) against its deep part (40 - 63 Hz) while it plays.
        std::vector<double> audible;
        if (tr.count ("bass"))
            for (size_t i = 0; i < m; ++i)
                if (on["bass"][i]) audible.push_back (toDb (rangeE (frames["bass"][i], 6, 11)) - toDb (rangeE (frames["bass"][i], 3, 5)));
        // Loudness of each against the kick, energy over the moments each plays (Balance's weights).
        auto loud = [&] (const std::string& k) {
            double e = 0.0; int c = 0;
            for (size_t i = 0; i < m; ++i) if (on[k][i]) { e += toE (frames[k][i].loudness); ++c; }
            return c > 0 ? toDb (e / c) : -999.0;
        };
        const double kL = loud ("kick");
        std::printf ("%s\t%d\t%.3f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f", argv[a], together, together > 0 ? shareSum / together : -1.0,
                     together > 0 ? toDb (kickLowE) - toDb (bassLowE) : -999.0, median (crest), median (click), median (audible), median (vsMix), median (attack));
        for (const char* r : { "snare", "hats", "perc", "bass" }) std::printf ("\t%.2f", tr.count (r) ? loud (r) - kL : -999.0);
        std::printf ("\n");
    }
}
