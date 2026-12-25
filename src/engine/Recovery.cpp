#include "Recovery.h"
#include "Codecs.h"
#include "ALACBitUtilities.h"
#include "ALACDecoder.h"
#include "dr_wav.h"
#define MINIMP3_FLOAT_OUTPUT
#include "minimp3.h"
#include "neaacdec.h"
#include <opus.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <functional>
#include <map>
#include <new>

// Each kind of file is made of pieces that say what they are: chunks, pages or frames. Recovering one means finding the
// pieces that are still good, decoding those, and putting each where it belongs in time, with silence for the ones that are lost.

namespace root
{
namespace
{

using Result = std::optional<Recovered>;
using byte = juce::uint8;

constexpr juce::int64 kMostSamples = 500000000;

struct Span
{
    const byte* data = nullptr;
    size_t size = 0;

    Span from (size_t at) const                   { return at < size ? Span { data + at, size - at } : Span(); }
    Span first (size_t count) const               { return { data, juce::jmin (count, size) }; }
    bool has (size_t at, const char* name) const  { const auto n = std::strlen (name); return at <= size && n <= size - at && std::memcmp (data + at, name, n) == 0; }
    juce::uint32 le16 (size_t at) const           { return at + 2 <= size ? juce::ByteOrder::littleEndianShort (data + at) : 0u; }
    juce::uint32 le32 (size_t at) const           { return at + 4 <= size ? juce::ByteOrder::littleEndianInt (data + at) : 0u; }
    juce::uint64 le64 (size_t at) const           { return at + 8 <= size ? juce::ByteOrder::littleEndianInt64 (data + at) : 0u; }
    juce::uint32 be16 (size_t at) const           { return at + 2 <= size ? juce::ByteOrder::bigEndianShort (data + at) : 0u; }
    juce::uint32 be32 (size_t at) const           { return at + 4 <= size ? juce::ByteOrder::bigEndianInt (data + at) : 0u; }
    juce::uint64 be64 (size_t at) const           { return at + 8 <= size ? juce::ByteOrder::bigEndianInt64 (data + at) : 0u; }

    /** Where a name is next, or the size if it's nowhere. */
    size_t find (const char* name, size_t start = 0) const
    {
        const auto n = std::strlen (name);
        while (start + n <= size)
        {
            const auto* hit = static_cast<const byte*> (std::memchr (data + start, name[0], size - start - n + 1));
            if (hit == nullptr)
                break;
            start = (size_t) (hit - data);
            if (std::memcmp (hit, name, n) == 0)
                return start;
            ++start;
        }
        return size;
    }
};

Span spanOf (const juce::MemoryBlock& block)    { return { static_cast<const byte*> (block.getData()), block.getSize() }; }
bool isLikelyRate (double rate)                 { return rate >= 4000.0 && rate <= 768000.0; }
bool isUsualRate (double rate)
{
    for (const int usual : { 8000, 11025, 12000, 16000, 22050, 24000, 32000, 44100, 48000, 64000, 88200, 96000, 176400, 192000, 352800, 384000 })
        if (std::abs (rate - usual) < 0.5)
            return true;
    return false;
}

/** The size of an ID3v2 tag at the start, which music players put before MP3 files and sometimes others. */
size_t tagSize (Span s)
{
    if (! s.has (0, "ID3") || s.size < 10 || ((s.data[6] | s.data[7] | s.data[8] | s.data[9]) & 0x80) != 0)
        return 0;
    const size_t size = 10 + ((size_t) s.data[6] << 21 | (size_t) s.data[7] << 14 | (size_t) s.data[8] << 7 | s.data[9]) + ((s.data[5] & 0x10) != 0 ? 10u : 0u);
    return size < s.size ? size : 0;
}

/** What has been decoded so far, in stereo or mono. */
class Tape
{
public:
    explicit Tape (int numChannels) : channels ((size_t) juce::jlimit (1, 2, numChannels)) {}

    juce::int64 length() const    { return (juce::int64) channels[0].size(); }

    void add (const float* samples, int count, int from)
    {
        for (size_t ch = 0; ch < channels.size(); ++ch)
            for (int n = 0; n < count; ++n)
                channels[ch].push_back (clean (samples[n * from + juce::jmin ((int) ch, from - 1)]));
    }
    /** Something is missing here. */
    void skip (juce::int64 count)
    {
        count = juce::jmin (count, kMostSamples - length());
        if (count <= 0)
            return;
        if (! gaps.empty() && gaps.back().getEnd() == length())
            gaps.back().setEnd (length() + count);
        else
            gaps.push_back ({ length(), length() + count });
        for (auto& channel : channels)
            channel.resize (channel.size() + (size_t) count, 0.0f);
    }
    /** What's there turned out to be no good. */
    void silence (juce::int64 from, juce::int64 to)
    {
        to = juce::jmin (to, length());
        if (from >= to)
            return;
        for (auto& channel : channels)
            std::fill (channel.begin() + (std::ptrdiff_t) from, channel.begin() + (std::ptrdiff_t) to, 0.0f);
        gaps.push_back ({ from, to });
    }

    Result finish (double rate, juce::int64 start = 0, juce::int64 end = std::numeric_limits<juce::int64>::max())
    {
        end = juce::jmin (end, length());
        start = juce::jlimit ((juce::int64) 0, end, start);
        if (end - start < 1 || rate <= 0.0)
            return {};
        Recovered result;
        result.rate = rate;
        const auto fade = (juce::int64) (rate * 0.002);
        juce::int64 silent = 0;
        for (const auto& gap : gaps)
        {
            silent += juce::jmax ((juce::int64) 0, juce::jmin (gap.getEnd(), end) - juce::jmax (gap.getStart(), start));
            // The edges of a hole would click.
            for (auto& channel : channels)
                for (juce::int64 n = 0; n < fade; ++n)
                {
                    const float gain = (float) n / (float) fade;
                    if (const auto at = gap.getStart() - 1 - n; at >= 0)
                        channel[(size_t) at] *= gain;
                    if (const auto at = gap.getEnd() + n; at < length())
                        channel[(size_t) at] *= gain;
                }
        }
        result.silentSeconds = (double) silent / rate;
        result.damaged = silent > 0;
        result.sound.setSize ((int) channels.size(), (int) (end - start));
        for (size_t ch = 0; ch < channels.size(); ++ch)
        {
            result.sound.copyFrom ((int) ch, 0, channels[ch].data() + start, (int) (end - start));
            std::vector<float>().swap (channels[ch]);
        }
        return result;
    }

    static float clean (float value)    { return std::isfinite (value) && std::abs (value) < 16.0f ? value : 0.0f; }

private:
    std::vector<std::vector<float>> channels;
    std::vector<juce::Range<juce::int64>> gaps;
};

/** The answer that most of them give, so that a few damaged ones can't mislead. */
template <typename Items, typename Get>
auto mostCommon (const Items& items, Get get)
{
    std::map<std::decay_t<decltype (get (*items.begin()))>, size_t> votes;
    for (const auto& item : items)
        ++votes[get (item)];
    auto best = votes.begin();
    for (auto it = votes.begin(); it != votes.end(); ++it)
        if (it->second > best->second)
            best = it;
    return best->first;
}

//==============================================================================
// Plain samples: WAV, AIFF, and files that have lost everything that says what they are.

struct Layout
{
    enum Kind { whole, floating, aLaw, uLaw };
    Kind kind = whole;
    int bytes = 2, channels = 2;
    bool bigEndian = false;
    int frame() const    { return bytes * channels; }
};

float readSample (const byte* at, const Layout& layout)
{
    juce::uint64 bits = 0;
    for (int i = 0; i < layout.bytes; ++i)
        bits = bits << 8 | at[layout.bigEndian ? i : layout.bytes - 1 - i];
    if (layout.kind == Layout::aLaw || layout.kind == Layout::uLaw)
    {
        float value = 0.0f;
        (layout.kind == Layout::aLaw ? drwav_alaw_to_f32 : drwav_mulaw_to_f32) (&value, at, 1);
        return value;
    }
    if (layout.kind == Layout::floating)
    {
        if (layout.bytes == 8)
        {
            double value;
            std::memcpy (&value, &bits, 8);
            return std::abs (value) < 1000.0 ? (float) value : 1.0e9f;
        }
        const auto word = (juce::uint32) bits;
        float value;
        std::memcpy (&value, &word, 4);
        return value;
    }
    if (layout.bytes == 1)
        return layout.bigEndian ? (float) (juce::int8) bits / 128.0f : ((float) bits - 128.0f) / 128.0f;    // AIFF's have a sign, WAV's don't
    return (float) ((double) (juce::int64) (bits << (64 - 8 * layout.bytes)) / 9223372036854775808.0);
}

/** How much the sound jumps from one sample to the next, against how loud it is. Music is under 0.8. Samples read from the
    wrong place are noise, which is over 1. Counts from "at", in one stream or in two that take turns, whichever is smoother. */
struct Smoothness
{
    double one = 0.0, two = 0.0, even = 0.0, odd = 0.0, loud = 0.0;
    int strange = 0, count = 0;

