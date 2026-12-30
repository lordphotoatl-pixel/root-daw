#include "Codecs.h"
#include <AudioToolbox/AudioToolbox.h>

// Apart from Codecs.cpp, because Apple's own ALAC code has the same names in it as macOS.

namespace root
{

namespace
{

AudioStreamBasicDescription floats (double rate, int channels)
{
    AudioStreamBasicDescription d {};
    d.mSampleRate = rate;
    d.mFormatID = kAudioFormatLinearPCM;
    d.mFormatFlags = kAudioFormatFlagsNativeFloatPacked;
    d.mChannelsPerFrame = (UInt32) channels;
    d.mBitsPerChannel = 32;
    d.mFramesPerPacket = 1;
    d.mBytesPerFrame = d.mBytesPerPacket = (UInt32) channels * 4;
    return d;
}

class MacAacEncoder : public FileEncoder
{
public:
    MacAacEncoder (const juce::File& target, const Options& options)
    {
        const auto path = target.getFullPathName();
        const auto url = CFURLCreateFromFileSystemRepresentation (nullptr, reinterpret_cast<const UInt8*> (path.toRawUTF8()), (CFIndex) path.getNumBytesAsUTF8(), false);
        AudioStreamBasicDescription aac {};
        aac.mFormatID = kAudioFormatMPEG4AAC;
        aac.mSampleRate = options.rate;
        aac.mChannelsPerFrame = 2;
        UInt32 size = sizeof (aac);
        const bool made = url != nullptr && AudioFormatGetProperty (kAudioFormatProperty_FormatInfo, 0, nullptr, &size, &aac) == noErr
                            && ExtAudioFileCreateWithURL (url, kAudioFileM4AType, &aac, nullptr, kAudioFileFlags_EraseFile, &file) == noErr;
        if (url != nullptr)
            CFRelease (url);
        const auto plain = floats (options.rate, 2);
        AudioConverterRef converter = nullptr;
        size = sizeof (converter);
        if (! made || ExtAudioFileSetProperty (file, kExtAudioFileProperty_ClientDataFormat, sizeof (plain), &plain) != noErr
             || ExtAudioFileGetProperty (file, kExtAudioFileProperty_AudioConverter, &size, &converter) != noErr || converter == nullptr)
            return;
        const auto bits = (UInt32) options.kbps * 1000;
        const CFArrayRef sameSettings = nullptr;    // tells the file that its converter has changed
        ready = AudioConverterSetProperty (converter, kAudioConverterEncodeBitRate, sizeof (bits), &bits) == noErr
                 && ExtAudioFileSetProperty (file, kExtAudioFileProperty_ConverterConfig, sizeof (sameSettings), &sameSettings) == noErr;
    }
    ~MacAacEncoder() override    { close(); }
    bool isReady() const         { return ready; }

    bool write (const float* left, const float* right, int count) override
    {
        both.resize ((size_t) count * 2);
        for (int n = 0; n < count; ++n)
        {
            both[(size_t) n * 2] = left[n];
            both[(size_t) n * 2 + 1] = right[n];
        }
        AudioBufferList list {};
        list.mNumberBuffers = 1;
        list.mBuffers[0] = { 2, (UInt32) (both.size() * sizeof (float)), both.data() };
        return ExtAudioFileWrite (file, (UInt32) count, &list) == noErr;
    }
    bool finish() override       { return close(); }

private:
    bool close()    { return file == nullptr || ExtAudioFileDispose (std::exchange (file, nullptr)) == noErr; }
    ExtAudioFileRef file = nullptr;
    std::vector<float> both;
    bool ready = false;
};

} // namespace

std::unique_ptr<FileEncoder> createMacAacEncoder (const juce::File& file, const FileEncoder::Options& options)
{
    auto encoder = std::make_unique<MacAacEncoder> (file, options);
    if (encoder->isReady())
        return encoder;
    return nullptr;
}

std::optional<std::pair<juce::AudioBuffer<float>, double>> decodeWithMac (const juce::MemoryBlock& block)
{
    AudioFileID id = nullptr;
    ExtAudioFileRef file = nullptr;
    const auto read = [] (void* from, SInt64 at, UInt32 wanted, void* to, UInt32* got) -> OSStatus
    {
        const auto& all = *static_cast<const juce::MemoryBlock*> (from);
        const auto start = (size_t) juce::jlimit ((SInt64) 0, (SInt64) all.getSize(), at);
        *got = (UInt32) juce::jmin ((size_t) wanted, all.getSize() - start);
        std::memcpy (to, static_cast<const char*> (all.getData()) + start, *got);
        return noErr;
    };
    const auto length = [] (void* from) { return (SInt64) static_cast<const juce::MemoryBlock*> (from)->getSize(); };
    if (AudioFileOpenWithCallbacks (const_cast<juce::MemoryBlock*> (&block), read, nullptr, length, nullptr, kAudioFileM4AType, &id) != noErr)
        return {};
    std::optional<std::pair<juce::AudioBuffer<float>, double>> result;
    AudioStreamBasicDescription kept {};
    UInt32 size = sizeof (kept);
    if (ExtAudioFileWrapAudioFileID (id, false, &file) == noErr && ExtAudioFileGetProperty (file, kExtAudioFileProperty_FileDataFormat, &size, &kept) == noErr
         // Root reads these itself, so the file is damaged, and macOS would play the damage as noise.
         && ! (kept.mFormatID == kAudioFormatAppleLossless && kept.mChannelsPerFrame <= 2 && kept.mFormatFlags != kAppleLosslessFormatFlag_20BitSourceData)
         && kept.mChannelsPerFrame >= 1 && kept.mChannelsPerFrame <= 8 && kept.mSampleRate > 0)
    {
        const auto channels = (int) kept.mChannelsPerFrame;
        const auto plain = floats (kept.mSampleRate, channels);
        constexpr UInt32 kBlock = 8192;
        std::vector<float> all, some ((size_t) channels * kBlock);
        bool good = ExtAudioFileSetProperty (file, kExtAudioFileProperty_ClientDataFormat, sizeof (plain), &plain) == noErr;
        while (good)
        {
            UInt32 count = kBlock;
            AudioBufferList list {};
            list.mNumberBuffers = 1;
            list.mBuffers[0] = { (UInt32) channels, (UInt32) (some.size() * sizeof (float)), some.data() };
            good = ExtAudioFileRead (file, &count, &list) == noErr;
            if (! good || count == 0)
                break;
            all.insert (all.end(), some.begin(), some.begin() + (std::ptrdiff_t) count * channels);
        }
        if (const int frames = (int) (all.size() / (size_t) channels); good && frames > 0)
        {
            juce::AudioBuffer<float> sound (channels, frames);
            for (int ch = 0; ch < channels; ++ch)
                for (int n = 0; n < frames; ++n)
                    sound.setSample (ch, n, all[(size_t) (n * channels + ch)]);
            result.emplace (std::move (sound), kept.mSampleRate);
        }
    }
    if (file != nullptr)
        ExtAudioFileDispose (file);
    AudioFileClose (id);
    return result;
}

} // namespace root
