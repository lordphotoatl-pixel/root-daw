#include "Device.h"
#include "KilnMachines.h"

namespace root
{

const std::vector<DeviceInfo>& deviceCatalogue()
{
    static const std::vector<DeviceInfo> all = []
    {
        std::vector<DeviceInfo> list;
        addKilnMachines (list);
        return list;
    }();
    return all;
}

const DeviceInfo* findDevice (const juce::String& id)
{
    for (const auto& info : deviceCatalogue())
        if (info.id == id)
            return &info;
    return nullptr;
}

DeviceState makeDeviceState (const DeviceInfo& info)
{
    DeviceState state;
    state.type = info.id;
    for (const auto& param : info.params)
        state.values.push_back (param.initial);
    state.steps = info.steps;
    return state;
}

//==============================================================================
DeviceNode::DeviceNode (const DeviceInfo& info, double sampleRate)
    : type (info.id), rate (sampleRate), processor (info.create (sampleRate)), numValues ((int) info.params.size())
{
    jassert (numValues <= kMaxValues);
}

void DeviceNode::apply (const DeviceState& state)
{
    for (size_t i = 0; i < state.values.size() && i < targets.size(); ++i)
        targets[i] = juce::jlimit (0.0f, 1.0f, state.values[i]);
    for (size_t i = 0; i < state.steps.size() && i < steps.size(); ++i)
        steps[i] = state.steps[i];
    trim = juce::Decibels::decibelsToGain (state.trimDb);
    bypass = state.bypass;
}

void DeviceNode::process (float* left, float* right, int numSamples, PlayContext context) noexcept
{
    const bool wanted = ! bypass.load (std::memory_order_relaxed);
    if (! started)
    {
        started = true;
        active = wanted ? 1.0f : 0.0f;
        currentTrim = trim;
        for (int i = 0; i < numValues; ++i)
            values[(size_t) i] = targets[(size_t) i];
    }
    if (! wanted && active <= 0.0f)
        return;
    if (wanted && active <= 0.0f)
        processor->reset();   // nothing old should ring out when it comes back

    std::array<int, DeviceProcessor::kSteps> stepNow;
    for (size_t i = 0; i < stepNow.size(); ++i)
        stepNow[i] = steps[i].load (std::memory_order_relaxed);

    const float fade = (float) (1.0 / (0.01 * rate));
    const double startBeat = context.beat;
    float loudest = 0.0f;

    for (int done = 0; done < numSamples;)
    {
        const int count = juce::jmin (DeviceProcessor::kMaxBlock, numSamples - done);
        const float smoothing = dsp::smoothingFor (0.02, rate / count);
        for (int i = 0; i < numValues; ++i)
        {
            auto& value = values[(size_t) i];
            const float target = targets[(size_t) i].load (std::memory_order_relaxed);
            value += smoothing * (target - value);
            if (std::abs (target - value) < 1.0e-5f)
                value = target;
        }

        float* l = left + done;
        float* r = right + done;
        std::array<float, DeviceProcessor::kMaxBlock> dryL, dryR;
        std::copy_n (l, count, dryL.data());
        std::copy_n (r, count, dryR.data());

        context.beat = startBeat + done / rate * context.bpm / 60.0;
        processor->process (l, r, count, values.data(), stepNow.data(), context);

        currentTrim += smoothing * (trim.load (std::memory_order_relaxed) - currentTrim);
        bool broken = false;
        for (int n = 0; n < count; ++n)
        {
            active = juce::jlimit (0.0f, 1.0f, active + (wanted ? fade : -fade));
            l[n] = dryL[(size_t) n] + active * (l[n] * currentTrim - dryL[(size_t) n]);
            r[n] = dryR[(size_t) n] + active * (r[n] * currentTrim - dryR[(size_t) n]);
            const float size = juce::jmax (std::abs (l[n]), std::abs (r[n]));
            broken = broken || ! (size < 100.0f);
            loudest = juce::jmax (loudest, size);
        }
        if (broken)   // never let a runaway filter reach the speakers
        {
            processor->reset();
            std::copy_n (dryL.data(), count, l);
            std::copy_n (dryR.data(), count, r);
            loudest = 0.0f;
        }
        done += count;
    }

    float now = peak.load (std::memory_order_relaxed);
    while (loudest > now && ! peak.compare_exchange_weak (now, loudest, std::memory_order_relaxed)) {}
}

} // namespace root