    void look (Span s, size_t at, const Layout& layout, int samples)
    {
        double sum = 0.0;
        std::vector<double> x;
        x.reserve ((size_t) samples);
        for (; samples > 0 && at + (size_t) layout.bytes <= s.size; --samples, at += (size_t) layout.bytes)
        {
            const float value = readSample (s.data + at, layout);
            ++count;
            if (! std::isfinite (value) || std::abs (value) > 8.0f || (std::abs (value) > 0.0f && std::abs (value) < 1.0e-12f))
            {
                ++strange;
                x.push_back (0.0);
                continue;
            }
            x.push_back (value);
            sum += value;
        }
        if (x.size() < 8)
            return;
        const double mean = sum / (double) x.size();
        for (size_t n = 2; n < x.size(); ++n)
        {
            const double step = std::abs (x[n] - x[n - 1]);
            one += step;
            two += std::abs (x[n] - x[n - 2]);
            (n % 2 == 0 ? even : odd) += step;
            loud += std::abs (x[n] - mean);
        }
    }
    double roughness() const    { return loud > 0.0 && strange * 50 <= count ? juce::jmin (one, two) / loud : 10.0; }
    bool isStereo() const       { return two < 0.9 * one || juce::jmin (even, odd) < 0.7 * juce::jmax (even, odd); }
};

struct Guess { Layout layout; size_t offset = 0; };

/** Works out what kind of samples these are, from which way of reading them sounds like sound. */
std::optional<Guess> guessLayout (Span s, bool bigEndian, bool startIsKnown)
{
    constexpr int kWindow = 2048, kWindows = 24;
    std::vector<size_t> places;
    for (int i = 0; i < kWindows; ++i)
        if (const auto at = (size_t) ((double) s.size * (i + 0.5) / kWindows) / 96 * 96; places.empty() || at > places.back())
            places.push_back (at);
    struct Try { Guess guess; double rough; Smoothness smooth; };
    std::vector<Try> tries;
    double worst = 0.0;
    for (const auto& [kind, bytes] : { std::pair { Layout::floating, 4 }, { Layout::whole, 2 }, { Layout::whole, 3 }, { Layout::whole, 4 }, { Layout::whole, 1 } })
        for (int offset = 0; offset < (startIsKnown ? 1 : bytes); ++offset)
        {
            Try t { { { kind, bytes, 1, bigEndian }, (size_t) offset }, 0.0, {} };
            for (const auto place : places)
                t.smooth.look (s, place + (size_t) offset, t.guess.layout, kWindow);
            t.rough = t.smooth.roughness();
            if (t.rough < 9.0)
                worst = juce::jmax (worst, t.rough);
            tries.push_back (t);
        }
    // Floating point shows itself: hardly anything else has only values that make sense when it's read like that. It also looks a little like whole numbers.
    const Try* best = nullptr;
    for (const auto& t : tries)
        if (best == nullptr || (t.rough < best->rough * 0.85 && (t.guess.layout.kind == Layout::floating || best->guess.layout.kind != Layout::floating || best->rough > 1.0)))
            best = &t;
    if (best == nullptr || best->rough > 0.8 || best->rough > worst * 0.7)
        return {};
    auto guess = best->guess;
    guess.layout.channels = best->smooth.isStereo() ? 2 : 1;
    return guess;
}

/** Decodes plain samples. When some bytes went missing in the middle, everything after would be noise: that's noticed, and it carries on from the right place. */
Result decodePlain (Span s, const Layout& layout, double rate, bool damaged, size_t missing = 0, bool* placed = nullptr)
{
    const auto frame = (size_t) layout.frame();
    Tape tape (layout.channels);
    std::vector<float> samples;
    constexpr int kBlock = 4096;
    const auto roughAt = [&] (size_t at)
    {
        Smoothness smooth;
        smooth.look (s, at, layout, kBlock);
        return smooth.loud / kBlock < 1.0e-4 ? -1.0 : smooth.roughness();      // -1: too quiet to tell
    };
    for (size_t at = 0; at + frame <= s.size;)
    {
        const int count = (int) juce::jmin ((size_t) kBlock, (s.size - at) / frame);
        if (damaged && layout.bytes > 1 && count == kBlock)
            if (const double now = roughAt (at + frame * kBlock / 2); now > 0.9)
            {
                size_t better = 0;
                double best = now * 0.5;
                // When it's known how many bytes are missing, only one place is right for left and right as well.
                const size_t known = missing > 0 ? (frame - missing % frame) % frame : 0;
                for (size_t shift = known != 0 ? known : 1; shift < (known != 0 ? known + 1 : (size_t) layout.bytes); ++shift)
                    if (const double rough = roughAt (at + frame * kBlock / 2 + shift); rough >= 0.0 && rough < best)
                    {
                        best = rough;
                        better = shift;
                    }
                if (better != 0)
                {
                    tape.skip (kBlock);              // the part in which it happens
                    if (placed != nullptr && ! std::exchange (*placed, true))
                        tape.skip ((juce::int64) (missing / frame));    // as many as the header says there should be
                    at += frame * kBlock + better;
                    continue;
                }
            }
        samples.resize ((size_t) (count * layout.channels));
        for (size_t i = 0; i < samples.size(); ++i)
            samples[i] = readSample (s.data + at + i * (size_t) layout.bytes, layout);
        tape.add (samples.data(), count, layout.channels);
        at += frame * (size_t) count;
        if (tape.length() >= kMostSamples)
            break;
    }
    return tape.finish (rate);
}

/** What the header of a WAV or AIFF file says, as far as it can still be read. */
struct PlainFile
{
    bool found = false;              // it is one
    bool layoutKnown = false, damaged = false, cutShort = false, empty = false;
    Layout layout;
    juce::uint32 tag = 1;            // WAV's number for the kind of sound
    int bits = 16, align = 0;
    double rate = 0.0;
    size_t start = 0, size = 0;      // the samples
    size_t missing = 0;              // how many bytes there should be more
};

bool isChunkName (Span s, size_t at)
{
    if (at + 8 > s.size)
        return false;
    for (size_t i = 0; i < 4; ++i)
        if (s.data[at + i] < 32 || s.data[at + i] > 126)
            return false;
    return true;
}

/** Works out where the samples end, given how long the file says they are. */
void measure (Span s, PlainFile& file, juce::uint64 declared, bool bigEndian)
{
    const size_t left = s.size - juce::jmin (s.size, file.start);
    file.size = left;
    const auto endsWell = [&] (juce::uint64 size)
    {
        const auto end = file.start + (size_t) size;
        if (end + 8 >= s.size)
            return true;
        for (const auto at : { end, end + 1 })
            if (isChunkName (s, at) && (bigEndian ? s.be32 (at + 4) : s.le32 (at + 4)) <= s.size - at - 8)
                return true;
        return false;
    };
    if (declared == 0)
    {
        // Either there's nothing in it, or the program that wrote it never got to fill this in.
        file.empty = left < 16 || (isChunkName (s, file.start) && endsWell (0));
        file.damaged = ! file.empty;
    }
    else if (declared > left)
    {
        const bool streamed = declared >= 0x7fffff00u && ! bigEndian;    // written without knowing how long it would get
        file.cutShort = file.damaged = ! streamed;
        file.missing = streamed ? 0 : (size_t) (declared - left);
    }
    else if (endsWell (declared))
        file.size = (size_t) declared;
    else
        file.damaged = true;
}

PlainFile readWavHeader (Span s)
{
    PlainFile file;
    static constexpr byte kWave64[] = { 'r', 'i', 'f', 'f', 0x2e, 0x91, 0xcf, 0x11 };
    const bool wave64 = s.size > 40 && std::memcmp (s.data, kWave64, 8) == 0;
    const bool named = wave64 || s.has (0, "RIFF") || s.has (0, "RF64") || s.has (0, "BW64") || s.has (8, "WAVE");
    const size_t head = wave64 ? 24 : 8;
    const auto sizeAt = [&] (size_t at) -> juce::uint64    { return wave64 ? juce::jmax ((juce::uint64) 24, s.le64 (at + 16)) - 24 : s.le32 (at + 4); };

    size_t format = named ? (wave64 ? 40u : 12u) : s.size, data = s.size;
    size_t about = s.size;
    for (size_t at = format; at + head <= s.size;)
    {
        const auto size = sizeAt (at);
        if (s.has (at, "fmt "))
            about = at;
        if (s.has (at, "data"))
        {
            data = at;
            break;
        }
        if (! isChunkName (s, at) || size > s.size - at - head)
            break;
        at += head + (size_t) size;
        at = wave64 ? (at + 7) / 8 * 8 : at + (at & 1);
    }
    if (about == s.size)
        about = s.find ("fmt ");
    if (about < s.size && (sizeAt (about) < 14 || sizeAt (about) > 4096))
        file.damaged = true;
    if (data == s.size)
    {
        data = s.find ("data", about < s.size ? about : 0);
        file.damaged = true;
    }
    const auto f = about + head;
    if (about < s.size)
    {
        file.tag = s.le16 (f);
        file.layout.channels = (int) s.le16 (f + 2);
        file.rate = s.le32 (f + 4);
        const double perSecond = s.le32 (f + 8);
        file.align = (int) s.le16 (f + 12);
        file.bits = (int) s.le16 (f + 14);
        if (file.tag == 0xfffe)
            file.tag = s.le16 (f + 24);
        file.layout.bytes = (file.bits + 7) / 8;
        file.layout.kind = file.tag == 3 ? Layout::floating : file.tag == 6 ? Layout::aLaw : file.tag == 7 ? Layout::uLaw : Layout::whole;
        const auto& l = file.layout;
        const bool plain = (file.tag == 1 && l.bytes >= 1 && l.bytes <= 8) || (file.tag == 3 && (file.bits == 32 || file.bits == 64)) || ((file.tag == 6 || file.tag == 7) && file.bits == 8);
        const bool packed = (file.tag == 2 || file.tag == 0x11) && file.bits == 4 && l.channels <= 2 && file.align > 7 * l.channels;
        file.layoutKnown = l.channels >= 1 && l.channels <= 64 && ((plain && file.align == l.frame()) || packed || file.tag == 0x55 || file.tag == 0x50);
        // The speed is in there twice.
        const double other = file.align > 0 ? perSecond / file.align : 0.0;
        if ((! isLikelyRate (file.rate) || (! isUsualRate (file.rate) && isUsualRate (other))) && isLikelyRate (other) && plain)
        {
            file.rate = other;
            file.damaged = true;
        }
    }
    file.found = named || (file.layoutKnown && isLikelyRate (file.rate));
    if (! file.found)
        return file;
    if (data < s.size)
    {
        auto declared = sizeAt (data);
        if (declared == 0xffffffffu && s.has (12, "ds64"))
            declared = s.le64 (28);
        file.start = juce::jmin (s.size, data + head);
        const bool before = file.damaged;
        measure (s, file, declared, false);
        file.damaged = file.damaged || before;
    }
    else
    {
        file.start = juce::jmin (s.size, about < s.size ? f + (size_t) (sizeAt (about) <= 4096 ? sizeAt (about) : 16) : 12);
        file.size = s.size - file.start;
    }
    file.damaged = file.damaged || ! file.layoutKnown || ! isLikelyRate (file.rate);
    return file;
}

double readExtended (Span s, size_t at)
{
    const auto power = (int) (s.be16 (at) & 0x7fff) - 16383 - 63;
    return power > -128 && power < 64 ? std::ldexp ((double) s.be64 (at + 2), power) : 0.0;
}

PlainFile readAiffHeader (Span s)
{
    PlainFile file;
    const bool named = s.has (0, "FORM") || s.has (8, "AIFF") || s.has (8, "AIFC");
    size_t about = s.size, data = s.size;
    for (size_t at = named ? 12 : s.size; at + 8 <= s.size;)
    {
        if (s.has (at, "COMM"))   about = at;
        if (s.has (at, "SSND"))   data = at;
        const size_t size = s.be32 (at + 4);
        if (! isChunkName (s, at) || size > s.size - at - 8)
            break;
        at += 8 + size + (size & 1);
    }
    file.damaged = about == s.size || data == s.size;
    if (about == s.size)   about = s.find ("COMM");
    if (data == s.size)    data = s.find ("SSND");
    auto& l = file.layout;
    l.bigEndian = true;
    if (about < s.size)
    {
        l.channels = (int) s.be16 (about + 8);
        file.bits = (int) s.be16 (about + 14);
        file.rate = readExtended (s, about + 16);
        l.bytes = (file.bits + 7) / 8;
        bool known = true;
        if (s.be32 (about + 4) >= 22 && ! s.has (8, "AIFF"))
        {
            const auto is = [&] (const char* name)    { return s.has (about + 26, name); };
            if (is ("sowt"))                                   l.bigEndian = l.bytes == 1;
            else if (is ("fl32") || is ("FL32"))               { l.kind = Layout::floating; l.bytes = 4; }
            else if (is ("fl64") || is ("FL64"))               { l.kind = Layout::floating; l.bytes = 8; }
            else if (is ("alaw") || is ("ALAW"))               { l.kind = Layout::aLaw; l.bytes = 1; }
            else if (is ("ulaw") || is ("ULAW"))               { l.kind = Layout::uLaw; l.bytes = 1; }
            else if (is ("in24"))                              l.bytes = 3;
            else if (is ("in32"))                              l.bytes = 4;
            else                                               known = is ("NONE") || is ("twos");
        }
        file.layoutKnown = known && l.channels >= 1 && l.channels <= 64 && (l.kind != Layout::whole || (l.bytes >= 1 && l.bytes <= 4));
    }
    file.found = named || (file.layoutKnown && isLikelyRate (file.rate) && data < s.size);
    if (! file.found)
        return file;
    if (data < s.size)
    {
        const size_t offset = s.be32 (data + 8);
        file.start = juce::jmin (s.size, data + 16 + (offset < 65536 ? offset : 0));
        const auto declared = s.be32 (data + 4);
        const bool before = file.damaged;
        measure (s, file, declared > 8 ? declared - 8 : 0, true);
        file.damaged = file.damaged || before;
    }
    else
    {
        file.start = juce::jmin (s.size, about < s.size ? about + 8 + (s.be32 (about + 4) < 256 ? s.be32 (about + 4) : 18) : 12);
        file.size = s.size - file.start;
    }
    file.damaged = file.damaged || ! file.layoutKnown || ! isLikelyRate (file.rate);
    return file;
}

Result recoverMp3 (Span s, bool sure);

/** ADPCM, made into whole blocks with a header of their own. */
Result decodePacked (Span s, const PlainFile& file)
{
    Tape tape (file.layout.channels);
    const auto block = (size_t) file.align;
    const size_t blocks = s.size / block, atOnce = juce::jmax ((size_t) 1, (size_t) 4000000 / block);
    static constexpr short kPairs[] = { 256, 0, 512, -256, 0, 0, 192, 64, 240, 0, 460, -208, 392, -232 };
    const int perBlock = file.tag == 2 ? (file.align / file.layout.channels - 7) * 2 + 2 : (file.align / file.layout.channels - 4) * 2 + 1;
    for (size_t at = 0; at < blocks; at += atOnce)
    {
        const auto size = juce::jmin (atOnce, blocks - at) * block;
        juce::MemoryOutputStream made;
        const int extra = file.tag == 2 ? 4 + (int) sizeof (kPairs) : 2;
        made.write ("RIFF", 4);
        made.writeInt ((int) (4 + 8 + 18 + (size_t) extra + 8 + size));
        made.write ("WAVEfmt ", 8);
        made.writeInt (18 + extra);
        made.writeShort ((short) file.tag);
        made.writeShort ((short) file.layout.channels);
        made.writeInt ((int) file.rate);
        made.writeInt ((int) (file.rate * file.align / perBlock));
        made.writeShort ((short) file.align);
        made.writeShort (4);
        made.writeShort ((short) extra);
        made.writeShort ((short) perBlock);
        if (file.tag == 2)
        {
            made.writeShort (7);
            for (const auto value : kPairs)
                made.writeShort (value);
        }
        made.write ("data", 4);
        made.writeInt ((int) size);
        made.write (s.data + at * block, size);
        drwav wav;
        if (! drwav_init_memory (&wav, made.getData(), made.getDataSize(), nullptr))
            return {};
        std::vector<float> samples ((size_t) (4096 * file.layout.channels));
        while (const auto count = drwav_read_pcm_frames_f32 (&wav, 4096, samples.data()))
            tape.add (samples.data(), (int) count, file.layout.channels);
        drwav_uninit (&wav);
    }
    return tape.finish (file.rate);
}

Result recoverPlain (Span s, PlainFile file)
{
    if (! file.found || file.empty || file.size < 4)
        return {};
    auto sound = Span { s.data + file.start, file.size };
    bool guessed = false;
    if (! file.layoutKnown)
    {
        const auto guess = guessLayout (sound, file.layout.bigEndian, true);
        const auto other = guess ? guess : guessLayout (sound, file.layout.bigEndian, false);
        if (other)
        {
            file.layout = other->layout;
            sound = sound.from (other->offset);
        }
        else
        {
            auto& l = file.layout;           // nothing to go by: the most usual, with whatever the header does say
            l = { Layout::whole, l.bytes >= 1 && l.bytes <= 4 ? l.bytes : 2, l.channels >= 1 && l.channels <= 2 ? l.channels : 2, l.bigEndian };
        }
        file.tag = 1;
        guessed = true;
    }
    if (! isLikelyRate (file.rate))
    {
        file.rate = file.layout.bytes == 2 ? 44100.0 : 48000.0;
        guessed = true;
    }
    bool placed = false;                     // whether it was found where they're missing
    auto result = file.tag == 0x55 || file.tag == 0x50 ? recoverMp3 (sound, true)
                : file.tag == 2 || file.tag == 0x11    ? decodePacked (sound, file)
                                                       : decodePlain (sound, file.layout, file.rate, file.damaged, file.missing, &placed);
    if (result)
    {
        result->damaged = result->damaged || file.damaged;
        result->cutShort = result->cutShort || (file.cutShort && ! placed);
        result->guessed = guessed;
    }
    return result;
}

/** Nothing says what this is any more, only its name. */
Result recoverRaw (Span s, bool bigEndian)
{
    if (std::count_if (s.data, s.data + s.size, [] (byte b)    { return (b >= 32 && b < 127) || b == '\n' || b == '\r' || b == '\t'; }) > (std::ptrdiff_t) (s.size / 20 * 19))
        return {};                            // writing
    const auto guess = guessLayout (s, bigEndian, false);
    if (! guess)
        return {};
    // Left and right can't be told apart, but the samples usually begin right after a header of the usual size.
    size_t offset = guess->offset;
    if (const auto frame = (size_t) guess->layout.frame(); guess->layout.channels == 2 && (bigEndian ? 54u : 44u) % frame == offset + (size_t) guess->layout.bytes)
        offset += (size_t) guess->layout.bytes;
    auto result = decodePlain (s.from (offset), guess->layout, guess->layout.bytes == 2 ? 44100.0 : 48000.0, true);
    if (result)
        result->damaged = result->guessed = true;
    return result;
}

//==============================================================================
// FLAC: frames, each with two checksums and its place in time.

template <typename Type, int Bits, juce::uint32 Polynomial>
struct Checksum
{
    std::array<Type, 256> table {};
    Checksum()
    {
        for (juce::uint32 i = 0; i < 256; ++i)
        {
            juce::uint32 value = i << (Bits - 8);
            for (int bit = 0; bit < 8; ++bit)
                value = value << 1 ^ ((value >> (Bits - 1) & 1) != 0 ? Polynomial : 0);
            table[i] = (Type) value;
        }
    }
    void add (Type& sum, byte value) const
    {
        if constexpr (Bits == 8)
            sum = table[(size_t) (sum ^ value)];
        else
            sum = (Type) (sum << 8 ^ table[(size_t) ((sum >> (Bits - 8) ^ value) & 0xff)]);
    }
    Type of (Span s) const
    {
        Type sum = 0;
        for (size_t i = 0; i < s.size; ++i)
            add (sum, s.data[i]);
        return sum;
    }
};
const Checksum<byte, 8, 0x07>& crc8()                            { static const Checksum<byte, 8, 0x07> c; return c; }
const Checksum<juce::uint16, 16, 0x8005>& crc16()                { static const Checksum<juce::uint16, 16, 0x8005> c; return c; }
const Checksum<juce::uint32, 32, 0x04c11db7>& crc32()            { static const Checksum<juce::uint32, 32, 0x04c11db7> c; return c; }

struct FlacFrame
{
    size_t at = 0, size = 0;
    int block = 0, rate = 0, channels = 0, bits = 0, numberSize = 0, headSize = 0;
    bool variable = false;
    juce::int64 number = 0, start = 0;
};

struct FlacInfo { int rate = 0, channels = 0, bits = 0, minBlock = 0, maxBlock = 0; juce::int64 total = 0; size_t end = 0; };

std::optional<FlacInfo> readFlacInfo (Span s, size_t at)
{
    if (! s.has (at, "fLaC") || at + 42 > s.size || (s.data[at + 4] & 0x7f) != 0)
        return {};
    FlacInfo info;
    info.minBlock = (int) s.be16 (at + 8);
    info.maxBlock = (int) s.be16 (at + 10);
    const auto packed = s.be64 (at + 18);
    info.rate = (int) (packed >> 44);
    info.channels = (int) (packed >> 41 & 7) + 1;
    info.bits = (int) (packed >> 36 & 31) + 1;
    info.total = (juce::int64) (packed & 0xfffffffffu);
    if (info.rate == 0 || info.bits < 4 || info.maxBlock < 16)
        return {};
    for (size_t block = at + 4; block + 4 <= s.size;)
    {
        const bool last = (s.data[block] & 0x80) != 0;
        block += 4 + (s.be32 (block) & 0xffffff);
        if (last)
        {
            info.end = block;
            break;
        }
    }
    return info;
}

std::optional<FlacFrame> readFlacFrame (Span s, size_t at, const FlacInfo& info)
{
    if (at + 7 > s.size || s.data[at] != 0xff || (s.data[at + 1] & 0xfe) != 0xf8 || (s.data[at + 3] & 1) != 0)
        return {};
    const auto* p = s.data + at;
    const int blockCode = p[2] >> 4, rateCode = p[2] & 15, channelCode = p[3] >> 4, bitCode = p[3] >> 1 & 7;
    if (blockCode == 0 || rateCode == 15 || channelCode > 10 || bitCode == 3)
        return {};
    FlacFrame frame;
    frame.at = at;
    frame.variable = (p[1] & 1) != 0;
    int more = 0;
    for (int mask = 0x80; mask != 0 && (p[4] & mask) != 0; mask >>= 1)
        ++more;
    if (more == 1 || more > 7)
        return {};
    frame.numberSize = juce::jmax (1, more);
    size_t next = at + 4 + (size_t) frame.numberSize;
    if (next + 5 > s.size)
        return {};
    frame.number = more == 0 ? p[4] : p[4] & (0x7f >> more);
    for (int i = 1; i < more; ++i)
        frame.number = frame.number << 6 | (p[4 + i] & 0x3f);
    static constexpr int kRates[] = { 0, 88200, 176400, 192000, 8000, 16000, 22050, 24000, 32000, 44100, 48000, 96000 };
    static constexpr int kBits[] = { 0, 8, 12, 0, 16, 20, 24, 32 };
    frame.block = blockCode == 1 ? 192 : blockCode < 6 ? 576 << (blockCode - 2) : 256 << juce::jmax (0, blockCode - 8);
    if (blockCode == 6)        frame.block = s.data[next++] + 1;
    else if (blockCode == 7)   { frame.block = (int) s.be16 (next) + 1; next += 2; }
    frame.rate = rateCode < 12 ? kRates[rateCode] : 0;
    if (rateCode == 0)         frame.rate = info.rate;
    else if (rateCode == 12)   frame.rate = s.data[next++] * 1000;
    else if (rateCode > 12)    { frame.rate = (int) s.be16 (next) * (rateCode == 14 ? 10 : 1); next += 2; }
    frame.channels = channelCode < 8 ? channelCode + 1 : 2;
    frame.bits = bitCode == 0 ? info.bits : kBits[bitCode];
    if (next >= s.size || crc8().of ({ p, next - at }) != s.data[next])
        return {};
    frame.headSize = (int) (next + 1 - at);
    return frame;
}

/** Every frame of which nothing has changed. */
std::vector<FlacFrame> findFlacFrames (Span s, const FlacInfo& info)
{
    std::vector<FlacFrame> all;
    for (size_t at = info.end; at < s.size;)
    {
        const auto* hit = static_cast<const byte*> (std::memchr (s.data + at, 0xff, s.size - at));
        if (hit == nullptr)
            break;
        at = (size_t) (hit - s.data);
        if (auto frame = readFlacFrame (s, at, info))
            all.push_back (*frame);
        ++at;
    }
    std::vector<FlacFrame> good;
    for (size_t i = 0; i < all.size();)
    {
        auto frame = all[i];
        const auto most = (size_t) (frame.block * frame.channels * juce::jmax (16, frame.bits + 1) / 8 + 64 + frame.headSize);
        juce::uint16 sum = 0;
        size_t at = frame.at, j = i + 1;
        bool whole = false;
        // It ends where another begins, or with the file. Then the checksum over all of it is zero.
        for (; ! whole; ++j)
        {
            const bool last = j >= all.size();
            size_t end = last ? s.size : all[j].at;
            if (last && end - frame.at > most)
                end = frame.at + most;
            if (! last && end - frame.at > most)
                break;
            for (; at < end; ++at)
            {
                crc16().add (sum, s.data[at]);
                if (last && sum == 0 && at > frame.at + (size_t) frame.headSize + 2)
                {
                    whole = true;                 // something else may come after the last one
                    end = at + 1;
                    break;
                }
            }
            whole = whole || (sum == 0 && ! last);
            if (whole)
            {
                frame.size = end - frame.at;
                good.push_back (frame);
            }
            if (last)
                break;
        }
        ++i;
        while (whole && i < all.size() && all[i].at < good.back().at + good.back().size)
            ++i;
    }
    return good;
}

void writeFlacNumber (juce::MemoryOutputStream& to, juce::uint64 number)
{
    if (number < 0x80)
    {
        to.writeByte ((char) number);
        return;
    }
    int more = 1;
    while (number >= (juce::uint64) 1 << (6 * more + 6 - more))
        ++more;
    to.writeByte ((char) (0xff00 >> (more + 1) | (int) (number >> (6 * more))));
    while (--more >= 0)
        to.writeByte ((char) (0x80 | (number >> (6 * more) & 0x3f)));
}

struct FlacLook { std::optional<FlacInfo> info; std::vector<FlacFrame> frames; };

FlacLook lookAtFlac (Span s)
{
    FlacLook look;
    look.info = readFlacInfo (s, juce::jmin (s.find ("fLaC"), s.size));
    if (look.info && ! readFlacFrame (s, look.info->end, *look.info))
        look.info->end = 0;                   // the notes before the sound are damaged, and with them where it begins
    const auto info = look.info.value_or (FlacInfo());
    look.frames = findFlacFrames (s, info);
    auto& frames = look.frames;
    if (frames.empty())
        return look;
    const auto kind = [] (const FlacFrame& f)    { return std::tuple { f.rate, f.channels, f.bits, f.variable }; };
    const auto usual = mostCommon (frames, kind);
    std::erase_if (frames, [&] (const FlacFrame& f)    { return kind (f) != usual || f.rate <= 0 || f.bits <= 0; });
    if (frames.empty())
        return look;
    const int block = mostCommon (frames, [] (const FlacFrame& f)    { return f.block; });
    for (auto& f : frames)
        f.start = f.variable ? f.number : f.number * block;
    return look;
}

Result recoverFlac (Span s, bool sure)
{
    const auto [info, frames] = lookAtFlac (s);
    if (frames.size() < (sure ? 1u : 3u))
        return {};
    // A new file with only the good frames, numbered as if nothing had been between them.
    juce::MemoryOutputStream made;
    int smallest = 65535, largest = 16;
    juce::int64 total = 0;
    for (const auto& f : frames)
    {
        smallest = juce::jmin (smallest, f.block);
        largest = juce::jmax (largest, f.block);
        total += f.block;
    }
    const auto& one = frames.front();
    made.write ("fLaC", 4);
    made.writeIntBigEndian ((int) 0x80000022);
    made.writeShortBigEndian ((short) juce::jmax (16, smallest));
    made.writeShortBigEndian ((short) largest);
    made.writeRepeatedByte (0, 6);
    made.writeInt64BigEndian ((juce::int64) ((juce::uint64) one.rate << 44 | (juce::uint64) (one.channels - 1) << 41 | (juce::uint64) (one.bits - 1) << 36 | (juce::uint64) total));
    made.writeRepeatedByte (0, 16);
    juce::int64 at = 0;
    for (const auto& f : frames)
    {
        juce::MemoryOutputStream frame;
        const auto* p = s.data + f.at;
        frame.writeByte ((char) p[0]);
        frame.writeByte ((char) (p[1] | 1));                 // numbered by sample
        frame.write (p + 2, 2);
        writeFlacNumber (frame, (juce::uint64) at);
        frame.write (p + 4 + f.numberSize, (size_t) (f.headSize - 5 - f.numberSize));
        frame.writeByte ((char) crc8().of ({ static_cast<const byte*> (frame.getData()), frame.getDataSize() }));
        frame.write (p + f.headSize, f.size - (size_t) f.headSize - 2);
        frame.writeShortBigEndian ((short) crc16().of ({ static_cast<const byte*> (frame.getData()), frame.getDataSize() }));
        made.write (frame.getData(), frame.getDataSize());
        at += f.block;
    }
    const auto block = made.getMemoryBlock();
    const std::unique_ptr<juce::AudioFormatReader> reader (juce::FlacAudioFormat().createReaderFor (new juce::MemoryInputStream (block, false), true));
    if (reader == nullptr)
        return {};
    const int channels = juce::jmin (2, one.channels);
    Tape tape (channels);
    juce::AudioBuffer<float> sound (channels, largest);
    std::vector<float> mixed ((size_t) (largest * channels));
    juce::int64 read = 0;
    // Something missing at the start is worth keeping as silence only when it's short: a song keeps its place, a piece of an hour doesn't.
    const juce::int64 origin = frames.front().start <= (juce::int64) one.rate * 30 ? 0 : frames.front().start;
    for (const auto& f : frames)
    {
        const auto place = f.start - origin;
        if (place > tape.length() && place - tape.length() < (juce::int64) one.rate * 3600)
            tape.skip (place - tape.length());
        reader->read (sound.getArrayOfWritePointers(), channels, read, f.block);
        read += f.block;
        for (int n = 0; n < f.block; ++n)
            for (int ch = 0; ch < channels; ++ch)
                mixed[(size_t) (n * channels + ch)] = sound.getSample (ch, n);
        tape.add (mixed.data(), f.block, channels);
    }
    const auto last = frames.back().start + frames.back().block;
    auto result = tape.finish (one.rate);
    if (result)
    {
        result->cutShort = info.has_value() && info->total > last;
        result->damaged = result->damaged || result->cutShort || ! info.has_value();
    }
    return result;
}

bool isFlacWhole (Span s)
{
    const auto [info, frames] = lookAtFlac (s);
    if (! info || frames.empty() || frames.front().at != info->end || frames.front().start != 0)
        return false;
    for (size_t i = 1; i < frames.size(); ++i)
        if (frames[i].at != frames[i - 1].at + frames[i - 1].size)
            return false;
    return info->total == frames.back().start + frames.back().block;
}

//==============================================================================
// Ogg: pages, each with a checksum, a number and its place in time. They hold Vorbis or Opus.

struct Page
{
    size_t at = 0, body = 0, size = 0;       // size is of the whole page
    juce::int64 granule = -1;
    juce::uint32 serial = 0, number = 0;
    int flags = 0;
    bool good = false;
    Span lacing;
    enum { continued = 1, first = 2, last = 4 };
};

juce::uint32 pageChecksum (Span page)
{
    juce::uint32 sum = 0;
    for (size_t i = 0; i < page.size; ++i)
        crc32().add (sum, i >= 22 && i < 26 ? (byte) 0 : page.data[i]);
    return sum;
}

std::vector<Page> findPages (Span s, bool& gaps)
{
    std::vector<Page> pages;
    size_t expected = 0;
    gaps = false;
    for (size_t at = s.find ("OggS"); at + 27 <= s.size; at = s.find ("OggS", at))
    {
        Page page;
        page.at = at;
        const size_t segments = s.data[at + 26];
        page.body = at + 27 + segments;
        size_t end = page.body;
        for (size_t i = at + 27; i < juce::jmin (page.body, s.size); ++i)
            end += s.data[i];
        if (s.data[at + 4] != 0 || end > s.size)
        {
            ++at;
            continue;
        }
        page.size = end - at;
        page.lacing = { s.data + at + 27, segments };
        page.flags = s.data[at + 5];
        page.granule = (juce::int64) s.le64 (at + 6);
        page.serial = s.le32 (at + 14);
        page.number = s.le32 (at + 18);
        page.good = pageChecksum ({ s.data + at, page.size }) == s.le32 (at + 22);
        if (at != expected || ! page.good)
            gaps = true;
        // A damaged page is only of use for the headers at the start, and where the next one begins shows that its size is right.
        if (page.good || s.has (end, "OggS"))
        {
            pages.push_back (page);
            at = expected = end;
        }
        else
            ++at;
    }
    gaps = gaps || expected != s.size;
    return pages;
}

struct Packet { std::vector<byte> data; bool whole = true; };

/** The packets that end in a page, given the start of one that was carried over from the page before. */
std::vector<Packet> packetsIn (Span s, const Page& page, std::vector<byte>& carried, bool followsOn)
{
    std::vector<Packet> packets;
    if (! followsOn)
        carried.clear();
    bool broken = (page.flags & Page::continued) != 0 && carried.empty();
    size_t at = page.body;
    for (size_t i = 0; i < page.lacing.size; ++i)
    {
        const size_t part = page.lacing.data[i];
        carried.insert (carried.end(), s.data + at, s.data + at + part);
        at += part;
        if (part == 255)
            continue;
        packets.push_back ({ std::move (carried), ! broken });
        carried.clear();
        broken = false;
    }
    if (broken)
        carried.clear();
    return packets;
}

void writePage (juce::MemoryOutputStream& to, const std::vector<Span>& packets, juce::int64 granule, int flags, juce::uint32& number)
{
    // One packet may need several pages: headers are often larger than one holds.
    std::vector<byte> lacing, body;
    const auto flush = [&] (juce::int64 position)
    {
        juce::MemoryOutputStream page;
        page.write ("OggS", 4);
        page.writeByte (0);
        page.writeByte ((char) flags);
        page.writeInt64 (position);
        page.writeInt (1);
        page.writeInt ((int) number++);
        page.writeInt (0);
        page.writeByte ((char) lacing.size());
        page.write (lacing.data(), lacing.size());
        page.write (body.data(), body.size());
        auto block = page.getMemoryBlock();
        const auto sum = juce::ByteOrder::swapIfBigEndian (pageChecksum (spanOf (block)));
        block.copyFrom (&sum, 22, 4);
        to.write (block.getData(), block.getSize());
        lacing.clear();
        body.clear();
        flags = Page::continued;
    };
    for (const auto& packet : packets)
        for (size_t at = 0; ; at += 255)
        {
            if (lacing.size() == 255)
                flush (-1);
            const auto part = juce::jmin ((size_t) 255, packet.size - at);
            lacing.push_back ((byte) part);
            body.insert (body.end(), packet.data + at, packet.data + at + part);
            if (part < 255)
                break;
        }
    flush (granule);
}

Result recoverVorbis (Span s, const std::vector<Page>& pages)
{
    std::array<std::vector<byte>, 3> heads;
    size_t start = 0;
    std::vector<byte> carried;
    // Only from pages that are as they were: a changed one here can make the decoder divide by zero.
    for (; start < pages.size() && heads[2].empty(); ++start)
        for (auto& packet : pages[start].good ? packetsIn (s, pages[start], carried, start == 0 || (pages[start - 1].good && pages[start].number == pages[start - 1].number + 1)) : std::vector<Packet>())
            for (size_t i = 0; i < 3; ++i)
                if (packet.whole && packet.data.size() > 7 && packet.data[0] == i * 2 + 1 && std::memcmp (packet.data.data() + 1, "vorbis", 6) == 0)
                    heads[i] = std::move (packet.data);
    if (heads[0].size() < 30 || heads[2].empty())
        return {};
    static constexpr byte kNoComment[] = { 3, 'v', 'o', 'r', 'b', 'i', 's', 0, 0, 0, 0, 0, 0, 0, 0, 1 };
    heads[1].assign (std::begin (kNoComment), std::end (kNoComment));      // only names, and a place where damage shows
    const int channels = heads[0][11];
    const auto rate = (double) juce::ByteOrder::littleEndianInt (heads[0].data() + 12);
    if (channels < 1 || ! isLikelyRate (rate))
        return {};
    juce::MemoryOutputStream header;
    juce::uint32 heading = 0;
    writePage (header, { { heads[0].data(), heads[0].size() } }, 0, Page::first, heading);
    writePage (header, { { heads[1].data(), heads[1].size() }, { heads[2].data(), heads[2].size() } }, 0, 0, heading);

    // Pages that follow each other are played together. Every such run knows when it ends.
    Tape tape (channels);
    bool ended = false, any = false;
    juce::int64 origin = 0;
    for (size_t i = start; i < pages.size();)
    {
        if (! pages[i].good)
        {
            ++i;
            continue;
        }
        const size_t from = i;
        juce::int64 end = -1;
        for (++i; i < pages.size() && pages[i].good && pages[i].number == pages[from].number + (i - from);)
            ++i;
        const auto open = [&] (juce::int64 earlier)
        {
            juce::MemoryOutputStream made;
            made.write (header.getData(), header.getDataSize());
            for (size_t j = from; j < i; ++j)
            {
                auto page = juce::MemoryBlock (s.data + pages[j].at, pages[j].size);
                const auto granule = juce::ByteOrder::swapIfBigEndian ((juce::uint64) (pages[j].granule >= 0 ? pages[j].granule - earlier : -1));
                const auto serial = juce::ByteOrder::swapIfBigEndian (1u), number = juce::ByteOrder::swapIfBigEndian ((juce::uint32) (heading + j - from));
                page.copyFrom (&granule, 6, 8);
                page.copyFrom (&serial, 14, 4);
                page.copyFrom (&number, 18, 4);
                const auto sum = juce::ByteOrder::swapIfBigEndian (pageChecksum (spanOf (page)));
                page.copyFrom (&sum, 22, 4);
                made.write (page.getData(), page.getSize());
                if (pages[j].granule >= 0)
                    end = pages[j].granule;
                ended = (pages[j].flags & Page::last) != 0;
            }
            return std::unique_ptr<juce::AudioFormatReader> (juce::OggVorbisAudioFormat().createReaderFor (new juce::MemoryInputStream (made.getMemoryBlock()), true));
        };
        auto reader = open (0);
        // The reader finds its way by these times, and loses it when they don't begin at zero.
        if (reader != nullptr && reader->lengthInSamples > 0 && end > reader->lengthInSamples)
            reader = open (end - reader->lengthInSamples);
        if (reader == nullptr || reader->lengthInSamples <= 0 || end < 0 || reader->lengthInSamples > kMostSamples)
            continue;
        const auto length = reader->lengthInSamples;
        auto place = end - length;
        if (! std::exchange (any, true))
            origin = place > (juce::int64) (rate * 30.0) ? place : juce::jmin ((juce::int64) 0, place);
        place -= origin;
        if (place > tape.length() && place - tape.length() < (juce::int64) (rate * 3600.0))
            tape.skip (place - tape.length());
        const int used = juce::jmin (2, channels);
        juce::AudioBuffer<float> sound (used, 4096);
        std::vector<float> mixed ((size_t) (4096 * used));
        for (juce::int64 at = 0; at < length;)
        {
            const int count = (int) juce::jmin ((juce::int64) 4096, length - at);
            reader->read (sound.getArrayOfWritePointers(), used, at, count);
            for (int n = 0; n < count; ++n)
                for (int ch = 0; ch < used; ++ch)
                    mixed[(size_t) (n * used + ch)] = sound.getSample (ch, n);
            tape.add (mixed.data(), count, used);
            at += count;
        }
    }
    auto result = tape.finish (rate);
    if (result)
    {
        result->damaged = true;
        result->cutShort = ! ended;
    }
    return result;
}

Result recoverOpus (Span s, const std::vector<Page>& pages)
{
    int channels = 2, skip = 312, error = 0;
    bool named = false;
    float gain = 1.0f;
    for (const auto& page : pages)
        if (s.has (page.body, "OpusHead") && page.size >= 27 + 1 + 19)
        {
            const auto head = s.from (page.body);
            if (head.data[9] < 1 || head.data[9] > 2 || head.data[18] != 0)
                return {};
            named = true;
            channels = head.data[9];
            skip = (int) head.le16 (10);
            gain = page.good ? std::pow (10.0f, (float) (short) head.le16 (16) / (20.0f * 256.0f)) : 1.0f;
        }
    const std::unique_ptr<OpusDecoder, decltype (&opus_decoder_destroy)> decoder (opus_decoder_create (48000, channels, &error), opus_decoder_destroy);
    if (decoder == nullptr)
        return {};
    Tape tape (channels);
    std::vector<byte> carried;
    std::vector<float> decoded ((size_t) (5760 * channels)), sound;
    std::optional<juce::uint32> before;
    juce::int64 end = std::numeric_limits<juce::int64>::max(), origin = 0;
    juce::int64 previous = 0;
    int right = 0, checked = 0;
    bool any = false, ended = false;
    for (const auto& page : pages)
    {
        if (! page.good || s.has (page.body, "OpusHead") || s.has (page.body, "OpusTags"))
        {
            if (page.good)
                before = page.number;
            continue;
        }
        const bool followsOn = before.has_value() && page.number == *before + 1;
        before = page.number;
        sound.clear();
        for (const auto& packet : packetsIn (s, page, carried, followsOn))
            if (packet.whole && ! packet.data.empty())
                if (const int count = opus_decode_float (decoder.get(), packet.data.data(), (opus_int32) packet.data.size(), decoded.data(), 5760, 0); count > 0)
                    for (int n = 0; n < count * channels; ++n)
                        sound.push_back (decoded[(size_t) n] * gain);
        const auto count = (juce::int64) sound.size() / channels;
        ended = (page.flags & Page::last) != 0;
        if (followsOn && ! ended)
        {
            ++checked;
            right += page.granule - previous == count ? 1 : 0;
        }
        previous = page.granule;
        if (count == 0)
            continue;
        if (! followsOn && page.granule > 0 && ! ended)
        {
            const auto place = page.granule - count;
            if (! any)
                origin = place > 48000 * 30 ? place - skip : 0;
            if (place - origin > tape.length() && place - origin - tape.length() < (juce::int64) 48000 * 3600)
                tape.skip (place - origin - tape.length());
        }
        any = true;
        tape.add (sound.data(), (int) count, channels);
        if (ended && page.granule > 0)
            end = page.granule - origin;
    }
    if (! named && (checked == 0 || right * 10 < checked * 7))       // each page says how much it holds. If that's not what came out, it's not Opus
        return {};
    auto result = tape.finish (48000.0, skip, end);
    if (result)
    {
        result->damaged = true;
        result->cutShort = ! ended;
    }
    return result;
}

/** The pages of the first sound in the file. */
std::vector<Page> soundPages (Span s, bool& gaps)
{
    auto pages = findPages (s, gaps);
    if (pages.empty())
        return pages;
    std::optional<juce::uint32> serial;
    for (const auto& page : pages)
        if (s.has (page.body, "\x01vorbis") || s.has (page.body, "OpusHead"))
        {
            serial = page.serial;
            break;
        }
    if (! serial)
        serial = mostCommon (pages, [] (const Page& p)    { return p.serial; });
    std::erase_if (pages, [&] (const Page& p)    { return p.serial != *serial; });
    return pages;
}

Result recoverOgg (Span s)
{
    bool gaps = false;
    const auto pages = soundPages (s, gaps);
    if (std::none_of (pages.begin(), pages.end(), [] (const Page& p)    { return p.good; }))
        return {};
    for (const auto& page : pages)
        if (s.has (page.body, "\x7f" "FLAC") || s.has (page.body, "Speex"))
            return {};
    if (auto vorbis = recoverVorbis (s, pages))
        return vorbis;
    for (const auto& page : pages)           // without its headers, Vorbis can't be told from noise
        if (s.has (page.body, "\x01vorbis") || s.has (page.body, "\x03vorbis"))
            return {};
    return recoverOpus (s, pages);
}

bool isOggWhole (Span s)
{
    bool gaps = false;
    const auto pages = soundPages (s, gaps);
    for (size_t i = 1; i < pages.size(); ++i)
        if (pages[i].number != pages[i - 1].number + 1)
            return false;
    return ! gaps && ! pages.empty();
}

//==============================================================================
// MP3: frames that begin with a header of four bytes.

struct Mp3Frame { size_t at; int size, rate, samples; };

std::vector<Mp3Frame> findMp3Frames (Span s)
{
    std::vector<Mp3Frame> frames;
    mp3dec_t decoder;
    mp3dec_init (&decoder);
    constexpr size_t kWindow = 1 << 24;
    for (size_t at = tagSize (s); at + 4 < s.size;)
    {
        const auto left = s.size - at;
        mp3dec_frame_info_t info {};
        const int samples = mp3dec_decode_frame (&decoder, s.data + at, (int) juce::jmin (left, kWindow), nullptr, &info);
        if (samples > 0)
        {
            frames.push_back ({ at + (size_t) info.frame_offset, info.frame_bytes - info.frame_offset, info.hz, samples });
            at += (size_t) info.frame_bytes;
        }
        else if (left > kWindow)
            at += kWindow - 65536;
        else
            break;
    }
    return frames;
}

/** Some files begin with a frame that only says how many follow. */
std::optional<juce::int64> countFrames (Span s, const Mp3Frame& frame)
{
    const auto f = Span { s.data + frame.at, (size_t) frame.size }.first (64);
    for (const auto* name : { "Xing", "Info" })
        if (const auto at = f.find (name); at < f.size)
            return (f.be32 (at + 4) & 1) != 0 ? (juce::int64) f.be32 (at + 8) : 0;
    return {};
}

Result recoverMp3 (Span s, bool sure)
{
    auto frames = findMp3Frames (s);
    if (frames.size() < (sure ? 2u : 8u))
        return {};
    const int rate = mostCommon (frames, [] (const Mp3Frame& f)    { return f.rate; });
    std::erase_if (frames, [&] (const Mp3Frame& f)    { return f.rate != rate; });
    size_t held = 0;
    for (const auto& f : frames)
        held += (size_t) f.size;
    if (! sure && held < s.size / 2)
        return {};
    const auto count = countFrames (s, frames.front());
    const double average = (double) held / (double) frames.size();

    mp3dec_t decoder;
    mp3dec_init (&decoder);
    Tape tape (2);
    std::vector<float> sound (MINIMP3_MAX_SAMPLES_PER_FRAME);
    juce::int64 lost = 0;
    bool afterGap = false;
    int holes = 0;
    for (size_t i = 1; i < frames.size(); ++i)
        holes += frames[i].at != frames[i - 1].at + (size_t) frames[i - 1].size ? 1 : 0;
    for (size_t i = count ? 1 : 0; i < frames.size(); ++i)
    {
        const auto& f = frames[i];
        if (i > 0)
            if (const auto between = (double) (f.at - frames[i - 1].at - (size_t) frames[i - 1].size); between > 0.0)
            {
                auto missing = juce::jmax ((juce::int64) 1, (juce::int64) std::llround (between / average));
                // Bytes may be gone altogether. With one hole, that's where they're missing.
                if (count && holes == 1 && *count > (juce::int64) frames.size() - 1 && *count - (juce::int64) frames.size() + 1 < 2000)
                    missing = juce::jmax (missing, *count - (juce::int64) frames.size() + 1);
                lost += missing;
                tape.skip (missing * f.samples);
                afterGap = true;
            }
        mp3dec_frame_info_t info {};
        if (const int samples = mp3dec_decode_frame (&decoder, s.data + f.at, f.size, sound.data(), &info); samples > 0)
        {
            for (auto& value : sound)
                value = juce::jlimit (-1.0f, 1.0f, value);      // a damaged frame can be far louder than any music
            tape.add (sound.data(), samples, info.channels);
            afterGap = false;
        }
        else if (afterGap || i > 4)
            tape.skip (f.samples);                              // it needed something from a frame that's lost
        else
        {
            std::fill (sound.begin(), sound.end(), 0.0f);
            tape.add (sound.data(), f.samples, 2);
        }
    }
    auto result = tape.finish (rate);
    if (result)
    {
        result->cutShort = count.has_value() && *count > (juce::int64) frames.size() - 1 + lost + 2;
        result->damaged = result->damaged || result->cutShort;
    }
    return result;
}

bool isMp3Whole (Span s)
{
    const auto frames = findMp3Frames (s);
    if (frames.size() < 2 || frames.front().at > tagSize (s) + 4096)
        return false;
    for (size_t i = 1; i < frames.size(); ++i)
        if (frames[i].at != frames[i - 1].at + (size_t) frames[i - 1].size || frames[i].rate != frames[0].rate)
            return false;
    const auto count = countFrames (s, frames.front());
    return ! count || *count <= (juce::int64) frames.size() + 1;
}

//==============================================================================
// AAC and Apple Lossless: packets that don't say what they are. A table in the file, or a header before each, says where they begin.

struct Heard
{
    bool ok = false;
    const float* sound = nullptr;
    int count = 0, channels = 0;
    double rate = 0.0;
    size_t used = 0;                 // bytes
};

class PacketDecoder
{
public:
    virtual ~PacketDecoder() = default;
    virtual void restart() = 0;
    virtual Heard decode (Span packet) = 0;
    virtual bool canStart (Span) const = 0;   // a packet could begin like this
};

class AacPackets : public PacketDecoder
{
public:
    explicit AacPackets (std::vector<byte> aboutIt) : about (std::move (aboutIt))    { restart(); }
    ~AacPackets() override                                                          { if (decoder != nullptr) NeAACDecClose (decoder); }

