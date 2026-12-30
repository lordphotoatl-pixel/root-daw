#include "AudioData.h"
#include "Codecs.h"
#include "Recovery.h"
#include <algorithm>
#include <cmath>
#include <numeric>

namespace root
{

//==============================================================================
void PeakCache::build (const juce::AudioBuffer<float>& buffer)
{
    levels.clear();
    const int length = buffer.getNumSamples();
    if (length == 0 || buffer.getNumChannels() == 0)
        return;

    std::vector<juce::Range<float>> base ((size_t) ((length + kBase - 1) / kBase));
    for (size_t i = 0; i < base.size(); ++i)
    {
        const int start = (int) i * kBase;
        base[i] = buffer.findMinMax (0, start, juce::jmin (kBase, length - start));
        for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
            base[i] = base[i].getUnionWith (buffer.findMinMax (ch, start, juce::jmin (kBase, length - start)));
    }
    levels.push_back (std::move (base));

    while (levels.back().size() > 64)
    {
        const auto& fine = levels.back();
        std::vector<juce::Range<float>> coarse ((fine.size() + kFactor - 1) / kFactor);
        for (size_t i = 0; i < coarse.size(); ++i)
        {
            coarse[i] = fine[i * kFactor];
            for (size_t j = i * kFactor + 1; j < juce::jmin ((i + 1) * kFactor, fine.size()); ++j)
                coarse[i] = coarse[i].getUnionWith (fine[j]);
        }
        levels.push_back (std::move (coarse));
    }
}

juce::Range<float> PeakCache::getRange (const juce::AudioBuffer<float>& buffer, juce::int64 start, juce::int64 end) const
{
    start = juce::jlimit ((juce::int64) 0, (juce::int64) buffer.getNumSamples(), start);
    end   = juce::jlimit (start, (juce::int64) buffer.getNumSamples(), end);
    if (end <= start || levels.empty())
        return {};

    if (end - start < kBase * 2)
    {
        auto range = buffer.findMinMax (0, (int) start, (int) (end - start));
        for (int ch = 1; ch < buffer.getNumChannels(); ++ch)
            range = range.getUnionWith (buffer.findMinMax (ch, (int) start, (int) (end - start)));
        return range;
    }

    size_t level = 0;
    juce::int64 size = kBase;
    while (level + 1 < levels.size() && size * kFactor * 2 <= end - start)
    {
        ++level;
        size *= kFactor;
    }

    const auto& peaks = levels[level];
    const auto first = (size_t) (start / size);
    const auto last  = juce::jmin (peaks.size(), (size_t) ((end + size - 1) / size));
    auto range = peaks[first];
    for (auto i = first + 1; i < last; ++i)
        range = range.getUnionWith (peaks[i]);
    return range;
}

//==============================================================================
RateConverter::RateConverter (double sourceRate, double targetRate) : step (sourceRate / targetRate)
{
    // Low-pass at the lower of the two Nyquist limits, so downsampling doesn't alias.
    const double cutoff = juce::jmin (1.0, 1.0 / step) * 0.96;
    half = (int) std::ceil (32.0 / cutoff);
    kernel.assign ((size_t) (half * resolution + 2), 0.0f);
    for (int i = 0; i <= half * resolution; ++i)
    {
        const double x = (double) i / resolution;
        const double phase = juce::MathConstants<double>::pi * x * cutoff;
        const double sinc  = i == 0 ? 1.0 : std::sin (phase) / phase;
        const double w     = x / half;
        const double window = 0.42 + 0.5 * std::cos (juce::MathConstants<double>::pi * w)
                                   + 0.08 * std::cos (juce::MathConstants<double>::twoPi * w);
        kernel[(size_t) i] = (float) (sinc * window * cutoff);
    }
}

float RateConverter::at (juce::int64 n, const float* in, juce::int64 inLength, int stride) const
{
    const double centre = (double) n * step;
    const auto first = juce::jmax ((juce::int64) 0, (juce::int64) std::ceil (centre - half));
    const auto last  = juce::jmin (inLength - 1, (juce::int64) std::floor (centre + half));
    double sum = 0.0;
    for (auto i = first; i <= last; ++i)
    {
        const double position = std::abs ((double) i - centre) * resolution;
        const auto index = (size_t) position;
        const auto frac  = (float) (position - (double) index);
        sum += in[i * stride] * (kernel[index] + frac * (kernel[index + 1] - kernel[index]));
    }
    return (float) sum;
}

juce::AudioBuffer<float> resample (const juce::AudioBuffer<float>& source, double sourceRate, double targetRate)
{
    if (sourceRate <= 0.0 || targetRate <= 0.0 || std::abs (sourceRate - targetRate) < 0.01)
        return source;
    const RateConverter converter (sourceRate, targetRate);
    juce::AudioBuffer<float> result (source.getNumChannels(), (int) converter.getLength (source.getNumSamples()));
    for (int ch = 0; ch < source.getNumChannels(); ++ch)
        for (int n = 0; n < result.getNumSamples(); ++n)
            result.setSample (ch, n, converter.at (n, source.getReadPointer (ch), source.getNumSamples()));
    return result;
}

//==============================================================================
AudioPool::AudioPool()
{
    formats.registerFormat (new OpusFormat(), false);
    formats.registerBasicFormats();
    formats.registerFormat (new AlacFormat(), false);    // where the computer can read .m4a files itself, that's tried first
}

// Kinds that Root's own readers take, besides those that JUCE knows by name.
static constexpr const char* kMoreKinds = "*.wave;*.bwf;*.rf64;*.w64;*.aifc;*.mp2;*.mpga;*.oga;*.aac;*.mp4;*.m4b;*.m4r;*.mov;*.3gp";

juce::String AudioPool::getWildcard() const    { return formats.getWildcardForAllFormats() + ";" + kMoreKinds; }

bool AudioPool::canRead (const juce::File& file) const
{
    const auto kind = file.getFileExtension().toLowerCase();
    // Rescued files often have no ending any more. What's inside tells.
    return kind.isEmpty() ? file.existsAsFile() : formats.findFormatForFileExtension (kind) != nullptr || juce::StringArray::fromTokens (kMoreKinds, ";", {}).contains ("*" + kind);
}

bool AudioPool::Repair::save (const juce::File& file) const
{
    std::unique_ptr<juce::OutputStream> stream (file.createOutputStream());
    if (stream == nullptr)
        return false;
    auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions{}.withSampleRate (rate).withNumChannels (sound.getNumChannels())
                                                                      .withBitsPerSample (32).withSampleFormat (juce::AudioFormatWriterOptions::SampleFormat::floatingPoint));
    const bool done = writer != nullptr && writer->writeFromAudioSampleBuffer (sound, 0, sound.getNumSamples()) && writer->flush();
    writer.reset();
    if (! done)
        file.deleteFile();
    return done;
}

