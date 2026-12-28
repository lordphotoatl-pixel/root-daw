#include "Poor.h"
#include <juce_dsp/juce_dsp.h>

namespace root
{

using namespace dsp;

namespace
{

/** Thirds of an octave, and how loud a well recorded voice is in each: louder and softer voices averaged, and brighter
    towards the top, the way finished songs are. In decibels, against each other. */
constexpr int kBands = 23;
constexpr std::array<float, kBands> kCentres { 100, 125, 160, 200, 250, 315, 400, 500, 630, 800, 1000, 1250, 1600, 2000, 2500, 3150, 4000, 5000, 6300, 8000, 10000, 12500, 16000 };
constexpr std::array<float, kBands> kVoice   { 46,  50,  55,  59,  60,  59,  60,  60,  58.5f, 56, 54, 53.5f, 53, 51.5f, 51, 50.5f, 49.5f, 48.5f, 48, 47.5f, 46.5f, 44, 41 };
constexpr int kFirstMiddle = 3, kLastMiddle = 13;    // 200 Hz to 2 kHz: where every microphone hears something

float powerOf (float db)    { return std::pow (10.0f, db * 0.1f); }
float dbOf (float power)    { return 10.0f * std::log10 (std::max (power, 1.0e-20f)); }

} // namespace

struct Poor::Work
{
    using Bin = juce::dsp::Complex<float>;
    static constexpr int kParts = 8, kHarmonics = 12;

    const double rate;
    const int order, size, hop, half;
    juce::dsp::FFT fft;
    std::vector<float> window, inL, inR, outL, outR;
    std::vector<Bin> frame, bins;
    std::vector<float> power, smooth, least, noiseFloor, lastClean, gain, tail, gone, steady, original;
    std::vector<int> bandOf;                 // the band below each bin
    std::vector<float> between;              // and how far it is to the next one
    std::array<std::pair<int, int>, kBands> edges {};
    int at = 0, sinceHop = 0, partFrames = 0, part = 0, sounding = 0, held = 0, learnt = 0;
    const int framesPerPart, wait;

    std::array<double, kBands> heard {};     // the voice's average, band by band
    double heardFor = 0.0;
    std::array<float, kBands> voicePower {};
    std::array<float, kBands> tilt {}, fill {}, target {};
    float quiet = 0.0f, level = 0.0f, levelNow = 0.0f, removed = 0.0f;
    bool voice = false;

    // Hum: mains at 50 or 60 Hz and its harmonics, each followed by itself.
    struct Line { double cosine = 1.0, sine = 0.0, stepC = 1.0, stepS = 0.0; std::array<double, 2> re {}, im {}; std::array<float, kParts> smallest {}; float now = 1.0f, sure = 0.0f; };
    std::array<Line, kHarmonics * 2> lines;
    int humSamples = 0, humPart = 0, humParts = 0;

    std::array<Biquad, 2> cut;
    Biquad ess;
    Compressor even, essPress, top;
    float lift = 1.0f;

    static int orderFor (double r)    { return r > 100000.0 ? 13 : r > 60000.0 ? 12 : 11; }

