#include "Testing.h"
#include "ui/RemoteDesk.h"

using namespace root;

namespace
{
void letRun (int milliseconds)    { juce::MessageManager::getInstance()->runDispatchLoopUntil (milliseconds); }

/** Another program, as Soul is. */
struct Caller
{
    explicit Caller (const juce::File& file)
    {
        about = juce::JSON::parse (file);
        connected = socket.connect ("127.0.0.1", (int) about["port"], 1000);
    }
    void send (const juce::String& line)    { const auto out = (line + "\n").toStdString(); socket.write (out.data(), (int) out.size()); }
    void hello()                            { send ("{\"hello\":\"soul\",\"v\":1,\"token\":\"" + about["token"].toString() + "\"}"); }
    void order (const juce::String& what, const juce::var& value = {}, int id = 0)
    {
        auto* object = new juce::DynamicObject();
        const juce::var line (object);
        object->setProperty ("do", what);
        object->setProperty ("id", id);
        object->setProperty ("value", value);
        send (juce::JSON::toString (line, true));
    }
    /** Takes in what has come, and tells whether the line is still open. */
    bool listen (int milliseconds = 300)
    {
        for (const auto end = juce::Time::getMillisecondCounter() + (juce::uint32) milliseconds; juce::Time::getMillisecondCounter() < end;)
        {
            letRun (5);
            char block[8192];
            while (socket.waitUntilReady (true, 0) == 1)
            {
                const int size = socket.read (block, sizeof (block), false);
                if (size <= 0)
                    return false;
                text.append (block, (size_t) size);
            }
            for (size_t at; (at = text.find ('\n')) != std::string::npos; text.erase (0, at + 1))
            {
                const auto line = juce::JSON::parse (juce::String::fromUTF8 (text.data(), (int) at));
                CHECK (line.isObject());
                if (line.hasProperty ("state"))     { state = line["state"]; ++states; }
                if (line.hasProperty ("levels"))    { levels = line["levels"]; ++numLevels; }
                if (line.hasProperty ("error"))     error = line["error"].toString();
            }
        }
        return true;
    }
    /** Asks for something and gives back what was in the way. */
    juce::String ask (const juce::String& what, const juce::var& value = {}, int id = 0)
    {
        error.clear();
        order (what, value, id);
        CHECK (listen());
        return error;
    }

    juce::StreamingSocket socket;
    juce::var about, state, levels;
    juce::String error;
    std::string text;
    int states = 0, numLevels = 0;
    bool connected = false;
};
}

