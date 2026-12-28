#pragma once

#include <array>
#include <string>
#include <vector>

namespace mixology::mix
{
    /** The tone each style aims for (Analyze Mix's target, the Tone page's red line), measured on released songs
        instead of guessed: dB per 1/3-octave band (bandHz 0 - 30), as the tone view shows a mix (+1.5 dB/oct tilt,
        lined up on its 40 Hz - 16 kHz average). Numbers in ProTone.cpp, written by tools/pro/py/make_tables.py from
        the measurements (claude/RESUME-HERE.md, "Pro targets research"); plugin/ui/protone.js has the same (tests check). */
    struct ProToneCurve
    {
        const char* key;      // "hiphop.boombap"
        const char* source;   // where the numbers come from ("measured: ...", "genre curve + this style's character")
        std::array<float, 31> db;
    };
    struct ProToneGenre
    {
        const char* key;      // "hiphop"
        const char* source;   // "measured: ..." or "borrowed ..."
        double bass, scoop, air;   // its styles' average character (styles without a curve of their own move from here)
        std::array<float, 31> db;
    };

    /** The style's own curve, else nullptr. */
    const ProToneCurve* proToneStyle (const std::string& key) noexcept;
    /** The genre's curve ("hiphop"), else nullptr. */
    const ProToneGenre* proToneGenre (const std::string& key) noexcept;
    /** All styles (tests). */
    std::vector<const ProToneCurve*> proToneStyles();
}