    explicit Work (double r)
        : rate (r), order (orderFor (r)), size (1 << order), hop (size / 4), half (size / 2), fft (order),
          framesPerPart (std::max (1, (int) (0.4 * r / hop))), wait ((int) std::ceil (0.05 * r / hop))
    {
        const auto n = (size_t) size, h = (size_t) half + 1;
        window.resize (n);
        for (size_t i = 0; i < n; ++i)
            window[i] = std::sqrt (0.5f - 0.5f * std::cos ((float) (2.0 * kPi * (double) i / size)));
        for (auto* v : { &inL, &inR, &outL, &outR })
            v->resize (n);
        frame.resize (n);
        bins.resize (n);
        for (auto* v : { &power, &smooth, &noiseFloor, &lastClean, &gain, &steady, &original, &between })
            v->resize (h);
        least.resize (h * (kParts + 1));
        tail.resize (h * (size_t) wait);
        gone.resize (h);
        bandOf.resize (h);
        const double width = rate / size;
        for (size_t k = 0; k < h; ++k)
        {
            const double hz = std::max (1.0, (double) k * width);
            int b = 0;
            while (b < kBands - 2 && hz >= kCentres[(size_t) b + 1])
                ++b;
            bandOf[k] = b;
            between[k] = (float) std::clamp (std::log (hz / kCentres[(size_t) b]) / std::log ((double) kCentres[(size_t) b + 1] / kCentres[(size_t) b]), 0.0, 1.0);
        }
        for (size_t b = 0; b < kBands; ++b)
        {
            voicePower[b] = powerOf (kVoice[b]);
            const int low = juce::jlimit (1, half, juce::roundToInt (kCentres[b] / 1.1225 / width));
            edges[b] = { low, juce::jlimit (low + 1, half + 1, juce::roundToInt (kCentres[b] * 1.1225 / width)) };
            if (kCentres[b] > rate * 0.46)
                edges[b].second = edges[b].first = half;
        }
        for (int i = 0; i < (int) lines.size(); ++i)
        {
            const double w = 2.0 * kPi * (i < kHarmonics ? 50.0 : 60.0) * (i % kHarmonics + 1) / rate;
            lines[(size_t) i].stepC = std::cos (w);
            lines[(size_t) i].stepS = std::sin (w);
        }
        reset();
    }

    void reset()
    {
        for (auto* v : { &inL, &inR, &outL, &outR, &power, &smooth, &noiseFloor, &steady, &lastClean, &gain, &tail, &gone })
            std::fill (v->begin(), v->end(), 0.0f);
        std::fill (least.begin(), least.end(), 1.0e9f);
        at = sinceHop = partFrames = part = sounding = held = learnt = humSamples = humPart = humParts = 0;
        heard = {};
        heardFor = 0.0;
        tilt = {};
        fill = {};
        target = {};
        quiet = level = levelNow = removed = 0.0f;
        lift = 1.0f;
        voice = false;
        for (auto& line : lines)
        {
            line.cosine = 1.0;
            line.sine = 0.0;
            line.re = line.im = {};
            line.smallest.fill (1.0e9f);
            line.now = 1.0e9f;
            line.sure = 0.0f;
        }
        for (auto* f : { &cut[0], &cut[1], &ess })
            f->reset();
        for (auto* p : { &even, &essPress, &top })
            p->reset();
    }

    /** Takes out what hums along at exactly the same strength, and nothing that comes and goes. */
    void unhum (float& l, float& r, float amount)
    {
        const double follow = 1.0 / (0.3 * rate);
        double sumL = 0.0, sumR = 0.0;
        for (size_t i = 0; i < lines.size(); ++i)
        {
            auto& line = lines[i];
            if (i < kHarmonics && i % 6 == 5)
                continue;    // 300 and 600 Hz belong to both. The other one looks after them
            const double c = line.cosine * line.stepC - line.sine * line.stepS;
            line.sine = line.sine * line.stepC + line.cosine * line.stepS;
            line.cosine = c;
            const double x[2] { l, r };
            for (size_t ch = 0; ch < 2; ++ch)
            {
                line.re[ch] += follow * (2.0 * x[ch] * line.cosine - line.re[ch]);
                line.im[ch] += follow * (2.0 * x[ch] * line.sine - line.im[ch]);
            }
            if (line.sure > 0.0f)
            {
                sumL += (line.re[0] * line.cosine + line.im[0] * line.sine) * line.sure;
                sumR += (line.re[1] * line.cosine + line.im[1] * line.sine) * line.sure;
            }
        }
        l -= (float) sumL * amount;
        r -= (float) sumR * amount;
        if ((++humSamples & 255) != 0)
            return;
        const bool next = humSamples >= (int) (0.35 * rate);
        if (next)
            humSamples = 0;
        for (auto& line : lines)
        {
            const double turn = 1.5 - 0.5 * (line.cosine * line.cosine + line.sine * line.sine);    // keeps it from drifting in size
            line.cosine *= turn;
            line.sine *= turn;
            const auto now = (float) std::sqrt (line.re[0] * line.re[0] + line.im[0] * line.im[0] + line.re[1] * line.re[1] + line.im[1] * line.im[1]);
            line.now = std::min (line.now, now);
            if (next)
                line.smallest[(size_t) humPart] = std::exchange (line.now, 1.0e9f);
            const float always = std::min (line.now, *std::min_element (line.smallest.begin(), line.smallest.end()));
            line.sure += 0.05f * ((humParts < 3 ? 0.0f : std::min (1.0f, always / std::max (now, 1.0e-7f))) - line.sure);
            if (line.sure < 1.0e-4f)
                line.sure = 0.0f;
        }
        if (next)
        {
            humPart = (humPart + 1) % kParts;
            ++humParts;
        }
    }