static void testRemoteLine (const juce::File& folder)
{
    const auto file = folder.getChildFile ("line").getChildFile ("remote.json");
    int heard = 0;
    auto remote = std::make_unique<Remote> (file, [&] (const juce::var& line, const Remote::Answer& answer) { ++heard; answer (line); });
    CHECK (remote->start());
    const auto about = juce::JSON::parse (file);
    const auto token = about["token"].toString();
    CHECK ((int) about["v"] == 1 && (int) about["port"] > 1023 && token.length() == 32 && token.containsOnly ("0123456789abcdef") && (int) about["pid"] > 0);
   #if ! JUCE_WINDOWS
    juce::ChildProcess look;
    look.start (juce::StringArray { "ls", "-l", file.getFullPathName() });
    CHECK (look.readAllProcessOutput().startsWith ("-rw-------"));
   #endif

    juce::DynamicObject::Ptr secret = new juce::DynamicObject();
    secret->setProperty ("state", "first");
    remote->sendState (juce::var (secret.get()));

    // Whoever doesn't know the secret is told nothing and heard no further.
    const auto turnedAway = [&] (const juce::String& first)
    {
        Caller caller (file);
        CHECK (caller.connected);
        caller.send (first);
        caller.order ("play");
        CHECK (! caller.listen (400) && caller.states == 0 && caller.text.empty());
    };
    turnedAway ("{\"hello\":\"soul\",\"v\":1,\"token\":\"" + juce::String::repeatedString ("0", 32) + "\"}");
    turnedAway ("{\"hello\":\"soul\",\"v\":1,\"token\":\"\"}");
    turnedAway ("{\"hello\":\"soul\",\"v\":1,\"token\":\"" + token.dropLastCharacters (1) + "\"}");
    turnedAway ("{\"hello\":\"soul\",\"v\":1}");
    turnedAway ("{\"hello\":\"soul\",\"v\":2,\"token\":\"" + token + "\"}");
    turnedAway ("{\"do\":\"record\"}");
    turnedAway ("POST / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n{\"do\":\"record\"}");      // what a web page could send
    turnedAway (juce::String::repeatedString ("x", 5000));
    CHECK (heard == 0 && ! remote->hasClients());
    {
        Caller silent (file);
        CHECK (silent.listen (200) && ! silent.listen (3500));
    }

    Caller one (file), two (file);
    one.hello();
    two.hello();
    CHECK (one.listen() && two.listen() && one.state == "first" && two.state == "first" && remote->hasClients());
    one.send ("not json");
    one.send ("{\"error\":\"back to me\"}");
    CHECK (one.listen() && two.listen() && heard == 1 && one.error == "back to me" && two.error.isEmpty());
    remote->sendState (juce::var (secret.get()));                                       // the same again isn't sent
    CHECK (one.listen() && one.states == 1);
    // One that leaves doesn't bother the other.
    two.socket.close();
    secret->setProperty ("state", "second");
    remote->sendState (juce::var (secret.get()));
    CHECK (one.listen() && one.state == "second");
    one.send ("{\"long\":\"" + juce::String::repeatedString ("x", 70000) + "\"}");
    CHECK (! one.listen (500) && heard == 1);

    // One that never reads what it's sent can't hold Root up, nor keep it from closing.
    Caller deaf (file);
    deaf.hello();
    letRun (100);
    secret->setProperty ("state", juce::String::repeatedString ("y", 60000));
    const auto began = juce::Time::getMillisecondCounter();
    for (int i = 0; i < 200; ++i)
    {
        secret->setProperty ("n", i);
        remote->sendState (juce::var (secret.get()));
        letRun (2);
    }
    remote.reset();
    CHECK (juce::Time::getMillisecondCounter() - began < 5000);
    CHECK (! file.existsAsFile());

    // A Root that leaves doesn't take away the file of one that came after it.
    auto older = std::make_unique<Remote> (file, [] (const juce::var&, const Remote::Answer&) {});
    CHECK (older->start());
    Remote newer (file, [] (const juce::var&, const Remote::Answer&) {});
    CHECK (newer.start());
    older.reset();
    CHECK (file.existsAsFile());
}

