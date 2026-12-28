#include "Testing.h"
#include "devices/Plugins.h"
#include "devices/RemotePlugin.h"
#include "engine/Presets.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #undef near
 #undef far
#endif

using namespace root;

static constexpr double kRate = 48000.0;

static void setMood (const char* mood)
{
   #if JUCE_WINDOWS
    _putenv_s ("ROOT_TEST_PLUGIN_MOOD", mood);
   #else
    setenv ("ROOT_TEST_PLUGIN_MOOD", mood, 1);
   #endif
}

static void waitForScan()
{
    auto& store = PluginStore::get();
    for (int i = 0; i < 3000 && store.isScanning(); ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil (10);
    juce::MessageManager::getInstance()->runDispatchLoopUntil (100);
}

#if JUCE_WINDOWS
/** Opens a plugin's own window and checks that what the plugin draws really is inside it. */
static void testPluginWindow (juce::AudioPluginInstance& instance)
{
    CHECK (instance.hasEditor());
    std::unique_ptr<juce::AudioProcessorEditor> editor (instance.createEditorAndMakeActive());
    CHECK (editor != nullptr && editor->getWidth() > 50 && editor->getHeight() > 50);
    if (editor == nullptr)
        return;
    juce::DocumentWindow window ("Plugin", juce::Colours::black, juce::DocumentWindow::closeButton);
    window.setUsingNativeTitleBar (true);
    window.setContentNonOwned (editor.get(), true);
    window.centreWithSize (window.getWidth(), window.getHeight());
    window.setVisible (true);
    juce::MessageManager::getInstance()->runDispatchLoopUntil (500);

    // Root's window holds a frame for the plugin, and the plugin puts its own window in that.
    const auto top = (HWND) window.getWindowHandle();
    std::vector<HWND> inside;
    EnumChildWindows (top, [] (HWND child, LPARAM list) -> BOOL { reinterpret_cast<std::vector<HWND>*> (list)->push_back (child); return TRUE; }, reinterpret_cast<LPARAM> (&inside));
    bool found = false;
    for (const auto child : inside)
    {
        RECT size {};
        GetClientRect (child, &size);
        found = found || (GetParent (child) != top && IsWindowVisible (child) && size.right > 50 && size.bottom > 50);
    }
    CHECK (inside.size() >= 2 && found);
    window.clearContentComponent();
}
#endif

/** A folder with the test plugin in it. */
static juce::File copyPlugin (const juce::File& folder)
{
    // JUCE names the plugin inside the bundle. Its folder is the one that ends in .vst3.
    juce::File bundle (ROOT_TEST_PLUGIN);
    while (bundle.getParentDirectory() != bundle && ! (bundle.isDirectory() && bundle.hasFileExtension ("vst3")))
        bundle = bundle.getParentDirectory();
    CHECK (bundle.hasFileExtension ("vst3"));
    const auto plugins = folder.getChildFile ("Plugins");
    CHECK (bundle.copyDirectoryTo (plugins.getChildFile (bundle.getFileName())));
    return plugins;
}

/** Plays and pumps until something's true, for up to ten seconds. */
static bool waitUntil (Session& session, FakeDevice& audio, const std::function<bool()>& happened)
{
    for (int i = 0; i < 1000 && ! happened(); ++i)
    {
        audio.run (1);
        session.pump();
        juce::Thread::sleep (10);
    }
    return happened();
}

/** Plugins in processes of their own: the same sound, and no harm done when they break. */
void testSeparatePlugins (const juce::File& parent)
{
    const auto folder = parent.getChildFile ("Separate");
    folder.createDirectory();
    auto& store = PluginStore::get();
    store.open (folder.getChildFile ("plugins.xml"));
    store.setExtraFolders ({ copyPlugin (folder).getFullPathName() });
    store.scan (false);
    waitForScan();
    const DeviceInfo* info = nullptr;
    for (const auto* one : store.getAll())
        info = one->name == "Root Test Plugin" ? one : info;
    CHECK (info != nullptr && info->takesKey);
    if (info == nullptr)
        return;
    const auto type = info->id;
    const auto knobOf = [&] (const char* label) { int at = 0; while (info->params[(size_t) at].label != label) ++at; return at; };
    RemotePlugin::patience = 2000.0;

    Engine engine;
    engine.prepare (kRate, 0);
    Session session (engine);
    juce::StringArray messages;
    session.onMessage = [&] (const juce::String& text) { messages.add (text); };
    CHECK (session.createProject (folder, "Song").wasOk());
    FakeDevice audio (engine, 480);
    int id = 0, track = session.getProject().tracks[0].id;
    session.edit ([&] (Project& p) { id = p.addDevice (track, type); });
    CHECK (session.getProject().findDeviceState (id)->separate);
    const auto plugin = [&] { return dynamic_cast<HostedPlugin*> (session.getDevice (id)->getProcessor()); };
    CHECK (plugin() != nullptr && plugin()->getInstance() == nullptr && plugin()->isHere());
    CHECK (waitUntil (session, audio, [&] { return plugin()->isReady() && session.getDeviceLatency (id) == 100; }));

    // Notes go in and sound comes out, and what it's set to is saved and comes back.
    session.edit ([&] (Project& p) { p.findClip (p.addNoteClip (track, 0.0, 20.0))->notes.push_back ({ 0.0, 40.0, 60, 1.0f }); });
    engine.play();
    const auto isAt = [&] (double level) { return waitUntil (session, audio, [&] { return near (session.getMasterLevels().left, level, 0.004); }); };
    CHECK (isAt (0.25));
    session.edit ([&] (Project& p) { p.addLane (track, Control::device (id, knobOf ("Gain")))->points = { { 0.0, 0.5f } }; });
    CHECK (isAt (0.125));
    session.capturePlugins();
    const auto half = session.getProject().findDeviceState (id)->pluginState;
    CHECK (half.isNotEmpty());
    session.edit ([&] (Project& p) { p.findTrack (track)->automation.clear(); });
    session.edit ([&] (Project& p) { p.findDeviceState (id)->pluginState = {}; });
    CHECK (isAt (0.25));
    session.edit ([&] (Project& p) { p.findDeviceState (id)->pluginState = half; });
    CHECK (isAt (0.125));

    // It crashes: Root says so and plays on, and it can be started again as it was.
    const auto breakIt = [&] (float how) { session.edit ([&] (Project& p) { p.addLane (track, Control::device (id, knobOf ("Trouble")))->points = { { 0.0, how } }; }); };
    CHECK (! session.hasCrashed (id) && messages.isEmpty());
    breakIt (0.5f);
    CHECK (waitUntil (session, audio, [&] { return session.hasCrashed (id); }));
    CHECK (messages.size() == 1 && messages[0].startsWith ("Root Test Plugin stopped working"));
    CHECK (isAt (0.0) && session.getDeviceLatency (id) == 0 && engine.isPlaying());
    session.capturePlugins();
    CHECK (session.getProject().findDeviceState (id)->pluginState == half);
    CHECK (session.save().wasOk());
    session.edit ([&] (Project& p) { p.findTrack (track)->automation.clear(); });
    session.restartPlugin (id);
    CHECK (waitUntil (session, audio, [&] { return plugin()->isReady() && ! session.hasCrashed (id); }));
    session.stopTransport();
    audio.run (4);
    engine.seek (0);
    engine.play();
    CHECK (isAt (0.125));

    // It hangs: a block is waited for once, then left behind.
    RemotePlugin::patience = 0.0;
    breakIt (1.0f);
    audio.run (4);
    const auto began = juce::Time::getMillisecondCounterHiRes();
    audio.run (100);
    CHECK (juce::Time::getMillisecondCounterHiRes() - began < 1000.0);
    CHECK (! session.hasCrashed (id));
    RemotePlugin::patience = 2000.0;
    session.stopTransport();

    // The sidechain reaches it, both ways of running it, and an export sounds the same.
    juce::String error;
    AudioPool pool;
    Project p;
    const auto source = folder.getChildFile ("half.wav");
    juce::AudioBuffer<float> steady (1, 48000);
    for (int n = 0; n < 48000; ++n)
        steady.setSample (0, n, n < 24000 ? 0.0f : 0.5f);
    writeWav (source, steady, kRate);
    CHECK (pool.loadFile (source, kRate, error) != nullptr);
    pool.put (pool.loadFile (source, kRate, error));
    Clip clip;
    clip.file = source;
    clip.length = 1.0;
    const int kick = p.addTrack().id, keyed = p.addTrack().id;
    p.placeClip (*p.findTrack (kick), clip);
    p.findTrack (kick)->gainDb = -100.0f;
    const int listener = p.addDevice (keyed, type);
    CHECK (p.setSidechain (listener, kick));
    for (const bool separate : { false, true })
    {
        p.findDeviceState (listener)->separate = separate;
        const auto file = folder.getChildFile ("keyed.wav");
        CHECK (exportMix (buildMix (p, pool, kRate), kRate, { file, 0.0, 1.0 }, [] (double) { return true; }).result.wasOk());
        const auto heard = pool.loadFile (file, kRate, error);
        // The plugin says it's 100 late, and lets the sidechain through at once, so that comes out 100 early.
        CHECK (heard != nullptr && heard->buffer.getMagnitude (0, 23890) < 0.001f && near (heard->buffer.getSample (0, 23910), 0.5, 0.001));
    }

    store.setExtraFolders ({});
    store.scan (false);
    waitForScan();
}

/** A plugin that only does mono runs as a pair on a stereo track. */
void testMonoPlugins (const juce::File& parent)
{
    const auto folder = parent.getChildFile ("Mono");
    folder.createDirectory();
    setMood ("mono");
    auto& store = PluginStore::get();
    store.open (folder.getChildFile ("plugins.xml"));
    store.setExtraFolders ({ copyPlugin (folder).getFullPathName() });
    store.scan (false);
    waitForScan();
    const DeviceInfo* info = nullptr;
    for (const auto* one : store.getAll())
        info = one->name == "Root Test Plugin" ? one : info;
    CHECK (info != nullptr && ! info->takesKey);
    if (info == nullptr)
        return;
    juce::String error;
    juce::AudioPluginFormatManager formats;
    juce::addDefaultFormatsToManager (formats);
    juce::OwnedArray<juce::PluginDescription> types;
    for (auto* format : formats.getFormats())
        if (format->getName() == "VST3")
            for (const auto& path : format->searchPathsForPlugins (juce::FileSearchPath (folder.getChildFile ("Plugins").getFullPathName()), true, false))
                format->findAllTypesForFile (types, path);
    CHECK (types.size() == 1);
    if (types.size() != 1)
        return;
    types[0]->isInstrument = false;    // the test plugin calls itself a synth
    const auto plugin = PluginProcessor::open (formats, *types[0], kRate, true, error);
    CHECK (plugin != nullptr && plugin->isPair());
    if (plugin == nullptr)
        return;
    std::array<float, 512> left, right;
    left.fill (0.5f);
    right.fill (-0.25f);
    NoteBuffer notes;
    plugin->automate (0, 0.5f);
    plugin->processWhole (left.data(), right.data(), 512, notes, {});
    CHECK (near (left[50], 0.0, 1e-6) && near (left[400], 0.25, 1e-4) && near (right[400], -0.125, 1e-4));
    const auto state = plugin->getState();
    plugin->getInstance()->getParameters()[0]->setValueNotifyingHost (1.0f);
    left.fill (0.5f);
    right.fill (-0.25f);
    plugin->processWhole (left.data(), right.data(), 512, notes, {});
    CHECK (near (left[400], 0.5, 1e-4) && near (right[400], -0.25, 1e-4));
    CHECK (plugin->getState() != state);    // Root always picks up a change before it puts something else in its place
    plugin->setState (state);
    plugin->processWhole (left.data(), right.data(), 512, notes, {});
    CHECK (near (left[400] * 2.0f, 0.5, 1e-3) && near (right[400] * 2.0f, -0.25, 1e-3));
    setMood ("");
}

/** What the tests' own copy does in place of a real scan: a shell of five plugins, two of them broken. */
int scanPretendShell (const juce::StringArray& arguments)
{
    ScanReport report (arguments);
    if (! report.isValid())
        return 1;
    for (const char* name : { "Good one", "Bad one", "Another good one", "Another bad one", "Last one" })
    {
        if (report.skips (name))
            continue;
        report.trying (name, name);
        if (juce::String (name).containsIgnoreCase ("bad"))
            juce::Process::terminate();
        juce::PluginDescription description;
        description.name = name;
        description.pluginFormatName = "VST3";
        description.fileOrIdentifier = report.getFile();
        description.uniqueId = juce::String (name).hashCode();
        juce::XmlElement one ("ONE");
        one.addChildElement (description.createXml().release());
        report.found (one);
    }
    report.done();
    return 0;
}

#if JUCE_MAC
/** Finds the Audio Units every Mac comes with, and plays through one in a process of its own. */
void testAudioUnits (const juce::File& parent)
{
    const auto folder = parent.getChildFile ("Units");
    folder.createDirectory();
    auto& store = PluginStore::get();
    const auto app = juce::SystemStats::getEnvironmentVariable ("ROOT_APP", {});    // to try it with the real program
    store.open (folder.getChildFile ("plugins.xml"), app.isNotEmpty() ? juce::File (app) : juce::File::getSpecialLocation (juce::File::currentExecutableFile));
    store.findAudioUnits = true;
    const auto scan = [&]
    {
        const auto began = juce::Time::getMillisecondCounter();
        store.scan (false);
        while (store.isScanning() && juce::Time::getMillisecondCounter() - began < 240000)
            juce::MessageManager::getInstance()->runDispatchLoopUntil (20);
        juce::MessageManager::getInstance()->runDispatchLoopUntil (100);
        return (juce::Time::getMillisecondCounter() - began) / 1000.0;
    };
    const double first = scan(), second = scan();
    std::cout << "  " << store.getAll().size() << " found in " << first << " s, then again in " << second << " s. Failed: "
              << store.getFailed().joinIntoString (", ") << std::endl;
    CHECK (second < juce::jmax (2.0, first * 0.5));    // it remembers them

    const DeviceInfo* lowpass = nullptr;
    for (const auto* one : store.getAll())
        lowpass = one->name == "AULowpass" ? one : lowpass;
    CHECK (lowpass != nullptr && lowpass->params.size() >= 2);
    if (lowpass != nullptr)
    {
        const auto levelAt = [&] (double frequency)
        {
            const auto device = store.create (*lowpass, kRate, true, true);
            auto sound = sine (frequency, kRate, 0.5, 0.5f, 2);
            PlayContext context;
            context.rate = kRate;
            const NoteBuffer none {};
            for (int at = 0; at + 512 <= sound.getNumSamples(); at += 512)
                dynamic_cast<HostedPlugin&> (*device).processWhole (sound.getWritePointer (0, at), sound.getWritePointer (1, at), 512, none, context);
            return sound.getRMSLevel (0, 12000, 8192);
        };
        const float low = levelAt (200.0), high = levelAt (18000.0);
        std::cout << "  AULowpass: " << low << " at 200 Hz, " << high << " at 18 kHz" << std::endl;
        CHECK (near (low, 0.3535, 0.03) && high < 0.12f);
    }
    store.findAudioUnits = false;
    store.scan (false);
    waitForScan();
}
#endif

void testShells (const juce::File& parent)
{
    const auto folder = parent.getChildFile ("Shell");
    folder.createDirectory();
    auto& store = PluginStore::get();
    const auto list = folder.getChildFile ("plugins.xml");
    store.open (list);
    store.setExtraFolders ({ copyPlugin (folder).getFullPathName() });
    setMood ("shell");
    const auto check = [&]
    {
        juce::StringArray names;
        for (const auto* info : store.getAll())
            names.add (info->name);
        names.removeDuplicates (false);     // plugins this computer has of its own give the same five
        CHECK (names == juce::StringArray ({ "Another good one", "Good one", "Last one" }));
        auto failed = store.getFailed();
        failed.sort (false);
        failed.removeDuplicates (false);
        CHECK (failed == juce::StringArray ({ "Another bad one", "Bad one" }));
    };
    store.scan (false);
    waitForScan();
    check();
    store.open (list);
    check();
    setMood ("");
    store.setExtraFolders ({});
    store.scan (false);
    waitForScan();
}

void testPlugins (const juce::File& folder)
{
    const auto plugins = copyPlugin (folder);
    auto& store = PluginStore::get();
    const auto list = folder.getChildFile ("plugins.xml");
    store.open (list);
    store.setExtraFolders ({ plugins.getFullPathName() });
    const auto ours = [&]() -> const DeviceInfo*
    {
        for (const auto* info : store.getAll())
            if (info->name == "Root Test Plugin")
                return info;
        return nullptr;
    };

    // One that crashes is put on the list of those to leave alone, and Root carries on.
    setMood ("crash");
    store.scan (false);
    waitForScan();
    CHECK (ours() == nullptr && store.getFailed().contains ("Root Test Plugin"));
    setMood ("");
    store.scan (false);
    waitForScan();
    CHECK (ours() == nullptr);
    store.scan (true);
    waitForScan();
    CHECK (ours() != nullptr && ! store.getFailed().contains ("Root Test Plugin"));
    store.open (list);   // it's remembered
    const auto* info = ours();
    CHECK (info != nullptr && info->kind == DeviceKind::instrument && info->findParam ("no such") == -1 && info->params.size() >= 2);
    if (info == nullptr)
        return;
    const auto type = info->id;
    int gain = -1;
    for (size_t i = 0; i < info->params.size(); ++i)
        if (info->params[i].label == "Gain")
            gain = (int) i;
    CHECK (gain >= 0);

    // It plays notes, in time in spite of its delay.
    Project p;
    const int track = p.addTrack().id;
    const int device = p.addDevice (track, type);
    CHECK (device != 0 && p.tracks[0].hasInstrument());
    const int clip = p.addNoteClip (track, 0.5, 1.0);
    p.findClip (clip)->notes.push_back ({ 0.0, 1.0, 60, 1.0f });   // half a second at 120
    AudioPool pool;
    juce::String error;
    const auto render = [&] (Project& project)
    {
        const auto file = folder.getChildFile ("plugin.wav");
        CHECK (exportMix (buildMix (project, pool, kRate), kRate, { file, 0.0, 2.0 }, [] (double) { return true; }).result.wasOk());
        return pool.loadFile (file, kRate, error);
    };
    auto heard = render (p);
    CHECK (heard != nullptr && heard->buffer.getMagnitude (0, 23990) < 0.001f && near (heard->buffer.getSample (0, 24010), 0.25, 0.001)
            && near (heard->buffer.getSample (0, 47990), 0.25, 0.001) && heard->buffer.getMagnitude (48010, 20000) < 0.001f);

    // Its knobs can be automated.
    p.addLane (track, Control::device (device, gain))->points = { { 0.0, 1.0f }, { 0.7, 1.0f }, { 0.9, 0.5f } };
    heard = render (p);
    CHECK (near (heard->buffer.getSample (0, 30000), 0.25, 0.002) && near (heard->buffer.getSample (0, 46000), 0.125, 0.002));
    CHECK (p.getControlName (track, Control::device (device, gain)) == "Root Test Plugin: Gain");
    p.tracks[0].automation.clear();

    // In a session: what's done in its window is saved, undone, and copied into exports.
    {
        Engine engine;
        engine.prepare (kRate, 0);
        Session session (engine);
        CHECK (session.createProject (folder, "Plugin song").wasOk());
        int id = 0;
        session.edit ([&] (Project& song) { id = song.addDevice (song.tracks[0].id, type); song.findDeviceState (id)->separate = false; });
        const auto node = session.getDevice (id);
        auto* running = node != nullptr ? dynamic_cast<PluginProcessor*> (node->getProcessor()) : nullptr;
        CHECK (running != nullptr && running->getInstance() != nullptr && running->latency() == 100);
        if (running == nullptr || running->getInstance() == nullptr)
            return;
        auto* knob = running->getInstance()->getParameters()[gain];
        CHECK (near (knob->getValue(), 1.0, 1e-4));
        knob->setValueNotifyingHost (0.25f);
        FakeDevice audio (engine, 480);
        audio.run (4);
        juce::Thread::sleep (450);
        session.pump();
        CHECK (session.getProject().findDeviceState (id)->pluginState.isNotEmpty());
        CHECK (session.save().wasOk());

        Session other (engine);
        CHECK (other.openProject (session.getProjectFile()).wasOk());
        const auto copy = other.getDevice (other.getProject().tracks[0].devices[0].id);
        audio.run (4);
        auto* theirs = copy != nullptr ? dynamic_cast<PluginProcessor*> (copy->getProcessor()) : nullptr;
        CHECK (theirs != nullptr && theirs->getInstance() != nullptr && near (theirs->getInstance()->getParameters()[gain]->getValue(), 0.25, 1e-4));

        CHECK (session.undo());
        audio.run (4);
        CHECK (near (knob->getValue(), 1.0, 1e-4));
        CHECK (session.redo());
        audio.run (4);
        CHECK (near (knob->getValue(), 0.25, 1e-4));

        // Turning it in its own window while writing automation.
        session.setWritingAutomation (true);
        engine.play();
        audio.run (100);
        knob->beginChangeGesture();
        knob->setValueNotifyingHost (0.75f);
        session.pump();
        audio.run (50);
        session.pump();
        knob->endChangeGesture();
        session.pump();
        const auto* lane = session.getProject().findLane (session.getProject().tracks[0].id, Control::device (id, gain));
        CHECK (lane != nullptr && near (lane->at (1.2), 0.75, 0.01));
       #if JUCE_WINDOWS
        testPluginWindow (*running->getInstance());
       #endif
    }

    // Gone from this computer: the song still opens, keeps its settings, and plays what it can.
    p.findDeviceState (device)->pluginState = "10.abcdefghijkl";
    const auto text = p.toJson (folder).replace (type, juce::String (PluginStore::kPrefix) + "VST3-Lost Synth-1-2");
    Project back;
    CHECK (Project::fromJson (text, folder, back).wasOk() && back.tracks[0].devices.size() == 1);
    CHECK (back.tracks[0].devices[0].pluginState == "10.abcdefghijkl" && findDevice (back.tracks[0].devices[0].type)->missing && back.tracks[0].hasInstrument());
    CHECK (back.toJson (folder).contains ("10.abcdefghijkl"));
    heard = render (back);
    CHECK (heard != nullptr && heard->buffer.getMagnitude (0, 96000) < 1.0e-6f);

    // Everything off the list, before the folder goes. (Windows won't delete a plugin that's been loaded.)
    store.setExtraFolders ({});
    store.scan (false);
    waitForScan();
    CHECK (ours() == nullptr && findDevice (type) != nullptr && findDevice (type)->missing);
}

void testPresets (const juce::File& folder)
{
    Presets::setFolder (folder.getChildFile ("Presets"));
    const auto& info = *findDevice ("echo.channel");
    auto device = makeDeviceState (info);
    device.values[2] = 0.123f;
    device.trimDb = -3.0f;
    CHECK (Presets::list (info).isEmpty() && Presets::save (device, "  ").failed());
    CHECK (Presets::save (device, "My voice: loud").wasOk() && Presets::list (info).size() == 1);
    const auto back = Presets::load (info, Presets::list (info)[0]);
    CHECK (back.has_value() && near (back->values[2], 0.123, 1e-6) && near (back->trimDb, -3.0, 1e-6));
    CHECK (! Presets::load (info, "no such").has_value() && ! Presets::load (*findDevice ("echo.space"), "My voice loud").has_value());

    // Chains that come with Root name real machines and real knobs.
    const auto chains = Presets::listChains();
    CHECK (chains.size() >= 12);
    for (const auto& chain : chains)
        CHECK (! Presets::loadChain (chain.name, true).empty());
    CHECK (Presets::saveChain ({ device, makeDeviceState (*findDevice ("stomp.delay")) }, "Mine").wasOk());
    CHECK (Presets::listChains().size() == chains.size() + 1 && Presets::loadChain ("Mine", false).size() == 2);
    Presets::setFolder ({});
}