    /** What's there all the time, even between words. Across the voice's range it's taken from many neighbours at once, so a long held note isn't mistaken for it. */
    void learnNoise()
    {
        const auto h = (size_t) half + 1;
        auto* now = least.data() + h * kParts;
        for (size_t k = 0; k < h; ++k)
        {
            now[k] = std::min (now[k], smooth[k]);
        }
        if (++partFrames >= framesPerPart)
        {
            partFrames = 0;
            std::copy_n (now, h, least.data() + h * (size_t) part);
            std::copy (smooth.begin(), smooth.end(), now);
            part = (part + 1) % kParts;
        }
        ++learnt;
        if (partFrames % 4 != 0)
            return;
        for (size_t k = 0; k < h; ++k)
        {
            float lowest = now[k];
            for (size_t p = 0; p < kParts; ++p)
                lowest = std::min (lowest, least[h * p + k]);
            steady[k] = lowest * 2.6f;    // the least of a noise is this much under its average
        }
        std::array<float, kBands> middle {};
        for (size_t b = 0; b < kBands; ++b)
        {
            // At the bottom a band is only a few bins wide, so it looks a little further.
            const int from = std::max (1, std::min (edges[b].first, (edges[b].first + edges[b].second) / 2 - 5)), to = std::min (half, std::max (edges[b].second, from + 11));
            const int count = std::min (to - from, half);
            if (count <= 0)
            {
                middle[b] = b > 0 ? middle[b - 1] : 0.0f;
                continue;
            }
            std::copy_n (steady.begin() + from, count, original.begin());
            std::nth_element (original.begin(), original.begin() + count * 2 / 5, original.begin() + count);
            middle[b] = original[(size_t) (count * 2 / 5)];
        }
        const int whine = (int) (5000.0 / rate * size);
        for (size_t k = 0; k < h; ++k)
        {
            const float around = mixLinear (middle[(size_t) bandOf[k]], middle[(size_t) bandOf[k] + 1], between[k]);
            noiseFloor[k] = (int) k > whine ? std::max (around, std::min (steady[k], 1.0e9f)) : around;    // up there a line that never stops is a charger or a fan
        }
    }

    void learnVoice()
    {
        heardFor = std::min (heardFor + 1.0, 8.0 * rate / hop);
        const double step = std::max (1.0 / heardFor, hop / (8.0 * rate));
        for (size_t b = 0; b < kBands; ++b)
        {
            double sum = 0.0;
            for (int k = edges[b].first; k < edges[b].second; ++k)
                sum += std::max (0.0f, power[(size_t) k] * gain[(size_t) k] * gain[(size_t) k]);
            heard[b] += step * (sum - heard[b]);
        }
    }

