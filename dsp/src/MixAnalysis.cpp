#include "mixology/MixAnalysis.h"

#include "mixology/BridgeProtocol.h"
#include "mixology/MixPlanner.h"
#include "mixology/Pack.h"
#include "mixology/ProTone.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <map>
#include <numeric>
#include <regex>
#include <set>

namespace mixology::mix
{
    namespace
    {
        double toE (double db) { return std::pow (10.0, db / 10.0); }
        double toDb (double e) { return e > 1.0e-14 ? 10.0 * std::log10 (e) : -120.0; }

        std::string fmt1 (double v)
        {
            char b[32];
            std::snprintf (b, sizeof (b), "%.1f", v);
            return b;
        }
        std::string fmt0 (double v)
        {
            char b[32];
            std::snprintf (b, sizeof (b), "%.0f", v);
            return b;
        }
        std::string signedDb (double v) { return (v >= 0.05 ? "+" : "") + fmt1 (v) + " dB"; }

        std::string quoteName (const std::string& n) { return "'" + n + "'"; }

        std::string joinNames (const std::vector<std::string>& names, std::size_t max = 3)
        {
            std::string out;
            for (std::size_t i = 0; i < names.size() && i < max; ++i)
            {
                if (i > 0) out += i + 1 == std::min (names.size(), max) ? " and " : ", ";
                out += "'" + names[i] + "'";
            }
            if (names.size() > max) out += " and " + std::to_string (names.size() - max) + " more";
            return out;
        }

        // Band ranges (indices into the 31 one-third-octave bands)
        constexpr int kSubTo = 5;      // <= 63 Hz
        constexpr int kLowTo = 9;      // <= 158 Hz
        constexpr int kHpTo = 7;       // <= 100 Hz: what a high-pass on a non-bass track would remove
        constexpr int kMudFrom = 10, kMudTo = 14;      // 200 - 500 Hz
        constexpr int kBoxFrom = 14, kBoxTo = 16;      // 500 - 800 Hz: boxy, cardboard
        constexpr int kMidFrom = 15, kMidTo = 20;      // 630 Hz - 2 kHz
        constexpr int kPresFrom = 19, kPresTo = 23;    // 1.6 - 4 kHz: where words are understood
        constexpr int kHarshFrom = 21, kHarshTo = 24;  // 2.5 - 5 kHz
        constexpr int kHighFrom = 25;                  // >= 6.3 kHz
        constexpr int kAirFrom = 26, kAirTo = 29;      // 8 - 16 kHz
        constexpr int kKickBassFrom = 3, kKickBassTo = 9;   // 40 - 160 Hz

        double rangeE (const std::array<float, kBands>& db, int from, int to, double offset = 0.0)
        {
            double e = 0.0;
            for (int b = from; b <= to; ++b) e += toE (db[static_cast<std::size_t> (b)] + offset);
            return e;
        }
        double rangeE (const std::vector<double>& db, int from, int to)
        {
            double e = 0.0;
            for (int b = from; b <= to; ++b) e += toE (db[static_cast<std::size_t> (b)]);
            return e;
        }

        // How far above (+) or below (-) the rest of the mix the vocals sit in released songs, per genre (dB, K-weighted
        // loudness while the vocal sings, the middle value), measured the way Analyze Mix measures it on songs with
        // stems: MoisesDB (240 songs: rap -1.9, pop -1.8, singer-songwriter -2.7, rock -2.8, electronic -3.9) and
        // MUSDB18 (144, mostly rock / pop: -2.8). Genres without enough songs borrow the closest: trap, R&B and afro
        // from rap and pop; gospel, worship and latin from pop; country, folk, jazz and cinematic from
        // singer-songwriter. (Until v0.43 these were guesses 3 - 4 dB louder.)
        double vocalTarget (const std::string& styleKey)
        {
            const auto genre = styleKey.substr (0, styleKey.find ('.'));
            if (genre == "rock") return -3.0;
            if (genre == "electronic") return -4.0;
            if (genre == "country" || genre == "folk" || genre == "jazz" || genre == "cinematic") return -2.5;
            return -2.0;   // hip hop, trap, R&B, pop, gospel, worship, latin, afro
        }

        // Left and right energy of a frame (from its level and balance), optionally after a fader.
        std::pair<double, double> leftRight (const AnalysisFrame& f, double faderDb = 0.0)
        {
            const double ms = toE (f.rmsDb + faderDb);       // mean square of the average channel
            const double r = toE (f.balanceDb);              // left / right
            return { 2.0 * ms * r / (1.0 + r), 2.0 * ms / (1.0 + r) };
        }
        constexpr double kVocalTolerance = 3.0;

        struct Acc   // one track over the whole listening time
        {
            std::uint32_t key = 0;
            std::string name;
            bool faderKnown = false;
            double maxLoud = -120.0;
            int seen = 0, active = 0;
            double loudE = 0.0, crestSum = 0.0, widthSum = 0.0, corrSum = 0.0, peak = -120.0, leftE = 0.0, rightE = 0.0;
            std::array<double, kBands> bandE {}, sideE {};
            std::vector<int> momentIndex;   // moments where it was active
            std::vector<double> rmsE, peaks;   // per active moment, before the fader (energy, dBFS)
            std::vector<double> lowE;          // per active moment: its low end (up to 160 Hz) before the fader (energy)
            std::vector<double> quietRms, quietPeak;   // moments it didn't play but wasn't silent (a noise floor?), dBFS
        };

        double percentile (std::vector<double> v, double q)
        {
            if (v.empty()) return -120.0;
            std::sort (v.begin(), v.end());
            const double pos = std::clamp (q, 0.0, 1.0) * static_cast<double> (v.size() - 1);
            const auto lo = static_cast<std::size_t> (pos);
            const auto hi = std::min (lo + 1, v.size() - 1);
            return v[lo] + (v[hi] - v[lo]) * (pos - static_cast<double> (lo));
        }

        std::uint32_t keyOf (const TrackSample& t) { return t.hash != 0 ? t.hash : bridge::nameHash ("#" + t.name); }

        bool activeIn (const TrackSample& t, double maxLoud)
        {
            const double l = t.frame.loudness + t.faderDb;
            return ! t.frame.silent && l > -70.0 && l > maxLoud - 25.0;
        }

        Role roleFromSound (const TrackReport& t)
        {
            // A whole beat on one track: strong low end, low mids, mids and highs all at once, playing most of the
            // time, and not as spiky as a drum kit alone. Checked first: its low end would make it a "bass" below.
            {
                double region[5] {};   // per band, average energy: lows, low mids, mids, presence, highs
                const int from[5] = { 3, 10, 15, 21, 25 }, to[5] = { 9, 14, 20, 24, 29 };
                double top = -200.0, all = 0.0;
                for (int b = 0; b < kBands; ++b) { top = std::max (top, t.bands[static_cast<std::size_t> (b)]); all += toE (t.bands[static_cast<std::size_t> (b)]); }
                bool everywhere = all > 0.0;
                double share[5] {};
                for (int k = 0; k < 5; ++k)
                {
                    for (int b = from[k]; b <= to[k]; ++b) region[k] += toE (t.bands[static_cast<std::size_t> (b)]);
                    share[k] = all > 0.0 ? region[k] / all : 0.0;
                    region[k] = toDb (region[k] / (to[k] - from[k] + 1));
                    everywhere = everywhere && region[k] > top - 38.0;
                }
                if (everywhere && t.activity >= 0.5 && t.crest < 13.0 && share[0] >= 0.15 && share[0] <= 0.85 && share[1] >= 0.03
                    && share[2] + share[3] >= 0.05 && share[4] >= 0.005)
                    return Role::beat;
            }
            double total = 0.0, low = 0.0, high = 0.0, mud = 0.0, mid = 0.0, pres = 0.0;
            for (int b = 0; b < kBands; ++b)
            {
                const double e = toE (t.bands[static_cast<std::size_t> (b)]);
                total += e;
                if (b <= kLowTo) low += e;
                if (b >= kHighFrom) high += e;
                if (b >= kMudFrom && b <= kMudTo) mud += e;
                if (b >= kMidFrom && b <= kMidTo) mid += e;
                if (b >= kHarshFrom && b <= kHarshTo) pres += e;
            }
            if (total <= 0.0) return Role::other;
            low /= total; high /= total; mud /= total; mid /= total; pres /= total;
            if (low > 0.55) return t.crest >= 11.0 ? Role::kick : Role::bass;
            if (high > 0.45) return Role::hats;
            if (t.crest >= 13.0) return mud + pres > 0.4 ? Role::snare : Role::perc;
            if (t.width < 0.12 && mid + pres > 0.45) return Role::vox;
            if (t.width >= 0.2) return Role::synth;
            if (mud > 0.35) return Role::keys;
            return Role::other;
        }

        // ---- name pairs, by ear --------------------------------------------------------------------
        // How alike two tracks' levels move while both play: the correlation of their moments' RMS (dB). Each Link
        // measures on its own clock, up to a moment apart, so the best of a moment either way counts. Two steady
        // levels (a sustained pad, a test tone) are alike; one steady and one moving are not.
        double alikeness (const std::vector<float>& a, const std::vector<char>& actA, const std::vector<float>& b, const std::vector<char>& actB)
        {
            constexpr double kSteadyDb = 0.5;
            auto stats = [&] (int lag, double& r, double& sa, double& sb) {
                double n = 0.0, ma = 0.0, mb = 0.0;
                const int m = static_cast<int> (a.size());
                for (int i = std::max (0, -lag); i < m && i + lag < m; ++i)
                    if (actA[static_cast<std::size_t> (i)] && actB[static_cast<std::size_t> (i + lag)])
                    {
                        ma += a[static_cast<std::size_t> (i)];
                        mb += b[static_cast<std::size_t> (i + lag)];
                        n += 1.0;
                    }
                if (n < 8.0) return false;
                ma /= n;
                mb /= n;
                double saa = 0.0, sbb = 0.0, sab = 0.0;
                for (int i = std::max (0, -lag); i < m && i + lag < m; ++i)
                    if (actA[static_cast<std::size_t> (i)] && actB[static_cast<std::size_t> (i + lag)])
                    {
                        const double x = a[static_cast<std::size_t> (i)] - ma, y = b[static_cast<std::size_t> (i + lag)] - mb;
                        saa += x * x;
                        sbb += y * y;
                        sab += x * y;
                    }
                sa = std::sqrt (saa / n);
                sb = std::sqrt (sbb / n);
                r = saa > 0.0 && sbb > 0.0 ? sab / std::sqrt (saa * sbb) : 0.0;
                return true;
            };
            double r = 0.0, sa = 0.0, sb = 0.0;
            if (! stats (0, r, sa, sb)) return 0.0;
            if (sa <= kSteadyDb && sb <= kSteadyDb) return 1.0;
            if (sa <= kSteadyDb || sb <= kSteadyDb) return 0.0;
            double best = r;
            for (int lag : { -1, 1 })
            {
                double rl = 0.0, al = 0.0, bl = 0.0;
                if (stats (lag, rl, al, bl) && al > kSteadyDb && bl > kSteadyDb) best = std::max (best, rl);
            }
            return best;
        }

        PairCheck::Verdict verdictOf (const PairCheck& c)
        {
            using V = PairCheck::Verdict;
            if (c.activeA < kPairMinMoments || c.activeB < kPairMinMoments) return V::notHeard;
            if (c.overlap < kPairOverlap) return V::apart;
            if (c.both < kPairMinMoments) return V::notHeard;
            return c.alike >= kPairAlike ? V::together : V::unlike;
        }
    }

    // ---------------------------------------------------------------------------------------------
    // Roles

    double vocalTargetFor (const std::string& styleKey) { return vocalTarget (styleKey); }

    const PairCheck* pairCheck (const Report& r, std::uint32_t a, std::uint32_t b)
    {
        for (const auto& c : r.pairs)
            if ((c.a == a && c.b == b) || (c.a == b && c.b == a)) return &c;
        return nullptr;
    }

    const TrackReport* trackIn (const Report& r, std::uint32_t hash)
    {
        for (const auto& t : r.tracks)
            if (t.hash == hash) return &t;
        return nullptr;
    }

    bool heardEnough (const Report& r, std::uint32_t hash)
    {
        const auto* t = r.valid ? trackIn (r, hash) : nullptr;
        return t != nullptr && ! t->excluded && t->loudness > -100.0 && t->activeSeconds >= kAutoHeardSeconds - 1.0e-6
               && t->bands.size() == static_cast<std::size_t> (kBands);
    }

    Report mergeTrack (const Report& into, const Report& fresh, std::uint32_t hash)
    {
        const auto* heard = trackIn (fresh, hash);
        if (heard == nullptr || ! into.valid) return into;
        Report out = into;
        auto t = *heard;
        // The way to the master channel (group faders, pan law) as the full listen found it by ear, in place of what this
        // short one found (or didn't): the track's levels after the fader then match the rest of the report.
        if (! t.excluded)
        {
            const bool vocal = t.role == Role::vox || t.role == Role::adlibs;
            auto path = [vocal] (const Report& x) { return x.routingFromSound ? (vocal ? x.vocalPathDb : x.musicPathDb) : 0.0; };
            const double g = path (into) - path (fresh);
            if (std::abs (g) > 1.0e-9)
            {
                if (t.loudness > -100.0) t.loudness += g;
                for (auto& b : t.bands) if (b > -100.0) b += g;
            }
        }
        bool replaced = false;
        for (auto& x : out.tracks)
            if (x.hash == hash) { x = t; replaced = true; }
        if (! replaced) out.tracks.push_back (t);
        out.pairs.erase (std::remove_if (out.pairs.begin(), out.pairs.end(), [hash] (const PairCheck& c) { return c.a == hash || c.b == hash; }), out.pairs.end());
        for (const auto& c : fresh.pairs)
            if (c.a == hash || c.b == hash) out.pairs.push_back (c);
        return out;
    }

