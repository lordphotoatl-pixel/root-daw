#include "Codecs.h"
#include <cmath>
#include <lame.h>
#include <opus.h>
#define ELEMENT_TYPE AlacElementType   // Windows has one too
#include "ALACBitUtilities.h"
#include "ALACDecoder.h"
#include "ALACEncoder.h"
#undef ELEMENT_TYPE
#if JUCE_WINDOWS
 #include <windows.h>
 #include <mfapi.h>
 #include <mferror.h>
 #include <mfidl.h>
 #include <mfreadwrite.h>
 #include <shlwapi.h>
#endif

namespace root
{

const std::vector<FileKindInfo>& getFileKinds()
{
   #if JUCE_MAC
    static const std::vector<int> kAac { 320, 256, 192, 160, 128, 96 };
   #else
    static const std::vector<int> kAac { 192, 160, 128, 96 };    // all that the encoder in Windows does
   #endif
    static const std::vector<FileKindInfo> kinds {
        { FileKind::wav,  "WAV",  "exact, opens anywhere",               ".wav",  {}, { 24, 16, 32 }, {} },
        { FileKind::flac, "FLAC", "smaller, nothing lost",               ".flac", {}, { 24, 16 }, {} },
        { FileKind::ogg,  "Ogg Vorbis", "small, for games and the web",  ".ogg",  { 320, 256, 192, 128, 96, 64 }, {}, { 44100.0, 48000.0, 96000.0 } },
        { FileKind::aiff, "AIFF", "exact, common on Macs",               ".aiff", {}, { 24, 16 }, {} },
        { FileKind::alac, "ALAC", "Apple's, smaller, nothing lost",      ".m4a",  {}, { 24, 16 }, {} },
        { FileKind::mp3,  "MP3",  "small, plays on everything",          ".mp3",  { 320, 256, 192, 128, 96, 64 }, {}, { 44100.0, 48000.0 } },
        { FileKind::aac,  "AAC",  "small, for phones and video",         ".m4a",  kAac, {}, { 44100.0, 48000.0 } },
        { FileKind::opus, "Opus", "smallest for how good it sounds",     ".opus", { 256, 192, 160, 128, 96, 64 }, {}, { 48000.0 } } };
    return kinds;
}

const FileKindInfo& getFileKind (FileKind kind)
{
    for (const auto& info : getFileKinds())
        if (info.kind == kind)
            return info;
    return getFileKinds().front();
}

double fitRate (FileKind kind, double rate)
{
    const auto& rates = getFileKind (kind).rates;
    if (rates.empty())
        return rate;
    double best = rates.front();
    for (const double r : rates)
    {
        // A whole step down is cleanest: 88.2 kHz becomes 44.1.
        const auto distance = [rate] (double to) { return std::abs (std::remainder (rate / to, 1.0)) * 10.0 + std::abs (std::log2 (rate / to)); };
        if (distance (r) < distance (best))
            best = r;
    }
    return best;
}

double estimateFileSize (FileKind kind, double seconds, double rate, int bits, int kbps)
{
    if (! getFileKind (kind).qualities.empty())
        return seconds * kbps * 125.0;
    const double plain = seconds * rate * 2.0 * bits / 8.0;
    // How much a lossless one saves depends on the music. This is usual for a finished song.
    return kind == FileKind::flac || kind == FileKind::alac ? plain * (bits == 16 ? 0.65 : 0.72) : plain;
}

juce::String describeSize (double bytes)
{
    const double mb = bytes / 1.0e6;
    return mb >= 1000.0 ? juce::String (mb / 1000.0, 1) + " GB" : mb >= 100.0 ? juce::String (juce::roundToInt (mb)) + " MB"
         : mb >= 0.1 ? juce::String (mb, 1) + " MB" : juce::String (juce::jmax (1, juce::roundToInt (bytes / 1000.0))) + " kB";
}

//==============================================================================
namespace
{

/** WAV, AIFF, FLAC and Ogg Vorbis, which come with JUCE. */
class JuceEncoder : public FileEncoder
{
public:
    explicit JuceEncoder (std::unique_ptr<juce::AudioFormatWriter> w) : writer (std::move (w)) {}
    bool write (const float* left, const float* right, int count) override
    {
        const float* channels[] = { left, right };
        return writer->writeFromFloatArrays (channels, 2, count);
    }
    bool finish() override
    {
        const bool good = writer->flush() || true;    // most kinds can't, and only write the end when they go
        writer.reset();
        return good;
    }

private:
    std::unique_ptr<juce::AudioFormatWriter> writer;
};

//==============================================================================
class Mp3Encoder : public FileEncoder
{
public:
    Mp3Encoder (std::unique_ptr<juce::FileOutputStream> s, const Options& options) : stream (std::move (s))
    {
        const auto quiet = [] (const char*, va_list) {};
        lame = lame_init();
        if (lame == nullptr)
            return;
        lame_set_errorf (lame, quiet);
        lame_set_debugf (lame, quiet);
        lame_set_msgf (lame, quiet);
        lame_set_num_channels (lame, 2);
        lame_set_in_samplerate (lame, juce::roundToInt (options.rate));
        lame_set_out_samplerate (lame, juce::roundToInt (options.rate));
        lame_set_mode (lame, JOINT_STEREO);
        lame_set_brate (lame, options.kbps);
        lame_set_quality (lame, 2);
        lame_set_bWriteVbrTag (lame, 1);          // tells players exactly where the song begins and ends
        lame_set_write_id3tag_automatic (lame, 0);
        if (options.title.isNotEmpty())
        {
            id3tag_init (lame);
            id3tag_v2_only (lame);
            std::vector<unsigned short> text { 0xfeff };
            for (auto p = options.title.toUTF16(); *p.getAddress() != 0; ++p)
            {
                const auto letter = *p;           // one or two units
                if (letter > 0xffff)
                {
                    text.push_back ((unsigned short) (0xd800 + ((letter - 0x10000) >> 10)));
                    text.push_back ((unsigned short) (0xdc00 + ((letter - 0x10000) & 0x3ff)));
                }
                else
                    text.push_back ((unsigned short) letter);
            }
            text.push_back (0);
            id3tag_set_textinfo_utf16 (lame, "TIT2", text.data());
        }
        ready = lame_init_params (lame) >= 0;
        if (ready && options.title.isNotEmpty())
        {
            std::vector<unsigned char> tag (lame_get_id3v2_tag (lame, nullptr, 0));
            if (! tag.empty())
            {
                lame_get_id3v2_tag (lame, tag.data(), tag.size());
                ready = stream->write (tag.data(), tag.size());
            }
        }
        start = stream->getPosition();
    }
    ~Mp3Encoder() override    { if (lame != nullptr) lame_close (lame); }
    bool isReady() const      { return ready; }