    /** How far each band is from where a good recording would have it. */
    void judge (float toneAmount, float shineAmount)
    {
        // At the bottom a band can fall between two of the voice's harmonics, so each is judged together with its neighbours.
        std::array<float, kBands> off {};
        const auto against = [&] (int from, int to)
        {
            float is = 0.0f, should = 0.0f;
            for (int b = std::max (0, from); b <= std::min (kBands - 1, to); ++b)
                if (edges[(size_t) b].second > edges[(size_t) b].first)
                {
                    is += (float) heard[(size_t) b];
                    should += voicePower[(size_t) b];
                }
            return should > 0.0f ? dbOf (is) - dbOf (should) : -200.0f;
        };
        const float middle = against (kFirstMiddle, kLastMiddle);
        for (int b = 0; b < kBands; ++b)
            off[(size_t) b] = against (b - (kCentres[(size_t) b] < 350.0f ? 2 : 1), b + (kCentres[(size_t) b] < 350.0f ? 2 : 1)) - middle;
        // Until it has heard a few seconds it leans on what cheap microphones have in common.
        const auto known = (float) (heardFor / (heardFor + 1.2 * rate / hop));
        std::array<float, kBands> want {}, absent {};
        for (size_t b = 0; b < kBands; ++b)
        {
            const float hz = kCentres[b], usual = hz > 250.0f && hz < 700.0f ? -2.5f : hz > 2800.0f && hz < 9000.0f ? 2.5f : 0.0f;
            const float missing = -off[b];
            const float most = hz < 260.0f ? 4.0f : hz < 2800.0f ? 9.0f : 12.0f;
            want[b] = mixLinear (usual, juce::jlimit (-10.0f, most, missing * 1.15f), known);
            // What an equaliser can't bring back, because the microphone never heard it, is made anew from the octave below.
            const float gap = hz >= 4500.0f ? missing - 8.0f : 0.0f;
            const float add = juce::jlimit (0.0f, 1.0f, gap / 6.0f) * known;
            absent[b] = juce::jlimit (0.0f, 1.0f, (gap - 6.0f) / 8.0f);
            fill[b] += 0.02f * (add * shineAmount - fill[b]);
            target[b] = powerOf (kVoice[b] + middle - (hz < 9000.0f ? 2.0f : hz < 11000.0f ? 3.5f : hz < 14000.0f ? 5.0f : 9.0f));    // modest: made up highs turn harsh quickly
        }
        for (size_t b = 0; b < kBands; ++b)
        {
            const float before = want[b > 0 ? b - 1 : b], after = want[b + 1 < kBands ? b + 1 : b];
            const float amount = kCentres[b] > 4500.0f ? std::max (shineAmount, 0.0f) : toneAmount;
            tilt[b] += 0.03f * ((0.25f * before + 0.5f * want[b] + 0.25f * after) * amount * (1.0f - absent[b]) - tilt[b]);
        }
    }

