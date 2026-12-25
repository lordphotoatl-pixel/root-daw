#include "RemoteDesk.h"
#include "Pages.h"

namespace root
{

namespace
{
struct Object
{
    juce::DynamicObject::Ptr object = new juce::DynamicObject();
    Object& set (const char* name, const juce::var& value)    { object->setProperty (name, value); return *this; }
    operator juce::var() const                                { return object.get(); }
};

/** The program whose page shows a machine. */
App programOf (const DeviceInfo& info)
{
    return info.module == "stomp" ? App::stomp : info.module == "echo" ? App::echo : App::kiln;
}

const DeviceInfo* infoOf (const DeviceState& device, App program, const char* look = nullptr)
{
    const auto* info = findDevice (device.type);
    return info != nullptr && programOf (*info) == program && (look == nullptr || info->look == look) ? info : nullptr;
}

const DeviceState* findMachine (const Track& track, const juce::String& type)
{
    for (const auto& device : track.devices)
        if (device.type == type)
            return &device;
    return nullptr;
}

/** The amp of a track, and its gain knob. */
std::pair<const DeviceState*, int> findAmp (const Track& track)
{
    for (const auto& device : track.devices)
        if (const auto* info = infoOf (device, App::stomp, "amp"))
            if (const int knob = info->findParam ("gain"); knob >= 0)
                return { &device, knob };
    return { nullptr, -1 };
}

constexpr const char* kPickTrack = "Pick a track in Root first.";
constexpr const char* kGone = "That isn't on the chosen track any more.";
}

RemoteDesk::RemoteDesk (Context context, const juce::File& file, Hooks h)
    : c (context), hooks (std::move (h)),
      remote (file, [this] (const juce::var& line, const Remote::Answer& answer)
      {
          if (const auto problem = obey (line); problem.isNotEmpty())
              answer (Object().set ("error", problem).set ("do", line["do"].toString().substring (0, 40)));
      })
{
    listening = remote.start();
    startTimerHz (15);
}

RemoteDesk::~RemoteDesk()    { letGo(); }

//==============================================================================
juce::var RemoteDesk::describe() const
{
    Object open;
    for (const auto app : { App::root, App::kiln, App::echo, App::stomp })
        open.set (juce::String (lookOf (app).name).toLowerCase().toRawUTF8(), hooks.isOpen (app));
    Object state;
    state.set ("open", open);
    for (const auto* part : { "song", "root", "echo", "kiln", "stomp" })
        state.set (part, {});
    if (! hooks.isSongOpen())
        return Object().set ("state", state);

    const auto& p = c.session.getProject();
    const auto beats = (juce::int64) std::floor (c.playheadSeconds() / p.secondsPerBeat() + 1.0e-6);
    const bool recording = c.session.isRecording();
    state.set ("song", Object().set ("name", p.name).set ("bpm", p.bpm).set ("bar", (int) (beats / p.beatsPerBar) + 1).set ("beat", (int) (beats % p.beatsPerBar) + 1)
                               .set ("playing", c.engine.isPlaying()).set ("recording", recording).set ("loop", p.loopOn));

    juce::Array<juce::var> tracks;
    for (const auto& track : p.tracks)
        if (tracks.size() < kMostTracks)
            tracks.add (Object().set ("id", track.id).set ("name", track.name).set ("colour", "#" + juce::Colour (track.colour).toDisplayString (false).toLowerCase())
                                .set ("volume", c.session.getControlNow (track.id, Control::volume())).set ("mute", track.mute).set ("solo", track.solo).set ("armed", track.armed));
    state.set ("root", Object().set ("tracks", tracks));

    const auto* track = chosen();
    juce::var its;
    if (track != nullptr)
        its = Object().set ("id", track->id).set ("name", track->name);
    const auto voice = [&] (const char* type, const char* param)
    {
        const auto* machine = track != nullptr ? findMachine (*track, type) : nullptr;
        return machine != nullptr ? c.session.getControlNow (track->id, Control::device (machine->id, findDevice (type)->findParam (param))) : 0.0f;
    };
    state.set ("echo", Object().set ("track", its).set ("takes", track != nullptr ? (int) track->takes.size() : 0).set ("recording", recording && track != nullptr && track->armed)
                               .set ("monitor", track != nullptr && track->monitor).set ("tune", voice ("echo.tune", "amount")).set ("space", voice ("echo.space", "room")));

    juce::Array<juce::var> chain, pedals;
    juce::var amp;
    if (track != nullptr)
    {
        for (const auto& device : track->devices)
            if (const auto* info = infoOf (device, App::kiln); info != nullptr && chain.size() < kMostMachines)
                chain.add (Object().set ("id", device.id).set ("name", info->name).set ("on", ! device.bypass).set ("amount", device.blend));
            else if (const auto* pedal = infoOf (device, App::stomp, "pedal"); pedal != nullptr && pedals.size() < kMostMachines)
                pedals.add (Object().set ("id", device.id).set ("name", pedal->name).set ("on", ! device.bypass));
        if (const auto [device, knob] = findAmp (*track); device != nullptr)
            amp = Object().set ("name", findDevice (device->type)->name).set ("gain", c.session.getControlNow (track->id, Control::device (device->id, knob)));
    }
    state.set ("kiln", Object().set ("track", its).set ("chain", chain));
    state.set ("stomp", Object().set ("track", its).set ("pedals", pedals).set ("amp", amp));
    return Object().set ("state", state);
}

juce::var RemoteDesk::describeLevels() const
{
    const auto master = c.session.getMasterLevels();
    Object tracks;
    int count = 0;
    for (const auto& track : c.session.getProject().tracks)
        if (count++ < kMostTracks)
        {
            const auto level = c.session.getLevels (track.id);
            tracks.set (juce::String (track.id).toRawUTF8(), juce::jmax (level.left, level.right));
        }
    return Object().set ("levels", Object().set ("input", c.session.getLevels (c.view.selectedTrack).input).set ("master", juce::jmax (master.left, master.right)).set ("tracks", tracks));
}

void RemoteDesk::timerCallback()
{
    if (held.isNotEmpty() && juce::Time::getMillisecondCounter() - heldAt > 600)
        letGo();
    followTake();
    if (! remote.hasClients())
        return;
    // Levels 15 times a second, the rest 7 or 8 times, and only when it's different.
    if (++ticks % 2 == 0)
        remote.sendState (describe());
    if (hooks.isSongOpen())
        remote.sendLevels (describeLevels());
}

//==============================================================================
void RemoteDesk::hold (const juce::String& what, const std::function<void()>& begin)
{
    heldAt = juce::Time::getMillisecondCounter();
    // If someone changed the song in the meantime, that has to stay a step of its own, and stay at all.
    if (held == what && heldRevision == c.session.getRevision())
        return;
    letGo();
    held = what;
    begin();
    heldRevision = c.session.getRevision();
}

void RemoteDesk::letGo()
{
    held.clear();
    if (std::exchange (heldControl, false))
        c.session.endControl();
}

juce::String RemoteDesk::turn (int trackId, const Control& control, float value)
{
    hold ("control " + juce::String (trackId) + " " + juce::String ((int) control.kind) + " " + juce::String (control.id) + " " + juce::String (control.index),
          [&] { c.session.beginControl (trackId, control); heldControl = true; });
    c.session.moveControl (trackId, control, control.getRange().clipValue (value));
    return {};
}

juce::String RemoteDesk::turnVoice (const char* type, const char* param, float value)
{
    const auto* track = chosen();
    if (track == nullptr)
        return kPickTrack;
    const int id = track->id, knob = findDevice (type)->findParam (param);
    if (const auto* machine = findMachine (*track, type))
        return turn (id, Control::device (machine->id, knob), value);
    if ((int) track->devices.size() >= Project::kMaxDevices)
        return "That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.";
    letGo();
    int added = 0;
    const int at = findPlaceInVoice (track->devices, type);
    c.session.edit ([&] (Project& p) { added = p.addDevice (id, type, at); });
    // Adding it and turning it are one step to undo.
    const auto control = Control::device (added, knob);
    hold ("control " + juce::String (id) + " " + juce::String ((int) control.kind) + " " + juce::String (added) + " " + juce::String (knob),
          [&] { c.session.beginControl (id, control, false); heldControl = true; });
    return turn (id, control, value);
}

bool RemoteDesk::isThere (int deviceId, App program) const
{
    const auto* track = chosen();
    return track != nullptr && std::any_of (track->devices.begin(), track->devices.end(), [&] (const DeviceState& d) { return d.id == deviceId && infoOf (d, program) != nullptr; });
}

/** Notices when a take has landed on its track, which can be a moment after stopping. */
void RemoteDesk::followTake()
{
    const bool recording = c.session.isRecording();
    if (recording && ! wasRecording)
    {
        takeRevision = -1;
        takesTrack = 0;
        const auto* track = chosen();
        for (const auto& t : c.session.getProject().tracks)
            if (t.armed && (takesTrack == 0 || (track != nullptr && t.id == track->id)))
            {
                takesTrack = t.id;
                takesBefore = (int) t.takes.size();
            }
    }
    wasRecording = recording;
    if (! recording && takesTrack != 0 && takeRevision < 0)
        if (const auto* track = c.session.getProject().findTrack (takesTrack); track != nullptr && (int) track->takes.size() > takesBefore)
            takeRevision = c.session.getRevision();
}

juce::String RemoteDesk::obey (const juce::var& order)
{
    const auto problem = carryOut (order);
    heldRevision = c.session.getRevision();
    return problem;
}

juce::String RemoteDesk::carryOut (const juce::var& order)
{
    const auto what = order["do"].toString();
    const auto is = [&] (const char* name) { return what == name; };
    const auto& value = order["value"];
    const bool on = (bool) value;
    const int id = (int) order["id"];
    const auto number = (float) (double) value;
    if (! std::isfinite (number))
        return "That isn't a number.";

    if (is ("show"))
    {
        for (const auto app : { App::root, App::kiln, App::echo, App::stomp })
            if (value.toString().equalsIgnoreCase (lookOf (app).name))
            {
                hooks.show (app);
                return {};
            }
        return "Root has no program with that name.";
    }
    if (! hooks.isSongOpen())
        return "Open a song in Root first.";

    followTake();
    if (is ("stop") || is ("echo.stop"))
    {
        c.session.stopTransport();
        followTake();
        return {};
    }
    if (is ("play"))
        return c.engine.isPlaying() ? juce::String() : hooks.play();
    if (is ("record") || is ("echo.record"))
    {
        if (c.session.isRecording())
            return {};
        letGo();
        const auto& tracks = c.session.getProject().tracks;
        if (is ("echo.record") && std::none_of (tracks.begin(), tracks.end(), [] (const Track& t) { return t.armed; }))
        {
            const auto* track = chosen();
            if (track == nullptr || track->isGroup)
                return kPickTrack;
            const int armed = track->id;
            c.session.setSwitch (armed, [] (Track& t) { t.armed = true; });
            const auto problem = hooks.record();
            if (problem.isNotEmpty())
                c.session.setSwitch (armed, [] (Track& t) { t.armed = false; });
            followTake();
            return problem;
        }
        const auto problem = hooks.record();
        followTake();
        return problem;
    }
    if (is ("tempo"))
    {
        if (c.session.isRecording())
            return "Stop recording first.";
        if (number < 20.0f || number > 400.0f)
            return "The tempo goes from 20 to 400.";
        hold (what, [&] { c.session.beginGesture(); beforeTempo = c.session.getProject(); });
        // Always from where it began, as when it's dragged in Root.
        c.session.adjust ([&] (Project& p)
        {
            p.tracks = beforeTempo.tracks; p.loopStart = beforeTempo.loopStart; p.loopEnd = beforeTempo.loopEnd; p.markers = beforeTempo.markers;
            p.masterAutomation = beforeTempo.masterAutomation; p.bpm = beforeTempo.bpm;
            p.setTempo ((double) value);
        });
        return {};
    }

    if (what.startsWith ("track."))
    {
        const auto* track = c.session.getProject().findTrack (id);
        if (track == nullptr)
            return "That track isn't in the song any more.";
        if (is ("track.volume"))
            return turn (id, Control::volume(), number);
        if (is ("track.select"))
            c.view.select (id, 0);
        else if (is ("track.mute"))
            c.session.setSwitch (id, [on] (Track& t) { t.mute = on; });
        else if (is ("track.solo"))
            c.session.setSwitch (id, [on] (Track& t) { t.solo = on; });
        else if (is ("track.arm"))
        {
            if (c.session.isRecording())
                return "Stop recording first.";
            if (track->isGroup)
                return "A group has nothing to record.";
            c.session.setSwitch (id, [on] (Track& t) { t.armed = on; });
        }
        else
            return "Root doesn't know how to do that.";
        return {};
    }

    if (is ("echo.monitor"))
    {
        const auto* track = chosen();
        if (track == nullptr)
            return kPickTrack;
        c.session.setSwitch (track->id, [on] (Track& t) { t.monitor = on; });
        return {};
    }
    if (is ("echo.tune"))
        return turnVoice ("echo.tune", "amount", number);
    if (is ("echo.space"))
        return turnVoice ("echo.space", "room", number);
    if (is ("echo.undoTake"))
    {
        if (c.session.isRecording())
            return "Stop recording first.";
        if (takeRevision < 0)
            return "There's no new take to undo.";
        if (takeRevision != c.session.getRevision())
            return "The song has changed since that take. Undo it in Root.";
        letGo();
        takeRevision = -1;
        takesTrack = 0;
        c.session.undo();
        return {};
    }
    if (is ("kiln.on") || is ("stomp.on"))
    {
        letGo();
        if (! isThere (id, is ("kiln.on") ? App::kiln : App::stomp))
            return kGone;
        if (c.session.getProject().findDeviceState (id)->bypass == on)
            c.session.edit ([&] (Project& p) { p.findDeviceState (id)->bypass = ! on; });
        return {};
    }
    if (is ("kiln.amount"))
    {
        if (! isThere (id, App::kiln))
            return kGone;
        hold ("amount " + juce::String (id), [&] { c.session.beginGesture(); });
        c.session.adjust ([&] (Project& p) { p.findDeviceState (id)->blend = juce::jlimit (0.0f, 1.0f, number); });
        return {};
    }
    if (is ("stomp.gain"))
    {
        const auto* track = chosen();
        if (track == nullptr)
            return kPickTrack;
        const auto [device, knob] = findAmp (*track);
        return device != nullptr ? turn (track->id, Control::device (device->id, knob), number) : juce::String ("There's no amp on this track.");
    }
    return "Root doesn't know how to do that.";
}

} // namespace root
