#include "Device.h"
#include "EchoMachines.h"
#include "Instruments.h"
#include "KilnMachines.h"
#include "Mastering.h"
#include "NoteMachines.h"
#include "Plugins.h"
#include "RootMachines.h"
#include "StompMachines.h"
#include "../more/More.h"
#include <unordered_map>

namespace root
{

const std::vector<DeviceInfo>& deviceCatalogue()
{
    static const std::vector<DeviceInfo> all = []
    {
        std::vector<DeviceInfo> list;
        addKilnMachines (list);
        addInstruments (list);
        addNoteMachines (list);
        addWestFold (list);
        addEchoMachines (list);
        addStompPedals (list);
        addStompInstruments (list);
        addRootMachines (list);
        addMastering (list);
        more::addMoreMachines (list);
        return list;
    }();
    return all;
}

const DeviceInfo* findDevice (const juce::String& id)
{
    if (id.startsWith (PluginStore::kPrefix))
        return PluginStore::get().find (id);
    static const auto places = []
    {
        std::unordered_map<juce::String, const DeviceInfo*> map;
        for (const auto& info : deviceCatalogue())
            map.emplace (info.id, &info);
        return map;
    }();
    const auto found = places.find (id);
    return found != places.end() ? found->second : nullptr;
}

DeviceState makeDeviceState (const DeviceInfo& info)
{
    DeviceState state;
    state.type = info.id;
    if (info.plugin)
    {
        state.plugin = info.name;
        return state;
    }
    for (const auto& param : info.params)
        state.values.push_back (param.initial);
    state.steps = info.steps;
    return state;
}

//==============================================================================
DeviceNode::DeviceNode (const DeviceInfo& info, double sampleRate, bool offline, bool runSeparately)
    : type (info.id), kind (info.kind), missing (info.missing), goesOutside (info.goesOutside), separate (runSeparately), rate (sampleRate),
      processor (info.plugin ? PluginStore::get().create (info, sampleRate, offline, runSeparately) : info.create (sampleRate)),
      numValues (info.plugin ? 0 : (int) info.params.size()), whole (processor->takesWholeBlocks())
{
    jassert (numValues <= kMaxValues);
    for (size_t i = 0; i < (size_t) numValues; ++i)
        isChoice[i] = info.params[i].choices > 1;
}

void DeviceNode::apply (const DeviceState& state)
{
    for (size_t i = 0; i < state.values.size() && i < targets.size(); ++i)
        targets[i] = juce::jlimit (0.0f, 1.0f, state.values[i]);
    for (size_t i = 0; i < state.steps.size() && i < steps.size(); ++i)
        steps[i] = state.steps[i];
    trim = juce::Decibels::decibelsToGain (state.trimDb);
    gainIn = juce::Decibels::decibelsToGain (state.inDb);
    width = juce::jlimit (0.0f, 2.0f, state.width);
    blend = kind == DeviceKind::effect ? juce::jlimit (0.0f, 1.0f, state.blend) : 1.0f;
    if (blend < 1.0f && dryOwner == nullptr)
    {
        dryOwner = std::make_unique<DryLine>();
        dryLine.store (dryOwner.get(), std::memory_order_release);
    }
    bypass = state.bypass;
    processor->settingsChanged (state.values);
    if (whole)
        static_cast<HostedPlugin&> (*processor).setState (state.pluginState);
}

void DeviceNode::smoothValues (int numSamples) noexcept
{
    const float smoothing = dsp::smoothingFor (0.02, rate / numSamples);
    for (int i = 0; i < numValues; ++i)
    {
        auto& value = values[(size_t) i];
        const float target = isAutomated[(size_t) i] ? automated[(size_t) i] : targets[(size_t) i].load (std::memory_order_relaxed);
        value += smoothing * (target - value);
        if (isChoice[(size_t) i] || std::abs (target - value) < 1.0e-5f)   // a choice doesn't pass through its neighbours
            value = target;
    }
}

void DeviceNode::process (float* left, float* right, int numSamples, PlayContext context, NoteBuffer& notes) noexcept
{
    const bool wanted = isOn();
    if (! started)
    {
        started = true;
        wasOn = wanted;
        active = wanted ? 1.0f : 0.0f;
        currentTrim = trim;
        currentIn = gainIn;
        currentBlend = blend;
        currentWidth = width;
        for (int i = 0; i < numValues; ++i)
            values[(size_t) i] = isAutomated[(size_t) i] ? automated[(size_t) i] : targets[(size_t) i].load();
    }

    std::array<int, DeviceProcessor::kSteps> stepNow;
    for (size_t i = 0; i < stepNow.size(); ++i)
        stepNow[i] = steps[i].load (std::memory_order_relaxed);

    if (kind == DeviceKind::notes)
    {
        if (std::exchange (wasOn, wanted) != wanted)
        {
            processor->reset();
            notes.add ({ 0, -1, 0.0f });   // notes it had started must not hang
        }
        smoothValues (numSamples);
        if (wanted)
            processor->processNotes (notes, numSamples, values.data(), stepNow.data(), context);
        isAutomated.reset();
        return;
    }

    if (! wanted && active <= 0.0f)
    {
        isAutomated.reset();
        return;
    }
    if (wanted && active <= 0.0f)
        processor->reset();   // nothing old should ring out when it comes back

    const float fade = (float) (1.0 / (0.01 * rate));
    const double startBeat = context.beat;
    const auto key = context;
    float loudest = 0.0f;
    int nextNote = 0;

    for (int done = 0; done < numSamples;)
    {
        int count = whole ? juce::jmin (512, numSamples - done) : juce::jmin (DeviceProcessor::kMaxBlock, numSamples - done);
        if (kind == DeviceKind::instrument && ! whole)
        {
            for (; nextNote < notes.count && notes.events[(size_t) nextNote].offset <= done; ++nextNote)
                processor->note (notes.events[(size_t) nextNote].pitch, notes.events[(size_t) nextNote].velocity);
            if (nextNote < notes.count)
                count = juce::jmin (count, notes.events[(size_t) nextNote].offset - done);   // so notes start on the exact sample
        }
        smoothValues (count);

        float* l = left + done;
        float* r = right + done;
        std::array<float, 512> dryL, dryR;
        std::copy_n (l, count, dryL.data());
        std::copy_n (r, count, dryR.data());

        context.beat = startBeat + done / rate * context.bpm / 60.0;
        context.keyL = key.keyL != nullptr ? key.keyL + done : nullptr;
        context.keyR = key.keyR != nullptr ? key.keyR + done : nullptr;
        context.outsideOffset = key.outsideOffset + done;
        if (kind == DeviceKind::instrument)
        {
            std::fill_n (l, count, 0.0f);
            std::fill_n (r, count, 0.0f);
        }
        const float step = dsp::smoothingFor (0.02, rate / count);
        const auto follow = [step] (float& now, const std::atomic<float>& target)
        {
            const float to = target.load (std::memory_order_relaxed);
            now = std::abs (to - now) < 1.0e-4f ? to : now + step * (to - now);
        };
        follow (currentIn, gainIn);
        follow (currentBlend, blend);
        follow (currentWidth, width);
        if (kind == DeviceKind::effect && ! juce::exactlyEqual (currentIn, 1.0f))
            for (int n = 0; n < count; ++n)
            {
                l[n] *= currentIn;
                r[n] *= currentIn;
            }
        if (whole)
            processor->processWhole (l, r, count, done == 0 ? notes : NoteBuffer(), context);
        else
            processor->process (l, r, count, values.data(), stepNow.data(), context);

        if (kind == DeviceKind::instrument && ! juce::exactlyEqual (currentIn, 1.0f))    // nothing goes into one, so it's simply louder
            for (int n = 0; n < count; ++n)
            {
                l[n] *= currentIn;
                r[n] *= currentIn;
            }
        if (! juce::exactlyEqual (currentWidth, 1.0f))
            for (int n = 0; n < count; ++n)
            {
                const float mid = 0.5f * (l[n] + r[n]), side = 0.5f * (l[n] - r[n]) * currentWidth;
                l[n] = mid + side;
                r[n] = mid - side;
            }
        if (auto* line = dryLine.load (std::memory_order_acquire))
        {
            constexpr size_t mask = DryLine::kSize - 1;
            const auto late = (size_t) juce::jlimit (0, (int) mask, processor->latency());
            for (int n = 0; n < count; ++n, ++line->at)
            {
                line->left[line->at & mask] = dryL[(size_t) n];
                line->right[line->at & mask] = dryR[(size_t) n];
                l[n] = line->left[(line->at - late) & mask] * (1.0f - currentBlend) + l[n] * currentBlend;
                r[n] = line->right[(line->at - late) & mask] * (1.0f - currentBlend) + r[n] * currentBlend;
            }
        }

        currentTrim += dsp::smoothingFor (0.02, rate / count) * (trim.load (std::memory_order_relaxed) - currentTrim);
        bool broken = false;
        for (int n = 0; n < count; ++n)
        {
            active = juce::jlimit (0.0f, 1.0f, active + (wanted ? fade : -fade));
            const float wetL = l[n] * currentTrim, wetR = r[n] * currentTrim;
            const float size = juce::jmax (std::abs (wetL), std::abs (wetR));
            broken = broken || ! (size < 100.0f);
            loudest = juce::jmax (loudest, size);
            // An instrument adds to what's already on the track. An effect replaces it.
            const float dry = kind == DeviceKind::instrument ? 1.0f : 1.0f - active;
            l[n] = dryL[(size_t) n] * dry + wetL * active;
            r[n] = dryR[(size_t) n] * dry + wetR * active;
        }
        if (broken)   // never let a runaway filter reach the speakers
        {
            processor->reset();
            std::copy_n (dryL.data(), count, l);
            std::copy_n (dryR.data(), count, r);
            loudest = 0.0f;
        }
        for (int n = 0; n < count; ++n)
        {
            dryL[(size_t) n] = 0.5f * (dryL[(size_t) n] + dryR[(size_t) n]);
            dryR[(size_t) n] = 0.5f * (l[n] + r[n]);
        }
        scope.write (dryL.data(), dryR.data(), count);
        done += count;
    }
    isAutomated.reset();   // it's asked for again with every block

    float now = peak.load (std::memory_order_relaxed);
    while (loudest > now && ! peak.compare_exchange_weak (now, loudest, std::memory_order_relaxed)) {}
}

} // namespace root
