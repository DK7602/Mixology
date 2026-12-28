// A song's tone as Masterology's Auto-Master measures it (analyseMix bandDb: 7 bands, 4.5 dB/oct tilt, lined up on bands 1-5).
#include "polisher/AutoMaster.h"
#include <cstdio>
#include <cstring>
#include <fstream>
#include <vector>
int main (int, char** argv)
{
    std::ifstream f (argv[1], std::ios::binary);
    std::vector<char> d ((std::istreambuf_iterator<char> (f)), {});
    size_t p = 12; int ch = 2, bits = 32; double sr = 48000; const char* data = nullptr; size_t len = 0;
    while (p + 8 <= d.size())
    {
        uint32_t sz; std::memcpy (&sz, &d[p + 4], 4);
        if (! std::memcmp (&d[p], "fmt ", 4)) { uint16_t c, b; uint32_t r; std::memcpy (&c, &d[p + 10], 2); std::memcpy (&r, &d[p + 12], 4); std::memcpy (&b, &d[p + 22], 2); ch = c; sr = r; bits = b; }
        if (! std::memcmp (&d[p], "data", 4)) { data = &d[p + 8]; len = std::min<size_t> (sz, d.size() - p - 8); break; }
        p += 8 + sz + (sz & 1);
    }
    const size_t n = len / (bits / 8) / static_cast<size_t> (ch);
    polisher::AudioClip clip; clip.sampleRate = sr; clip.channels.assign (2, std::vector<float> (n));
    for (size_t i = 0; i < n; ++i)
        for (int c = 0; c < 2; ++c)
        {
            const size_t k = i * ch + (ch > 1 ? c : 0);
            float v;
            if (bits == 32) std::memcpy (&v, data + k * 4, 4);
            else if (bits == 24) { int32_t x = (static_cast<uint8_t> (data[k * 3]) | (static_cast<uint8_t> (data[k * 3 + 1]) << 8) | (static_cast<int8_t> (data[k * 3 + 2]) << 16)); v = x / 8388608.0f; }
            else { int16_t x; std::memcpy (&x, data + k * 2, 2); v = x / 32768.0f; }
            clip.channels[static_cast<size_t> (c)][i] = v;
        }
    const auto a = polisher::analyseMix (clip);
    for (double v : a.bandDb) std::printf ("%.2f ", v);
    std::printf ("\n");
}
