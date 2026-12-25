#include "Routing.h"
#include "engine/Outside.h"

namespace root
{

juce::StringArray getChannelNames (Context& c, bool inputs)
{
    juce::StringArray result;
    if (auto* device = c.devices.getCurrentAudioDevice())
    {
        const auto active = inputs ? device->getActiveInputChannels() : device->getActiveOutputChannels();
        const auto names = inputs ? device->getInputChannelNames() : device->getOutputChannelNames();
        for (int i = 0; i < names.size(); ++i)
            if (active[i])
                result.add (names[i]);
    }
    return result;
}

juce::String getPairName (int channel, bool input)
{
    if (channel >= Outside::kBridge)
        return "Bridge " + juce::String ((channel - Outside::kBridge) / 2 + 1);
    return (input ? "In " : "Out ") + juce::String (channel + 1) + "-" + juce::String (channel + 2);
}

juce::PopupMenu makePairMenu (Context& c, bool inputs, int chosen, std::function<void (int)> then)
{
    juce::PopupMenu menu, bridge;
    const auto names = getChannelNames (c, inputs);
    menu.addSectionHeader (inputs ? "From the audio interface" : "To the audio interface");
    for (int i = 0; i + 1 < names.size(); i += 2)
        menu.addItem (getPairName (i, inputs) + "    " + names[i], true, chosen == i, [then, i] { then (i); });
    if (names.size() < 2)
        menu.addItem (inputs ? "It has no pair of inputs" : "It has no pair of outputs", false, false, [] {});
    // One that was chosen on another computer still shows.
    if (chosen >= 0 && chosen < Outside::kInterface && chosen + 1 >= names.size())
        menu.addItem (getPairName (chosen, inputs) + "    not on this interface", false, true, [] {});
    for (int lane = 0; lane < Outside::kBridgeChannels / 2; ++lane)
    {
        const int channel = Outside::kBridge + lane * 2;
        const bool alive = inputs && c.engine.isBridgeAlive (lane);
        bridge.addItem (getPairName (channel, inputs) + (alive ? "    sending now" : ""), true, chosen == channel, [then, channel] { then (channel); });
    }
    menu.addSubMenu (inputs ? "From another program (Root Bridge)" : "To another program (Root Bridge)", bridge);
    return menu;
}

juce::PopupMenu makeVcaMenu (Context& c, int trackId)
{
    const auto& p = c.session.getProject();
    const auto* track = p.findTrack (trackId);
    juce::PopupMenu menu;
    if (track == nullptr)
        return menu;
    const auto choose = [&c, trackId] (int vca)
    {
        return [&c, trackId, vca] { c.session.edit ([=] (Project& project) { if (auto* t = project.findTrack (trackId)) t->vca = vca; }); };
    };
    menu.addItem ("None", true, track->vca == 0, choose (0));
    for (const auto& vca : p.vcas)
        menu.addItem (vca.name, true, track->vca == vca.id, choose (vca.id));
    menu.addSeparator();
    menu.addItem ("New VCA", ! c.session.isRecording(), false, [&c, trackId]
    {
        c.session.edit ([=] (Project& project)
        {
            const int id = project.addVca().id;
            if (auto* t = project.findTrack (trackId))
                t->vca = id;
        });
    });
    return menu;
}

juce::String getSidechainName (Context& c, int deviceId)
{
    const auto& p = c.session.getProject();
    const auto* device = p.findDeviceState (deviceId);
    const auto* track = device != nullptr ? p.findTrack (device->sidechain) : nullptr;
    return track != nullptr ? track->name : juce::String ("itself");
}

juce::PopupMenu makeSidechainMenu (Context& c, int deviceId)
{
    const auto& p = c.session.getProject();
    const auto* device = p.findDeviceState (deviceId);
    const int owner = p.findOwner (deviceId);
    juce::PopupMenu menu;
    if (device == nullptr)
        return menu;
    const auto choose = [&c, deviceId] (int track)
    {
        return [&c, deviceId, track] { c.session.edit ([=] (Project& project) { project.setSidechain (deviceId, track); }); };
    };
    menu.addSectionHeader ("Listen to");
    menu.addItem ("Itself", true, device->sidechain == 0, choose (0));
    for (const auto& track : p.tracks)
        if (track.id != owner)
        {
            juce::PopupMenu::Item item (track.name);
            item.colour = juce::Colour (track.colour).brighter (0.2f);
            item.isEnabled = p.canListen (track.id, owner);
            item.isTicked = device->sidechain == track.id;
            item.action = choose (track.id);
            menu.addItem (std::move (item));
        }
    return menu;
}

void addMixItems (Context& c, juce::PopupMenu& menu, int trackId)
{
    const auto& p = c.session.getProject();
    const auto* track = p.findTrack (trackId);
    if (track != nullptr)
    {
        menu.addSubMenu ("VCA fader", makeVcaMenu (c, trackId));
        menu.addItem ("Stays on when others are solo", true, track->soloSafe, [&c, trackId, on = ! track->soloSafe]
        {
            c.session.setSwitch (trackId, [on] (Track& t) { t.soloSafe = on; });
        });
    }
    const bool loop = p.loopOn && p.loopEnd > p.loopStart;
    const double start = loop ? p.loopStart : 0.0, end = loop ? p.loopEnd : p.getLength();
    menu.addItem (juce::String (track != nullptr ? "Print to a new track" : "Print the mix to a new track") + (loop ? "    just the loop" : ""),
                  end > start && ! c.session.isRecording(), false, [&c, trackId, start, end]
    {
        c.session.print (trackId, start, end);
        c.session.onMessage ("Printing. The new track appears when it's done, and you can keep working.");
    });
}

juce::PopupMenu makeMeterMenu (Context& c)
{
    juce::PopupMenu menu;
    const auto set = [&c] (bool ViewState::* field, bool on) { return [&c, field, on] { c.view.*field = on; c.view.sendChangeMessage(); }; };
    menu.addItem ("After the fader", true, ! c.view.metersBefore, set (&ViewState::metersBefore, false));
    menu.addItem ("Before the fader", true, c.view.metersBefore, set (&ViewState::metersBefore, true));
    menu.addSeparator();
    menu.addItem ("Show the average level (RMS) too", true, c.view.metersAverage, set (&ViewState::metersAverage, ! c.view.metersAverage));
    return menu;
}

} // namespace root