AudioDataPtr AudioPool::loadFile (const juce::File& file, double targetRate, juce::String& error, Repair* repair) const
{
    if (! file.existsAsFile())
    {
        error = file.getFileName() + " could not be found.";
        return {};
    }
    if (file.getSize() == 0)
    {
        error = file.getFileName() + " is empty.";
        return {};
    }

    juce::AudioBuffer<float> original;
    double rate = 0.0;
    bool tooLong = false;
    const auto fits = [&] (juce::int64 length, double from)
    {
        tooLong = (double) length * juce::jmax (1.0, targetRate / juce::jmax (1.0, from)) > 1.0e9;
        return ! tooLong;
    };
    const auto readAsUsual = [&]
    {
       #if JUCE_MAC
        // macOS plays what's damaged in an .m4a file as noise, so Root's own reader goes first and is the only one.
        const std::unique_ptr<juce::AudioFormatReader> reader (file.hasFileExtension ("m4a") ? AlacFormat().createReaderFor (file.createInputStream().release(), true) : formats.createReaderFor (file));
       #else
        const std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
       #endif
        if (reader == nullptr || reader->lengthInSamples <= 0 || reader->sampleRate <= 0.0 || reader->numChannels == 0 || ! fits (reader->lengthInSamples, reader->sampleRate))
            return false;
        original.setSize (juce::jlimit (1, 2, (int) reader->numChannels), (int) reader->lengthInSamples);
        rate = reader->sampleRate;
        return reader->read (original.getArrayOfWritePointers(), original.getNumChannels(), 0, original.getNumSamples());
    };

    // The usual readers take a file at its word, so look first whether it's all there.
    auto bytes = std::make_unique<FileBytes> (file);
    const bool whole = ! bytes->unreadable && looksWhole (bytes->data);
    const bool blank = std::all_of (bytes->data.begin(), bytes->data.end(), [] (char c)    { return c == 0; });
    if (whole)
        bytes.reset();                  // it may be large, and what's decoded is larger
    // One that isn't is kept from them: some of what they do with damage is far worse than turning it away.
    if (! whole || ! readAsUsual())
    {
        const bool couldBeLong = tooLong;
        if (bytes == nullptr)
            bytes = std::make_unique<FileBytes> (file);
        auto recovered = blank ? std::nullopt : recoverSound (bytes->data, file.getFileExtension());
        const bool unreadable = bytes->unreadable;
        bytes.reset();
        if (recovered && fits (recovered->sound.getNumSamples(), recovered->rate))
        {
            original = std::move (recovered->sound);
            rate = recovered->rate;
            if (repair != nullptr && (recovered->damaged || unreadable))
            {
                repair->what = juce::String (unreadable ? "The disk can't read all of it any more. " : "") + recovered->describe();
                if (repair->what.isEmpty())
                    repair->what = "What's left of it should play.";
            }
        }
        else
        {
            error = file.getFileName() + (couldBeLong || tooLong ? " is too long to load."
                                          : blank               ? " is blank. Something wiped it, and there is no sound left in it to rescue."
                                                                : " has no sound in it that Root can find.");
            return {};
        }
    }

    // One value that isn't a number would silence everything it's mixed with, and a damaged one can be louder than anything should be.
    for (int ch = 0; ch < original.getNumChannels(); ++ch)
        for (auto *value = original.getWritePointer (ch), *end = value + original.getNumSamples(); value != end; ++value)
            if (! (std::abs (*value) <= 64.0f))
                *value = 0.0f;

    auto data = std::make_shared<AudioData>();
    data->file = file;
    data->sampleRate = targetRate;
    data->buffer = resample (original, rate, targetRate);
    data->peaks.build (data->buffer);
    if (repair != nullptr && repair->what.isNotEmpty())
    {
        repair->sound = std::move (original);
        repair->rate = rate;
    }
    return data;
}

AudioDataPtr AudioPool::get (const juce::File& file) const
{
    const auto found = loaded.find (file.getFullPathName());
    return found != loaded.end() ? found->second : nullptr;
}

void AudioPool::put (const AudioDataPtr& data)
{
    if (data != nullptr)
        loaded[data->file.getFullPathName()] = data;
}

} // namespace root