    bool write (const float* left, const float* right, int count) override
    {
        coded.resize ((size_t) (count * 5 / 4 + 7200));
        const int size = lame_encode_buffer_ieee_float (lame, left, right, count, coded.data(), (int) coded.size());
        return size >= 0 && (size == 0 || stream->write (coded.data(), (size_t) size));
    }
    bool finish() override
    {
        coded.resize (7200);
        const int size = lame_encode_flush (lame, coded.data(), (int) coded.size());
        if (size < 0 || (size > 0 && ! stream->write (coded.data(), (size_t) size)))
            return false;
        // The first frame was left empty for this: how long the song is, down to the sample.
        std::vector<unsigned char> info (lame_get_lametag_frame (lame, nullptr, 0));
        if (! info.empty())
        {
            lame_get_lametag_frame (lame, info.data(), info.size());
            const auto end = stream->getPosition();
            if (! stream->setPosition (start) || ! stream->write (info.data(), info.size()) || ! stream->setPosition (end))
                return false;
        }
        stream->flush();
        return stream->getStatus().wasOk();
    }

private:
    std::unique_ptr<juce::FileOutputStream> stream;
    lame_global_flags* lame = nullptr;
    std::vector<unsigned char> coded;
    juce::int64 start = 0;
    bool ready = false;
};

//==============================================================================
juce::uint32 oggChecksum (const juce::uint8* data, size_t size, juce::uint32 sum = 0)
{
    static const auto table = []
    {
        std::array<juce::uint32, 256> all {};
        for (juce::uint32 i = 0; i < 256; ++i)
        {
            auto r = i << 24;
            for (int bit = 0; bit < 8; ++bit)
                r = (r & 0x80000000u) != 0 ? (r << 1) ^ 0x04c11db7u : r << 1;
            all[i] = r;
        }
        return all;
    }();
    for (size_t i = 0; i < size; ++i)
        sum = (sum << 8) ^ table[((sum >> 24) ^ data[i]) & 0xff];
    return sum;
}

/** Opus in an Ogg file, as RFC 7845 has it. */
class OpusFileEncoder : public FileEncoder
{
public:
    OpusFileEncoder (std::unique_ptr<juce::FileOutputStream> s, const Options& options) : stream (std::move (s))
    {
        int error = 0;
        encoder = opus_encoder_create (48000, 2, OPUS_APPLICATION_AUDIO, &error);
        if (encoder == nullptr || error != OPUS_OK)
            return;
        opus_encoder_ctl (encoder, OPUS_SET_BITRATE (options.kbps * 1000));
        opus_encoder_ctl (encoder, OPUS_SET_COMPLEXITY (10));
        opus_int32 ahead = 0;
        opus_encoder_ctl (encoder, OPUS_GET_LOOKAHEAD (&ahead));
        skip = ahead;

        juce::MemoryOutputStream head, tags;
        head.write ("OpusHead", 8);
        head.writeByte (1);
        head.writeByte (2);
        head.writeShort ((short) skip);
        head.writeInt (48000);
        head.writeShort (0);
        head.writeByte (0);
        const juce::String maker (opus_get_version_string()), title = "TITLE=" + options.title;
        tags.write ("OpusTags", 8);
        tags.writeInt ((int) maker.getNumBytesAsUTF8());
        tags.write (maker.toRawUTF8(), maker.getNumBytesAsUTF8());
        tags.writeInt (options.title.isNotEmpty() ? 1 : 0);
        if (options.title.isNotEmpty())
        {
            tags.writeInt ((int) title.getNumBytesAsUTF8());
            tags.write (title.toRawUTF8(), title.getNumBytesAsUTF8());
        }
        add (head.getData(), head.getDataSize());
        ready = flushPage (0, 2);
        add (tags.getData(), tags.getDataSize());
        ready = ready && flushPage (0, 0);
    }
    ~OpusFileEncoder() override    { if (encoder != nullptr) opus_encoder_destroy (encoder); }
    bool isReady() const           { return ready; }