    void transform (const float* set)
    {
        const auto n = (size_t) size, h = (size_t) half + 1;
        for (size_t i = 0; i < n; ++i)
        {
            const auto from = (size_t) (at + (int) i) & (n - 1);
            frame[i] = { inL[from] * window[i], inR[from] * window[i] };
        }
        fft.perform (frame.data(), bins.data(), false);    // left and right in one go: one is the real part, the other the imaginary
        float total = 0.0f;
        for (size_t k = 0; k < h; ++k)
        {
            power[k] = 0.5f * (std::norm (bins[k]) + std::norm (bins[(n - k) & (n - 1)]));
            total += power[k];
        }
        const float loud = total * 2.0f / ((float) size * (float) half);    // mean square
        const bool something = loud > 1.0e-9f;
        sounding = something ? sounding + 1 : 0;
        for (size_t k = 0; k < h; ++k)
            smooth[k] += (sounding <= 4 ? 1.0f : 0.3f) * (power[k] - smooth[k]);
        if (sounding > 8)    // the silence between clips isn't the microphone's
            learnNoise();

        const float all = set[strength], less = set[noise] * all, dry = set[room] * all;
        const float lowest = std::pow (10.0f, -1.2f * less), pause = std::pow (10.0f, -0.05f * quiet * 20.0f * less);
        const float roomLowest = std::pow (10.0f, -0.5f * dry);
        float inVoice = 0.0f, inNoise = 0.0f, always = 0.0f, before = 0.0f, after = 0.0f;
        const int from = (int) (150.0 / rate * size), to = (int) (4000.0 / rate * size);
        auto* late = tail.data() + h * (size_t) held;
        held = (held + 1) % wait;
        for (size_t k = 0; k < h; ++k)
        {
            const float floor = noiseFloor[k] * 1.6f + 1.0e-12f, over = power[k] / floor;
            const float likely = 0.94f * lastClean[k] / floor + 0.06f * std::max (0.0f, over - 1.0f);
            const float clean = std::max (likely / (1.0f + likely), 0.02f);
            lastClean[k] = clean * clean * power[k];
            // The room's tail: what was there a twentieth of a second ago, a good deal quieter.
            const float echo = late[k] * 0.12f;
            const float direct = std::max (roomLowest, std::sqrt (std::max (0.0f, 1.0f - 1.6f * dry * echo / (power[k] + 1.0e-12f))));
            gone[k] += 0.35f * (power[k] - gone[k]);
            late[k] = gone[k];
            gain[k] = std::max (lowest, 1.0f - (1.0f - clean) * less) * direct;
            if ((int) k >= from && (int) k < to)
            {
                inVoice += power[k];
                inNoise += noiseFloor[k];
                always += std::max (noiseFloor[k], steady[k]);
            }
            before += power[k];
            after += power[k] * gain[k] * gain[k];
        }
        const bool heardSomeone = something && inVoice > 5.0f * inNoise && loud > 3.0e-7f;
        voice = heardSomeone && learnt > 12 && inVoice > 5.0f * always;    // it only learns from what comes and goes, the way words do
        quiet += heardSomeone ? 0.6f * (0.0f - quiet) : 0.04f * (1.0f - quiet);
        removed += 0.1f * (dbOf (after + 1.0e-9f) - dbOf (before + 1.0e-9f) - removed);
        if (voice)
            learnVoice();
        judge (set[tone] * all, set[shine] * all);

        std::array<float, kBands> bandGain;
        for (size_t b = 0; b < kBands; ++b)
        {
            bandGain[b] = std::pow (10.0f, tilt[b] * 0.05f);
            if (kCentres[b] <= 160.0f && heardFor > 40.0)
            {
                // A breath that hits the microphone booms far over what the voice ever does down there.
                float now = 0.0f;
                for (int k = edges[b].first; k < edges[b].second; ++k)
                    now += power[(size_t) k];
                const float most = (float) heard[b] * 10.0f + 1.0e-9f;
                if (now > most)
                    bandGain[b] *= mixLinear (1.0f, std::sqrt (most / now), set[tone] * all);
            }
        }
        float made = 0.0f;
        for (size_t k = 0; k < h; ++k)
        {
            // A little of the neighbours, so no bin chirps on its own.
            const float g = (k > 0 && k + 1 < h ? 0.25f * gain[k - 1] + 0.5f * gain[k] + 0.25f * gain[k + 1] : gain[k]) * pause
                              * mixLinear (bandGain[(size_t) bandOf[k]], bandGain[(size_t) bandOf[k] + 1], between[k]);
            bins[k] *= g;
            if (k > 0 && k < (size_t) half)
                bins[n - k] *= g;
            if ((int) k >= from && (int) k < to)
                made += power[k] * g * g;
        }
        for (size_t b = 1; b < kBands; ++b)
        {
            if (fill[b] < 0.01f || edges[b].second <= edges[b].first)
                continue;
            const int down = ((edges[b].first + edges[b].second) / 4 + 2) & ~3;    // four hops to a window: a shift by fours keeps every wave going
            const auto source = std::min_element (kCentres.begin(), kCentres.end(), [&] (float x, float y) { return std::abs (x - kCentres[b] * 0.5f) < std::abs (y - kCentres[b] * 0.5f); }) - kCentres.begin();
            // Twice as wide as the band below it, so with the same energy in each bin it holds twice as much.
            const float there = (float) std::max (heard[(size_t) source], 1.0e-12) * powerOf (tilt[(size_t) source]) * 2.0f + target[(size_t) source] * 0.02f;
            const float g = std::min (2.0f, std::sqrt (target[b] / there)) * fill[b];
            for (int k = edges[b].first; k < edges[b].second && k < half; ++k)
            {
                bins[(size_t) k] += bins[(size_t) (k - down)] * g;
                bins[(size_t) (size - k)] += bins[(size_t) (size - k + down)] * g;
            }
        }
        if (voice)
        {
            const float isNow = dbOf (made * 2.0f / ((float) size * (float) half));
            const float wanted = juce::jlimit (-12.0f, 26.0f, -17.0f - isNow);
            const float speed = (float) (hop / rate) / (heardFor < 60.0 ? 0.25f : wanted < level ? 0.6f : 1.6f);
            level += std::min (1.0f, speed) * (wanted - level);
        }

        fft.perform (bins.data(), frame.data(), true);
        for (size_t i = 0; i < n; ++i)
        {
            const auto into = (size_t) (at + (int) i) & (n - 1);
            outL[into] += frame[i].real() * window[i] * 0.5f;
            outR[into] += frame[i].imag() * window[i] * 0.5f;
        }
    }

