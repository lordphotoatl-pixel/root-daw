#include "MixRenderer.h"
#include <algorithm>
#include <cmath>

namespace root
{

void MixRenderer::prepare (double sampleRate)
{
    smoothing = 1.0f - std::exp (-1.0f / (0.005f * (float) sampleRate));   // 5 ms, so faders never click
}

void MixRenderer::addClip (const RenderClip& clip, juce::int64 position, int numSamples, float* left, float* right) noexcept
{
    const auto from = std::max (position, clip.start);
    const auto to   = std::min (position + numSamples, clip.start + clip.length);
    if (from >= to || clip.data == nullptr)
        return;

    const auto& buffer = clip.data->buffer;
    const float* inL = buffer.getReadPointer (0);
    const float* inR = buffer.getReadPointer (buffer.getNumChannels() > 1 ? 1 : 0);
    const juce::int64 available = buffer.getNumSamples();

    for (auto t = from; t < to; ++t)
    {
        const auto inClip = t - clip.start;
        const auto source = clip.offset + inClip;
        if (source < 0 || source >= available)
            continue;

        float gain = clip.gain;
        if (inClip < clip.fadeIn)
            gain *= std::sin (juce::MathConstants<float>::halfPi * (float) inClip / (float) clip.fadeIn);
        const auto remaining = clip.length - inClip;
        if (remaining <= clip.fadeOut)
            gain *= std::sin (juce::MathConstants<float>::halfPi * (float) (remaining - 1) / (float) clip.fadeOut);

        left [t - position] += inL[source] * gain;
        right[t - position] += inR[source] * gain;
    }
}

void MixRenderer::processMaster (const std::vector<DeviceNodePtr>& devices, const PlayContext& context, int numSamples,
                                 double* mixL, double* mixR) noexcept
{
    if (devices.empty())
        return;
    for (int n = 0; n < numSamples; ++n)
    {
        left[(size_t) n]  = (float) mixL[n];
        right[(size_t) n] = (float) mixR[n];
    }
    for (const auto& device : devices)
        device->process (left.data(), right.data(), numSamples, context);
    std::copy_n (left.data(),  numSamples, mixL);
    std::copy_n (right.data(), numSamples, mixR);
}

void MixRenderer::render (const std::vector<RenderTrack>& tracks, const PlayContext& context, juce::int64 position, int numSamples,
                          bool playClips, float rampStart, float rampStep,
                          const float* const* inputs, int numInputs, int inputOffset,
                          double* mixL, double* mixR) noexcept
{
    jassert (numSamples <= kMaxBlock);

    bool anySolo = false;
    for (const auto& track : tracks)
        anySolo = anySolo || track.channel->solo.load (std::memory_order_relaxed);

    for (const auto& track : tracks)
    {
        auto& channel = *track.channel;
        std::fill_n (left.data(),  numSamples, 0.0f);
        std::fill_n (right.data(), numSamples, 0.0f);

        if (playClips)
        {
            for (const auto& clip : track.clips)
                addClip (clip, position, numSamples, left.data(), right.data());

            if (rampStart < 1.0f || rampStep < 0.0f)
            {
                float ramp = rampStart;
                for (int n = 0; n < numSamples; ++n)
                {
                    left[(size_t) n]  *= ramp;
                    right[(size_t) n] *= ramp;
                    ramp = juce::jlimit (0.0f, 1.0f, ramp + rampStep);
                }
            }
        }

        // Live input: always metered while armed, only heard when monitoring is on.
        const int  first  = channel.input.load (std::memory_order_relaxed);
        const bool armed  = channel.armed.load (std::memory_order_relaxed);
        const bool listen = channel.monitor.load (std::memory_order_relaxed);
        if ((armed || listen) && inputs != nullptr && juce::isPositiveAndBelow (first, numInputs) && inputs[first] != nullptr)
        {
            const float* inL = inputs[first] + inputOffset;
            const bool stereo = channel.stereoInput.load (std::memory_order_relaxed)
                                  && first + 1 < numInputs && inputs[first + 1] != nullptr;
            const float* inR = stereo ? inputs[first + 1] + inputOffset : inL;

            float peak = 0.0f;
            for (int n = 0; n < numSamples; ++n)
            {
                peak = std::max ({ peak, std::abs (inL[n]), std::abs (inR[n]) });
                if (listen)
                {
                    left[(size_t) n]  += inL[n];
                    right[(size_t) n] += inR[n];
                }
            }
            raiseMeter (channel.peakIn, peak);
        }

        for (const auto& device : track.devices)
            device->process (left.data(), right.data(), numSamples, context);

        // Constant-power pan, unity at centre.
        const bool  silent = channel.mute.load (std::memory_order_relaxed)
                               || (anySolo && ! channel.solo.load (std::memory_order_relaxed));
        const float gain   = silent ? 0.0f : channel.gain.load (std::memory_order_relaxed);
        const float angle  = (juce::jlimit (-1.0f, 1.0f, channel.pan.load (std::memory_order_relaxed)) + 1.0f)
                               * juce::MathConstants<float>::pi * 0.25f;
        const float targetL = gain * std::cos (angle) * juce::MathConstants<float>::sqrt2;
        const float targetR = gain * std::sin (angle) * juce::MathConstants<float>::sqrt2;

        if (channel.currentL < 0.0f)   // first block: start at the right level
        {
            channel.currentL = targetL;
            channel.currentR = targetR;
        }

        float peakL = 0.0f, peakR = 0.0f;
        for (int n = 0; n < numSamples; ++n)
        {
            channel.currentL += smoothing * (targetL - channel.currentL);
            channel.currentR += smoothing * (targetR - channel.currentR);
            const float l = left[(size_t) n]  * channel.currentL;
            const float r = right[(size_t) n] * channel.currentR;
            peakL = std::max (peakL, std::abs (l));
            peakR = std::max (peakR, std::abs (r));
            mixL[n] += l;
            mixR[n] += r;
        }
        raiseMeter (channel.peakL, peakL);
        raiseMeter (channel.peakR, peakR);
    }
}

} // namespace root
