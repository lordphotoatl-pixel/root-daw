// Soul inside Root itself: Root's own engine finds the plugin, runs it in a process of its own as it does for people, plays a song through it and exports it.
#include "../../../tests/Testing.h"
#include "Listen.h"
#include "devices/Plugins.h"
#include "devices/RemotePlugin.h"

using namespace root;

static void pump (int ms)    { juce::MessageManager::getInstance()->runDispatchLoopUntil (ms); }

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::StringArray arguments (argv, argc);
    if (argc > 1 && arguments[1] == PluginStore::kScanArgument)
        return PluginStore::scanOne (arguments) ? 0 : 1;
    if (PluginHostProcess::isWanted (arguments))
    {
        const PluginHostProcess host (arguments);
        juce::MessageManager::getInstance()->runDispatchLoop();
        // On a Mac that comes straight back in a program that isn't an app, and a plugin's process has to stay.
        while (juce::MessageManager::getInstance()->runDispatchLoopUntil (1000)) {}
        return 0;
    }
    constexpr double rate = 48000.0;
    const auto folder = juce::File::createTempFile ("soul-in-root");
    folder.createDirectory();
   #ifdef SOUL_PLUGIN
    juce::File bundle (SOUL_PLUGIN);
   #else
    juce::File bundle (juce::SystemStats::getEnvironmentVariable ("SOUL_PLUGIN", {}));
   #endif
    while (bundle.getParentDirectory() != bundle && ! (bundle.isDirectory() && bundle.hasFileExtension ("vst3")))
        bundle = bundle.getParentDirectory();
    CHECK (bundle.copyDirectoryTo (folder.getChildFile ("Plugins").getChildFile (bundle.getFileName())));

    auto& store = PluginStore::get();
    store.open (folder.getChildFile ("plugins.xml"));
    store.setExtraFolders ({ folder.getChildFile ("Plugins").getFullPathName() });
    store.scan (false);
    for (int i = 0; i < 3000 && store.isScanning(); ++i)
        pump (10);
    pump (100);
    const DeviceInfo* info = nullptr;
    for (const auto* one : store.getAll())
        info = one->name == "Soul" ? one : info;
    CHECK (info != nullptr);
    soul::Link link;
    const auto mine = [&] () -> soul::Slot* { for (auto& s : link->slots) if (s.isAlive()) return &s; return nullptr; };
    if (info != nullptr && link)
    {
        Listener ear (4.0);
        ear.write (folder.getChildFile ("tone.wav"));
        Engine engine;
        engine.prepare (rate, 0);
        Session session (engine);
        CHECK (session.createProject (folder, "Song").wasOk());
        const int track = session.getProject().tracks[0].id;
        session.importFiles ({ folder.getChildFile ("tone.wav") }, track, 0.0);
        for (int i = 0; i < 500 && session.isLoading(); ++i)
            pump (10);
        pump (200);
        const auto mixTo = [&] (const char* name)
        {
            ExportSettings settings;
            settings.file = folder.getChildFile (name);
            settings.end = 4.0;
            settings.bitsPerSample = 32;
            CHECK (exportMix (buildMix (session.getProject(), session.getPool(), rate), rate, settings, [] (double) { return true; }).result.wasOk());
            juce::MemoryBlock all;
            settings.file.loadFileAsData (all);
            return all;
        };
        const auto before = mixTo ("before.wav");

        int id = 0;
        session.edit ([&] (Project& p) { id = p.addDevice (Project::kMaster, info->id); });
        CHECK (session.getProject().findDeviceState (id)->separate);
        FakeDevice audio (engine, 480);
        const auto until = [&] (auto happened) { for (int i = 0; i < 1000 && ! happened(); ++i) { audio.run (1); session.pump(); pump (10); } return happened(); };
        CHECK (until ([&] { auto* p = dynamic_cast<HostedPlugin*> (session.getDevice (id)->getProcessor()); return p != nullptr && p->isReady() && mine() != nullptr; }));
        if (auto* p = dynamic_cast<HostedPlugin*> (session.getDevice (id)->getProcessor()); p == nullptr || ! p->isReady() || mine() == nullptr)
            std::cout << "  " << (p == nullptr ? "It isn't there" : p->hasCrashed() ? "It stopped working" : p->isReady() ? "It's there, without a place in Soul" : "It isn't ready") << ". " << (p != nullptr ? p->takeProblem() : juce::String()) << "\n";
       #if JUCE_MAC
        if (failures > 0)    // what the process with the plugin is doing instead
            juce::ignoreUnused (std::system ("sleep 1; ps -Ao pid,etime,command | grep -i '[S]oulInRoot'; for one in $(pgrep SoulInRoot); do sample $one 1 -mayDie -file /dev/stdout 2>/dev/null | sed -n '/Call graph/,/Total number/p' | cut -c1-200 | head -60; done"));
       #endif
        if (auto* slot = mine())
        {
            std::cout << "  Root's plugin on \"" << slot->name.get() << "\"\n";
            slot->sending = 1;
            ear.feed.start (*slot);
            engine.play();
            for (int i = 0; i < 300; ++i)
            {
                link->appBeat = juce::jmax (1u, juce::Time::getMillisecondCounter());     // the plugin stops sending as soon as the app is gone
                audio.run (1);
                pump (10);
                ear.listen (*slot);
            }
            ear.tell();
            CHECK (ear.allWell());
            engine.stop();
            audio.run (4);
        }
        // An export with Soul on the master is the same file, and nothing of it goes out.
        juce::uint64 sent = 0;
        for (auto& s : link->slots)
            sent += s.ring.written;
        CHECK (mixTo ("after.wav") == before && before.getSize() > 1000000);
        juce::uint64 after = 0;
        for (auto& s : link->slots)
            after += s.ring.written;
        CHECK (after == sent);
        session.edit ([&] (Project& p) { p.masterDevices.clear(); });
        CHECK (until ([&] { return mine() == nullptr; }));
    }
    folder.deleteRecursively();
    std::cout << checks << " checks, " << failures << " failed\n";
    return failures == 0 ? 0 : 1;
}