    void process (float* left, float* right, int count, const float* set) noexcept
    {
        const float all = set[Poor::strength];
        cut[0].set (FilterType::highpass, 20.0 + 60.0 * all * set[tone], 0.541, 0.0, rate);
        cut[1].set (FilterType::highpass, 20.0 + 60.0 * all * set[tone], 1.307, 0.0, rate);
        ess.set (FilterType::bandpass, 6800.0, 0.8, 0.0, rate);
        const float evenAmount = set[Poor::level] * all, slow = smoothingFor (0.05, rate);
        const float quick = smoothingFor (0.0008, rate), fast = smoothingFor (0.004, rate), fall = smoothingFor (0.14, rate), essFall = smoothingFor (0.05, rate), topFall = smoothingFor (0.06, rate);
        const float ratio = 1.0f + 2.2f * evenAmount;
        for (int i = 0; i < count; ++i)
        {
            float x[2] { left[i], right[i] };
            for (int ch = 0; ch < 2; ++ch)
                x[ch] = mixLinear (x[ch], cut[1].process (cut[0].process (x[ch], ch), ch), std::min (1.0f, all * 4.0f));
            unhum (x[0], x[1], set[noise] * all);
            const auto now = (size_t) at;
            inL[now] = x[0];
            inR[now] = x[1];
            float y[2] { outL[now], outR[now] };
            outL[now] = outR[now] = 0.0f;
            at = (at + 1) & (size - 1);
            if (++sinceHop >= hop)
            {
                sinceHop = 0;
                transform (set);
            }

            levelNow += slow * (level * evenAmount - levelNow);
            if ((i & 7) == 0)
                lift = std::pow (10.0f, levelNow * 0.05f);
            y[0] *= lift;
            y[1] *= lift;
            const float hiss[2] { ess.process (y[0], 0), ess.process (y[1], 1) };
            const float soft = essPress.next (std::max (std::abs (hiss[0]), std::abs (hiss[1])), -15.0f, 1.0f + 3.0f * all, 6.0f, quick, essFall);
            const float pressed = even.next (std::max (std::abs (y[0]), std::abs (y[1])), -20.0f, ratio, 12.0f, fast, fall) * (1.0f + 1.25f * evenAmount);
            for (int ch = 0; ch < 2; ++ch)
                y[ch] = (y[ch] - hiss[ch] * (1.0f - soft)) * pressed;
            const float limit = top.next (std::max (std::abs (y[0]), std::abs (y[1])), -4.0f, 1.0f + 19.0f * all, 3.0f, quick, topFall);
            for (int ch = 0; ch < 2; ++ch)
            {
                float out = y[ch] * limit;
                if (const float over = std::abs (out) - 0.7f; over > 0.0f && all > 0.0f)
                    out = std::copysign (mixLinear (std::abs (out), 0.7f + 0.24f * std::tanh (over / 0.24f), std::min (1.0f, all * 4.0f)), out);
                (ch == 0 ? left : right)[i] = out;
            }
        }
    }
};

Poor::Poor (double sampleRate) : work (std::make_unique<Work> (sampleRate))
{
    for (auto& s : shown)
        s = 0.0f;
}
Poor::~Poor() = default;
void Poor::reset()                          { work->reset(); }
int Poor::latency() const noexcept          { return work->size; }

void Poor::process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept
{
    work->process (left, right, n, v);
    shown[0].store (work->removed, std::memory_order_relaxed);
    shown[1].store (work->levelNow, std::memory_order_relaxed);
    shown[2].store (work->even.reduction, std::memory_order_relaxed);
}

} // namespace root
