#include "Testing.h"
#include "devices/Plugins.h"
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

void testPlugins (const juce::File& folder)
{
    // JUCE names the plugin inside the bundle. Its folder is the one that ends in .vst3.
    juce::File bundle (ROOT_TEST_PLUGIN);
    while (bundle.getParentDirectory() != bundle && ! (bundle.isDirectory() && bundle.hasFileExtension ("vst3")))
        bundle = bundle.getParentDirectory();
    CHECK (bundle.hasFileExtension ("vst3"));
    const auto plugins = folder.getChildFile ("Plugins");
    CHECK (bundle.copyDirectoryTo (plugins.getChildFile (bundle.getFileName())));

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
        session.edit ([&] (Project& song) { id = song.addDevice (song.tracks[0].id, type); });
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