void testRemote (const juce::File& folder)
{
    testRemoteLine (folder);

    Engine engine;
    engine.prepare (48000.0, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Far away").wasOk());
    ViewState view;
    juce::AudioDeviceManager devices;
    int voice = 0, guitar = 0, effect = 0, pedal = 0, amp = 0;
    session.edit ([&] (Project& p)
    {
        voice = p.tracks[0].id;
        guitar = p.addTrack ("Guitar").id;
        effect = p.addDevice (guitar, std::find_if (deviceCatalogue().begin(), deviceCatalogue().end(), [] (const DeviceInfo& i) { return i.module == "kiln" && i.kind == DeviceKind::effect; })->id);
        pedal = p.addDevice (guitar, std::find_if (deviceCatalogue().begin(), deviceCatalogue().end(), [] (const DeviceInfo& i) { return i.look == "pedal"; })->id);
        amp = p.addDevice (guitar, std::find_if (deviceCatalogue().begin(), deviceCatalogue().end(), [] (const DeviceInfo& i) { return i.look == "amp" && i.findParam ("gain") >= 0; })->id);
    });
    view.select (voice, 0);

    bool songOpen = true;
    juce::String problem, shown;
    std::set<App> open { App::root, App::echo };
    RemoteDesk::Hooks hooks;
    hooks.isSongOpen = [&] { return songOpen; };
    hooks.isOpen = [&] (App app) { return open.contains (app); };
    hooks.play = [&] { if (problem.isEmpty()) engine.play(); return problem; };
    hooks.record = [&] { return problem.isNotEmpty() ? problem : session.startRecording (0).getErrorMessage(); };
    hooks.show = [&] (App app) { shown = lookOf (app).name; };
    const auto file = folder.getChildFile ("remote.json");
    RemoteDesk desk ({ engine, session, view, devices }, file, std::move (hooks));
    CHECK (desk.isListening());
    FakeDevice device (engine, 480, 0);

    Caller soul (file);
    soul.hello();
    CHECK (soul.listen (500));
    CHECK ((bool) soul.state["open"]["root"] && (bool) soul.state["open"]["echo"] && ! (bool) soul.state["open"]["kiln"] && ! (bool) soul.state["open"]["stomp"]);
    CHECK (soul.state["song"]["name"] == "Far away" && (int) soul.state["song"]["bar"] == 1 && (int) soul.state["song"]["beat"] == 1);
    CHECK (soul.state["root"]["tracks"].size() == 2 && soul.state["root"]["tracks"][1]["name"] == "Guitar" && soul.state["root"]["tracks"][1]["colour"].toString().length() == 7);
    CHECK ((int) soul.state["echo"]["track"]["id"] == voice && soul.numLevels > 2);
    const int before = soul.states;
    CHECK (soul.listen (500) && soul.states == before);                                 // nothing's changed, so nothing's said
    open = { App::root, App::kiln, App::stomp };
    CHECK (soul.listen() && ! (bool) soul.state["open"]["echo"] && (bool) soul.state["open"]["kiln"] && (bool) soul.state["open"]["stomp"]);

    // Playing, stopping and where the song is
    CHECK (soul.ask ("play").isEmpty() && engine.isPlaying());
    device.run (125);                                                                   // two and a half beats at 120
    CHECK (soul.ask ("play").isEmpty() && engine.isPlaying());                          // it doesn't stop it again
    CHECK ((bool) soul.state["song"]["playing"] && (int) soul.state["song"]["beat"] == 3);
    CHECK (soul.ask ("stop").isEmpty() && ! engine.isPlaying());
    CHECK (soul.ask ("stop").isEmpty() && ! engine.isPlaying());
    problem = "No sound card.";
    CHECK (soul.ask ("play") == problem && ! engine.isPlaying());
    CHECK (soul.ask ("echo.record") == problem && ! session.getProject().findTrack (voice)->armed);
    problem.clear();
    CHECK (soul.ask ("show", "Kiln").isEmpty() && shown == "Kiln" && soul.ask ("show", "calc.exe").isNotEmpty());

    // Sliders: a whole drag is one step, and what someone does in between isn't lost
    CHECK (soul.ask ("track.volume", -12.0, guitar).isEmpty());
    for (int i = 0; i < 10; ++i)
        soul.order ("track.volume", -20.0 + i, guitar);
    CHECK (soul.listen (100) && near (session.getProject().findTrack (guitar)->gainDb, -11.0, 1e-4));
    CHECK (session.undo() && near (session.getProject().findTrack (guitar)->gainDb, 0.0, 1e-4));
    CHECK (session.redo());
    soul.ask ("track.volume", 99.0, guitar);
    CHECK (near (session.getProject().findTrack (guitar)->gainDb, 6.0, 1e-4));
    soul.order ("tempo", 100.0);
    soul.listen (60);
    session.edit ([&] (Project& p) { p.findTrack (guitar)->name = "Strings"; });
    CHECK (soul.ask ("tempo", 90.0).isEmpty() && near (session.getProject().bpm, 90.0, 1e-6) && session.getProject().findTrack (guitar)->name == "Strings");
    CHECK (soul.ask ("tempo", 0.0).isNotEmpty() && soul.ask ("tempo", 1.0e9).isNotEmpty() && near (session.getProject().bpm, 90.0, 1e-6));

    // Switches
    CHECK (soul.ask ("track.mute", true, guitar).isEmpty() && session.getProject().findTrack (guitar)->mute && (bool) soul.state["root"]["tracks"][1]["mute"]);
    CHECK (soul.ask ("track.mute", false, guitar).isEmpty() && ! session.getProject().findTrack (guitar)->mute);
    CHECK (soul.ask ("track.solo", true, guitar).isEmpty() && session.getProject().findTrack (guitar)->solo);
    CHECK (soul.ask ("track.solo", false, guitar).isEmpty() && soul.ask ("track.mute", true, 9999).isNotEmpty() && soul.ask ("track.fly", true, guitar).isNotEmpty());

    // Echo's sliders bring their machine along, as one step
    CHECK (soul.ask ("echo.space", 0.4).isEmpty() && soul.ask ("echo.tune", 0.7).isEmpty());
    const auto& chain = session.getProject().findTrack (voice)->devices;
    CHECK (chain.size() == 2 && chain[0].type == "echo.tune" && chain[1].type == "echo.space");
    CHECK (near ((double) soul.state["echo"]["tune"], 0.7, 0.001) && near ((double) soul.state["echo"]["space"], 0.4, 0.001));
    CHECK (session.undo() && session.getProject().findTrack (voice)->devices.size() == 1);
    CHECK (soul.ask ("echo.monitor", true).isEmpty() && session.getProject().findTrack (voice)->monitor && soul.ask ("echo.monitor", false).isEmpty());

    // Recording from Echo: arms the chosen track by itself, and the take can be thrown away
    CHECK (soul.ask ("echo.undoTake").isNotEmpty());
    CHECK (soul.ask ("echo.record").isEmpty() && session.isRecording() && session.getProject().findTrack (voice)->armed);
    device.run (100);
    CHECK (soul.listen() && (bool) soul.state["echo"]["recording"] && (bool) soul.state["song"]["recording"]);
    CHECK (soul.ask ("echo.undoTake").isNotEmpty() && soul.ask ("tempo", 100.0).isNotEmpty() && soul.ask ("track.arm", false, voice).isNotEmpty() && session.isRecording());
    CHECK (soul.ask ("echo.record").isEmpty() && session.isRecording());                // it only starts
    device.run (20);
    CHECK (soul.ask ("echo.stop").isEmpty() && ! session.isRecording());
    device.run (4);
    for (int i = 0; i < 50 && session.getProject().findTrack (voice)->clips.empty(); ++i)
        letRun (20);
    CHECK (session.getProject().findTrack (voice)->clips.size() == 1);
    CHECK (soul.listen (600) && (int) soul.state["echo"]["takes"] == 1);
    CHECK (soul.ask ("echo.undoTake").isEmpty() && session.getProject().findTrack (voice)->clips.empty());
    for (int i = 0; i < 20 && (int) soul.state["echo"]["takes"] != 0; ++i)
        soul.listen (100);    // a busy computer takes a moment longer to say so
    CHECK ((int) soul.state["echo"]["takes"] == 0);
    CHECK (soul.ask ("echo.undoTake").isNotEmpty());

    // Kiln and Stomp show the chosen track's machines, and only those can be reached
    CHECK (soul.ask ("kiln.on", false, effect).isNotEmpty());
    CHECK (soul.ask ("track.select", {}, guitar).isEmpty() && view.selectedTrack == guitar);
    CHECK (soul.state["kiln"]["chain"].size() == 1 && (int) soul.state["kiln"]["chain"][0]["id"] == effect && (bool) soul.state["kiln"]["chain"][0]["on"]);
    CHECK (soul.state["stomp"]["pedals"].size() == 1 && (int) soul.state["stomp"]["pedals"][0]["id"] == pedal && soul.state["stomp"]["amp"]["name"].toString().isNotEmpty());
    const auto its = [&] (int id) { return *session.getProject().findDeviceState (id); };
    CHECK (soul.ask ("kiln.on", false, effect).isEmpty() && its (effect).bypass && ! (bool) soul.state["kiln"]["chain"][0]["on"]);
    CHECK (soul.ask ("kiln.on", true, effect).isEmpty() && ! its (effect).bypass);
    CHECK (soul.ask ("kiln.amount", 0.25, effect).isEmpty() && near (its (effect).blend, 0.25, 1e-6) && soul.ask ("kiln.amount", 0.25, pedal).isNotEmpty());
    CHECK (soul.ask ("stomp.on", false, pedal).isEmpty() && its (pedal).bypass && soul.ask ("stomp.on", false, effect).isNotEmpty());
    CHECK (soul.ask ("stomp.gain", 0.8).isEmpty());
    for (int i = 0; i < 20 && ! near ((double) soul.state["stomp"]["amp"]["gain"], 0.8, 0.001); ++i)
        soul.listen (100);    // a busy computer takes a moment longer to say so
    CHECK (near ((double) soul.state["stomp"]["amp"]["gain"], 0.8, 0.001));
    juce::ignoreUnused (amp);

    // Nonsense
    CHECK (soul.ask ({}).isNotEmpty() && soul.ask ("format", "c:").isNotEmpty() && soul.ask ("track.volume", "loud", 9999).isNotEmpty());

    songOpen = false;
    CHECK (soul.listen() && soul.state["song"].isVoid() && soul.state["root"].isVoid() && (bool) soul.state["open"]["root"]);
    CHECK (soul.ask ("play").isNotEmpty() && ! engine.isPlaying());
}
