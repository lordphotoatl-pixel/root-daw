#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <optional>
#include <vector>

namespace root
{

/** The kinds of audio file Root can make. New ones go at the end: the order is kept in people's settings. */
enum class FileKind { wav, flac, ogg, aiff, alac, mp3, aac, opus };

struct FileKindInfo
{
    FileKind kind;
    const char *name, *blurb, *extension;
    std::vector<int> qualities;               // kbps, best first. Empty if nothing is lost
    std::vector<int> bits;                    // 32 is floating point
    std::vector<double> rates;                // the sample rates it can have, or empty for all
};
const std::vector<FileKindInfo>& getFileKinds();
const FileKindInfo& getFileKind (FileKind);
/** AAC needs the encoder that comes with Windows or macOS. A few editions of Windows leave it out. */
bool canMake (FileKind);
/** The nearest rate that this kind can have. */
double fitRate (FileKind, double rate);
/** About how large a stereo file will be, in bytes. */
double estimateFileSize (FileKind, double seconds, double rate, int bits, int kbps);
/** Such as "4.6 MB". */
juce::String describeSize (double bytes);

/** Writes one stereo file, from floating point. */
class FileEncoder
{
public:
    struct Options
    {
        FileKind kind = FileKind::wav;
        double rate = 48000.0;
        int bits = 24, kbps = 256;
        juce::String title;                   // for players to show, in the kinds that have a place for it
    };
    virtual ~FileEncoder() = default;
    virtual bool write (const float* left, const float* right, int count) = 0;
    /** Call once, at the end. False if something went wrong: then the file isn't whole. */
    virtual bool finish() = 0;

    /** Null if it can't be made there, or not like that. */
    static std::unique_ptr<FileEncoder> create (const juce::File& file, const Options& options);
};

#if JUCE_MAC
// AAC, by the parts of macOS that make and read it. See CodecsMac.cpp.
std::unique_ptr<FileEncoder> createMacAacEncoder (const juce::File&, const FileEncoder::Options&);
std::optional<std::pair<juce::AudioBuffer<float>, double>> decodeWithMac (const juce::MemoryBlock& file);
#endif

/** Opus files, which JUCE can't read by itself. */
class OpusFormat : public juce::AudioFormat
{
public:
    OpusFormat() : AudioFormat ("Opus file", ".opus") {}
    juce::Array<int> getPossibleSampleRates() override    { return { 48000 }; }
    juce::Array<int> getPossibleBitDepths() override      { return { 32 }; }
    bool canDoStereo() override                           { return true; }
    bool canDoMono() override                             { return true; }
    bool isCompressed() override                          { return true; }
    juce::AudioFormatReader* createReaderFor (juce::InputStream*, bool deleteStreamIfOpeningFails) override;
    std::unique_ptr<juce::AudioFormatWriter> createWriterFor (std::unique_ptr<juce::OutputStream>&, const juce::AudioFormatWriterOptions&) override    { return {}; }
};

/** ALAC in an .m4a file, and on Windows and Macs also AAC, with the decoder they come with. */
class AlacFormat : public juce::AudioFormat
{
public:
    AlacFormat() : AudioFormat ("Apple Lossless file", ".m4a") {}
    juce::Array<int> getPossibleSampleRates() override    { return { 44100, 48000, 88200, 96000 }; }
    juce::Array<int> getPossibleBitDepths() override      { return { 16, 24 }; }
    bool canDoStereo() override                           { return true; }
    bool canDoMono() override                             { return true; }
    bool isCompressed() override                          { return true; }
    juce::AudioFormatReader* createReaderFor (juce::InputStream*, bool deleteStreamIfOpeningFails) override;
    std::unique_ptr<juce::AudioFormatWriter> createWriterFor (std::unique_ptr<juce::OutputStream>&, const juce::AudioFormatWriterOptions&) override    { return {}; }
};

#if JUCE_WINDOWS
/** Whatever the decoders that are part of Windows can open, such as AAC in an .m4a file, which JUCE's reader for Windows doesn't take.
    Kind is what it's most likely to be, such as "audio/mp4". KeepPart takes what there is of a file that breaks off. */
std::optional<std::pair<juce::AudioBuffer<float>, double>> decodeWithWindows (const juce::MemoryBlock& file, const char* kind, bool keepPart);
#endif

} // namespace root