    /** From what an ADTS header holds. */
    static std::vector<byte> describe (int kind, int rateIndex, int channels)
    {
        return { (byte) (kind << 3 | rateIndex >> 1), (byte) (rateIndex << 7 | channels << 3) };
    }
    void restart() override
    {
        if (decoder != nullptr)
            NeAACDecClose (decoder);
        decoder = NeAACDecOpen();
        if (decoder == nullptr)
            return;
        auto* config = NeAACDecGetCurrentConfiguration (decoder);
        config->outputFormat = FAAD_FMT_FLOAT;
        config->downMatrix = 1;
        NeAACDecSetConfiguration (decoder, config);
        unsigned long rate = 0;
        unsigned char channels = 0;
        if (about.empty() || NeAACDecInit2 (decoder, about.data(), (unsigned long) about.size(), &rate, &channels) < 0)
        {
            NeAACDecClose (decoder);
            decoder = nullptr;
        }
    }
    Heard decode (Span packet) override
    {
        if (decoder == nullptr || packet.size < 2)
            return {};
        // It reads a little past the end.
        padded.assign (packet.data, packet.data + packet.size);
        padded.resize (packet.size + 64);
        NeAACDecFrameInfo info {};
        const auto* sound = static_cast<const float*> (NeAACDecDecode (decoder, &info, padded.data(), (unsigned long) packet.size));
        if (info.error != 0 || (sound == nullptr && info.samples > 0) || info.bytesconsumed == 0 || info.bytesconsumed > packet.size)
            return {};
        return { true, sound, info.channels > 0 ? (int) (info.samples / info.channels) : 0, info.channels, (double) info.samplerate, (size_t) info.bytesconsumed };
    }
    bool canStart (Span s) const override
    {
        if (s.size < 8)
            return false;
        const int channels = about.size() > 1 ? about[1] >> 3 & 15 : 2;
        return (s.data[0] & 0xfe) == (channels == 1 ? 0x00 : 0x20) && (s.le64 (0) >> 8) != 0;
    }

private:
    std::vector<byte> about, padded;
    NeAACDecHandle decoder = nullptr;
};

class AlacPackets : public PacketDecoder
{
public:
    explicit AlacPackets (std::vector<byte> aboutIt) : about (std::move (aboutIt))
    {
        about.resize (juce::jmax ((size_t) 48, about.size()));
        const auto s = Span { about.data(), about.size() };
        const int kb = about[8];
        if (s.be32 (0) == 0 || s.be32 (0) > 16384 || kb > 16 || decoder.Init (about.data(), 24) != 0)
            return;
        channels = decoder.mConfig.numChannels;
        bytes = decoder.mConfig.bitDepth / 8;
        ready = channels >= 1 && channels <= 2 && (bytes >= 2 && bytes <= 4 && decoder.mConfig.bitDepth % 8 == 0) && isLikelyRate (decoder.mConfig.sampleRate);
        plain.resize ((size_t) decoder.mConfig.frameLength * (size_t) channels * 4 + 64);
    }
    static std::vector<byte> describe (int bits, int channels, int rate)
    {
        std::vector<byte> about { 0, 0, 16, 0, 0, (byte) bits, 40, 10, 14, (byte) channels, 0, 255, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
        for (int i = 0; i < 4; ++i)
            about[(size_t) (20 + i)] = (byte) (rate >> (24 - 8 * i));
        return about;
    }
    void restart() override {}
    Heard decode (Span packet) override
    {
        if (! ready || packet.size < 4)
            return {};
        const auto frame = decoder.mConfig.frameLength;
        packet = packet.first ((size_t) frame * 10 + 1024);
        padded.assign (packet.data, packet.data + packet.size);
        padded.resize (packet.size + (size_t) frame * 16 + 1024);        // a damaged one can lead it far past the end
        BitBuffer bits;
        BitBufferInit (&bits, padded.data(), (juce::uint32) packet.size);
        juce::uint32 count = 0;
        if (decoder.Decode (&bits, plain.data(), frame, (juce::uint32) channels, &count) != 0 || count == 0 || count > frame || bits.cur >= bits.end)
            return {};
        // The end is marked. Finding the mark where it should be shows that all of it was read right.
        if (BitBufferReadSmall (&bits, 3) != 7)
            return {};
        const auto used = (size_t) (bits.cur - padded.data()) + (bits.bitIndex > 0 ? 1u : 0u);
        if (used > packet.size)
            return {};
        sound.resize ((size_t) count * (size_t) channels);
        const Layout layout { Layout::whole, bytes, channels, false };
        for (size_t i = 0; i < sound.size(); ++i)
            sound[i] = readSample (plain.data() + i * (size_t) bytes, layout);
        return { true, sound.data(), (int) count, channels, (double) decoder.mConfig.sampleRate, used };
    }
    bool canStart (Span s) const override    { return s.size > 8 && s.data[0] == (channels == 1 ? 0x00 : 0x20) && s.data[1] == 0 && s.data[2] < 0x20 && (s.le64 (0) >> 16) != 0; }

private:
    std::vector<byte> about, padded, plain;
    std::vector<float> sound;
    ALACDecoder decoder;
    int channels = 0, bytes = 0;
    bool ready = false;
};

struct Piece { size_t at = 0, size = 0, other = 0; };      // no size: it's lost. Other: where else it may be

/** Decodes packets that come one after another. Trim gives how many samples to leave out at the start, of a given length and rate. */
Result playPieces (Span s, PacketDecoder& decoder, const std::vector<Piece>& pieces, const std::function<double (int, double)>& trim, double* share = nullptr)
{
    std::optional<Tape> tape;
    int each = 0;
    double rate = 0.0;
    juce::int64 waiting = 0;                 // lost before it was known how long each is
    size_t good = 0, bad = 0;
    std::vector<juce::Range<juce::int64>> doubtful;
    decoder.restart();
    bool fresh = true, start = true, moved = false;
    for (const auto& piece : pieces)
    {
        auto heard = Heard();
        for (int attempt = 0; attempt < (piece.other != 0 ? 2 : 1) && piece.size > 0 && ! heard.ok; ++attempt)
        {
            const auto at = (attempt == 0) != moved ? piece.at : piece.other;
            if (at == 0 || at >= s.size || piece.size > s.size - at)
                continue;
            if (attempt > 0)
            {
                decoder.restart();
                fresh = true;
            }
            heard = decoder.decode ({ s.data + at, piece.size });
            heard.ok = heard.ok && (piece.other == 0 || heard.used + 1 >= piece.size);
            if (heard.ok && attempt > 0)
                moved = ! moved;
        }
        if (heard.ok && heard.count == 0 && fresh)
        {
            // The first never gives any sound, as each needs the one before.
            fresh = false;
            ++good;
            if (tape)         tape->skip (each);
            else              ++waiting;
            continue;
        }
        if (! heard.ok || heard.count == 0 || (rate > 0.0 && std::abs (heard.rate - rate) > 0.5))
        {
            ++bad;
            if (tape)         tape->skip (each);
            else              { ++waiting; start = false; }
            decoder.restart();
            fresh = true;
            continue;
        }
        ++good;
        fresh = false;
        if (! tape)
        {
            tape.emplace (heard.channels);
            each = heard.count;
            rate = heard.rate;
            if (start)
            {
                const std::vector<float> nothing ((size_t) (waiting * each));
                tape->add (nothing.data(), (int) nothing.size(), 1);
            }
            else
                tape->skip (waiting * each);
        }
        if (heard.used + 1 < piece.size)
            doubtful.push_back ({ tape->length(), tape->length() + heard.count });
        tape->add (heard.sound, heard.count, heard.channels);
        if (tape->length() >= kMostSamples)
            break;
    }
    if (share != nullptr)
        *share = pieces.empty() ? 0.0 : (double) good / (double) pieces.size();
    if (! tape || good < 3)
        return {};
    // One that was read without using all of it was read wrong. Unless they're all like that: then it's how this file was made.
    if (doubtful.size() * 10 < good)
        for (const auto& range : doubtful)
            tape->silence (range.getStart(), range.getEnd());
    return tape->finish (rate, (juce::int64) trim (each, rate));
}

struct AdtsFrame { size_t at, size; int head, kind, rateIndex, channels; };

std::optional<AdtsFrame> readAdtsFrame (Span s, size_t at)
{
    if (at + 7 > s.size || s.data[at] != 0xff || (s.data[at + 1] & 0xf6) != 0xf0)
        return {};
    const auto* p = s.data + at;
    const AdtsFrame frame { at, (size_t) ((p[3] & 3) << 11 | p[4] << 3 | p[5] >> 5), (p[1] & 1) != 0 ? 7 : 9, (p[2] >> 6) + 1, p[2] >> 2 & 15, (p[2] & 1) << 2 | p[3] >> 6 };
    if (frame.size <= (size_t) frame.head || frame.size > s.size - at || frame.rateIndex > 12)
        return {};
    return frame;
}

Result recoverAdts (Span s, bool sure)
{
    std::vector<AdtsFrame> frames;
    for (size_t at = tagSize (s); at < s.size;)
    {
        const auto frame = readAdtsFrame (s, at);
        // Another has to follow, unless this is the last.
        if (frame && (at + frame->size == s.size || readAdtsFrame (s, at + frame->size) || (s.has (at + frame->size, "TAG") && ! frames.empty())
                       || (! frames.empty() && frames.back().at + frames.back().size == at && frame->rateIndex == frames.back().rateIndex)))
        {
            frames.push_back (*frame);
            at += frame->size;
        }
        else
            ++at;
    }
    if (frames.size() < (sure ? 3u : 8u))
        return {};
    const auto kind = [] (const AdtsFrame& f)    { return std::tuple { f.kind, f.rateIndex, f.channels }; };
    const auto usual = mostCommon (frames, kind);
    std::erase_if (frames, [&] (const AdtsFrame& f)    { return kind (f) != usual; });
    double held = 0.0;
    for (const auto& f : frames)
        held += (double) f.size;
    if (! sure && held < (double) s.size / 2)
        return {};
    std::vector<Piece> pieces;
    for (size_t i = 0; i < frames.size(); ++i)
    {
        if (i > 0)
            if (const auto between = (double) (frames[i].at - frames[i - 1].at - frames[i - 1].size); between > 0.0)
                pieces.resize (pieces.size() + (size_t) juce::jmax (1.0, std::round (between * (double) frames.size() / held)));
        pieces.push_back ({ frames[i].at + (size_t) frames[i].head, frames[i].size - (size_t) frames[i].head });
    }
    AacPackets decoder (AacPackets::describe (std::get<0> (usual), std::get<1> (usual), std::get<2> (usual)));
    return playPieces (s, decoder, pieces, [] (int each, double)    { return (double) each; });
}

struct Mp4Track
{
    std::vector<byte> about;
    bool lossless = false, other = false;     // other: sound of a kind that's not known here
    std::vector<Piece> pieces;
    size_t shift = 0;                         // how much too far on the table points, for what's after some lost bytes
    double skip = -1.0, scale = 0.0;          // what to leave out at the start, in units of which there are "scale" in a second
    bool complete = true;                     // the file holds all that the table lists
};

Span findBox (Span in, const char* name, size_t from = 0)
{
    for (size_t at = from; at + 8 <= in.size;)
    {
        juce::uint64 size = in.be32 (at);
        size_t head = 8;
        if (size == 1)
        {
            size = in.be64 (at + 8);
            head = 16;
        }
        else if (size == 0)
            size = in.size - at;
        const bool isIt = in.has (at + 4, name);
        if (size < head || (size > in.size - at && ! isIt))
            break;
        if (isIt)
            return Span { in.data + at, juce::jmin ((size_t) size, in.size - at) }.from (head);
        at += (size_t) size;
    }
    return {};
}

/** What an MP4 file says about its first sound. */
std::optional<Mp4Track> readMp4 (Span s)
{
    auto movie = findBox (s, "moov");
    size_t shift = 0;
    if (movie.data == nullptr)
        if (const auto at = s.find ("moov"); at >= 4 && at < s.size)
        {
            movie = findBox (s.from (at - 4), "moov");
            // The sound says how long it is. If the next box is too near, that many bytes are gone from it.
            if (const auto body = findBox (s, "mdat"); body.data != nullptr)
            {
                const auto start = (size_t) (body.data - s.data);
                const auto wide = start >= 16 && s.has (start - 12, "mdat");
                const auto size = wide ? s.be64 (start - 8) : (juce::uint64) s.be32 (start - 8);
                if (const auto end = start - (wide ? 16 : 8) + size; end > at - 4 && end - (at - 4) < s.size)
                    shift = (size_t) (end - (at - 4));
            }
        }
    for (size_t at = 0; movie.data != nullptr && at < movie.size;)
    {
        const auto track = findBox (movie, "trak", at);
        if (track.data == nullptr)
            break;
        at = (size_t) (track.data - movie.data) + track.size;
        const auto media = findBox (track, "mdia");
        if (! findBox (media, "hdlr").has (8, "soun"))
            continue;
        Mp4Track result;
        const auto header = findBox (media, "mdhd");
        result.shift = shift;
        result.scale = header.size > 0 ? header.be32 (header.data[0] == 1 ? 20 : 12) : 0.0;
        if (const auto edits = findBox (findBox (track, "edts"), "elst"); edits.size >= 20 && edits.be32 (4) > 0)
        {
            const bool wide = edits.data[0] == 1;
            for (size_t i = 0; i < juce::jmin ((size_t) edits.be32 (4), (size_t) 4) && result.skip < 0.0; ++i)
                result.skip = wide ? (double) (juce::int64) edits.be64 (8 + i * 20 + 8) : (double) (juce::int32) edits.be32 (8 + i * 12 + 4);
        }
        const auto table = findBox (findBox (media, "minf"), "stbl");
        const auto entry = findBox (table, "stsd");
        if (entry.has (12, "alac"))
        {
            result.lossless = true;
            if (const auto cookie = entry.find ("alac", 16); cookie + 8 + 24 <= entry.size)
                result.about.assign (entry.data + cookie + 8, entry.data + cookie + 32);
        }
        else if (entry.has (12, "mp4a"))
        {
            // Inside "esds" are parts within parts, each with a number and a size of one to four bytes. Part 5 is the one.
            const auto esds = entry.from (entry.find ("esds")).first (256);
            for (size_t i = 8; i + 3 < esds.size && result.about.empty(); ++i)
                if (esds.data[i] == 5 && i > 13)
                {
                    size_t j = i + 1, size = 0;
                    while (j < esds.size && (esds.data[j] & 0x80) != 0 && j < i + 4)
                        size = size << 7 | (esds.data[j++] & 0x7f);
                    if (j < esds.size)
                        size = size << 7 | esds.data[j++];
                    if (size >= 2 && size <= 64 && j + size <= esds.size)
                        result.about.assign (esds.data + j, esds.data + j + size);
                }
        }
        else
            result.other = true;
        const auto sizes = findBox (table, "stsz"), runs = findBox (table, "stsc");
        auto chunks = findBox (table, "stco");
        const bool wide = chunks.data == nullptr;
        if (wide)
            chunks = findBox (table, "co64");
        const size_t same = sizes.be32 (4), numRuns = juce::jmin ((size_t) runs.be32 (4), runs.size / 12), numChunks = juce::jmin ((size_t) chunks.be32 (4), chunks.size / (wide ? 8 : 4));
        const size_t numPieces = same != 0 ? juce::jmin ((size_t) sizes.be32 (8), s.size / same + 1) : juce::jmin ((size_t) sizes.be32 (8), sizes.size / 4);
        result.complete = numPieces > 0 && numPieces == sizes.be32 (8) && numChunks == chunks.be32 (4) && numRuns == runs.be32 (4) && numRuns > 0;
        size_t run = 0;
        for (size_t chunk = 0; chunk < numChunks && numRuns > 0 && result.pieces.size() < numPieces; ++chunk)
        {
            while (run + 1 < numRuns && runs.be32 (8 + (run + 1) * 12) <= chunk + 1)
                ++run;
            auto place = wide ? chunks.be64 (8 + chunk * 8) : (juce::uint64) chunks.be32 (8 + chunk * 4);
            for (size_t i = runs.be32 (8 + run * 12 + 4); i > 0 && result.pieces.size() < numPieces; --i)
            {
                const size_t size = same != 0 ? same : sizes.be32 (12 + result.pieces.size() * 4);
                const bool there = size > 0 && place < s.size && size <= s.size - (size_t) place;
                result.complete = result.complete && there;
                result.pieces.push_back (there || (shift > 0 && size > 0 && place < s.size + shift && size <= s.size) ? Piece { (size_t) place, size } : Piece());
                place += size;
            }
        }
        result.complete = result.complete && result.pieces.size() == numPieces;
        return result;
    }
    return {};
}

/** Finds packets that follow each other without a table, by decoding from wherever one could begin. */
std::vector<Piece> searchPieces (Span s, size_t from, PacketDecoder& decoder, size_t enough, double seconds)
{
    std::vector<Piece> pieces;
    const auto until = juce::Time::getMillisecondCounterHiRes() + seconds * 1000.0;
    size_t held = 0;
    constexpr size_t kLongest = 80000;
    for (size_t at = from; at + 8 < s.size && pieces.size() < enough;)
    {
        // Three in a row, to be sure of the first.
        if (! decoder.canStart (s.from (at)))
        {
            ++at;
            continue;
        }
        if (juce::Time::getMillisecondCounterHiRes() > until)
            break;
        decoder.restart();
        std::vector<Piece> some;
        size_t next = at;
        while (next + 8 < s.size && pieces.size() + some.size() < enough)
        {
            const auto left = s.from (next).first (kLongest);
            const auto heard = decoder.canStart (left) ? decoder.decode (left) : Heard();
            if (! heard.ok || heard.used < 6)
                break;
            some.push_back ({ next, heard.used });
            next += heard.used;
        }
        if (some.size() < 3)
        {
            ++at;
            continue;
        }
        if (! pieces.empty())
        {
            const auto between = (double) (at - pieces.back().at - pieces.back().size);
            pieces.resize (pieces.size() + (size_t) juce::jlimit (0.0, 20000.0, std::round (between * (double) pieces.size() / (double) juce::jmax ((size_t) 1, held))));
        }
        for (const auto& piece : some)
        {
            pieces.push_back (piece);
            held += piece.size;
        }
        at = next;
    }
    return pieces;
}

Result recoverMp4 (Span s, bool sure)
{
    const auto track = readMp4 (s);
    if (track && track->other)
        return {};
    const auto trim = [&] (int each, double rate)
    {
        return track && track->skip >= 0.0 && track->scale > 0.0 ? track->skip * rate / track->scale : track && track->lossless ? 0.0 : (double) each;
    };
    const auto make = [] (bool lossless, const std::vector<byte>& about) -> std::unique_ptr<PacketDecoder>
    {
        if (lossless)
            return std::make_unique<AlacPackets> (about);
        return std::make_unique<AacPackets> (about);
    };
    Result listed;
    double share = 0.0;
    if (track && ! track->about.empty() && ! track->pieces.empty())
    {
        auto pieces = track->pieces;
        if (track->shift > 0)
            for (auto& piece : pieces)
                piece.other = piece.at > track->shift ? piece.at - track->shift : 0;
        while (! pieces.empty() && pieces.back().size == 0)
            pieces.pop_back();                                 // past the end of the file
        const auto decoder = make (track->lossless, track->about);
        listed = playPieces (s, *decoder, pieces, trim, &share);
        if (listed)
        {
            listed->cutShort = pieces.size() < track->pieces.size();
            listed->damaged = listed->damaged || ! track->complete;
        }
        if (listed && share > 0.5)
            return listed;
    }
    // The table is gone, as when a phone or a program stopped while recording. The sound itself may still be there.
    const auto body = s.first (1 << 20).find ("mdat");
    if (! track && ! sure && body >= juce::jmin (s.size, (size_t) 1 << 20))
        return listed;
    const size_t from = body < juce::jmin (s.size, (size_t) 1 << 20) ? body + 4 + (s.be32 (body - juce::jmin (body, (size_t) 4)) == 1 ? 8 : 0) : 0;
    struct Kind { bool lossless; std::vector<byte> about; };
    std::vector<Kind> kinds;
    const bool known = track && ! track->about.empty();
    if (known)
        kinds.push_back ({ track->lossless, track->about });
    else
    {
        for (const int bits : { 16, 24 })
            for (const int channels : { 2, 1 })
                kinds.push_back ({ true, AlacPackets::describe (bits, channels, 44100) });
        for (const int rateIndex : { 4, 5, 7, 8, 11 })         // one of each group that is read alike
            for (const int channels : { 2, 1 })
                kinds.push_back ({ false, AacPackets::describe (2, rateIndex, channels) });
    }
    const Kind* best = nullptr;
    size_t most = 0;
    for (const auto& kind : kinds)
    {
        const auto decoder = make (kind.lossless, kind.about);
        size_t held = 0;
        for (const auto& piece : searchPieces (s.first (from + (1 << 19)), from, *decoder, 300, 4.0))
            held += piece.size;
        if (held > most)
        {
            most = held;
            best = &kind;
        }
    }
    if (best == nullptr)
        return listed;
    const auto decoder = make (best->lossless, best->about);
    const auto pieces = searchPieces (s, from, *decoder, std::numeric_limits<size_t>::max(), 60.0);
    double found = 0.0;
    auto result = playPieces (s, *decoder, pieces, trim, &found);
    if (! result || (listed && listed->sound.getNumSamples() - listed->silentSeconds * listed->rate > result->sound.getNumSamples() - result->silentSeconds * result->rate))
        return listed;
    result->damaged = true;
    result->guessed = ! known;
    return result;
}

//==============================================================================
#if JUCE_WINDOWS
/** The kinds that only Windows knows, such as WMA and what's in videos. */
Result recoverWithWindows (const juce::MemoryBlock& file)
{
    static constexpr byte kWindowsMedia[] = { 0x30, 0x26, 0xb2, 0x75, 0x8e, 0x66, 0xcf, 0x11 };
    const auto s = spanOf (file);
    const char* kind = s.size > 8 && std::memcmp (s.data, kWindowsMedia, 8) == 0 ? "audio/x-ms-wma" : s.has (4, "ftyp") ? "video/mp4" : s.has (0, "#!AMR") ? "audio/3gpp" : s.has (0, "RIFF") ? "video/avi" : nullptr;
    if (kind == nullptr)
        return {};
    auto sound = decodeWithWindows (file, kind, true);
    if (! sound)
        return {};
    Recovered result;
    result.sound = std::move (sound->first);
    result.rate = sound->second;
    for (int ch = 0; ch < result.sound.getNumChannels(); ++ch)
        for (int n = 0; n < result.sound.getNumSamples(); ++n)
            result.sound.setSample (ch, n, Tape::clean (result.sound.getSample (ch, n)));
    return result;
}
#endif

bool isMp4 (Span s)    { return s.has (4, "ftyp") || s.has (4, "moov") || s.has (4, "mdat"); }

Result recover (const juce::MemoryBlock& file, const juce::String& extension)
{
    const auto whole = spanOf (file);
    auto s = whole;
    const auto named = [&] (const char* list)    { return juce::StringArray::fromTokens (list, " ", {}).contains (extension.trimCharactersAtStart (".").toLowerCase()); };

    // What it says it is, and what's most like it. A few music players put a tag before any kind of file.
    if (const auto tag = tagSize (s); tag > 0 && (s.has (tag, "fLaC") || s.has (tag, "RIFF") || s.has (tag, "OggS")))
        s = s.from (tag);
    if (s.has (0, "RIFF") || s.has (0, "RF64") || s.has (0, "BW64") || s.has (0, "riff"))
        if (auto result = recoverPlain (s, readWavHeader (s)))
            return result;
    if (s.has (0, "FORM"))
        if (auto result = recoverPlain (s, readAiffHeader (s)))
            return result;
    if (const auto at = s.first (65536).find ("ftyp"); at > 4 && at + 4 < s.size && at < 65536)
        s = s.from (at - 4);                  // its table counts from here
    if (isMp4 (s))
        if (auto result = recoverMp4 (s, true))
            return result;

    // Then anything that shows itself, wherever it is. Those with checksums first, as they can't be mistaken.
    if (auto result = recoverOgg (s))
        return result;
    if (auto result = recoverFlac (s, s.has (0, "fLaC")))
        return result;
    if (const auto wav = readWavHeader (s); wav.found && ! wav.empty && wav.layoutKnown)
        if (auto result = recoverPlain (s, wav))
        {
            result->damaged = true;
            return result;
        }
    if (const auto aiff = readAiffHeader (s); aiff.found && ! aiff.empty && aiff.layoutKnown)
        if (auto result = recoverPlain (s, aiff))
        {
            result->damaged = true;
            return result;
        }
    if (auto result = recoverAdts (s, named ("aac")))
        return result;
    if (auto result = recoverMp3 (s, named ("mp3 mp2 mpga") || s.has (0, "ID3")))
        return result;
    if (! isMp4 (s))
        if (auto result = recoverMp4 (s, named ("m4a mp4 m4b m4r mov 3gp")))
            return result;
   #if JUCE_WINDOWS
    if (auto result = recoverWithWindows (file))
        return result;
   #endif
    if (named ("wav wave bwf rf64 w64 aif aiff aifc raw pcm"))
        return recoverRaw (s, named ("aif aiff aifc"));
    return {};
}

} // namespace

//==============================================================================
juce::String Recovered::describe() const
{
    juce::StringArray said;
    if (silentSeconds >= 0.05)
        said.add ((silentSeconds < 1.0 ? juce::String (silentSeconds, 1) : juce::String (juce::roundToInt (silentSeconds)))
                  + (silentSeconds >= 0.95 && silentSeconds < 1.5 ? " second" : " seconds") + " couldn't be read and will be silent.");
    if (cutShort)
        said.add ("The end is missing.");
    if (guessed)
        said.add ("Root had to work out what kind of sound it is, so check that it plays at the right speed.");
    return said.joinIntoString (" ");
}

FileBytes::FileBytes (const juce::File& file)
{
    juce::FileInputStream stream (file);
    const auto size = file.getSize();
    if (stream.failedToOpen() || size <= 0)
        return;
    data.setSize ((size_t) size, false);
    auto* to = static_cast<char*> (data.getData());
    if (to == nullptr)
    {
        data.reset();
        return;
    }
    for (juce::int64 at = 0; at < size;)
    {
        const int wanted = (int) juce::jmin ((juce::int64) 1 << 20, size - at);
        if (stream.read (to + at, wanted) == wanted)
        {
            at += wanted;
            continue;
        }
        // The disk can't read some of this. Go through it in small steps, and leave out only those that fail.
        for (const auto end = at + wanted; at < end;)
        {
            const int step = (int) juce::jmin ((juce::int64) 4096, end - at);
            juce::FileInputStream again (file);
            if (again.failedToOpen() || ! again.setPosition (at) || again.read (to + at, step) != step)
            {
                std::memset (to + at, 0, (size_t) step);
                unreadable = true;
            }
            at += step;
        }
        stream.setPosition (at);
    }
}

bool looksWhole (const juce::MemoryBlock& file)
{
    const auto s = spanOf (file);
    if (s.has (0, "RIFF") || s.has (0, "RF64") || s.has (0, "FORM"))
    {
        const auto plain = s.has (0, "FORM") ? readAiffHeader (s) : readWavHeader (s);
        return plain.empty || (! plain.damaged && plain.size + 8 <= s.size && (s.has (0, "FORM") || s.le32 (juce::jmax ((size_t) 4, plain.start) - 4) < 0x7fffff00u || s.has (0, "RF64")));
    }
    if (s.has (0, "fLaC"))
        return isFlacWhole (s);
    if (s.has (0, "OggS"))
        return isOggWhole (s);
    if (isMp4 (s))
    {
        const auto track = readMp4 (s);
        return track.has_value() && (track->complete || track->other || (track->pieces.empty() && s.find ("moof") < s.size));
    }
    if (const auto tag = tagSize (s); tag > 0 || (s.size > 4 && s.data[0] == 0xff && (s.data[1] & 0xe0) == 0xe0))
        return isMp3Whole (s);
    return true;
}

std::optional<Recovered> recoverSound (const juce::MemoryBlock& file, const juce::String& extension)
{
    try
    {
        return recover (file, extension);
    }
    catch (const std::bad_alloc&)
    {
        return {};
    }
}

} // namespace root