    ToneAgainstStyle toneAgainstStyle (const Report& r)
    {
        ToneAgainstStyle t;
        if (! r.valid || r.mixMoments < 5 || r.mixBands.size() < static_cast<std::size_t> (kBands) || r.targetBands.size() != r.mixBands.size()) return t;
        auto off = [&r] (int from, int to) {
            double d = 0.0;
            for (int b = from; b <= to; ++b) d += r.mixBands[static_cast<std::size_t> (b)] - r.targetBands[static_cast<std::size_t> (b)];
            return d / (to - from + 1);
        };
        t.valid = true;
        t.low = off (3, 8);
        t.lowMid = off (10, 14);
        t.presence = off (21, 23);
        t.air = off (26, 29);
        return t;
    }

    int lowCutTopBand (Role r) { return r == Role::keys || r == Role::synth ? 3 : kHpTo; }
    int lowCutTopHz (Role r) { return r == Role::keys || r == Role::synth ? 45 : 100; }

    bool viaMusicBus (Role r) { return r != Role::vox && r != Role::adlibs && r != Role::fx; }

    const char* roleKey (Role r)
    {
        static const char* keys[] = { "kick", "snare", "hats", "perc", "bass", "keys", "synth", "guitar", "vox", "adlibs", "fx", "other", "beat" };
        static_assert (std::size (keys) == kRoleCount);
        return keys[static_cast<int> (r)];
    }

    std::optional<Role> roleFromKey (const std::string& k)
    {
        for (int i = 0; i < kRoleCount; ++i)
            if (k == roleKey (static_cast<Role> (i))) return static_cast<Role> (i);
        return std::nullopt;
    }

    std::string nameWords (const std::string& name)
    {
        // Letters and digits only, lower case, one space between words. A new word also starts where a lower-case
        // letter meets a capital ("LeadVox") and where letters meet digits ("Vox2", "808s").
        std::string out;
        unsigned char prev = 0;
        for (const char ch : name)
        {
            const auto c = static_cast<unsigned char> (ch);
            const bool alnum = c < 128 && std::isalnum (c) != 0;
            if (! alnum)
            {
                if (! out.empty() && out.back() != ' ') out += ' ';
                prev = 0;
                continue;
            }
            const bool split = prev != 0 && ((std::islower (prev) != 0 && std::isupper (c) != 0)
                                             || ((std::isdigit (prev) != 0) != (std::isdigit (c) != 0)));
            if (split && out.back() != ' ') out += ' ';
            out += static_cast<char> (std::tolower (c));
            prev = c;
        }
        while (! out.empty() && out.back() == ' ') out.pop_back();
        return out;
    }

    std::optional<Role> roleFromName (const std::string& name)
    {
        // Whole words, the same rules as guessRole() in the interface (roles.js), both checked against
        // tests/role_names.txt. What the track IS wins over the part of the song it plays ("Keys - Verse" = keys,
        // "Hats - Chorus" = hats); a song part alone ("Verse 1", "Hook") is taken as a vocal.
        using R = std::regex;
        static const R fxReturn ("\\b(reverbs?|verbs?|delays?|echo(es)?|plate|hall|fx|sfx|efx|returns?)\\b");
        static const R adlib ("\\b(ad ?libs?|adlibs?|hypes?|bgvs?|bvs?)\\b");
        static const R vocal ("\\b(vox|vocals?|voc|vx|lv|voices?|raps?|rapper|rapping|sing|singer|singing|acapella|acappella|a ?cappella|acap|talkbox|vocoder|speech|spoken)\\b");
        static const R vocalPart ("\\b(backing|background|backups?|doubles?|dbls?|dubs?|harmony|harmonies|harms?|stacks?|layers?|chants?|whispers?|oohs?|ahhs?)\\b");
        static const std::vector<std::pair<Role, R>> instruments {
            { Role::kick,   R ("\\b(kicks?|kik|bd|bass ?drums?|kickdrums?)\\b") },
            { Role::snare,  R ("\\b(snares?|snr|claps?|sd|rims?|rimshots?|snaps?)\\b") },
            { Role::hats,   R ("\\b(hats?|hi ?hats?|hihats?|hh|cymbals?|rides?|crash(es)?)\\b") },
            { Role::perc,   R ("\\b(percs?|percussion|shakers?|tamb|tambourines?|tambo|congas?|bongos?|toms?|cowbells?|triangle|claves?|woodblocks?|timbales?|drums?|drm|kits?|drumkits?|breakbeats?|tops?)\\b") },
            { Role::bass,   R ("\\b(808s?|bass(es)?|basslines?|subs?|reese)\\b") },
            { Role::keys,   R ("\\b(keys?|keyboards?|pianos?|rhodes|organs?|ep|epiano|wurli|wurlitzer|clavs?|clavinet|harpsichord)\\b") },
            { Role::guitar, R ("\\b(guitars?|gtrs?|acoustic|strat|tele|electric|ukes?|ukulele|banjo|mandolin)\\b") },
            // A whole beat on one track ("Beat", "Trap Beat", "Instrumental", "Song Inst", "2-Track", "Riddim", "Backing
            // Track", "Prod. by ..."). Not "Beatbox" / "Beat Box" (a voice), not "Inst 1" (Logic's name for a new
            // instrument track). After the instruments ("Drum Beat" is drums, "Piano Beat" keys), before the synth
            // words ("Beat Loop" is the beat).
            { Role::beat,   R ("\\b(beats?(?! ?box)|instrumentals?|instrus?|inst(?! ?[0-9])|riddims?|karaoke|2 ?(tracks?|trk)|two tracks?|backing tracks?|music|prod|produced)\\b") },
            { Role::synth,  R ("\\b(synths?|pads?|leads?|plucks?|arps?|arpeggios?|strings?|brass|horns?|trumpets?|sax|flutes?|bells?|choirs?|samples?|melody|melodies|melodic|chords?|stabs?|loops?)\\b") },
        };
        static const R fxSound ("\\b(effects?|transitions?|risers?|sweeps?|impacts?|reverse|noise|uplifters?|downlifters?|whoosh(es)?|swells?|sirens?|scratch(es)?|vinyl|foley|atmos|atmosphere|ambience|textures?)\\b");
        static const R songPart ("\\b(verses?|hooks?|refrains?|prehooks?|pre hooks?)\\b");

        const auto words = nameWords (name);
        if (words.empty()) return std::nullopt;
        auto has = [&words] (const R& re) { return std::regex_search (words, re); };
        if (has (fxReturn)) return Role::fx;                       // "Vox Delay", "Drum Verb": an FX return
        if (has (adlib)) return Role::adlibs;
        if (has (vocal)) return has (vocalPart) ? Role::adlibs : Role::vox;   // "Vox Double" = ad-libs
        for (const auto& [role, re] : instruments)
            if (has (re)) return role;
        if (has (vocalPart)) return Role::adlibs;                  // "Doubles", "Harmonies" ("Double Bass" was bass above)
        if (has (fxSound)) return Role::fx;
        if (has (songPart)) return Role::vox;
        return std::nullopt;
    }

    Group groupOf (Role r)
    {
        switch (r)
        {
            case Role::kick: return Group::kick;
            case Role::bass: return Group::bass;
            case Role::snare: case Role::hats: case Role::perc: return Group::drums;
            case Role::vox: case Role::adlibs: return Group::vocals;
            case Role::keys: case Role::synth: case Role::guitar: case Role::beat: return Group::instruments;
            default: return Group::other;
        }
    }

    const char* groupKey (Group g)
    {
        static const char* keys[] = { "kick", "bass", "drums", "vocals", "instruments", "other" };
        return keys[static_cast<int> (g)];
    }

    PairName pairName (const std::string& name)
    {
        PairName p;
        std::string s;
        for (char ch : name) s += static_cast<char> (std::tolower (static_cast<unsigned char> (ch)));
        while (! s.empty() && std::isspace (static_cast<unsigned char> (s.back()))) s.pop_back();

        static const std::regex suffix (R"(^(.*?)[\s_\-]*[\(\[]?\s*(l|r|left|right|lft|rt|d|dbl|double|dub|dup|\d{1,2})\s*[\)\]]?$)", std::regex::icase);
        std::smatch m;
        if (std::regex_match (s, m, suffix) && ! m[1].str().empty())
        {
            const auto tag = m[2].str();
            const bool separated = m[1].str().size() + tag.size() < s.size();   // "Gtr L", "Gtr (L)", not "Gtrl" or "Lead"
            if (separated)
            {
                p.base = m[1].str();
                while (! p.base.empty() && (std::isspace (static_cast<unsigned char> (p.base.back())) || p.base.back() == '-' || p.base.back() == '_')) p.base.pop_back();
                if (tag == "l" || tag == "left" || tag == "lft") { p.side = -1; p.explicitPair = true; }
                else if (tag == "r" || tag == "right" || tag == "rt") { p.side = 1; p.explicitPair = true; }
                else if (std::isdigit (static_cast<unsigned char> (tag[0]))) p.order = std::max (0, std::stoi (tag) - 1);
                else { p.order = 1; p.explicitPair = true; }   // a double
                return p;
            }
        }
        p.base = s;
        return p;
    }

    // ---------------------------------------------------------------------------------------------

    void Analysis::begin (const Style& s)
    {
        style = s;
        moments.clear();
    }

    void Analysis::clear() { moments.clear(); }

    void Analysis::add (Moment m)
    {
        if (full()) return;
        moments.push_back (std::move (m));
    }

    namespace
    {
        constexpr std::uint32_t kAnalysisMagic = 0x3141584du;   // "MXA1"

        // A frame in about 100 bytes: band levels to 0.1 dB, side shares to 1/255 (the advice works in whole dB and
        // percent), the levels to 0.01 dB. A silent frame has no bands (the analyzer leaves them at silence).
        void writeFrame (pack::Writer& w, const AnalysisFrame& f)
        {
            w.flag (f.silent);
            w.centi (f.rmsDb);
            w.centi (f.peakDb);
            w.signedUnit (f.correlation);
            w.centi (f.balanceDb);
            if (f.silent) return;
            for (float v : f.bandDb) w.deci (v);
            for (float v : f.sideShare) w.unit8 (v);
            w.centi (f.loudness);
            w.unit (f.width);
        }

        AnalysisFrame readFrame (pack::Reader& r)
        {
            AnalysisFrame f;
            f.silent = r.flag();
            f.rmsDb = static_cast<float> (r.centi());
            f.peakDb = static_cast<float> (r.centi());
            f.correlation = static_cast<float> (r.signedUnit());
            f.balanceDb = static_cast<float> (r.centi());
            if (f.silent) return f;
            for (float& v : f.bandDb) v = static_cast<float> (r.deci());
            for (float& v : f.sideShare) v = static_cast<float> (r.unit8());
            f.loudness = static_cast<float> (r.centi());
            f.width = static_cast<float> (r.unit());
            return f;
        }
    }

    std::string Analysis::save() const
    {
        pack::Writer w;
        w.u32 (kAnalysisMagic);
        w.u16 (static_cast<std::uint16_t> (kBands));
        w.str (style.key);
        w.str (style.name);
        w.f64 (style.bass);
        w.f64 (style.scoop);
        w.f64 (style.air);
        w.f64 (style.vocalOffset);
        w.flag (style.vocalFromYou);
        w.flag (hasMusicBus);
        w.f64 (musicBusDb);

        // The tracks once (name and hash), then each moment points at them.
        std::vector<std::pair<std::uint32_t, std::string>> names;
        std::map<std::pair<std::uint32_t, std::string>, std::uint16_t> index;
        for (const auto& m : moments)
            for (const auto& t : m.tracks)
                if (index.emplace (std::make_pair (t.hash, t.name), static_cast<std::uint16_t> (names.size())).second)
                    names.emplace_back (t.hash, t.name);
        w.u32 (static_cast<std::uint32_t> (names.size()));
        for (const auto& [hash, name] : names) { w.u32 (hash); w.str (name); }

        w.u32 (static_cast<std::uint32_t> (moments.size()));
        for (const auto& m : moments)
        {
            writeFrame (w, m.mix);
            w.u16 (static_cast<std::uint16_t> (m.tracks.size()));
            for (const auto& t : m.tracks)
            {
                w.u16 (index[std::make_pair (t.hash, t.name)]);
                w.flag (t.faderKnown);
                w.f32 (static_cast<float> (t.faderDb));
                writeFrame (w, t.frame);
            }
        }
        return w.take();
    }

