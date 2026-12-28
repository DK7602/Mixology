// Pro songs (MUSDB18 stems): where the vocal sits against the beat, measured as Mixology's Analyze Mix measures it
// (85 ms moments, K-weighted loudness, the vocal while it sings, the middle value), and Masterology's vocal level
// (measureStemLevels on the finished mix, the number Auto-Master compares with its norm).
#include "mixology/TrackAnalyzer.h"
#include "polisher/LoudnessTargeting.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <string>
#include <vector>

struct Wav { double sr = 44100; std::vector<std::vector<float>> ch; };
static Wav readWav (const std::string& path)
{
    std::ifstream f (path, std::ios::binary);
    std::vector<char> d ((std::istreambuf_iterator<char> (f)), {});
    Wav w; size_t p = 12; int nch = 2; const char* data = nullptr; size_t len = 0;
    while (p + 8 <= d.size())
    {
        uint32_t sz; std::memcpy (&sz, &d[p + 4], 4);
        if (! std::memcmp (&d[p], "fmt ", 4)) { uint16_t c; uint32_t r; std::memcpy (&c, &d[p + 10], 2); std::memcpy (&r, &d[p + 12], 4); nch = c; w.sr = r; }
        if (! std::memcmp (&d[p], "data", 4)) { data = &d[p + 8]; len = std::min<size_t> (sz, d.size() - p - 8); break; }
        p += 8 + sz + (sz & 1);
    }
    const size_t n = len / 4 / static_cast<size_t> (nch);
    w.ch.assign (static_cast<size_t> (nch), std::vector<float> (n));
    for (size_t i = 0; i < n; ++i)
        for (int c = 0; c < nch; ++c) std::memcpy (&w.ch[static_cast<size_t> (c)][i], data + (i * static_cast<size_t> (nch) + static_cast<size_t> (c)) * 4, 4);
    return w;
}
static double median (std::vector<double> v) { std::nth_element (v.begin(), v.begin() + static_cast<long> (v.size() / 2), v.end()); return v[v.size() / 2]; }

int main (int argc, char** argv)
{
    // argv[1]: folder; argv[2..]: song names ("<name>.0.wav" mix, "<name>.4.wav" all vocals, "<name>.5.wav" lead vocal)
    for (int a = 2; a < argc; ++a)
    {
        const std::string base = std::string (argv[1]) + "/" + argv[a];
        const auto mix = readWav (base + ".0.wav"), voc = readWav (base + ".4.wav"), lead = readWav (base + ".5.wav");
        const size_t n = std::min (mix.ch[0].size(), voc.ch[0].size());
        std::vector<float> bl (n), br (n);
        for (size_t i = 0; i < n; ++i) { bl[i] = mix.ch[0][i] - voc.ch[0][i]; br[i] = mix.ch[1][i] - voc.ch[1][i]; }
        auto ratioOf = [&] (const Wav& v, int& count) {
            mixology::TrackAnalyzer va, ba;
            const int size = mixology::TrackAnalyzer::sizeFor (mix.sr);
            std::vector<double> vl, bLoud;
            for (size_t s = 0; s + static_cast<size_t> (size) <= n; s += static_cast<size_t> (size))
            {
                const auto fv = va.analyse (v.ch[0].data() + s, v.ch[1].data() + s, mix.sr);
                const auto fb = ba.analyse (bl.data() + s, br.data() + s, mix.sr);
                vl.push_back (fv.silent ? -120.0 : fv.loudness);
                bLoud.push_back (fb.silent ? -120.0 : fb.loudness);
            }
            const double maxV = vl.empty() ? -120.0 : *std::max_element (vl.begin(), vl.end());
            std::vector<double> ratios;
            for (size_t i = 0; i < vl.size(); ++i)
                if (vl[i] > -70.0 && vl[i] > maxV - 25.0 && bLoud[i] > -100.0) ratios.push_back (vl[i] - bLoud[i]);
            count = static_cast<int> (ratios.size());
            return ratios.size() >= 5 ? median (ratios) : -999.0;
        };
        int nAll = 0, nLead = 0;
        const double rAll = ratioOf (voc, nAll), rLead = ratioOf (lead, nLead);
        polisher::AudioClip clip; clip.sampleRate = mix.sr; clip.channels = mix.ch;
        const auto st = polisher::measureStemLevels (clip);
        std::printf ("%s\t%d\t%.2f\t%d\t%.2f\t%.2f\n", argv[a], nAll, rAll, nLead, rLead, st[0]);
    }
}