    bool write (const float* left, const float* right, int count) override
    {
        total += count;
        for (int n = 0; n < count; ++n)
        {
            waiting[(size_t) filled * 2] = left[n];
            waiting[(size_t) filled * 2 + 1] = right[n];
            if (++filled == kFrame && ! encode())
                return false;
        }
        return true;
    }
    bool finish() override
    {
        // The encoder is a little late, so it's pushed until the last of the song is out.
        while (coded < total + skip)
        {
            std::fill (waiting.begin() + filled * 2, waiting.end(), 0.0f);
            if (! encode())
                return false;
        }
        const bool good = flushPage (total + skip, 4);
        stream->flush();
        return good && stream->getStatus().wasOk();
    }

private:
    static constexpr int kFrame = 960;
    bool encode()
    {
        // A page goes out when it has a second in it. The last one is kept back, because it has to say so.
        if (inPage >= 50 && ! flushPage (coded, 0))
            return false;
        filled = 0;
        std::array<juce::uint8, 4000> packet;
        const int size = opus_encode_float (encoder, waiting.data(), kFrame, packet.data(), (opus_int32) packet.size());
        if (size < 1)
            return false;
        if (lacing.size() + (size_t) size / 255 + 1 > 255 && ! flushPage (coded, 0))
            return false;
        add (packet.data(), (size_t) size);
        coded += kFrame;
        ++inPage;
        return true;
    }
    void add (const void* data, size_t size)
    {
        for (size_t left = size;; left -= 255)
        {
            lacing.push_back ((juce::uint8) juce::jmin (left, (size_t) 255));
            if (left < 255)
                break;
        }
        body.append (data, size);
    }
    bool flushPage (juce::int64 granule, int flags)
    {
        juce::MemoryOutputStream page;
        page.write ("OggS", 4);
        page.writeByte (0);
        page.writeByte ((char) flags);
        page.writeInt64 (granule);
        page.writeInt (0x526f6f74);
        page.writeInt (pageNumber++);
        page.writeInt (0);
        page.writeByte ((char) lacing.size());
        page.write (lacing.data(), lacing.size());
        page.write (body.getData(), body.getSize());
        juce::MemoryBlock bytes (page.getData(), page.getDataSize());
        const auto sum = juce::ByteOrder::swapIfBigEndian (oggChecksum (static_cast<const juce::uint8*> (bytes.getData()), bytes.getSize()));
        bytes.copyFrom (&sum, 22, 4);
        lacing.clear();
        body.reset();
        inPage = 0;
        return stream->write (bytes.getData(), bytes.getSize());
    }

    std::unique_ptr<juce::FileOutputStream> stream;
    OpusEncoder* encoder = nullptr;
    std::array<float, 2 * kFrame> waiting {};
    std::vector<juce::uint8> lacing;
    juce::MemoryBlock body;
    juce::int64 total = 0, coded = 0;
    int filled = 0, skip = 0, inPage = 0, pageNumber = 0;
    bool ready = false;
};

//==============================================================================
/** One box of an MP4 file, with others inside it. */
struct Box
{
    explicit Box (const char* name)    { data.write ("\0\0\0\0", 4); data.write (name, 4); }
    Box& u8 (int v)                    { data.writeByte ((char) v); return *this; }
    Box& u16 (int v)                   { data.writeShortBigEndian ((short) v); return *this; }
    Box& u32 (juce::int64 v)           { data.writeIntBigEndian ((int) (juce::uint32) v); return *this; }
    Box& u64 (juce::int64 v)           { data.writeInt64BigEndian (v); return *this; }
    Box& text (const char* t)          { data.write (t, std::strlen (t)); return *this; }
    Box& zeros (int count)             { data.writeRepeatedByte (0, (size_t) count); return *this; }
    Box& bytes (const void* d, size_t size)    { data.write (d, size); return *this; }
    Box& add (Box&& inside)    { return add (inside); }
    Box& add (Box& inside)
    {
        const auto block = inside.close();
        data.write (block.getData(), block.getSize());
        return *this;
    }
    juce::MemoryBlock close()
    {
        juce::MemoryBlock all (data.getData(), data.getDataSize());
        const auto size = juce::ByteOrder::swapIfLittleEndian ((juce::uint32) all.getSize());
        all.copyFrom (&size, 0, 4);
        return all;
    }
    juce::MemoryOutputStream data;
};

AudioFormatDescription plainFormat (double rate, int bits)
{
    AudioFormatDescription f {};
    f.mSampleRate = rate;
    f.mFormatID = kALACFormatLinearPCM;
    f.mFormatFlags = kALACFormatFlagIsSignedInteger | kALACFormatFlagIsPacked;
    f.mFramesPerPacket = 1;
    f.mChannelsPerFrame = 2;
    f.mBitsPerChannel = (juce::uint32) bits;
    f.mBytesPerPacket = f.mBytesPerFrame = (juce::uint32) (bits / 8 * 2);
    return f;
}

/** ALAC in an MP4 file. */
class AlacFileEncoder : public FileEncoder
{
public:
    AlacFileEncoder (std::unique_ptr<juce::FileOutputStream> s, const Options& o) : stream (std::move (s)), options (o), in (plainFormat (o.rate, o.bits)), out (in)
    {
        out.mFormatID = kALACFormatAppleLossless;
        out.mFormatFlags = o.bits == 16 ? 1 : 3;
        out.mFramesPerPacket = kFrames;
        out.mBytesPerPacket = out.mBytesPerFrame = out.mBitsPerChannel = 0;
        encoder.SetFrameSize (kFrames);
        ready = encoder.InitializeEncoder (out) == 0;
        waiting.resize ((size_t) (kFrames * o.bits / 8 * 2));
        coded.resize (waiting.size() + 1024);
        const auto type = Box ("ftyp").text ("M4A ").u32 (0).text ("M4A ").text ("mp42").text ("isom").close();
        ready = ready && stream->write (type.getData(), type.getSize());
        music = stream->getPosition();
        // The size goes in at the end. It has room for a long one.
        ready = ready && stream->writeIntBigEndian (1) && stream->write ("mdat", 4) && stream->writeInt64 (0);
    }
    bool isReady() const    { return ready; }

