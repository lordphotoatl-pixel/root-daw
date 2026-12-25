#include "Midi.h"

namespace soul
{

static juce::var message (const juce::Identifier& name, const juce::var& value)
{
    auto* o = new juce::DynamicObject();
    o->setProperty ("t", "midi");
    o->setProperty (name, value);
    return o;
}

MidiKeys::~MidiKeys()
{
    cancelPendingUpdate();
    changes.reset();
    open.clear();
}

juce::var MidiKeys::toPage (const juce::MidiMessage& m)
{
    const auto* d = m.getRawData();
    const auto kind = d[0] & 0xf0;
    if (m.getRawDataSize() != 3 || (kind != 0x80 && kind != 0x90 && kind != 0xb0 && kind != 0xe0))
        return {};
    juce::Array<juce::var> one { (int) d[0], (int) d[1], (int) d[2] }, all;
    all.add (juce::var (one));
    return message ("e", all);
}

void MidiKeys::handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage& m)
{
    if (const auto v = toPage (m); wanted && ! v.isVoid())
        say (v);
}

void MidiKeys::handleAsyncUpdate()
{
    if (! wanted)
    {
        changes.reset();
        open.clear();
        return;
    }
    if (! changes)
        changes.emplace (juce::MidiDeviceListConnection::make ([this] { triggerAsyncUpdate(); }));

    const auto here = juce::MidiInput::getAvailableDevices();
    std::erase_if (open, [&] (const auto& one) { return std::none_of (here.begin(), here.end(), [&] (const auto& d) { return d.identifier == one.first; }); });
    juce::Array<juce::var> names;
    for (const auto& d : here)
    {
        auto& one = open[d.identifier];
        if (one == nullptr)
            if (one = juce::MidiInput::openDevice (d.identifier, this); one != nullptr)
                one->start();
        if (one != nullptr)
            names.add (d.name);
        else
            open.erase (d.identifier);      // another program has it
    }
    say (message ("names", names));
}

} // namespace soul
