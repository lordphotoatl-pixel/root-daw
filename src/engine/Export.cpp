#include "Export.h"
#include <cmath>

namespace root
{

ExportResult exportMix (RenderMix mix, double sampleRate,
                        const ExportSettings& settings, const std::function<bool (double)>& progress)
{
    ExportResult outcome;
    const auto fail = [&] (const juce::String& message)
    {
        outcome.result = juce::Result::fail (message);
        return outcome;
    };

    const auto first = (juce::int64) std::llround (settings.start * sampleRate);
    const auto last  = (juce::int64) std::llround (settings.end * sampleRate);
    if (last <= first)
        return fail ("There is nothing to export yet.");

    // Render to a temporary file first, so cancelling never destroys an earlier export.
    juce::TemporaryFile temp (settings.file);
    {
        std::unique_ptr<juce::OutputStream> stream (temp.getFile().createOutputStream());
        if (stream == nullptr)
            return fail ("Root can't write to that folder.");
        auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions{}
                                                                          .withSampleRate (sampleRate)
                                                                          .withNumChannels (2)
                                                                          .withBitsPerSample (settings.bitsPerSample));
        if (writer == nullptr)
            return fail ("Root can't export at this sample rate.");

        const juce::ScopedNoDenormals noDenormals;
        MixRenderer mixer;
        mixer.prepare (sampleRate);
        constexpr int block = MixRenderer::kMaxBlock;
        std::array<double, block> mixL {}, mixR {};
        juce::AudioBuffer<float> output (2, block);

        const auto latest = settings.tail ? last + (juce::int64) (sampleRate * 12.0) : last;
        int quiet = 0;
        for (auto position = first; position < latest;)
        {
            const bool inTail = position >= last;
            const int count = (int) juce::jmin ((juce::int64) block, (inTail ? latest : last) - position);
            mixL.fill (0.0);
            mixR.fill (0.0);
            const auto context = MixRenderer::contextAt (position, sampleRate, mix.bpm, ! inTail);
            mixer.render (mix.tracks, context, position, count, true, 1.0f, 0.0f, nullptr, 0, 0, NoteBuffer(), mixL.data(), mixR.data());
            mixer.processMaster (mix.masterDevices, context, count, mixL.data(), mixR.data());
            for (int n = 0; n < count; ++n)
            {
                output.setSample (0, n, (float) (mixL[(size_t) n] * mix.masterGain));
                output.setSample (1, n, (float) (mixR[(size_t) n] * mix.masterGain));
            }
            const float loudest = output.getMagnitude (0, count);
            outcome.peak = juce::jmax (outcome.peak, loudest);
            if (inTail)
            {
                quiet = loudest < 0.0001f ? quiet + count : 0;   // under -80 dB
                if (quiet > sampleRate * 0.5)
                    break;
            }
            if (! writer->writeFromAudioSampleBuffer (output, 0, count))
                return fail ("The export stopped because the disk is full or was disconnected.");
            if (! progress (juce::jmin (1.0, (double) (position - first) / (double) (last - first))))
                return fail ("Export cancelled.");
            position += count;
        }
    }

    if (! temp.overwriteTargetFileWithTemporary())
        return fail ("Root couldn't replace " + settings.file.getFileName() + ". It may be open in another program.");
    return outcome;
}

} // namespace root