    bool write (const float* left, const float* right, int count) override
    {
        const int bytes = options.bits / 8;
        const float scale = bytes == 2 ? 32768.0f : 8388608.0f;
        for (int n = 0; n < count; ++n)
        {
            for (const float value : { left[n], right[n] })
            {
                const int whole = juce::jlimit ((int) -scale, (int) scale - 1, (int) std::floor (value * scale));
                for (int b = 0; b < bytes; ++b)
                    waiting[at++] = (juce::uint8) (whole >> (8 * b));
            }
            if (at == waiting.size() && ! encode())
                return false;
        }
        total += count;
        return true;
    }

    bool finish() override
    {
        if (at > 0 && ! encode())
            return false;
        const auto end = stream->getPosition();
        const auto rate = (juce::int64) options.rate;
        juce::uint32 cookieSize = encoder.GetMagicCookieSize (2);
        std::vector<juce::uint8> cookie (cookieSize);
        encoder.GetMagicCookie (cookie.data(), &cookieSize);
        cookie.resize (cookieSize);

        const auto matrix = [] (Box& box) { box.u32 (0x10000).zeros (12).u32 (0x10000).zeros (12).u32 (0x40000000); };
        Box mvhd ("mvhd");
        mvhd.u32 (0).u32 (0).u32 (0).u32 (rate).u32 (total).u32 (0x10000).u16 (0x100).zeros (10);
        matrix (mvhd);
        mvhd.zeros (24).u32 (2);
        Box tkhd ("tkhd");
        tkhd.u32 (7).u32 (0).u32 (0).u32 (1).u32 (0).u32 (total).zeros (8).u16 (0).u16 (0).u16 (0x100).u16 (0);
        matrix (tkhd);
        tkhd.u32 (0).u32 (0);
        Box entry ("alac");
        entry.zeros (6).u16 (1).zeros (8).u16 (2).u16 (options.bits).zeros (4).u32 (rate < 65536 ? rate << 16 : 0);
        entry.add (Box ("alac").u32 (0).bytes (cookie.data(), cookie.size()));

        const auto packets = (juce::int64) sizes.size();
        const auto last = total - (packets - 1) * kFrames;
        Box stts ("stts"), stsc ("stsc"), stsz ("stsz"), places (end > 0xffffffffLL ? "co64" : "stco");
        stts.u32 (0).u32 (packets > 1 ? 2 : 1);
        if (packets > 1)
            stts.u32 (packets - 1).u32 (kFrames);
        stts.u32 (1).u32 (last);
        const auto chunks = (packets + kPerChunk - 1) / kPerChunk, inLast = packets - (chunks - 1) * kPerChunk;
        const bool uneven = chunks > 1 && inLast != kPerChunk;
        stsc.u32 (0).u32 (uneven ? 2 : 1).u32 (1).u32 (chunks > 1 ? kPerChunk : inLast).u32 (1);
        if (uneven)
            stsc.u32 (chunks).u32 (inLast).u32 (1);
        stsz.u32 (0).u32 (0).u32 (packets);
        places.u32 (0).u32 (chunks);
        auto where = music + 16;
        for (size_t i = 0; i < sizes.size(); ++i)
        {
            stsz.u32 (sizes[i]);
            if (i % kPerChunk == 0)
                end > 0xffffffffLL ? places.u64 (where) : places.u32 (where);
            where += sizes[i];
        }
        Box stbl ("stbl"), minf ("minf"), mdia ("mdia"), trak ("trak"), moov ("moov");
        stbl.add (Box ("stsd").u32 (0).u32 (1).add (entry)).add (stts).add (stsc).add (stsz).add (places);
        minf.add (Box ("smhd").u32 (0).u32 (0)).add (Box ("dinf").add (Box ("dref").u32 (0).u32 (1).add (Box ("url ").u32 (1)))).add (stbl);
        mdia.add (Box ("mdhd").u32 (0).u32 (0).u32 (0).u32 (rate).u32 (total).u16 (0x55c4).u16 (0))
            .add (Box ("hdlr").u32 (0).u32 (0).text ("soun").zeros (12).text ("Root").u8 (0)).add (minf);
        moov.add (mvhd).add (trak.add (tkhd).add (mdia));
        if (options.title.isNotEmpty())
            moov.add (Box ("udta").add (Box ("meta").u32 (0)
                .add (Box ("hdlr").u32 (0).u32 (0).text ("mdir").text ("appl").zeros (9))
                .add (Box ("ilst").add (Box ("\xa9nam").add (Box ("data").u32 (1).u32 (0).bytes (options.title.toRawUTF8(), options.title.getNumBytesAsUTF8()))))));
        const auto index = moov.close();
        const bool good = stream->write (index.getData(), index.getSize()) && stream->setPosition (music + 8) && stream->writeInt64BigEndian (end - music);
        stream->flush();
        return good && stream->getStatus().wasOk();
    }

private:
    static constexpr int kFrames = kALACDefaultFramesPerPacket, kPerChunk = 12;
    bool encode()
    {
        auto size = (juce::int32) at;
        at = 0;
        if (encoder.Encode (in, out, waiting.data(), coded.data(), &size) != 0 || size <= 0)
            return false;
        sizes.push_back ((juce::uint32) size);
        return stream->write (coded.data(), (size_t) size);
    }