    bool Analysis::load (const std::string& block)
    {
        pack::Reader r (block);
        if (r.u32() != kAnalysisMagic || r.u16() != kBands) return false;
        Style st;
        st.key = r.str();
        st.name = r.str();
        st.bass = r.f64();
        st.scoop = r.f64();
        st.air = r.f64();
        st.vocalOffset = r.f64();
        st.vocalFromYou = r.flag();
        const bool bus = r.flag();
        const double busDb = r.f64();

        std::vector<std::pair<std::uint32_t, std::string>> names (r.count (8));
        for (auto& [hash, name] : names) { hash = r.u32(); name = r.str(); }

        const auto n = r.count (11);   // a moment with a silent mix and no tracks is 11 bytes
        if (! r.ok() || n > static_cast<std::uint32_t> (kMaxMoments)) return false;
        std::vector<Moment> heard;
        heard.reserve (n);
        for (std::uint32_t i = 0; i < n && r.ok(); ++i)
        {
            Moment m;
            m.mix = readFrame (r);
            const auto tracks = r.u16();
            for (std::uint16_t k = 0; k < tracks && r.ok(); ++k)
            {
                TrackSample t;
                const auto at = r.u16();
                if (at >= names.size()) return false;
                t.hash = names[at].first;
                t.name = names[at].second;
                t.faderKnown = r.flag();
                t.faderDb = r.f32();
                t.frame = readFrame (r);
                m.tracks.push_back (std::move (t));
            }
            heard.push_back (std::move (m));
        }
        if (! r.ok()) return false;
        style = st;
        hasMusicBus = bus;
        musicBusDb = busDb;
        moments = std::move (heard);
        return true;
    }

    double Analysis::targetDb (const Style& s, double hz)
    {
        // Measured on released songs (ProTone.h): the style's own curve, else its genre's moved by the style's own
        // character (the old hand-set shape: bass bump at 55 Hz, low-mid scoop at 350 Hz, top sheen above 4 kHz, vs the
        // genre's average style). An unknown style keeps the old hand-set curve.
        const double lf = std::log2 (hz / 1000.0);
        auto shape = [hz, lf] (double bass, double scoop, double air) {
            return bass * std::exp (-std::pow (std::log2 (hz / 55.0), 2.0) / 2.2) - scoop * std::exp (-std::pow (std::log2 (hz / 350.0), 2.0) / 1.2)
                   + air * std::clamp ((lf - 2.0) / 3.0, 0.0, 1.0);
        };
        auto at = [lf] (const std::array<float, 31>& db) {   // straight lines between the band centres (log frequency)
            const double x = std::clamp (17.0 + 3.0 * lf, 0.0, 30.0);
            const int i = std::min (static_cast<int> (x), 29);
            const double t = x - i;
            return db[static_cast<std::size_t> (i)] + (db[static_cast<std::size_t> (i + 1)] - db[static_cast<std::size_t> (i)]) * t;
        };
        if (const auto* own = proToneStyle (s.key)) return at (own->db);
        if (const auto* g = proToneGenre (s.key.substr (0, s.key.find ('.'))))
            return at (g->db) + shape (s.bass, s.scoop, s.air) - shape (g->bass, g->scoop, g->air);
        return 2.0 + shape (s.bass, s.scoop, s.air) - 0.6 * lf;
    }

