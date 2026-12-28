// A song's 1/3-octave band energies as Mixology's Analyze Mix hears it on the Stereo Out (TrackAnalyzer moments,
// mean energy per band over the non-silent moments), printed tilted and lined up as MixAnalysis does.
#include "mixology/TrackAnalyzer.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
int main (int, char** argv)
{
    std::ifstream f (argv[1], std::ios::binary);
    std::vector<char> d ((std::istreambuf_iterator<char> (f)), {});
    size_t p = 12; int ch = 2; double sr = 48000; const char* data = nullptr; size_t len = 0; int bits = 32; int fmt = 3;
    while (p + 8 <= d.size())
    {
        uint32_t sz; std::memcpy (&sz, &d[p + 4], 4);
        if (! std::memcmp (&d[p], "fmt ", 4)) { uint16_t c, b, fm; uint32_t r; std::memcpy (&fm, &d[p + 8], 2); std::memcpy (&c, &d[p + 10], 2); std::memcpy (&r, &d[p + 12], 4); std::memcpy (&b, &d[p + 22], 2); ch = c; sr = r; bits = b; fmt = fm; }
        if (! std::memcmp (&d[p], "data", 4)) { data = &d[p + 8]; len = std::min<size_t> (sz, d.size() - p - 8); break; }
        p += 8 + sz + (sz & 1);
    }
    const size_t n = len / (bits / 8) / static_cast<size_t> (ch);
    std::vector<float> l (n), r (n);
    for (size_t i = 0; i < n; ++i)
    {
        float a, b;
        if (bits == 32) { std::memcpy (&a, data + (i * ch) * 4, 4); std::memcpy (&b, data + (i * ch + (ch > 1 ? 1 : 0)) * 4, 4); }
        else { int16_t x, y; std::memcpy (&x, data + (i * ch) * 2, 2); std::memcpy (&y, data + (i * ch + (ch > 1 ? 1 : 0)) * 2, 2); a = x / 32768.0f; b = y / 32768.0f; }
        l[i] = a; r[i] = b;
    }
    (void) fmt;
    mixology::TrackAnalyzer an;
    const int size = mixology::TrackAnalyzer::sizeFor (sr);
    std::vector<double> e (mixology::kBands, 0.0);
    int m = 0;
    for (size_t s = 0; s + static_cast<size_t> (size) <= n; s += static_cast<size_t> (size))
    {
        const auto fr = an.analyse (l.data() + s, r.data() + s, sr);
        if (fr.silent) continue;
        for (int b = 0; b < mixology::kBands; ++b) e[b] += std::pow (10.0, fr.bandDb[b] / 10.0);
        ++m;
    }
    double mean = 0.0;
    std::vector<double> db (mixology::kBands);
    for (int b = 0; b < mixology::kBands; ++b) db[b] = 10.0 * std::log10 (e[b] / m + 1e-30) + 1.5 * std::log2 (mixology::bandHz (b) / 1000.0);
    for (int b = 3; b <= 29; ++b) mean += db[b];
    mean /= 27.0;
    for (int b = 0; b < mixology::kBands; ++b) std::printf ("%.1f\t%.2f\n", mixology::bandHz (b), db[b] - mean);
}