    std::unique_ptr<juce::FileOutputStream> stream;
    const Options options;
    const AudioFormatDescription in;
    AudioFormatDescription out;
    ALACEncoder encoder;
    std::vector<juce::uint8> waiting, coded;
    std::vector<juce::uint32> sizes;
    size_t at = 0;
    juce::int64 total = 0, music = 0;
    bool ready = false;
};

//==============================================================================
#if JUCE_WINDOWS
template <typename Type>
struct Com
{
    ~Com()    { if (p != nullptr) p->Release(); }
    Type* operator->() const    { return p; }
    Type** operator&()          { return &p; }
    Type* p = nullptr;
};

/** Media Foundation, for as long as this is around. */
struct MediaFoundation
{
    MediaFoundation()
    {
        com = SUCCEEDED (CoInitializeEx (nullptr, COINIT_MULTITHREADED));
        started = SUCCEEDED (MFStartup (MF_VERSION, MFSTARTUP_LITE));
    }
    ~MediaFoundation()
    {
        if (started)  MFShutdown();
        if (com)      CoUninitialize();
    }
    bool com = false, started = false;
};

/** AAC, made by Windows. */
class AacEncoder : public FileEncoder
{
public:
    AacEncoder (const juce::File& file, const Options& options) : rate (juce::roundToInt (options.rate))
    {
        Com<IMFAttributes> settings;
        Com<IMFMediaType> out, in;
        if (! media.started || FAILED (MFCreateAttributes (&settings, 1)) || FAILED (settings->SetGUID (MF_TRANSCODE_CONTAINERTYPE, MFTranscodeContainerType_MPEG4))
             || FAILED (MFCreateSinkWriterFromURL (file.getFullPathName().toWideCharPointer(), nullptr, settings.p, &writer)) || FAILED (MFCreateMediaType (&out)) || FAILED (MFCreateMediaType (&in)))
            return;
        for (auto* type : { out.p, in.p })
        {
            type->SetGUID (MF_MT_MAJOR_TYPE, MFMediaType_Audio);
            type->SetUINT32 (MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
            type->SetUINT32 (MF_MT_AUDIO_SAMPLES_PER_SECOND, (UINT32) rate);
            type->SetUINT32 (MF_MT_AUDIO_NUM_CHANNELS, 2);
        }
        out->SetGUID (MF_MT_SUBTYPE, MFAudioFormat_AAC);
        out->SetUINT32 (MF_MT_AUDIO_AVG_BYTES_PER_SECOND, (UINT32) options.kbps * 125);
        in->SetGUID (MF_MT_SUBTYPE, MFAudioFormat_PCM);
        in->SetUINT32 (MF_MT_AUDIO_BLOCK_ALIGNMENT, 4);
        in->SetUINT32 (MF_MT_AUDIO_AVG_BYTES_PER_SECOND, (UINT32) rate * 4);
        ready = SUCCEEDED (writer->AddStream (out.p, &index)) && SUCCEEDED (writer->SetInputMediaType (index, in.p, nullptr)) && SUCCEEDED (writer->BeginWriting());
    }
    bool isReady() const    { return ready; }

    bool write (const float* left, const float* right, int count) override
    {
        Com<IMFMediaBuffer> buffer;
        Com<IMFSample> sample;
        BYTE* bytes = nullptr;
        const auto size = (DWORD) count * 4;
        if (FAILED (MFCreateMemoryBuffer (size, &buffer)) || FAILED (buffer->Lock (&bytes, nullptr, nullptr)))
            return false;
        auto* to = reinterpret_cast<short*> (bytes);
        for (int n = 0; n < count; ++n)
            for (const float value : { left[n], right[n] })
                *to++ = (short) juce::jlimit (-32768, 32767, (int) std::floor (value * 32768.0f + 0.5f + random.nextFloat() - random.nextFloat()));
        buffer->Unlock();
        buffer->SetCurrentLength (size);
        if (FAILED (MFCreateSample (&sample)) || FAILED (sample->AddBuffer (buffer.p)))
            return false;
        const auto time = [this] (juce::int64 samples) { return samples * 10000000 / rate; };
        sample->SetSampleTime (time (total));
        sample->SetSampleDuration (time (total + count) - time (total));
        total += count;
        return SUCCEEDED (writer->WriteSample (index, sample.p));
    }
    bool finish() override    { return SUCCEEDED (writer->Finalize()); }

private:
    MediaFoundation media;
    Com<IMFSinkWriter> writer;
    juce::Random random { 1 };
    DWORD index = 0;
    const int rate;
    juce::int64 total = 0;
    bool ready = false;
};
#endif

template <typename Type, typename... Args>
std::unique_ptr<FileEncoder> makeIfReady (Args&&... args)
{
    auto encoder = std::make_unique<Type> (std::forward<Args> (args)...);
    if (encoder->isReady())
        return encoder;
    return nullptr;
}

} // namespace

bool canMake (FileKind kind)
{
    if (kind != FileKind::aac)
        return true;
   #if JUCE_WINDOWS
    static const bool found = []
    {
        const MediaFoundation media;
        MFT_REGISTER_TYPE_INFO out { MFMediaType_Audio, MFAudioFormat_AAC };
        IMFActivate** all = nullptr;
        UINT32 count = 0;
        if (! media.started || FAILED (MFTEnumEx (MFT_CATEGORY_AUDIO_ENCODER, MFT_ENUM_FLAG_ALL, nullptr, &out, &all, &count)))
            return false;
        for (UINT32 i = 0; i < count; ++i)
            all[i]->Release();
        CoTaskMemFree (all);
        return count > 0;
    }();
    return found;
   #elif JUCE_MAC
    return true;
   #else
    return false;
   #endif
}

std::unique_ptr<FileEncoder> FileEncoder::create (const juce::File& file, const Options& options)
{
   #if JUCE_WINDOWS
    if (options.kind == FileKind::aac)
        return makeIfReady<AacEncoder> (file, options);
   #elif JUCE_MAC
    if (options.kind == FileKind::aac)
        return createMacAacEncoder (file, options);
   #endif
    auto stream = std::make_unique<juce::FileOutputStream> (file);
    if (! stream->openedOk() || ! canMake (options.kind))
        return nullptr;
    switch (options.kind)
    {
        case FileKind::mp3:   return makeIfReady<Mp3Encoder> (std::move (stream), options);
        case FileKind::opus:  return juce::roundToInt (options.rate) == 48000 ? makeIfReady<OpusFileEncoder> (std::move (stream), options) : nullptr;
        case FileKind::alac:  return makeIfReady<AlacFileEncoder> (std::move (stream), options);
        case FileKind::aac:   return nullptr;
        case FileKind::wav: case FileKind::flac: case FileKind::ogg: case FileKind::aiff: break;
    }
    juce::WavAudioFormat wav;
    juce::FlacAudioFormat flac;
    juce::OggVorbisAudioFormat ogg;
    juce::AiffAudioFormat aiff;
    auto& format = options.kind == FileKind::flac ? static_cast<juce::AudioFormat&> (flac) : options.kind == FileKind::ogg ? static_cast<juce::AudioFormat&> (ogg)
                 : options.kind == FileKind::aiff ? static_cast<juce::AudioFormat&> (aiff) : wav;
    static constexpr int kOgg[] = { 64, 80, 96, 112, 128, 160, 192, 224, 256, 320, 500 };    // what JUCE's qualities stand for
    const auto quality = std::lower_bound (std::begin (kOgg), std::end (kOgg) - 1, options.kbps) - std::begin (kOgg);
    const bool lossy = options.kind == FileKind::ogg;
    std::unique_ptr<juce::OutputStream> plain (std::move (stream));
    auto writer = format.createWriterFor (plain, juce::AudioFormatWriterOptions{}.withSampleRate (options.rate).withNumChannels (2).withBitsPerSample (lossy ? 16 : options.bits).withQualityOptionIndex (lossy ? (int) quality : 0));
    return writer != nullptr ? std::make_unique<JuceEncoder> (std::move (writer)) : nullptr;
}

//==============================================================================
namespace
{

/** A file that was decoded in one go. */
class WholeReader : public juce::AudioFormatReader
{
public:
    WholeReader (juce::InputStream* source, const juce::String& name, juce::AudioBuffer<float> sound, double rate) : AudioFormatReader (source, name), buffer (std::move (sound))
    {
        sampleRate = rate;
        bitsPerSample = 32;
        usesFloatingPointData = true;
        lengthInSamples = buffer.getNumSamples();
        numChannels = (unsigned int) buffer.getNumChannels();
    }
    bool readSamples (int* const* to, int channels, int offset, juce::int64 start, int count) override
    {
        for (int ch = 0; ch < channels; ++ch)
            if (to[ch] != nullptr)
                for (int n = 0; n < count; ++n)
                {
                    const auto from = start + n;
                    reinterpret_cast<float*> (to[ch])[offset + n] = ch < buffer.getNumChannels() && from >= 0 && from < buffer.getNumSamples() ? buffer.getSample (ch, (int) from) : 0.0f;
                }
        return true;
    }

private:
    const juce::AudioBuffer<float> buffer;
};

/** Collects sound of which the length isn't known yet. */
struct Growing
{
    std::vector<std::vector<float>> channels;
    juce::AudioBuffer<float> take (size_t from, size_t to) const
    {
        juce::AudioBuffer<float> all ((int) channels.size(), (int) (to > from ? to - from : 0));
        for (int ch = 0; ch < all.getNumChannels(); ++ch)
            for (int n = 0; n < all.getNumSamples(); ++n)
                all.setSample (ch, n, from + (size_t) n < channels[(size_t) ch].size() ? channels[(size_t) ch][from + (size_t) n] : 0.0f);
        return all;
    }
};

std::optional<juce::AudioBuffer<float>> decodeOpus (const juce::MemoryBlock& file)
{
    const auto* data = static_cast<const juce::uint8*> (file.getData());
    const auto size = file.getSize();
    std::unique_ptr<OpusDecoder, decltype (&opus_decoder_destroy)> decoder (nullptr, opus_decoder_destroy);
    Growing sound;
    std::vector<juce::uint8> packet;
    std::vector<float> decoded (5760 * 2);
    int packets = 0, channels = 0, skip = 0;
    float gain = 1.0f;
    juce::int64 end = 0;
    std::optional<juce::uint32> stream;
    for (size_t at = 0; at + 27 <= size;)
    {
        if (std::memcmp (data + at, "OggS", 4) != 0)
            return {};
        const size_t segments = data[at + 26];
        const auto serial = juce::ByteOrder::littleEndianInt (data + at + 14);
        auto body = at + 27 + segments;
        size_t bodySize = 0;
        for (size_t i = 0; i < segments && at + 27 + i < size; ++i)
            bodySize += data[at + 27 + i];
        if (body + bodySize > size)
            break;              // cut short: what came before it is still good
        const auto next = body + bodySize;
        if (stream.has_value() && serial != *stream)
        {
            at = next;
            continue;
        }
        stream = serial;
        if (const auto granule = (juce::int64) juce::ByteOrder::littleEndianInt64 (data + at + 6); granule > 0)
            end = granule;
        for (size_t i = 0; i < segments; ++i)
        {
            const size_t part = data[at + 27 + i];
            packet.insert (packet.end(), data + body, data + body + part);
            body += part;
            if (part == 255)
                continue;
            if (packets == 0)
            {
                if (packet.size() < 19 || std::memcmp (packet.data(), "OpusHead", 8) != 0 || packet[9] < 1 || packet[9] > 2 || packet[18] != 0)
                    return {};
                channels = packet[9];
                skip = juce::ByteOrder::littleEndianShort (packet.data() + 10);
                gain = std::pow (10.0f, (float) (short) juce::ByteOrder::littleEndianShort (packet.data() + 16) / (20.0f * 256.0f));
                int error = 0;
                decoder.reset (opus_decoder_create (48000, channels, &error));
                if (decoder == nullptr)
                    return {};
                sound.channels.resize ((size_t) channels);
            }
            else if (packets > 1)
                if (const int count = opus_decode_float (decoder.get(), packet.data(), (opus_int32) packet.size(), decoded.data(), 5760, 0); count > 0)
                    for (int n = 0; n < count; ++n)
                        for (int ch = 0; ch < channels; ++ch)
                            sound.channels[(size_t) ch].push_back (decoded[(size_t) (n * channels + ch)] * gain);
            ++packets;
            packet.clear();
        }
        at = next;
    }
    if (packets < 3)
        return {};
    return sound.take ((size_t) skip, juce::jmin (sound.channels[0].size(), end > skip ? (size_t) end : sound.channels[0].size()));
}

/** The first track of an MP4 file, if it's ALAC. */
std::optional<std::pair<juce::AudioBuffer<float>, double>> decodeAlac (const juce::MemoryBlock& file, bool& known)
{
    struct Span { const juce::uint8* data = nullptr; size_t size = 0; };
    const Span all { static_cast<const juce::uint8*> (file.getData()), file.getSize() };
    const auto u32 = [] (const Span& s, size_t at) { return at + 4 <= s.size ? (size_t) juce::ByteOrder::bigEndianInt (s.data + at) : 0; };
    const auto u64 = [] (const Span& s, size_t at) { return at + 8 <= s.size ? (size_t) juce::ByteOrder::bigEndianInt64 (s.data + at) : 0; };
    const auto find = [&] (const Span& in, const char* name, size_t from = 0)
    {
        for (size_t at = from; at + 8 <= in.size;)
        {
            size_t size = u32 (in, at), head = 8;
            if (size == 1)
            {
                size = u64 (in, at + 8);
                head = 16;
            }
            else if (size == 0)
                size = in.size - at;
            if (size < head || size > in.size - at)
                break;
            if (std::memcmp (in.data + at + 4, name, 4) == 0)
                return Span { in.data + at + head, size - head };
            at += size;
        }
        return Span();
    };
    Span at = all;
    for (const auto* name : { "moov", "trak", "mdia", "minf", "stbl" })
        at = find (at, name);
    const auto entry = find (find (at, "stsd"), "alac", 8);
    const auto cookie = find (entry, "alac", 28);
    const auto sizes = find (at, "stsz"), chunks = find (at, "stsc");
    auto places = find (at, "stco");
    const bool longPlaces = places.data == nullptr;
    if (longPlaces)
        places = find (at, "co64");
    if (cookie.size < 28 || sizes.size < 12 || chunks.size < 20 || places.size < 8)
        return {};

    ALACDecoder decoder;
    std::vector<juce::uint8> config (cookie.data + 4, cookie.data + cookie.size);
    if (decoder.Init (config.data(), (juce::uint32) config.size()) != 0)
        return {};
    const int channels = decoder.mConfig.numChannels, bits = decoder.mConfig.bitDepth, bytes = bits / 8;
    const auto frame = decoder.mConfig.frameLength;
    if (channels < 1 || channels > 2 || (bits != 16 && bits != 24 && bits != 32) || frame == 0 || frame > 65536)
        return {};
    known = true;
    Growing sound;
    sound.channels.resize ((size_t) channels);
    std::vector<juce::uint8> plain ((size_t) frame * (size_t) (channels * juce::jmax (4, bytes))), packet;
    const size_t numPackets = u32 (sizes, 8), same = u32 (sizes, 4), numRuns = u32 (chunks, 4), numChunks = u32 (places, 4);
    size_t number = 0, run = 0, unmarked = 0;
    for (size_t chunk = 0; chunk < numChunks && number < numPackets; ++chunk)
    {
        while (run + 1 < numRuns && u32 (chunks, 8 + (run + 1) * 12) <= chunk + 1)
            ++run;
        size_t from = longPlaces ? u64 (places, 8 + chunk * 8) : u32 (places, 8 + chunk * 4);
        for (size_t i = u32 (chunks, 8 + run * 12 + 4); i > 0 && number < numPackets; --i, ++number)
        {
            const size_t size = same != 0 ? same : u32 (sizes, 12 + number * 4);
            if (size == 0 || from > all.size || size > all.size - from)
                return {};
            packet.assign (all.data + from, all.data + from + size);
            packet.resize (size + (size_t) frame * 16 + 64);    // the reader looks ahead, and far when the file is damaged
            from += size;
            BitBuffer reader;
            BitBufferInit (&reader, packet.data(), (juce::uint32) size);
            juce::uint32 count = 0;
            if (decoder.Decode (&reader, plain.data(), frame, (juce::uint32) channels, &count) != 0)
                return {};
            unmarked += reader.cur >= reader.end || BitBufferReadSmall (&reader, 3) != 7 ? 1 : 0;    // the mark at the end of each
            const auto* s = plain.data();
            for (juce::uint32 n = 0; n < juce::jmin (count, frame); ++n)
                for (int ch = 0; ch < channels; ++ch, s += bytes)
                {
                    juce::uint32 value = 0;
                    for (int b = 0; b < bytes; ++b)
                        value |= (juce::uint32) s[b] << (8 * (b + 4 - bytes));
                    sound.channels[(size_t) ch].push_back ((float) (juce::int32) value / 2147483648.0f);
                }
        }
    }
    if (unmarked > 0 && unmarked * 10 < number)
        return {};              // those were read wrong: the file is damaged
    return std::pair { sound.take (0, sound.channels[0].size()), (double) decoder.mConfig.sampleRate };
}

juce::MemoryBlock readAll (juce::InputStream& stream)
{
    juce::MemoryBlock all;
    stream.setPosition (0);
    stream.readIntoMemoryBlock (all);
    return all;
}

} // namespace

#if JUCE_WINDOWS
std::optional<std::pair<juce::AudioBuffer<float>, double>> decodeWithWindows (const juce::MemoryBlock& file, const char* kind, bool keepPart)
{
    const MediaFoundation media;
    Com<IStream> stream;
    Com<IMFByteStream> bytes;
    Com<IMFSourceReader> reader;
    Com<IMFMediaType> wanted, given;
    constexpr auto audio = (DWORD) MF_SOURCE_READER_FIRST_AUDIO_STREAM;
    stream.p = SHCreateMemStream (static_cast<const BYTE*> (file.getData()), (UINT) file.getSize());
    if (! media.started || stream.p == nullptr || FAILED (MFCreateMFByteStreamOnStream (stream.p, &bytes)))
        return {};
    // There's no file name to tell what it is.
    Com<IMFAttributes> about;
    if (SUCCEEDED (bytes->QueryInterface (__uuidof (IMFAttributes), reinterpret_cast<void**> (&about))))
        about->SetString (MF_BYTESTREAM_CONTENT_TYPE, juce::String (kind).toWideCharPointer());
    if (FAILED (MFCreateSourceReaderFromByteStream (bytes.p, nullptr, &reader)) || FAILED (MFCreateMediaType (&wanted)))
        return {};
    wanted->SetGUID (MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    wanted->SetGUID (MF_MT_SUBTYPE, MFAudioFormat_Float);
    reader->SetStreamSelection ((DWORD) MF_SOURCE_READER_ALL_STREAMS, FALSE);
    UINT32 channels = 0, rate = 0;
    if (FAILED (reader->SetStreamSelection (audio, TRUE)) || FAILED (reader->SetCurrentMediaType (audio, nullptr, wanted.p)) || FAILED (reader->GetCurrentMediaType (audio, &given))
         || FAILED (given->GetUINT32 (MF_MT_AUDIO_NUM_CHANNELS, &channels)) || FAILED (given->GetUINT32 (MF_MT_AUDIO_SAMPLES_PER_SECOND, &rate)) || channels == 0 || rate == 0)
        return {};
    std::vector<float> all;
    for (;;)
    {
        Com<IMFSample> sample;
        Com<IMFMediaBuffer> buffer;
        DWORD flags = 0, size = 0;
        BYTE* data = nullptr;
        if (FAILED (reader->ReadSample (audio, 0, nullptr, &flags, nullptr, &sample)) || (flags & MF_SOURCE_READERF_ERROR) != 0)
        {
            if (keepPart)
                break;
            return {};
        }
        if (sample.p != nullptr && SUCCEEDED (sample->ConvertToContiguousBuffer (&buffer)) && SUCCEEDED (buffer->Lock (&data, nullptr, &size)))
        {
            const auto* values = reinterpret_cast<const float*> (data);
            all.insert (all.end(), values, values + size / sizeof (float));
            buffer->Unlock();
        }
        if ((flags & MF_SOURCE_READERF_ENDOFSTREAM) != 0)
            break;
    }
    const int length = (int) (all.size() / channels);
    if (length == 0)
        return {};
    juce::AudioBuffer<float> sound ((int) channels, length);
    for (int ch = 0; ch < (int) channels; ++ch)
        for (int n = 0; n < length; ++n)
            sound.setSample (ch, n, all[(size_t) n * channels + (size_t) ch]);
    return std::pair { std::move (sound), (double) rate };
}
#endif

juce::AudioFormatReader* OpusFormat::createReaderFor (juce::InputStream* stream, bool deleteIfFails)
{
    if (stream != nullptr)
        if (auto sound = decodeOpus (readAll (*stream)))
            return new WholeReader (stream, getFormatName(), std::move (*sound), 48000.0);
    if (deleteIfFails)
        delete stream;
    return nullptr;
}

juce::AudioFormatReader* AlacFormat::createReaderFor (juce::InputStream* stream, bool deleteIfFails)
{
    if (stream != nullptr)
    {
        const auto all = readAll (*stream);
        bool known = false;
        auto sound = decodeAlac (all, known);
       #if JUCE_WINDOWS
        // Windows plays what's damaged in Apple Lossless as noise, and says nothing. Turned away here, it gets repaired.
        if (! sound && ! known)
            sound = decodeWithWindows (all, "audio/mp4", false);
       #elif JUCE_MAC
        if (! sound)
            sound = decodeWithMac (all);
       #endif
        if (sound)
            return new WholeReader (stream, getFormatName(), std::move (sound->first), sound->second);
    }
    if (deleteIfFails)
        delete stream;
    return nullptr;
}

} // namespace root