    Report Analysis::evaluate (const std::map<std::uint32_t, TrackSettings>& settings, const std::vector<std::string>& unheard) const
    {
        Report r;
        r.style = style;
        r.secondsHeard = secondsHeard();
        r.unheard = unheard;
        if (moments.empty()) return r;
        r.valid = true;

        // ---- each track over all moments -------------------------------------------------------
        std::map<std::uint32_t, Acc> acc;
        for (const auto& m : moments)
            for (const auto& t : m.tracks)
            {
                auto& a = acc[keyOf (t)];
                a.key = keyOf (t);
                a.name = t.name;
                a.faderKnown = a.faderKnown || t.faderKnown;
                if (! t.frame.silent) a.maxLoud = std::max (a.maxLoud, static_cast<double> (t.frame.loudness) + t.faderDb);
            }
        for (int mi = 0; mi < static_cast<int> (moments.size()); ++mi)
            for (const auto& t : moments[static_cast<std::size_t> (mi)].tracks)
            {
                auto& a = acc[keyOf (t)];
                ++a.seen;
                a.peak = std::max (a.peak, static_cast<double> (t.frame.peakDb));
                if (! activeIn (t, a.maxLoud))
                {
                    if (! t.frame.silent) { a.quietRms.push_back (t.frame.rmsDb); a.quietPeak.push_back (t.frame.peakDb); }
                    continue;
                }
                ++a.active;
                a.momentIndex.push_back (mi);
                a.loudE += toE (t.frame.loudness + t.faderDb);
                a.crestSum += t.frame.peakDb - t.frame.rmsDb;
                a.rmsE.push_back (toE (t.frame.rmsDb));
                a.peaks.push_back (t.frame.peakDb);
                a.lowE.push_back (rangeE (t.frame.bandDb, 0, kLowTo));
                a.widthSum += t.frame.width;
                a.corrSum += t.frame.correlation;
                const auto [l, rgt] = leftRight (t.frame, t.faderDb);
                a.leftE += l;
                a.rightE += rgt;
                for (int b = 0; b < kBands; ++b)
                {
                    const auto i = static_cast<std::size_t> (b);
                    const double e = toE (t.frame.bandDb[i] + t.faderDb);
                    a.bandE[i] += e;
                    a.sideE[i] += e * t.frame.sideShare[i];
                }
            }

        // ---- name pairs, by ear: every pair of tracks whose names differ only by a number, a side or a double tag
        {
            std::map<std::string, std::vector<std::uint32_t>> byBase;
            for (const auto& [key, a] : acc)
                if (const auto pn = pairName (a.name); ! pn.base.empty()) byBase[pn.base].push_back (key);
            std::map<std::uint32_t, std::pair<std::vector<float>, std::vector<char>>> level;   // per moment: RMS (dB), playing
            auto levelsOf = [&] (std::uint32_t key) -> const std::pair<std::vector<float>, std::vector<char>>& {
                auto it = level.find (key);
                if (it != level.end()) return it->second;
                auto& l = level[key];
                l.first.assign (moments.size(), kSilentDb);
                l.second.assign (moments.size(), 0);
                const auto& a = acc.at (key);
                for (std::size_t mi = 0; mi < moments.size(); ++mi)
                    for (const auto& t : moments[mi].tracks)
                        if (keyOf (t) == key)
                        {
                            l.first[mi] = t.frame.silent ? kSilentDb : t.frame.rmsDb;
                            l.second[mi] = activeIn (t, a.maxLoud) ? 1 : 0;
                            break;
                        }
                return l;
            };
            for (const auto& [base, keys] : byBase)
                for (std::size_t i = 0; i < keys.size(); ++i)
                    for (std::size_t j = i + 1; j < keys.size(); ++j)
                    {
                        const auto& ta = acc.at (keys[i]);
                        const auto& tb = acc.at (keys[j]);
                        auto tagged = [] (const PairName& p) { return p.side != 0 || p.order != 0 || p.explicitPair; };
                        if (! tagged (pairName (ta.name)) && ! tagged (pairName (tb.name))) continue;   // one name spelt twice: not a pair
                        PairCheck c;
                        c.a = keys[i];
                        c.b = keys[j];
                        c.nameA = ta.name;
                        c.nameB = tb.name;
                        const auto& la = levelsOf (c.a);
                        const auto& lb = levelsOf (c.b);
                        for (std::size_t mi = 0; mi < moments.size(); ++mi)
                        {
                            const bool x = la.second[mi] != 0, y = lb.second[mi] != 0;
                            c.activeA += x ? 1 : 0;
                            c.activeB += y ? 1 : 0;
                            c.both += x && y ? 1 : 0;
                            c.either += x || y ? 1 : 0;
                        }
                        c.overlap = c.either > 0 ? static_cast<double> (c.both) / c.either : 0.0;
                        c.alike = alikeness (la.first, la.second, lb.first, lb.second);
                        c.verdict = verdictOf (c);
                        r.pairs.push_back (std::move (c));
                    }
        }

        const auto total = static_cast<double> (moments.size());
        std::map<std::uint32_t, std::size_t> indexOf;
        for (auto& [key, a] : acc)
        {
            TrackReport t;
            t.hash = key;
            t.name = a.name;
            t.faderKnown = a.faderKnown;
            t.peakBeforeFader = a.peak;
            t.activity = a.active / total;
            t.bands.assign (kBands, -120.0);
            if (a.active > 0)
            {
                const double n = a.active;
                t.loudness = toDb (a.loudE / n);
                t.crest = a.crestSum / n;
                t.width = a.widthSum / n;
                double lowE = 0.0, lowSide = 0.0;
                for (int b = 0; b < kBands; ++b)
                {
                    const auto i = static_cast<std::size_t> (b);
                    t.bands[i] = toDb (a.bandE[i] / n);
                    if (b <= kLowTo) { lowE += a.bandE[i]; lowSide += a.sideE[i]; }
                }
                t.lowWidth = lowE > 0.0 ? lowSide / lowE : 0.0;
                // Level swings: each snapshot averaged with its neighbours (about a second), loud minus quiet. The same
                // for its low end alone (a bass whose lows jump from note to note).
                auto swing = [] (const std::vector<double>& energies) {
                    if (energies.size() < 10) return 0.0;
                    std::vector<double> smooth;
                    const auto m = energies.size();
                    for (std::size_t k = 0; k < m; ++k)
                    {
                        double e = 0.0;
                        int cnt = 0;
                        for (std::size_t j = k >= 2 ? k - 2 : 0; j <= std::min (m - 1, k + 2); ++j) { e += energies[j]; ++cnt; }
                        smooth.push_back (toDb (e / cnt));
                    }
                    return percentile (smooth, 0.9) - percentile (smooth, 0.1);
                };
                t.levelRange = swing (a.rmsE);
                t.lowRange = swing (a.lowE);
                t.correlation = a.corrSum / n;
                t.activeSeconds = n * Analysis::kMomentSeconds;
                {
                    std::vector<double> rms;
                    for (double e : a.rmsE) rms.push_back (toDb (e));
                    t.activeRms = percentile (rms, 0.5);
                }
                t.loudPeak = percentile (a.peaks, 0.9);
                if (! a.quietRms.empty())
                {
                    t.floorMoments = static_cast<int> (a.quietRms.size());
                    t.floorRms = percentile (a.quietRms, 0.5);
                    t.floorPeak = percentile (a.quietPeak, 0.5);
                    t.floorSpread = percentile (a.quietRms, 0.9) - percentile (a.quietRms, 0.1);
                }
                t.balance = a.rightE > 0.0 && a.leftE > 0.0 ? std::clamp (toDb (a.leftE) - toDb (a.rightE), -40.0, 40.0) : 0.0;
            }

            const auto it = settings.find (key);
            t.reference = it != settings.end() && it->second.reference;
            t.excluded = (it != settings.end() && (it->second.excluded || it->second.musicBus)) || t.reference;
            if (it != settings.end() && it->second.role) { t.role = *it->second.role; t.roleFrom = "you"; }
            else if (it != settings.end() && it->second.fromVoxology) { t.role = *it->second.fromVoxology; t.roleFrom = "voxology"; }
            else if (auto byName = roleFromName (t.name)) { t.role = *byName; t.roleFrom = "name"; }
            else { t.role = roleFromSound (t); t.roleFrom = "sound"; }

            indexOf[key] = r.tracks.size();
            r.tracks.push_back (std::move (t));
        }
        // How the tracks reach the Stereo Out. The Links hear each track before group faders, group processing and
        // the panner; the Stereo Out hears the result. Fit, over all moments and bands, the Stereo Out's energy as
        // (vocals x Gv) + (instruments x Gi): weighted least squares on relative error. When that explains the mix
        // well, Gv and Gi are the paths (groups found by ear, whatever their names, never counted twice).
        std::map<std::uint32_t, int> part;   // 1 vocals (lead + ad-libs), 2 the rest
        for (const auto& t : r.tracks)
            if (! t.excluded) part[t.hash] = (t.role == Role::vox || t.role == Role::adlibs) ? 1 : 2;
        {
            struct Pt { double v, i, m; };
            std::vector<Pt> pts;
            for (const auto& m : moments)
            {
                if (m.mix.silent) continue;
                std::array<double, kBands> v {}, in {};
                for (const auto& t : m.tracks)
                {
                    const auto it = part.find (keyOf (t));
                    if (it == part.end() || t.frame.silent) continue;
                    auto& dst = it->second == 1 ? v : in;
                    for (int b = 0; b < kBands; ++b)
                        dst[static_cast<std::size_t> (b)] += toE (t.frame.bandDb[static_cast<std::size_t> (b)] + t.faderDb);
                }
                double top = -200.0;
                for (int b = 3; b <= 29; ++b) top = std::max (top, static_cast<double> (m.mix.bandDb[static_cast<std::size_t> (b)]));
                for (int b = 3; b <= 29; ++b)
                {
                    const auto i = static_cast<std::size_t> (b);
                    if (m.mix.bandDb[i] < top - 40.0 || v[i] + in[i] <= 0.0) continue;
                    pts.push_back ({ v[i], in[i], toE (m.mix.bandDb[i]) });
                }
            }
            if (pts.size() >= 200)
            {
                double a11 = 0.0, a12 = 0.0, a22 = 0.0, b1 = 0.0, b2 = 0.0;
                for (const auto& p : pts)
                {
                    const double w = 1.0 / (p.m * p.m);
                    a11 += w * p.v * p.v;
                    a12 += w * p.v * p.i;
                    a22 += w * p.i * p.i;
                    b1 += w * p.v * p.m;
                    b2 += w * p.i * p.m;
                }
                double gv = 1.0, gi = 1.0;
                const double det = a11 * a22 - a12 * a12;
                if (a11 <= 1.0e-12 && a22 > 1.0e-12) gi = b2 / a22;                  // no vocals
                else if (a22 <= 1.0e-12 && a11 > 1.0e-12) gv = b1 / a11;             // no instruments
                else if (det > 1.0e-6 * a11 * a22)
                {
                    gv = (b1 * a22 - b2 * a12) / det;
                    gi = (b2 * a11 - b1 * a12) / det;
                }
                if (! (gv > 0.0 && gi > 0.0) || det <= 1.0e-6 * a11 * a22)
                    gv = gi = (b1 + b2) / std::max (1.0e-30, a11 + 2.0 * a12 + a22);   // one common path
                gv = std::clamp (gv, 0.01, 100.0);
                gi = std::clamp (gi, 0.01, 100.0);
                std::vector<double> err;
                err.reserve (pts.size());
                int unexplained = 0;   // clearly more on the Stereo Out than the Links can account for: other music
                for (const auto& p : pts)
                {
                    const double d = toDb (p.m) - toDb (gv * p.v + gi * p.i);
                    err.push_back (std::abs (d));
                    if (d > 3.0) ++unexplained;
                }
                std::nth_element (err.begin(), err.begin() + static_cast<long> (err.size() / 2), err.end());
                r.routingFitDb = err[err.size() / 2];
                if (r.routingFitDb < 1.5 && unexplained < static_cast<int> (pts.size() / 10))
                {
                    r.routingFromSound = true;
                    r.vocalPathDb = toDb (gv);
                    r.musicPathDb = toDb (gi);
                }
            }
        }

        // The music group you marked (when the sound doesn't settle it): its fader counts for the instruments.
        const double bus = hasMusicBus && ! r.routingFromSound ? musicBusDb : 0.0;
        auto gainOf = [&] (std::uint32_t key) {
            const auto it = part.find (key);
            if (it == part.end()) return 0.0;
            if (r.routingFromSound) return it->second == 1 ? r.vocalPathDb : r.musicPathDb;
            const auto idx = indexOf.find (key);
            return it->second == 2 && idx != indexOf.end() && viaMusicBus (r.tracks[idx->second].role) ? bus : 0.0;
        };
        for (auto& t : r.tracks)
        {
            if (t.excluded) continue;
            const double g = gainOf (t.hash);
            if (std::abs (g) < 1.0e-9) continue;
            if (t.loudness > -100.0) t.loudness += g;
            for (auto& b : t.bands) if (b > -100.0) b += g;
        }
        auto busOf = gainOf;

        std::sort (r.tracks.begin(), r.tracks.end(), [] (const TrackReport& a, const TrackReport& b) { return a.loudness > b.loudness; });
        indexOf.clear();
        for (std::size_t i = 0; i < r.tracks.size(); ++i) indexOf[r.tracks[i].hash] = i;
        auto trackOf = [&] (std::uint32_t key) -> const TrackReport& { return r.tracks[indexOf.at (key)]; };
        auto counts = [&] (const TrackReport& t) { return ! t.excluded && t.activity > 0.0; };

        // ---- the mix ---------------------------------------------------------------------------
        std::array<double, kBands> mixE {}, mixSide {};
        double mixLoudE = 0.0, mixCorr = 0.0, mixLeft = 0.0, mixRight = 0.0, mixWidthSum = 0.0;
        int mixN = 0;
        for (const auto& m : moments)
        {
            if (m.mix.silent) continue;
            ++mixN;
            mixLoudE += toE (m.mix.loudness);
            mixCorr += m.mix.correlation;
            mixWidthSum += m.mix.width;
            const auto [ml, mr] = leftRight (m.mix);
            mixLeft += ml;
            mixRight += mr;
            r.mixPeak = std::max (r.mixPeak, static_cast<double> (m.mix.peakDb));
            for (int b = 0; b < kBands; ++b)
            {
                const auto i = static_cast<std::size_t> (b);
                mixE[i] += toE (m.mix.bandDb[i]);
                mixSide[i] += toE (m.mix.bandDb[i]) * m.mix.sideShare[i];
            }
        }
        // The channels without a Link, together: what the Stereo Out hears beyond the Links (moments where
        // that is clearly more than measuring error).
        if (! unheard.empty())
        {
            double resE = 0.0;
            int resN = 0, playing = 0;
            for (const auto& m : moments)
            {
                if (m.mix.silent) continue;
                ++playing;
                double linked = 0.0;
                for (const auto& t : m.tracks)
                {
                    const auto it = indexOf.find (keyOf (t));
                    if (t.frame.silent || it == indexOf.end() || r.tracks[it->second].excluded) continue;
                    linked += toE (t.frame.loudness + t.faderDb + busOf (keyOf (t)));
                }
                const double rest = toE (m.mix.loudness) - linked;
                if (rest > 0.1 * toE (m.mix.loudness)) { resE += rest; ++resN; }
            }
            // Most of the time the Links explain the whole mix: those channels add nothing of their own (a group the
            // tracks play through, or silent). They aren't counted as extra music.
            if (playing >= 5 && resN < 0.2 * playing) r.groupHints = unheard;
            else if (resN > 0) r.unheardLoudness = toDb (resE / resN);
        }

        std::vector<double> mixDb (kBands, -120.0);
        r.mixMoments = mixN;
        if (mixN > 0)
        {
            r.mixLoudness = toDb (mixLoudE / mixN);
            r.mixCorrelation = mixCorr / mixN;
            r.mixWidth = mixWidthSum / mixN;
            r.mixBalance = mixLeft > 0.0 && mixRight > 0.0 ? toDb (mixLeft) - toDb (mixRight) : 0.0;
            for (int b = 0; b < kBands; ++b) mixDb[static_cast<std::size_t> (b)] = toDb (mixE[static_cast<std::size_t> (b)] / mixN);
        }

        // Tonal balance against the style: both curves tilted so a balanced mix reads flat (1/3-octave bands
        // of a typical mix fall about 1.5 dB per octave), then lined up on their average 40 Hz - 16 kHz.
        r.mixBands.assign (kBands, 0.0);
        r.targetBands.assign (kBands, 0.0);
        double mixMean = 0.0, targetMean = 0.0;
        for (int b = 3; b <= 29; ++b)
        {
            const double hz = bandHz (b);
            mixMean += mixDb[static_cast<std::size_t> (b)] + 1.5 * std::log2 (hz / 1000.0);
            targetMean += targetDb (style, hz);
        }
        mixMean /= 27.0;
        targetMean /= 27.0;
        for (int b = 0; b < kBands; ++b)
        {
            const double hz = bandHz (b);
            r.mixBands[static_cast<std::size_t> (b)] = mixN > 0 ? mixDb[static_cast<std::size_t> (b)] + 1.5 * std::log2 (hz / 1000.0) - mixMean : 0.0;
            r.targetBands[static_cast<std::size_t> (b)] = targetDb (style, hz) - targetMean;
        }
        // Reference Match: the reference song's spectrum, tilted and lined up the same way as the mix's.
        for (const auto& t : r.tracks)
        {
            if (! t.reference) continue;
            auto& ref = r.reference;
            ref.chosen = true;
            ref.hash = t.hash;
            ref.name = t.name;
            ref.heard = t.activity > 0.0 && mixN > 0;
            if (! ref.heard) break;
            ref.loudness = t.loudness;
            ref.width = t.width;
            ref.loudnessDiff = t.loudness - r.mixLoudness;
            ref.widthDiff = r.mixWidth - t.width;
            double mean = 0.0;
            for (int b = 3; b <= 29; ++b) mean += t.bands[static_cast<std::size_t> (b)] + 1.5 * std::log2 (bandHz (b) / 1000.0);
            mean /= 27.0;
            ref.bands.assign (kBands, 0.0);
            for (int b = 0; b < kBands; ++b)
                ref.bands[static_cast<std::size_t> (b)] = t.bands[static_cast<std::size_t> (b)] + 1.5 * std::log2 (bandHz (b) / 1000.0) - mean;
            struct Span { const char* name; const char* what; int from, to; };
            for (const auto& sp : { Span { "Low end (40 - 125 Hz)", "low end", 3, 8 }, Span { "Low mids (200 - 500 Hz)", "low mids", 10, 14 },
                                    Span { "Mids (630 Hz - 2 kHz)", "mids", 15, 20 }, Span { "Presence (2.5 - 5 kHz)", "presence", 21, 24 },
                                    Span { "Air (8 - 16 kHz)", "air", 26, 29 } })
            {
                double d = 0.0;
                for (int b = sp.from; b <= sp.to; ++b) d += r.mixBands[static_cast<std::size_t> (b)] - ref.bands[static_cast<std::size_t> (b)];
                d /= (sp.to - sp.from + 1);
                ReferenceReport::Region rg;
                rg.name = sp.name;
                rg.diff = d;
                rg.text = std::abs (d) < 1.5 ? std::string ("About the same as '") + t.name + "'."
                                             : "Your mix has " + fmt1 (std::abs (d)) + " dB " + (d > 0.0 ? "more " : "less ") + sp.what + " than '" + t.name + "'.";
                ref.regions.push_back (rg);
            }
            break;
        }

        auto deviation = [&] (int from, int to) {
            double d = 0.0;
            for (int b = from; b <= to; ++b) d += r.mixBands[static_cast<std::size_t> (b)] - r.targetBands[static_cast<std::size_t> (b)];
            return d / (to - from + 1);
        };
        auto contributors = [&] (int from, int to, std::size_t max) {
            std::vector<std::pair<double, std::string>> v;
            for (const auto& t : r.tracks)
                if (counts (t)) v.push_back ({ rangeE (t.bands, from, to) * t.activity, t.name });
            std::sort (v.begin(), v.end(), [] (auto& a, auto& b) { return a.first > b.first; });
            std::vector<std::string> names;
            for (std::size_t i = 0; i < v.size() && i < max; ++i) names.push_back (v[i].second);
            return names;
        };

        auto& out = r.suggestions;

        // ---- 1. listening time and unheard channels --------------------------------------------
        if (r.secondsHeard < kEnoughSeconds)
            out.push_back ({ "short", "info", "clock", "Only " + fmt0 (r.secondsHeard) + " seconds heard",
                             "The more of the song Mixology hears, the surer it is. Short listens can miss the hook or the drop.",
                             "Not urgent: for a reliable picture let it hear at least 20 seconds of the busiest part.",
                             { "Press Analyze Mix again, play the hook or the busiest 30 - 60 seconds, then Finish." }, {} });
        if (! r.groupHints.empty())
        {
            const bool one = r.groupHints.size() == 1;
            out.push_back ({ "group-hint", "info", "link",
                             one ? quoteName (r.groupHints.front()) + " adds no sound of its own" : std::to_string (r.groupHints.size()) + " channels add no sound of their own",
                             "Everything Mixology hears on the {daw:master} channel is already on your tracks with a Link, so " + joinNames (r.groupHints, 4)
                                 + (one ? " is" : " are") + " a group your tracks play through (or silent). Mixology doesn't count "
                                 + (one ? "it" : "them") + " as extra music"
                                 + (r.routingFromSound && std::abs (r.musicPathDb) >= 0.5 ? ", and allows for the " + signedDb (r.musicPathDb) + " the instruments get on their way to the {daw:master} channel." : "."),
                             "No: Mixology already takes care of it. Optional: if your instruments play through it, say so, and Balance moves the music on that one fader instead of each instrument.",
                             { "Optional: press 'It's the music group' below, or click its icon on the Tracks page and choose Music group." },
                             r.groupHints });
        }
        else if (! unheard.empty())
            out.push_back ({ "unheard", "info", "link", std::to_string (unheard.size()) + " channel" + (unheard.size() == 1 ? "" : "s") + " without Mixology Link",
                             joinNames (unheard, 4) + (unheard.size() == 1 ? " plays" : " play") + " in your mix, but Mixology can't hear " + (unheard.size() == 1 ? "it" : "them") + " one by one, so the advice below leaves " + (unheard.size() == 1 ? "it" : "them") + " out.",
                             "Only if those tracks matter for the balance (they usually do).",
                             { "Insert Mixology Link on each of them, after their other plug-ins, then Analyze Mix again.",
                               "Is one of them a group your other tracks play through (e.g. a \"Beat\" group for Voxology)? Then it isn't extra music: "
                               "click its icon on the Tracks page and choose 'Music group'." }, unheard });

        // ---- 2. vocal level against the beat ---------------------------------------------------
        // The beat = everything but the vocals. Measured two ways and the larger one kept: the tracks with a Link
        // added up, and the whole mix (Mixology on the Stereo Out) minus the vocals, which also counts channels
        // without a Link (e.g. a printed beat).
        std::vector<std::uint32_t> vocals, others, adlibs;
        for (const auto& t : r.tracks)
        {
            if (! counts (t)) continue;
            if (t.role == Role::vox) vocals.push_back (t.hash);
            else if (t.role == Role::adlibs) adlibs.push_back (t.hash);
            else others.push_back (t.hash);
        }
        if (! vocals.empty())
        {
            struct At { double vE = 0.0, aE = 0.0, bE = 0.0, mixE = 0.0; std::vector<std::pair<std::uint32_t, double>> singing; };
            std::vector<At> at;
            at.reserve (moments.size());
            for (const auto& m : moments)
            {
                At x;
                for (const auto& t : m.tracks)
                {
                    const auto key = keyOf (t);
                    const auto& a = acc.at (key);
                    if (! activeIn (t, a.maxLoud)) continue;
                    const double e = toE (t.frame.loudness + t.faderDb + busOf (key));
                    if (std::find (vocals.begin(), vocals.end(), key) != vocals.end()) { x.vE += e; x.singing.push_back ({ key, e }); }
                    else if (std::find (adlibs.begin(), adlibs.end(), key) != adlibs.end()) x.aE += e;
                    else if (std::find (others.begin(), others.end(), key) != others.end()) x.bE += e;
                }
                x.mixE = m.mix.silent ? 0.0 : toE (m.mix.loudness);
                at.push_back (std::move (x));
            }
            // v0.55: when the sound doesn't settle the routing, the Stereo Out can hold more than the Links add up to.
            // Whose is it? Where the vocals rest, the Stereo Out against the instruments' Links gives what the beat
            // adds on its way (channels without a Link that play along, a group's fader); what is left over while the
            // vocal sings comes with the vocal (a vocal group's fader, processing after its Link, its reverb / delay
            // returns). Each moment's extra is shared out between the two that way. Counting all of it as beat read a
            // vocal 15 dB too low, and Auto Mix turned the music down.
            double beatGain = 1.0, vocalGain = 1.0, alongside = 0.0;
            if (! r.routingFromSound && ! others.empty())
            {
                double restMix = 0.0, restBeat = 0.0;
                int rests = 0;
                for (const auto& x : at)
                    if (x.vE <= 0.0 && x.aE <= 0.0 && x.bE > 1.0e-12 && x.mixE > 0.0) { restMix += x.mixE; restBeat += x.bE; ++rests; }
                if (rests >= 20)
                {
                    beatGain = std::clamp (restMix / restBeat, 0.1, 10.0);
                    // What grows with the vocal is the vocal's: the slope of the leftover against the vocal's level
                    // (music without a Link that happens to play more in the sung parts stays out of it).
                    double sx = 0.0, sy = 0.0, sxx = 0.0, sxy = 0.0;
                    int sung = 0;
                    for (const auto& x : at)
                        if (x.vE > 0.0 && x.bE > 1.0e-12 && x.mixE > 0.0)
                        {
                            const double y = x.mixE - beatGain * x.bE - x.aE;
                            sx += x.vE; sy += y; sxx += x.vE * x.vE; sxy += x.vE * y;
                            ++sung;
                        }
                    if (sung >= 5 && sx > 0.0)
                    {
                        const double n = sung, mx = sx / n, varX = sxx / n - mx * mx;
                        const double gain = varX > 0.04 * mx * mx ? (sxy / n - mx * sy / n) / varX : sy / sx;
                        vocalGain = std::clamp (gain, 0.03, 30.0);
                        alongside = std::max (0.0, sy / n - vocalGain * mx);   // the rest of the leftover: not the vocal's
                    }
                    r.vocalFromRest = vocalGain > 1.0;
                    r.vocalExtraDb = toDb (vocalGain);
                    r.beatExtraDb = toDb (beatGain);
                }
            }
            std::vector<double> ratios;
            std::map<std::uint32_t, std::vector<double>> each;   // every vocal track on its own, while it sings
            for (const auto& x : at)
            {
                double bE = x.bE, vE = x.vE;
                const double extra = x.mixE > 0.0 ? x.mixE - x.vE - x.aE - x.bE : 0.0;
                if (extra > 0.0)
                {
                    // Shared out the way the leftover goes on average: with the vocal's level, or not.
                    const double wV = std::max (0.0, vocalGain - 1.0) * x.vE, wB = std::max (0.0, beatGain - 1.0) * x.bE + (x.vE > 0.0 ? alongside : 0.0);
                    const double toVocal = wV > 0.0 ? extra * wV / (wV + wB) : 0.0;
                    vE += toVocal;
                    bE += extra - toVocal;
                }
                if (vE > 0.0 && bE > 1.0e-12) ratios.push_back (toDb (vE) - toDb (bE));
                if (bE > 1.0e-12)
                    for (const auto& [key, e] : x.singing) each[key].push_back (toDb (e * vE / std::max (1.0e-30, x.vE)) - toDb (bE));
            }
            auto median = [] (std::vector<double> v) {
                std::nth_element (v.begin(), v.begin() + static_cast<long> (v.size() / 2), v.end());
                return v[v.size() / 2];
            };
            const double styleTarget = vocalTarget (style.key);
            // Each vocal track on its own (a verse and a hook on their own tracks sit differently): where it sits while
            // it sings, and where you like it (its own setting, else the whole vocal's).
            bool anyOwn = false;
            for (auto& t : r.tracks)
            {
                const auto it = each.find (t.hash);
                if (it == each.end() || it->second.size() < 5) continue;
                const auto s = settings.find (t.hash);
                t.hasVocalRatio = true;
                t.vocalRatio = median (it->second);
                t.vocalOwn = s != settings.end() && s->second.vocalOffset.has_value();
                t.vocalTarget = styleTarget + (t.vocalOwn ? *s->second.vocalOffset : style.vocalOffset);
                anyOwn = anyOwn || t.vocalOwn;
            }
            if (ratios.size() >= 5)
            {
                const double ratio = median (ratios);
                const double target = styleTarget + style.vocalOffset;
                r.hasVocalRatio = true;
                r.vocalRatio = ratio;
                r.vocalTarget = target;
                r.styleVocalTarget = styleTarget;
                std::vector<std::string> names;
                for (auto k : vocals) names.push_back (trackOf (k).name);
                const std::string where = target >= 0 ? fmt0 (target) + " dB above" : fmt0 (-target) + " dB under";
                const std::string aim = style.vocalFromYou ? "You like it about " + where + " it (your setting)."
                                                           : "For " + style.name + " it usually sits about " + where + " it.";
                const std::string yourEars = "If it already sounds right to you, press 'Sounds right' below: Mixology remembers how you like your vocal.";
                r.vocalUnsure = style.vocalUnsure;
                if (style.vocalUnsure)
                    // v0.53: its last level change didn't land: no verdict on the vocal level (it would be the same
                    // wrong one again), and why.
                    out.push_back ({ "vocal-unsure", "info", "vox", "Mixology can't measure your vocal against the music here",
                                     "After Mixology last moved the vocal against the music, it heard the vocal almost where it was before, not where it "
                                     "moved it. Something between your tracks and Mixology on the {daw:master} channel changes the level: most often a "
                                     "plug-in before Mixology on that channel (Mixology then hears the mix louder than your tracks add up to), or groups "
                                     "and effect returns it can't hear. So Balance and Auto Mix no longer move the vocal against the music in this "
                                     "project: they would only push further.",
                                     "Only if the vocal and the music aren't where you like them: set them with your faders, by ear.",
                                     { "Put Mixology in the first insert slot on the {daw:master} channel, above your other plug-ins there.",
                                       "Then press FIX IT: Mixology measures the vocal again, and checks its next change the same way." }, names });
                else if (anyOwn)
                {
                    // A vocal track has a setting of its own: each one against its own aim.
                    std::vector<const TrackReport*> lines, low, high;
                    for (auto k : vocals)
                        if (const auto& t = trackOf (k); t.hasVocalRatio) lines.push_back (&t);
                    for (const auto* t : lines)
                    {
                        if (t->vocalRatio < t->vocalTarget - kVocalTolerance) low.push_back (t);
                        else if (t->vocalRatio > t->vocalTarget + kVocalTolerance + 1.0) high.push_back (t);
                    }
                    auto dbText = [] (double v) { return v >= 0 ? fmt1 (v) + " dB above" : fmt1 (-v) + " dB under"; };
                    auto sits = [&] (const TrackReport& t) {
                        const std::string aimT = t.vocalOwn ? "you like it about " + dbText (t.vocalTarget) + " it (this track's setting)"
                                               : style.vocalFromYou ? "you like it about " + dbText (t.vocalTarget) + " it (your setting)"
                                               : style.name + " usually has it about " + dbText (t.vocalTarget) + " it";
                        return "'" + t.name + "' sits " + dbText (t.vocalRatio) + " the rest of the mix while it sings; " + aimT + ".";
                    };
                    auto namesOf = [] (const std::vector<const TrackReport*>& v) {
                        std::vector<std::string> n;
                        for (const auto* t : v) n.push_back (t->name);
                        return n;
                    };
                    auto textOf = [&] (const std::vector<const TrackReport*>& v) {
                        std::string s;
                        for (const auto* t : v) s += (s.empty() ? "" : " ") + sits (*t);
                        return s;
                    };
                    const std::string yourEarsEach = "If one already sounds right to you, pick it below and press 'Sounds right': Mixology remembers it for that track.";
                    if (! low.empty())
                    {
                        const bool yours = std::any_of (low.begin(), low.end(), [&] (const TrackReport* t) { return t->vocalOwn || style.vocalFromYou; });
                        out.push_back ({ "vocal-low", yours ? "warn" : "info", "vox",
                                         low.size() == lines.size() ? std::string ("The vocal may be buried")
                                         : low.size() == 1 ? "'" + low.front()->name + "' may be buried" : std::string ("Some vocals may be buried"),
                                         textOf (low), "Only if the words are hard to follow there. Your ears decide.",
                                         { "Raise " + joinNames (namesOf (low)) + " 2 - 3 dB, then listen.", yourEarsEach }, names });
                    }
                    else if (! high.empty())
                        out.push_back ({ "vocal-high", "info", "vox",
                                         high.size() == lines.size() ? std::string ("The vocal sits far on top")
                                         : high.size() == 1 ? "'" + high.front()->name + "' sits far on top" : std::string ("Some vocals sit far on top"),
                                         textOf (high), "Only if the band sounds weak behind it. Your ears decide.",
                                         { "Try " + joinNames (namesOf (high)) + " 2 - 3 dB lower and listen again.", yourEarsEach }, names });
                    else
                        out.push_back ({ "vocal-ok", "calm", "vox", "Vocal levels fit your settings", textOf (lines), "No.", {}, names });
                }
                else if (ratio < target - kVocalTolerance)
                    out.push_back ({ "vocal-low", style.vocalFromYou ? "warn" : "info", "vox", "The vocal may be buried",
                                     "While it sings, the vocal sits " + fmt1 (-ratio) + " dB under the rest of the mix. " + aim,
                                     "Only if the words are hard to follow. Your ears decide: some songs want the vocal inside the band.",
                                     { "Raise " + joinNames (names) + " 2 - 3 dB (or lower the band as much), then listen.", yourEars }, names });
                else if (ratio > target + kVocalTolerance + 1.0)
                    out.push_back ({ "vocal-high", "info", "vox", "The vocal sits far on top",
                                     "While it sings, the vocal is " + fmt1 (ratio) + " dB louder than the rest of the mix. " + aim,
                                     "Only if the band sounds weak behind it. Your ears decide.",
                                     { "Try " + joinNames (names) + " 2 - 3 dB lower and listen to the hook again.", yourEars }, names });
                else
                    out.push_back ({ "vocal-ok", "calm", "vox", "Vocal level fits " + (style.vocalFromYou ? std::string ("your setting") : style.name),
                                     "While it sings, the vocal sits " + signedDb (ratio) + " against the rest of the mix. " + aim, "No.", {}, names });
            }
        }

        // ---- 3. kick and 808 / bass ------------------------------------------------------------
        // Where the kick and the 808 / bass sit in released songs with stems, measured the way Mixology Link hears
        // tracks (MoisesDB: 17 rap songs, 41 pop / electronic; tools/pro/kick_measure). Each check names only what is
        // outside about 9 in 10 of them; genres without measured songs get only the first two (kick and 808 sharing
        // the low end, the kick buried under it).
        std::vector<std::uint32_t> kicks, basses;
        for (const auto& t : r.tracks)
        {
            if (! counts (t)) continue;
            if (t.role == Role::kick) kicks.push_back (t.hash);
            if (t.role == Role::bass) basses.push_back (t.hash);
        }
        struct PunchNorms { bool measured; const char* songs; double kickVsMix, kickCrest, bassAudible; };
        const auto genreKey = style.key.substr (0, style.key.find ('.'));
        const PunchNorms norms = genreKey == "hiphop" || genreKey == "trap" || genreKey == "rnb" || genreKey == "afro" || genreKey == "latin"
                                     ? PunchNorms { true, "released rap songs", -8.0, 6.0, -10.0 }
                                 : genreKey == "pop" || genreKey == "electronic" ? PunchNorms { true, "released pop and electronic songs", -11.0, 7.5, -5.0 }
                                                                                 : PunchNorms { false, "", 0.0, 0.0, 0.0 };
        auto isIn = [] (const std::vector<std::uint32_t>& v, std::uint32_t key) { return std::find (v.begin(), v.end(), key) != v.end(); };
        auto medianOf = [] (std::vector<double> v) {
            std::nth_element (v.begin(), v.begin() + static_cast<long> (v.size() / 2), v.end());
            return v[v.size() / 2];
        };
        std::vector<double> bassAudible;   // the 808 / bass's 80 - 250 Hz against its 40 - 63 Hz, moment by moment
        std::vector<std::string> bassNamesAll;
        for (auto key : basses) bassNamesAll.push_back (trackOf (key).name);
        // v0.50: the drums on one track (a loop or a whole kit: no kick, snare or hats tracks of their own; "Drums ...",
        // "Drum Loop", "Kit"). Before, every check here needed a kick on its own track, so a song like that got none.
        std::vector<std::uint32_t> kits;
        {
            bool parts = false;
            for (const auto& t : r.tracks)
                if (counts (t) && (t.role == Role::kick || t.role == Role::snare || t.role == Role::hats)) parts = true;
            if (! parts)
                for (const auto& t : r.tracks)
                {
                    if (! counts (t) || t.role != Role::perc) continue;
                    const auto words = " " + nameWords (t.name) + " ";
                    if (words.find (" drum ") != std::string::npos || words.find (" drums ") != std::string::npos || words.find (" kit ") != std::string::npos
                        || words.find (" drumkit ") != std::string::npos || words.find (" drumloop ") != std::string::npos)
                        kits.push_back (t.hash);
                }
        }
        if (! kicks.empty())
        {
            double shareSum = 0.0, kickLowE = 0.0, bassLowE = 0.0;
            int together = 0;
            std::vector<double> kickVsMix, kickCrest;
            for (const auto& m : moments)
            {
                std::array<double, kBands> k {}, b {};
                bool kOn = false, bOn = false;
                double kickE = 0.0, loudestKick = -1.0e9, crestOfLoudest = 0.0;
                for (const auto& t : m.tracks)
                {
                    const auto key = keyOf (t);
                    const bool isKick = isIn (kicks, key), isBass = isIn (basses, key);
                    if (! (isKick || isBass) || ! activeIn (t, acc.at (key).maxLoud)) continue;
                    for (int i = 0; i < kBands; ++i)
                        (isKick ? k : b)[static_cast<std::size_t> (i)] += toE (t.frame.bandDb[static_cast<std::size_t> (i)] + t.faderDb);
                    (isKick ? kOn : bOn) = true;
                    if (isKick)
                    {
                        const double heard = t.frame.loudness + t.faderDb + busOf (key);
                        kickE += toE (heard);
                        if (heard > loudestKick) { loudestKick = heard; crestOfLoudest = t.frame.peakDb - t.frame.rmsDb; }
                    }
                }
                auto range = [] (const std::array<double, kBands>& e, int from, int to) {
                    double s = 0.0;
                    for (int i = from; i <= to; ++i) s += e[static_cast<std::size_t> (i)];
                    return s;
                };
                if (kOn)
                {
                    kickCrest.push_back (crestOfLoudest);
                    if (! m.mix.silent) kickVsMix.push_back (toDb (kickE) - m.mix.loudness);
                }
                if (bOn && range (b, 3, 5) > 0.0) bassAudible.push_back (toDb (range (b, 6, 11)) - toDb (range (b, 3, 5)));
                if (! (kOn && bOn)) continue;
                double shared = 0.0, kT = 0.0, bT = 0.0;
                for (int i = kKickBassFrom; i <= kKickBassTo; ++i)
                {
                    const auto u = static_cast<std::size_t> (i);
                    shared += std::min (k[u], b[u]);
                    kT += k[u];
                    bT += b[u];
                }
                if (std::min (kT, bT) <= 0.0) continue;
                shareSum += shared / std::min (kT, bT);
                kickLowE += kT;
                bassLowE += bT;
                ++together;
            }
            std::vector<std::string> kickNames, bassNames, names;
            for (auto key : kicks) kickNames.push_back (trackOf (key).name);
            for (auto key : basses) bassNames.push_back (trackOf (key).name);
            names = kickNames;
            names.insert (names.end(), bassNames.begin(), bassNames.end());
            if (together >= 5)
            {
                const double overlap = shareSum / together;
                const double balance = toDb (kickLowE) - toDb (bassLowE);
                // Most released songs share 45 - 75 % (median 59 %): only more than that is a fight.
                if (overlap > 0.75)
                    out.push_back ({ "kick-bass", "warn", "kick", "Kick and bass fight for the low end",
                                     "When they hit together, " + fmt0 (overlap * 100.0) + " % of their low end (40 - 160 Hz) sits in the same place, more than in 9 in 10 "
                                     "released songs (most share 45 - 75 %). That makes the bottom muddy and the kick lose its punch.",
                                     "Yes, for most " + style.name + " mixes: a clean low end is what makes it hit on big speakers and in the car.",
                                     { "Let each own a spot: the kick's punch around 60 - 100 Hz, the 808 / bass below 60 Hz (a small EQ dip in each where the other lives).",
                                       "Or duck the 808 for a moment each time the kick hits (sidechain compression on the 808, triggered by the kick)." }, names });
                // In released songs the kick has about as much low end as the bass or more (rap: +4.6 dB, the least 0).
                if (balance < -6.0)
                    out.push_back ({ "kick-quiet", "info", "kick", "The kick hides under the bass",
                                     "In the low end the kick is " + fmt1 (-balance) + " dB under the 808 / bass while both play. In released songs the kick "
                                     "has about as much low end as the 808 or more, so it punches through.",
                                     "Only if the kick doesn't come through.",
                                     { "Raise " + joinNames ({ kickNames.front() }) + " 2 - 3 dB or turn the 808 down 1 - 2 dB, or bring out the kick's click around 2 - 4 kHz." }, names });
            }
            if (kickVsMix.size() >= 10 && kickCrest.size() >= 10)
            {
                r.kickMeasured = true;
                r.kickVsMixDb = medianOf (kickVsMix);
                r.kickCrestDb = medianOf (kickCrest);
            }
            if (norms.measured && kickVsMix.size() >= 10)
            {
                const double level = medianOf (kickVsMix);
                if (level < norms.kickVsMix)
                    out.push_back ({ "kick-low", level < norms.kickVsMix - 3.0 ? "warn" : "info", "kick", "The kick sits low in the mix",
                                     "While it hits, the kick is " + fmt1 (-level) + " dB under the whole mix. In 9 in 10 " + std::string (norms.songs) + " it is "
                                     + fmt0 (-norms.kickVsMix) + " dB under or closer, so the beat loses its punch.",
                                     level < norms.kickVsMix - 3.0 ? "Yes: the drums won't hit." : "Only if the kick doesn't punch through.",
                                     { "Raise " + joinNames (kickNames) + " 1 - 2 dB.", "If the low end then gets heavy, turn the 808 down a little instead of the kick." }, kickNames });
            }
            if (norms.measured && kickCrest.size() >= 10)
            {
                const double crest = medianOf (kickCrest);
                if (crest < norms.kickCrest)
                    out.push_back ({ "kick-soft", "info", "kick", "The kick's hits are flattened",
                                     "The kick's peaks stand only " + fmt1 (crest) + " dB above its body. In 9 in 10 " + std::string (norms.songs) + " they stand "
                                     + fmt1 (norms.kickCrest) + " dB or more: a squashed kick (heavy compression, a limiter or clipper on it) loses the snap that makes it punch.",
                                     "Only if the kick sounds soft or flat.",
                                     { "On " + joinNames (kickNames) + ": less compression or clipping, or a compressor with a slow attack (20 - 30 ms) so the front of each hit gets through.",
                                       "Or a transient shaper with more attack." }, kickNames });
            }
            // The 808 / bass against the kick, as loud as each plays (Balance's measure and aim, from released songs).
            if (! basses.empty())
            {
                double kE = 0.0, bE = 0.0;
                for (auto key : kicks) kE += toE (trackOf (key).loudness);
                for (auto key : basses) bE += toE (trackOf (key).loudness);
                const double gap = toDb (bE) - toDb (kE);
                const double aim = instrumentAimDb (style.key, Role::bass) - instrumentAimDb (style.key, Role::kick);
                const double dev = gap - aim;
                auto words = [] (double v) { return std::abs (v) < 0.5 ? std::string ("about as loud as") : fmt1 (std::abs (v)) + " dB " + (v > 0.0 ? "louder than" : "quieter than"); };
                // v0.49: with the whole mix's low end where released songs have it (or lighter), the 808 isn't too loud:
                // the kick is too quiet (FIX IT then raises the kick, and the 808 goes down only as far as the low end allows).
                const double lowNow = deviation (3, 8);
                if (dev > 3.0 && lowNow <= 1.0)
                {
                    out.erase (std::remove_if (out.begin(), out.end(), [] (const Suggestion& s) { return s.id == "kick-quiet"; }), out.end());
                    out.push_back ({ "bass-loud", dev > 6.0 ? "warn" : "info", "kick", "The kick is quiet next to the 808 / bass",
                                     "The 808 / bass plays " + words (gap) + " the kick. In released " + style.name + " songs it is " + words (aim)
                                     + " the kick. The whole mix's low end is " + (lowNow < -0.75 ? fmt1 (-lowNow) + " dB lighter than" : std::string ("about where it is in"))
                                     + " released songs, so the 808 isn't too loud: the kick is too quiet to punch through it.",
                                     dev > 6.0 ? "Yes: it's the biggest thing between your kick and its punch." : "Only if the kick doesn't punch through.",
                                     { "Press FIX IT: the kick comes up (up to 4 dB); the 808 goes down only as far as keeps the low end full.",
                                       "Or raise " + joinNames (kickNames) + " about " + fmt0 (std::min (4.0, dev - 1.0)) + " dB yourself." }, names });
                }
                else if (dev > 3.0)
                {
                    // (Says what "The kick hides under the bass" would, and more: one point.)
                    out.erase (std::remove_if (out.begin(), out.end(), [] (const Suggestion& s) { return s.id == "kick-quiet"; }), out.end());
                    out.push_back ({ "bass-loud", dev > 6.0 ? "warn" : "info", "bass", "The 808 / bass is loud against the kick",
                                     "The 808 / bass plays " + words (gap) + " the kick. In released " + style.name + " songs it is " + words (aim)
                                     + " the kick, so the kick punches through. This loud, the 808 covers the kick and the beat loses its punch.",
                                     dev > 6.0 ? "Yes: it's the biggest thing between your kick and its punch." : "Only if the kick doesn't punch through.",
                                     { "Open Balance: it turns " + joinNames (bassNames) + " down to where released songs have it (you see each move before Apply).",
                                       "Or turn " + joinNames (bassNames) + " down about " + fmt0 (dev - 1.0) + " dB yourself." }, names });
                }
                else if (dev < -4.5)
                    out.push_back ({ "bass-quiet", "info", "bass", "The 808 / bass is quiet against the kick",
                                     "The 808 / bass plays " + words (gap) + " the kick. In released " + style.name + " songs it is " + words (aim)
                                     + " the kick: this quiet, the low end gets thin between the kicks.",
                                     "Only if the low end sounds thin.",
                                     { "Open Balance: it brings " + joinNames (bassNames) + " up to where released songs have it.",
                                       "Or raise " + joinNames (bassNames) + " about " + fmt0 (-dev - 1.0) + " dB yourself." }, names });
            }
        }
        // Without a kick track the 808 / bass is still measured on its own (v0.50: it used to need one).
        if (kicks.empty() && ! basses.empty())
            for (const auto& m : moments)
            {
                std::array<double, kBands> b {};
                bool bOn = false;
                for (const auto& t : m.tracks)
                {
                    const auto key = keyOf (t);
                    if (! isIn (basses, key) || ! activeIn (t, acc.at (key).maxLoud)) continue;
                    for (int i = 0; i < kBands; ++i) b[static_cast<std::size_t> (i)] += toE (t.frame.bandDb[static_cast<std::size_t> (i)] + t.faderDb);
                    bOn = true;
                }
                double sub = 0.0, up = 0.0;
                for (int i = 3; i <= 5; ++i) sub += b[static_cast<std::size_t> (i)];
                for (int i = 6; i <= 11; ++i) up += b[static_cast<std::size_t> (i)];
                if (bOn && sub > 0.0) bassAudible.push_back (toDb (up) - toDb (sub));
            }
        if (norms.measured && ! basses.empty() && bassAudible.size() >= 10)
        {
            const double audible = medianOf (bassAudible);
            if (audible < norms.bassAudible)
                out.push_back ({ "bass-deep", "info", "bass", "The 808 / bass is mostly deep sub",
                                 "Its 80 - 250 Hz (what phones, laptops and car speakers play) is " + fmt1 (-audible) + " dB under its 40 - 63 Hz. In 9 in 10 "
                                 + std::string (norms.songs) + " it's " + fmt0 (-norms.bassAudible) + " dB under or more: on small speakers this 808 nearly disappears.",
                                 "Only if the bass gets lost on phones or small speakers.",
                                 { "Press FIX IT: Harmonics on " + joinNames (bassNamesAll) + " (Tone page) carry its note up where small speakers play it.",
                                   "Or add a little saturation yourself, or raise it 1 - 2 dB around 100 - 150 Hz." }, bassNamesAll });
        }
        // The drums on one track against the whole mix, while they play. Released songs' kick, snare and hats together
        // sit about 2.2 dB over the kick alone (rap: snare -2.7, hats -12.5, percussion -11.2 against the kick), so the
        // kick's limit plus 2.2 dB.
        if (norms.measured && ! kits.empty())
        {
            std::vector<double> kitVsMix;
            for (const auto& m : moments)
            {
                if (m.mix.silent) continue;
                double e = 0.0;
                for (const auto& t : m.tracks)
                {
                    const auto key = keyOf (t);
                    if (! isIn (kits, key) || ! activeIn (t, acc.at (key).maxLoud)) continue;
                    e += toE (t.frame.loudness + t.faderDb + busOf (key));
                }
                if (e > 0.0) kitVsMix.push_back (toDb (e) - m.mix.loudness);
            }
            r.kitHashes = kits;
            if (kitVsMix.size() >= 10)
            {
                const double level = medianOf (kitVsMix), aim = norms.kickVsMix + 2.2;
                r.kitMeasured = true;
                r.kitVsMixDb = level;
                r.kitAimDb = aim;
                std::vector<std::string> kitNames;
                for (auto key : kits) kitNames.push_back (trackOf (key).name);
                if (level < aim)
                    out.push_back ({ "drums-low", level < aim - 3.0 ? "warn" : "info", "kick", "The drums sit low in the mix",
                                     "While they play, " + joinNames (kitNames) + (kitNames.size() == 1 ? " is " : " are ") + fmt1 (-level)
                                     + " dB under the whole mix. In 9 in 10 " + std::string (norms.songs) + " the drums (kick, snare and hats together) are about "
                                     + fmt0 (-aim) + " dB under or closer: this low, the kick can't punch and the 808 and the vocal take over.",
                                     level < aim - 3.0 ? "Yes: the beat won't hit." : "Only if the drums don't punch through.",
                                     { "Press FIX IT: " + joinNames (kitNames) + " come" + (kitNames.size() == 1 ? "s" : "") + " up (its fader, then its Mixology Link's Trim once the fader is at the top).",
                                       "Then let Mixology hear it again: if the vocal now sits too low for you, Balance brings it back." }, kitNames });
            }
        }

        // ---- 4. tonal balance against the style -----------------------------------------------
        if (mixN >= 5)
        {
            const double mud = deviation (kMudFrom, kMudTo);
            const double harsh = deviation (kHarshFrom, kHarshTo);
            const double lows = deviation (kKickBassFrom, kKickBassTo - 1);
            auto names0 = [] (const std::vector<std::string>& names, bool light) {
                return names.empty() ? std::string (light ? "Raise the kick and bass tracks 1 - 2 dB." : "Lower the kick and bass tracks 1 - 2 dB.")
                                     : std::string (light ? "Raise " : "Lower ") + joinNames (names) + " 1 - 2 dB.";
            };
            const double air = deviation (kAirFrom, kAirTo);
            if (mud > 2.5)
            {
                const auto names = contributors (kMudFrom, kMudTo, 3);
                out.push_back ({ "mud", mud > 4.5 ? "warn" : "info", "freq", "Muddy low mids (200 - 500 Hz)",
                                 "The mix has " + fmt1 (mud) + " dB more 200 - 500 Hz than " + style.name + " usually does. Too much there sounds boxy and cloudy.",
                                 mud > 4.5 ? "Yes: it clouds everything else." : "Only if the mix sounds boxy or crowded.",
                                 { "The most in that range: " + joinNames (names) + ".", "Dip them 2 - 3 dB around 300 Hz (a wide EQ bell), starting with the ones that aren't bass instruments." }, names });
            }
            // v0.56: boxy mids. Every bounce of the user's song had 500 - 800 Hz about 3 dB over West Coast's, and no
            // check named it (the mud check stops at 500 Hz). An EQ dip suits the instruments carrying it; the kick
            // and 808 have their own box rules, and a vocal's body lives there (Voxology's Tone EQ shapes it).
            const double box = deviation (kBoxFrom, kBoxTo);
            if (box > 2.5)
            {
                r.boxyDb = box;
                for (int b = kBoxFrom; b <= kBoxTo; ++b)
                    if (r.mixBands[static_cast<std::size_t> (b)] - r.targetBands[static_cast<std::size_t> (b)]
                        > r.mixBands[static_cast<std::size_t> (r.boxyBand)] - r.targetBands[static_cast<std::size_t> (r.boxyBand)])
                        r.boxyBand = b;
                std::vector<std::pair<double, const TrackReport*>> carry, vocalsCarry;
                double all = 0.0, voc = 0.0;
                for (const auto& t : r.tracks)
                {
                    if (! counts (t)) continue;
                    const double e = rangeE (t.bands, kBoxFrom, kBoxTo) * t.activity;
                    all += e;
                    if (t.role == Role::vox || t.role == Role::adlibs) { voc += e; vocalsCarry.push_back ({ e, &t }); }
                    else if (t.role != Role::kick && t.role != Role::bass && t.role != Role::fx) carry.push_back ({ e, &t });
                }
                r.boxyVocalShare = all > 0.0 ? voc / all : 0.0;
                // v0.57: a boxy mix that is mostly the vocal: the vocals carrying the most of it (Voxology trims them).
                std::vector<std::string> vocalNames;
                if (r.boxyVocalShare >= 0.5)
                {
                    std::sort (vocalsCarry.begin(), vocalsCarry.end(), [] (auto& a, auto& b) { return a.first > b.first; });
                    for (const auto& [e, t] : vocalsCarry)
                    {
                        if (r.boxyVocalHashes.size() >= 3 || e < 0.3 * vocalsCarry.front().first) break;
                        r.boxyVocalHashes.push_back (t->hash);
                        vocalNames.push_back (t->name);
                    }
                }
                std::sort (carry.begin(), carry.end(), [] (auto& a, auto& b) { return a.first > b.first; });
                const std::size_t slots = box >= 4.0 ? 5 : 3;
                std::vector<std::string> names;
                for (const auto& [e, t] : carry)
                {
                    if (names.size() >= slots || e < 0.15 * carry.front().first) break;
                    r.boxyHashes.push_back (t->hash);
                    names.push_back (t->name);
                }
                const bool vocalMost = r.boxyVocalShare >= 0.5;
                const std::string boxHz = std::string (r.boxyBand <= 14 ? "500" : r.boxyBand == 15 ? "630" : "800") + " Hz";
                std::vector<std::string> steps;
                if (vocalMost && ! vocalNames.empty())
                    steps.push_back ("Press FIX IT: Voxology's Tone EQ takes 1 - 2 dB out of " + joinNames (vocalNames) + " around " + boxHz
                                     + " (its Mud or Nasal band; on a vocal without Voxology, Mixology's EQ does it)"
                                     + (names.empty() ? std::string (".") : ", and a wide EQ dip there goes on " + joinNames (names) + "."));
                else if (! names.empty())
                    steps.push_back ("Press FIX IT: a wide EQ dip around " + boxHz + " on " + joinNames (names)
                                     + (names.size() == 1 ? " (the track carrying the most of it)." : " (the tracks carrying the most of it)."));
                for (const auto& n : vocalNames) names.push_back (n);
                steps.push_back ("Or dip them 2 - 3 dB around 500 - 700 Hz yourself (a wide EQ bell), then listen: the mix should open up, not thin out.");
                out.push_back ({ "boxy", box > 4.5 ? "warn" : "info", "freq", "Boxy mids (500 - 800 Hz)",
                                 "The mix has " + fmt1 (box) + " dB more 500 - 800 Hz than " + style.name + " usually does. Too much there sounds boxy, "
                                     "like cardboard or a small room: it crowds the vocal and makes the whole mix sound smaller."
                                     + std::string (vocalMost ? " Most of it is the vocal." : ""),
                                 box > 4.5 ? "Yes: it makes the whole mix sound smaller." : "Only if the mix sounds boxy, honky or small.",
                                 steps, names });
            }
            if (harsh > 2.5)
            {
                const auto names = contributors (kHarshFrom, kHarshTo, 3);
                out.push_back ({ "harsh", harsh > 4.5 ? "warn" : "info", "freq", "Harsh upper mids (2.5 - 5 kHz)",
                                 "The mix has " + fmt1 (harsh) + " dB more 2.5 - 5 kHz than " + style.name + " usually does. That's the range that tires ears at high volume.",
                                 harsh > 4.5 ? "Yes: it gets painful when played loud." : "Only if it sounds sharp or tiring.",
                                 { "The most in that range: " + joinNames (names) + ".", "Turn the loudest of them down 1 - 2 dB, or dip it around 3 - 4 kHz." }, names });
            }
            std::vector<std::string> lowNames;   // the kick, bass / 808 and printed beats: where the low end comes from
            for (const auto& t : r.tracks) if (counts (t) && (t.role == Role::kick || t.role == Role::bass || t.role == Role::beat)) lowNames.push_back (t.name);
            const std::string lowWho = lowNames.empty() ? std::string ("the kick and bass tracks") : joinNames (lowNames);
            if (lows < -3.0 || lows > 3.0)
            {
                const bool light = lows < 0.0;
                out.push_back ({ light ? "bass-light" : "bass-heavy", std::abs (lows) > 5.0 ? "warn" : "info", "bass",
                                 light ? "The low end is light for " + style.name : "The low end is heavy for " + style.name,
                                 "40 - 125 Hz is " + fmt1 (std::abs (lows)) + " dB " + (light ? "under" : "over") + " what " + style.name + " usually has.",
                                 light ? "Only if the mix sounds thin on good speakers or headphones." : "Only if it booms or your speakers struggle.",
                                 { names0 (lowNames, light) }, lowNames });
            }
            else
            {
                // The two halves of the low end, each against the style: a lot of deep sub can hide a light punch in
                // the 40 - 125 Hz average (and the other way round). Released songs spread widely down here (the 808's
                // note moves it), so only clear outliers are named, the deep sub with the most room.
                const double sub = deviation (kKickBassFrom, kSubTo), punch = deviation (kSubTo + 1, kKickBassTo - 1);
                if (sub > 4.0 && sub - punch > 3.0)
                    out.push_back ({ "sub-heavy", sub > 6.0 ? "warn" : "info", "bass", "Lots of deep sub (40 - 63 Hz)",
                                     "40 - 63 Hz is " + fmt1 (sub) + " dB over what " + style.name + " usually has, while 80 - 125 Hz is "
                                         + (std::abs (punch) < 1.5 ? std::string ("about where it usually is") : fmt1 (std::abs (punch)) + " dB " + (punch < 0.0 ? "under" : "over"))
                                         + ". Deep sub is felt more than heard: phones, laptops and most speakers can't play it, but it still"
                                           " uses up loudness, so the bass can sound smaller than in pro songs and the master won't get as loud.",
                                     sub > 6.0 ? "Yes: it costs loudness and hides the bass you can hear." : "Only if the bass sounds smaller than in songs you compare with, or the master won't get loud.",
                                     { "Lower " + lowWho + " 2 - 3 dB below 50 Hz (a low shelf), or cut under 25 - 30 Hz.",
                                       "If the bass then needs weight, raise 80 - 120 Hz on it 1 - 2 dB, or add a little saturation so its harmonics carry it." }, lowNames });
                if (punch < -3.0)
                    out.push_back ({ "punch-light", punch < -5.0 ? "warn" : "info", "bass", "The bass punch is light (80 - 125 Hz)",
                                     "80 - 125 Hz is " + fmt1 (-punch) + " dB under what " + style.name + " usually has. That's the part of the kick and the 808"
                                         " that phones and car speakers play, so the bass sounds small there even when the deep sub is fine.",
                                     punch < -5.0 ? "Yes: the bass disappears on small speakers." : "Only if the bass gets lost on phones or small speakers.",
                                     { "Raise " + lowWho + " 1 - 2 dB around 100 Hz (a wide EQ bell), or add a little saturation to the 808 so its harmonics carry." }, lowNames });
                else if (punch > 3.5)
                    out.push_back ({ "punch-heavy", punch > 5.5 ? "warn" : "info", "bass", "Boomy bass (80 - 125 Hz)",
                                     "80 - 125 Hz is " + fmt1 (punch) + " dB over what " + style.name + " usually has: the low end gets boomy and covers the kick's attack.",
                                     punch > 5.5 ? "Yes: it muddies the whole low end." : "Only if the low end booms or the kick loses its click.",
                                     { "Dip " + lowWho + " 1 - 2 dB around 100 Hz (a wide EQ bell), starting with the louder one." }, lowNames });
            }
            if (air < -3.5 || air > 3.5)
            {
                const bool dull = air < 0.0;
                out.push_back ({ dull ? "dull" : "bright", "info", "highshelf", dull ? "The top end is dull" : "The top end is very bright",
                                 "8 - 16 kHz is " + fmt1 (std::abs (air)) + " dB " + (dull ? "under" : "over") + " what " + style.name + " usually has.",
                                 dull ? "Only if the mix sounds closed in. Masterology can add a little air at the end too." : "Only if hats and esses sound sharp.",
                                 { dull ? "Brighten the vocal and hats a little (a gentle high shelf above 8 kHz)." : "Turn the hats down 1 - 2 dB or soften them above 8 kHz." }, {} });
            }
        }

        // ---- 5. what masks the vocal -----------------------------------------------------------
        if (! vocals.empty())
        {
            std::map<std::uint32_t, std::pair<double, int>> diff;   // presence-band level vs the vocal's
            for (const auto& m : moments)
            {
                double vE = 0.0;
                for (const auto& t : m.tracks)
                {
                    const auto key = keyOf (t);
                    if (std::find (vocals.begin(), vocals.end(), key) != vocals.end() && activeIn (t, acc.at (key).maxLoud))
                        vE += rangeE (t.frame.bandDb, kPresFrom, kPresTo, t.faderDb + busOf (key));
                }
                if (vE <= 0.0) continue;
                for (const auto& t : m.tracks)
                {
                    const auto key = keyOf (t);
                    const auto& tr = trackOf (key);
                    if (! counts (tr) || tr.role == Role::vox || tr.role == Role::adlibs || ! activeIn (t, acc.at (key).maxLoud)) continue;
                    auto& d = diff[key];
                    d.first += toDb (rangeE (t.frame.bandDb, kPresFrom, kPresTo, t.faderDb + busOf (key))) - toDb (vE);
                    ++d.second;
                }
            }
            std::vector<std::pair<double, std::string>> maskers;
            for (const auto& [key, d] : diff)
            {
                if (d.second >= 5) r.tracks[indexOf.at (key)].maskDb = d.first / d.second;
                if (d.second >= 5 && d.first / d.second > -6.0) maskers.push_back ({ d.first / d.second, trackOf (key).name });
            }
            std::sort (maskers.begin(), maskers.end(), [] (auto& a, auto& b) { return a.first > b.first; });
            if (! maskers.empty())
            {
                std::vector<std::string> names;
                for (std::size_t i = 0; i < maskers.size() && i < 3; ++i) names.push_back (maskers[i].second);
                const bool strong = maskers.front().first > -3.0;
                out.push_back ({ "vocal-pocket", strong ? "warn" : "info", "mic", "Instruments cover the vocal's words",
                                 joinNames (names) + (names.size() == 1 ? " is" : " are") + " nearly as loud as the vocal at 1.6 - 4 kHz while it sings: the range where words are understood.",
                                 strong ? "Yes, if lyrics get lost in busy parts." : "Only if the vocal disappears in the busy parts.",
                                 { "Dip " + joinNames (names) + " 2 - 3 dB around 2 - 3 kHz (a medium EQ bell), or pan " + (names.size() == 1 ? "it" : "them") + " a little off-centre.",
                                   "Vocal Pocket (left of the analyzer) makes these dips for you, in each track's Mixology Link." }, names });
            }
        }

        // ---- 6. low end in tracks that don't need it --------------------------------------------
        {
            std::vector<std::string> names;
            bool vocalAmong = false;
            const double mixSub = rangeE (mixDb, 0, kHpTo);
            for (const auto& t : r.tracks)
            {
                if (! counts (t) || t.role == Role::kick || t.role == Role::bass || t.role == Role::fx || t.role == Role::beat) continue;
                const double low = rangeE (t.bands, 0, lowCutTopBand (t.role)), all = rangeE (t.bands, 0, kBands - 1);
                if (all <= 0.0 || low / all < 0.2 || toDb (low) < toDb (mixSub) - 18.0) continue;
                r.tracks[indexOf.at (t.hash)].rumble = true;
                names.push_back (t.name);
                vocalAmong = vocalAmong || t.role == Role::vox || t.role == Role::adlibs;
            }
            if (! names.empty())
                out.push_back ({ "highpass", vocalAmong ? "warn" : "info", "lowcut", "Low rumble in tracks that don't need it",
                                 joinNames (names) + (names.size() == 1 ? " has" : " have") + " a lot of energy in the lowest lows. It adds mud and fights the kick and bass without being heard as part of the sound.",
                                 vocalAmong ? "Yes for vocals: there's nothing useful down there." : "Usually yes: it's free headroom and a cleaner low end.",
                                 { std::string ("Put a low cut (high-pass) on ") + (names.size() == 1 ? "it" : "them") + ": about 80 - 100 Hz for vocals, 60 - 80 Hz for guitars, 40 - 50 Hz for keys and synths." }, names });
        }

        // ---- 7. stereo: low end in the middle, mono-safe -------------------------------------
        {
            std::vector<std::string> wideLows;
            for (const auto& t : r.tracks)
                if (counts (t) && (t.role == Role::kick || t.role == Role::bass || t.role == Role::beat) && t.lowWidth > 0.15) wideLows.push_back (t.name);
            double mixLowSide = 0.0, mixLowE = 0.0;
            for (int b = 0; b <= kLowTo; ++b) { mixLowSide += mixSide[static_cast<std::size_t> (b)]; mixLowE += mixE[static_cast<std::size_t> (b)]; }
            const bool mixLowWide = mixLowE > 0.0 && mixLowSide / mixLowE > 0.15;
            if (! wideLows.empty() || mixLowWide)
                out.push_back ({ "low-wide", "warn", "mono", "The low end isn't centred",
                                 (wideLows.empty() ? std::string ("Part of the mix's low end") : joinNames (wideLows)) + " spreads bass to the sides. Low end should sit in the middle: club systems and phones play it in mono and it can thin out or vanish.",
                                 "Yes: it's an easy win for every playback system.",
                                 { "Make the low end mono below about 120 Hz ({daw:monoLows}).",
                                   "Check any stereo widener or chorus on bass sounds." }, wideLows });
            std::vector<std::string> outOfPhase;
            double worstCorr = 1.0;
            for (const auto& t : r.tracks)
            {
                if (! counts (t) || t.activity <= 0.0) continue;
                const auto& a = acc.at (t.hash);
                if (a.active > 0 && a.corrSum / a.active < -0.3)
                {
                    outOfPhase.push_back (t.name);
                    worstCorr = std::min (worstCorr, a.corrSum / a.active);
                }
            }
            // In plain words (v0.47): what it means, why it matters, and the FIX IT that flips one side in the track's
            // Mixology Link (Stereo: Flip right side).
            const bool one = outOfPhase.size() == 1;
            if (! outOfPhase.empty())
                out.push_back ({ "phase", "warn", "corr", one ? quoteName (outOfPhase.front()) + " cancels itself in mono" : std::to_string (outOfPhase.size()) + " tracks cancel themselves in mono",
                                 joinNames (outOfPhase) + (one ? " has" : " have") + " a left and a right side that work against each other (correlation " + fmt1 (worstCorr)
                                     + "; healthy stereo is above 0). In stereo that only sounds wide, but phones, Bluetooth speakers and club systems often play songs in mono:"
                                       " they add the two sides together, these cancel out, and " + (one ? "it gets" : "they get") + " thin or almost disappear"
                                       ". It usually comes from a stereo widener or a wide chorus on the track, or from the audio itself.",
                                 "Yes: many people will hear your song in mono.",
                                 { "Press FIX IT: Mixology Link on " + joinNames (outOfPhase) + " flips " + (one ? "its" : "their") + " right side (Stereo page: Flip right side), so"
                                   " both sides play together. It stays wide in stereo and full in mono, and you can undo it in the History.",
                                   "Check it: on the Stereo page click MONO CHECK and play that part. " + std::string (one ? "It" : "They") + " should stay full.",
                                   "Sounds odd in stereo after the flip? Undo it, then look for a stereo widener, chorus or 'wide' preset on "
                                   + std::string (one ? "the track" : "those tracks") + " in {daw} and bypass it instead." }, outOfPhase });
            else if (mixN >= 5 && r.mixCorrelation < 0.2)
                out.push_back ({ "phase", "warn", "corr", "The mix may fall apart in mono",
                                 "Left and right of your whole mix are very different (correlation " + fmt1 (r.mixCorrelation) + "; healthy stereo is above 0.3). On phones,"
                                 " Bluetooth speakers and club systems, which play in mono, parts of it can cancel out and get thin.",
                                 "Yes: check it in mono before you finish the mix.",
                                 { "On the Stereo page click MONO CHECK and play the song: listen for what gets thin or disappears.",
                                   "Narrow the widest effects a little (stereo wideners, wide choruses, ping-pong delays), or put Mixology Link on the widest tracks so Mixology can name them." }, {} });
        }

        // ---- 7a. a mono mix: left and right the same (a mono group or output on the way) ----------
        if (mixN >= 5 && r.mixWidth < 0.002 && r.mixCorrelation > 0.998)
        {
            r.monoMix = true;
            std::vector<std::string> stereoTracks;
            for (const auto& t : r.tracks)
                if (counts (t) && t.width > 0.03) stereoTracks.push_back (t.name);
            out.push_back ({ "mono-mix", "info", "mono", "Your mix is mono",
                             "Left and right of the {daw:master} channel are the same: every track ends up in the middle, and panning changes nothing."
                                 + (stereoTracks.empty() ? std::string()
                                                         : " " + joinNames (stereoTracks) + (stereoTracks.size() == 1 ? " is" : " are") + " stereo on its track but reaches the {daw:master} channel in mono.")
                                 + " That usually means a mono group or output on the way (for example a mono group the instruments play through).",
                             "Only if you want width: most songs are stereo (guitar pairs left and right, a wide drum kit).",
                             { "{daw:monoMeter}.",
                               "To keep the width, use a stereo group instead (add a stereo group track and route the same tracks to it).",
                               "Then Stereo Architect can place pairs left and right." }, stereoTracks });
        }

        // ---- 7b. left / right balance ----------------------------------------------------------
        if (mixN >= 5 && std::abs (r.mixBalance) >= 1.5)
        {
            const bool left = r.mixBalance > 0.0;
            std::vector<std::pair<double, std::string>> pulling;
            for (const auto& t : r.tracks)
                if (counts (t) && (left ? t.balance > 6.0 : t.balance < -6.0) && t.loudness > r.mixLoudness - 18.0)
                    pulling.push_back ({ t.loudness, t.name });
            std::sort (pulling.begin(), pulling.end(), [] (auto& a, auto& b) { return a.first > b.first; });
            std::vector<std::string> names;
            for (const auto& p : pulling) names.push_back (p.second);
            const std::string side = left ? "left" : "right", other = left ? "right" : "left";
            const bool strong = std::abs (r.mixBalance) >= 3.0;
            out.push_back ({ left ? "lean-left" : "lean-right", strong ? "warn" : "info", "pan",
                             "The mix leans to the " + side,
                             "The mix is " + fmt1 (std::abs (r.mixBalance)) + " dB louder on the " + side + " than on the " + other + "."
                                 + (names.empty() ? std::string() : " Pulling it there: " + joinNames (names, 4) + ".")
                                 + " On headphones and in the car the song feels lopsided.",
                             strong ? "Yes: a lopsided mix sounds unfinished." : "Only if it feels lopsided on headphones.",
                             { names.size() >= 2 ? "Pan some of " + joinNames (names, 4) + " to the " + other + " (for example: one guitar left, its double right)."
                                                 : std::string ("Balance what is panned hard to the ") + side + " with something of similar weight on the " + other + ".",
                               "Check nothing loud is panned to one side by mistake (Pan on the Tracks page shows L / R)." }, names });
        }

        // ---- 8. tracks you can hardly hear, tracks running very hot ----------------------------
        {
            std::vector<std::string> quiet, hot;
            for (const auto& t : r.tracks)
            {
                if (! counts (t)) continue;
                if (t.role != Role::fx && t.activity > 0.2 && t.loudness < r.mixLoudness - 24.0) quiet.push_back (t.name);
                if (t.peakBeforeFader > 0.5) hot.push_back (t.name);
            }
            if (! quiet.empty())
                out.push_back ({ "quiet", "info", "speaker", "Tracks you can hardly hear",
                                 joinNames (quiet) + (quiet.size() == 1 ? " plays" : " play") + " more than 24 dB under the mix: in a full mix " + (quiet.size() == 1 ? "it's" : "they're") + " practically gone.",
                                 "Only if they're meant to be heard. Background textures can be that quiet on purpose.",
                                 { "Bring them up until you just notice them, then 1 - 2 dB more, or mute them if the song doesn't miss them." }, quiet });
            if (! hot.empty())
                out.push_back ({ "hot", "info", "headroom", "Very hot tracks before the fader",
                                 joinNames (hot) + (hot.size() == 1 ? " peaks" : " peak") + " above 0 dB before the fader. {daw} doesn't distort inside, but plug-ins and meters behave better with room to spare.",
                                 "Not for the sound. It's good housekeeping.",
                                 { std::string ("Turn the Trim in ") + (hot.size() == 1 ? "its" : "their") + " Mixology Link down about 6 dB and the fader up as much." }, hot });
        }

        // ---- 9. headroom for Masterology --------------------------------------------------------
        if (mixN >= 5)
        {
            if (r.mixPeak > -1.0)
                out.push_back ({ "headroom", "warn", "headroom", "No headroom left for mastering",
                                 "The mix peaks at about " + fmt1 (r.mixPeak) + " dBFS. Masterology (or any mastering) works best with 3 - 6 dB to spare.",
                                 "Yes, before mastering.",
                                 { "Open Balance and tick 'Also make room for Masterology' (best done last, when the balance is right): Mixology turns the whole "
                                   "mix down in one go on its Final Output, after its own processing and before Masterology, so the balance stays exactly. "
                                   "The mix then plays quieter until Masterology brings it back: run Auto-Master in Masterology afterwards.",
                                   "Without Mixology on the {daw:master} channel: pull all the track faders down together until the loudest parts peak around "
                                   "-6 to -3 dBFS (not the {daw:master} fader: it comes after Mixology and Masterology, so they would still hear the peaks)." }, {} });
            else if (r.mixPeak > -3.0)
                out.push_back ({ "headroom", "info", "headroom", "A bit hot for mastering",
                                 "The mix peaks at about " + fmt1 (r.mixPeak) + " dBFS. Aim for peaks around -6 to -3 dBFS.",
                                 "Only before mastering.", { "Open Balance and tick 'Also make room for Masterology' (the whole mix 2 - 3 dB down in one go, "
                                                             "on Mixology's Final Output), or pull all faders down 2 - 3 dB together." }, {} });
        }

        // ---- order: worth fixing first; a calm word when nothing big stands out ------------------
        const bool anyWarn = std::any_of (out.begin(), out.end(), [] (const Suggestion& s) { return s.kind == "warn"; });
        if (! anyWarn && r.secondsHeard >= kEnoughSeconds)
            out.push_back ({ "fine", "calm", "check", "Nothing big stands out",
                             "For " + style.name + ", the balance, low end and stereo picture look healthy.", "No. Trust your ears for the details.", {}, {} });
        auto rank = [] (const Suggestion& s) { return s.kind == "warn" ? 0 : s.kind == "info" ? 1 : 2; };
        std::stable_sort (out.begin(), out.end(), [&] (const Suggestion& a, const Suggestion& b) { return rank (a) < rank (b); });
        return r;
    }
}
