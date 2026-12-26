// Tests for the plugin and the app's insides. With "host" it's a small DAW instead: it plays a known song through the real plugin.
#include "Listen.h"
#include "Companion.h"
#include "OurFolder.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <iostream>

using namespace soul;

/** The same song as in tests/companion.mjs: noise that's different at every sample, so its place can be told to the sample. */
static float songAt (juce::int64 k)
{
    if (k < 0)
        return 0.0f;
    const auto one = [] (juce::int64 n) { auto t = ((juce::uint32) n ^ 0x5bd1e995u) * 0x27d4eb2du; t ^= t >> 15; t *= 0x85ebca6bu; return (double) (t ^ (t >> 13)) / 4294967296.0 - 0.5; };
    double sum = 0.0;
    for (int j = 0; j < 8; ++j)
        sum += one (k - j);
    return (float) (sum * 0.12);
}

struct Song : juce::AudioPlayHead
{
    juce::Optional<PositionInfo> getPosition() const override
    {
        PositionInfo p;
        p.setTimeInSamples (at);
        p.setTimeInSeconds ((double) at / rate);
        p.setBpm (120.0);
        p.setPpqPosition ((double) at / rate * 2.0);
        p.setIsPlaying (playing);
        return p;
    }
    juce::int64 at = 0;
    double rate = 48000.0;
    bool playing = true;
};

static std::unique_ptr<juce::AudioPluginInstance> load (double rate, int block)
{
    static juce::VST3PluginFormat format;
    static const auto found = [] { juce::OwnedArray<juce::PluginDescription> all; format.findAllTypesForFile (all, SOUL_PLUGIN); return all.isEmpty() ? juce::PluginDescription() : *all[0]; }();
    juce::String wrong;
    auto plugin = format.createInstanceFromDescription (found, rate, block, wrong);
    if (plugin == nullptr)
        std::cerr << wrong << "\n";
    return plugin;
}

static void wait (int ms)    { juce::MessageManager::getInstance()->runDispatchLoopUntil (ms); }

/** The one plugin this process has. */
static Slot* theSlot (const Link& link, int which = 0)
{
    for (auto& s : link->slots)
        if (s.isAlive() && which-- == 0)
            return &s;
    return nullptr;
}

//==============================================================================
struct SharedTests : juce::UnitTest
{
    SharedTests() : UnitTest ("Sound between programs") {}
    void runTest() override
    {
        beginTest ("At 48 kHz it's the same, to the bit, and knows its place");
        auto slot = std::make_unique<Slot>();
        const auto play = [&] (double rate, int block, int blocks, auto sound, auto check)
        {
            std::memset (static_cast<void*> (slot.get()), 0, sizeof (Slot));
            Marker marker;
            Feed feed;
            juce::AudioBuffer<float> b (2, block);
            juce::int64 at = 0;
            slot->ring.rate = rate;
            feed.start (*slot);
            for (int n = 0; n < blocks; ++n, at += block)
            {
                for (int i = 0; i < block; ++i)
                {
                    b.setSample (0, i, sound (at + i));
                    b.setSample (1, i, -sound (at + i));
                }
                marker.mark (*slot, slot->ring.written, rate, 10.0 + (double) at / rate, 20.0 + 2.0 * (double) at / rate, 120.0, true);
                writeRing (slot->ring, b.getReadPointer (0), b.getReadPointer (1), block, rate, block);
                Feed::Piece piece;
                while (feed.next (*slot, piece))
                    check (piece);
            }
        };
        juce::int64 got = 0;
        bool same = true, placed = true;
        play (48000.0, 512, 200, songAt, [&] (const Feed::Piece& p)
        {
            for (int i = 0; i < Feed::kPiece; ++i)
                same = same && juce::exactlyEqual (p.sound[i * 2], songAt (got + i)) && juce::exactlyEqual (p.sound[i * 2 + 1], -songAt (got + i));
            placed = placed && std::abs (p.seconds - 10.0 - (double) got / 48000.0) < 1.0e-9 && std::abs (p.beats - 20.0 - (double) got / 24000.0) < 1.0e-9 && p.playing && juce::exactlyEqual (p.at, (double) got);
            got += Feed::kPiece;
        });
        expect (same && placed);
        expect (got > 200 * 512 - 960);

        for (const double rate : { 44100.0, 88200.0, 96000.0, 192000.0 })
            for (const double tone : { 997.0, 15000.0 })
            {
                beginTest ("From " + juce::String (rate) + " Hz, a tone of " + juce::String (tone));
                juce::int64 n = 0;
                double worst = 0.0;
                play (rate, 480, 400, [&] (juce::int64 k) { return (float) (0.5 * std::sin (juce::MathConstants<double>::twoPi * tone * (double) k / rate)); }, [&] (const Feed::Piece& p)
                {
                    for (int i = 0; i < Feed::kPiece; ++i, ++n)
                        if (n > 200)
                            worst = juce::jmax (worst, std::abs (p.sound[i * 2] - 0.5 * std::sin (juce::MathConstants<double>::twoPi * tone * (double) n / 48000.0)));
                });
                logMessage ("  furthest off: " + juce::String (juce::Decibels::gainToDecibels (worst / 0.5), 1) + " dB");
                expect (n > 48000 / 4 && worst < 0.5 * 0.001);
            }

        beginTest ("Notes from a MIDI keyboard reach the page, and its chatter doesn't");
        {
            const auto e = soul::MidiKeys::toPage (juce::MidiMessage::noteOn (10, 38, (juce::uint8) 90))["e"];
            expect (e.isArray() && (int) e[0][0] == 0x99 && (int) e[0][1] == 38 && (int) e[0][2] == 90);
            expect ((int) soul::MidiKeys::toPage (juce::MidiMessage::controllerEvent (1, 64, 127))["e"][0][0] == 0xb0);
            expect (soul::MidiKeys::toPage (juce::MidiMessage::midiClock()).isVoid() && soul::MidiKeys::toPage (juce::MidiMessage::programChange (1, 3)).isVoid());
            int told = 0;
            {
                soul::MidiKeys keys { [&] (const juce::var& m) { told += m["names"].isArray() ? 1 : 0; } };
                keys.want (true); wait (150); keys.want (false); wait (50);
            }
            expectEquals (told, 1);
        }

        beginTest ("Text is whole, even when cut");
        SharedText<8> t {};
        t.set (juce::String::fromUTF8 ("abcdef\xc3\xa9"));
        expectEquals (t.get(), juce::String ("abcdef"));

        beginTest ("What a browser expects to hear");
        expectEquals (webSocketAnswer ("dGhlIHNhbXBsZSBub25jZQ=="), juce::String ("s3pPLMBiTxaQ9kYGzzhZRbK+xOo="));
    }
};

struct ProjectTests : juce::UnitTest
{
    ProjectTests() : UnitTest ("Root projects") {}
    void runTest() override
    {
        const auto home = juce::File::createTempFile ("soul-test");
        const auto song = home.getChildFile ("Night Drive");
        song.getChildFile ("Audio").createDirectory();
        song.getChildFile ("Backups").createDirectory();
        song.getChildFile ("Night Drive.root").replaceWithText ("{\"tracks\":[]}");
        song.getChildFile ("Audio/Vocal 1.wav").replaceWithText ("sound");
        song.getChildFile ("Audio/run.exe").replaceWithText ("no");
        song.getChildFile ("Backups/old.root").replaceWithText ("{}");
        const auto zip = home.getChildFile ("a.zip"), back = home.getChildFile ("back");

        beginTest ("There and back, with what belongs in it and nothing else");
        expectEquals (packProject (song, zip), juce::String());
        expectEquals (unpackProject (zip, back), juce::String());
        expectEquals (back.getChildFile ("Night Drive.root").loadFileAsString(), juce::String ("{\"tracks\":[]}"));
        expectEquals (back.getChildFile ("Audio/Vocal 1.wav").loadFileAsString(), juce::String ("sound"));
        expect (! back.getChildFile ("Audio/run.exe").exists() && ! back.getChildFile ("Backups").exists());
        expect (packProject (home, zip).isNotEmpty(), "a folder that isn't a project");
        expect (unpackProject (zip, back).isNotEmpty(), "never on top of a folder that's there");

        beginTest ("A song with no sound files yet");
        song.getChildFile ("Audio").deleteRecursively();
        zip.deleteFile();
        expectEquals (packProject (song, zip), juce::String());
        expectEquals (unpackProject (zip, home.getChildFile ("bare")), juce::String());

        beginTest ("Nothing gets out of its folder");
        const auto make = [&] (std::initializer_list<const char*> names)
        {
            juce::ZipFile::Builder b;
            for (const auto* n : names)
                b.addEntry (std::make_unique<juce::MemoryInputStream> ("x", 1, true), 0, n, juce::Time());
            zip.deleteFile();
            juce::FileOutputStream out (zip);
            b.writeToStream (out, nullptr);
        };
        make ({ "a.root", "../out.root", "Audio/../../out.wav", "/tmp/out.root", "C:\\out.root", "Audio\\..\\..\\out.wav", "start.bat", "Audio/x.dll" });
        const auto to = home.getChildFile ("to");
        expectEquals (unpackProject (zip, to), juce::String());
        expectEquals (to.getNumberOfChildFiles (juce::File::findFilesAndDirectories), 1);
        expect (! home.getChildFile ("out.root").exists() && ! home.getChildFile ("out.wav").exists());
        make ({ "Audio/only.wav" });
        expect (unpackProject (zip, home.getChildFile ("none")).isNotEmpty() && ! home.getChildFile ("none").exists());
        zip.replaceWithText ("this is no zip");
        expect (unpackProject (zip, home.getChildFile ("none")).isNotEmpty());
        make ({ "Song/Song.root", "Song/Audio/a.wav" });
        expectEquals (unpackProject (zip, home.getChildFile ("wrapped")), juce::String());
        expect (home.getChildFile ("wrapped/Audio/a.wav").existsAsFile());

        beginTest ("What an earlier version kept under another name moves along");
        {
            const juce::TemporaryFile temporary;
            const auto place = temporary.getFile();
            const auto before = place.getChildFile ("Dark Tools").getChildFile ("Soul"), now = place.getChildFile ("Shenaniganz").getChildFile ("Soul");
            expect (ourFolder (place) == now && ! place.exists(), "looking makes nothing");
            before.getChildFile ("server").createDirectory();
            before.getChildFile ("settings.dat").replaceWithText ("signed in");
            before.getChildFile ("server/accounts").replaceWithText ("people");
            expect (ourFolder (place) == now);
            expectEquals (now.getChildFile ("settings.dat").loadFileAsString(), juce::String ("signed in"));
            expectEquals (now.getChildFile ("server/accounts").loadFileAsString(), juce::String ("people"));
            expect (! before.getParentDirectory().exists(), "and the empty folder goes");
            before.getChildFile ("settings.dat").create();
            before.getChildFile ("settings.dat").replaceWithText ("older");
            expect (ourFolder (place) == now, "what's here now is never replaced");
            expectEquals (now.getChildFile ("settings.dat").loadFileAsString(), juce::String ("signed in"));
            place.deleteRecursively();
           #if JUCE_WINDOWS
            before.createDirectory();
            {
                juce::FileOutputStream open (before.getChildFile ("settings.dat"));
                expect (ourFolder (place) == before, "still open: it stays in use where it is");
            }
            expect (ourFolder (place) == now && now.getChildFile ("settings.dat").exists(), "and moves the next time");
            place.deleteRecursively();
           #endif
        }

        beginTest ("Settings come back, and aren't readable on Windows");
        const auto file = home.getChildFile ("deep/settings.dat");
        expect (writePrivately (file, "{\"token\":\"secret\"}"));
        expectEquals (readPrivately (file), juce::String ("{\"token\":\"secret\"}"));
       #if JUCE_WINDOWS
        juce::MemoryBlock raw;
        file.loadFileAsData (raw);
        expect (! juce::String::createStringFromData (raw.getData(), (int) raw.getSize()).contains ("secret"));
       #endif
        home.deleteRecursively();
    }
};

struct ServerTests : juce::UnitTest
{
    ServerTests() : UnitTest ("The app's pages") {}
    void runTest() override
    {
        beginTest ("A big file arrives whole, however slowly it's read");
        juce::MemoryBlock big ((size_t) 20000000);
        for (size_t i = 0; i < big.getSize(); ++i)
            big[i] = (char) (i * 31 + (i >> 11));
        LocalServer server ({ .request = [&] (const LocalServer::Request&) { return LocalServer::Answer { 200, "text/plain", big, {} }; }, .opened = {}, .closed = {}, .text = {}, .bytes = {} });
        expect (server.start (47910));
        juce::StreamingSocket page;
        expect (page.connect ("127.0.0.1", server.getPort(), 3000));
        const auto ask = "GET " + server.getAddress().fromFirstOccurrenceOf (juce::String (server.getPort()), false, false) + " HTTP/1.1\r\nHost: 127.0.0.1:" + juce::String (server.getPort()) + "\r\n\r\n";
        page.write (ask.toRawUTF8(), (int) ask.getNumBytesAsUTF8());
        juce::Thread::sleep (300);
        juce::MemoryOutputStream all;
        juce::HeapBlock<char> part (1 << 16);
        for (int n; (n = page.read (part, 1 << 16, true)) > 0;)
            all.write (part, (size_t) n);
        const auto* text = static_cast<const char*> (all.getData());
        const auto head = juce::String::fromUTF8 (text, (int) juce::jmin (all.getDataSize(), (size_t) 1000)).upToFirstOccurrenceOf ("\r\n\r\n", true, false).getNumBytesAsUTF8();
        expectEquals ((juce::int64) (all.getDataSize() - head), (juce::int64) big.getSize());
        expect (all.getDataSize() - head == big.getSize() && std::memcmp (text + head, big.getData(), big.getSize()) == 0);
    }
};

struct PluginTests : juce::UnitTest
{
    PluginTests() : UnitTest ("The plugin in a host") {}

    void through (juce::AudioPluginInstance& p, juce::AudioBuffer<float>& b, juce::int64 at)
    {
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = 0; i < b.getNumSamples(); ++i)
                b.setSample (ch, i, songAt (at + i) * (ch == 0 ? 1.0f : -1.0f));
        juce::MidiBuffer midi;
        p.processBlock (b, midi);
    }
    bool isSong (const juce::AudioBuffer<float>& b, juce::int64 at)
    {
        for (int ch = 0; ch < b.getNumChannels(); ++ch)
            for (int i = 0; i < b.getNumSamples(); ++i)
                if (! juce::exactlyEqual (b.getSample (ch, i), songAt (at + i) * (ch == 0 ? 1.0f : -1.0f)))
                    return false;
        return true;
    }

    void runTest() override
    {
        Link link;
        beginTest ("Songs saved with an earlier Soul still find it");
        {
            juce::VST3PluginFormat format;
            juce::OwnedArray<juce::PluginDescription> all;
            format.findAllTypesForFile (all, SOUL_PLUGIN);
            expectEquals (all.size(), 1);
            if (! all.isEmpty())
            {
                logMessage ("  " + all[0]->createIdentifierString() + " by " + all[0]->manufacturerName);
                expectEquals (all[0]->manufacturerName, juce::String ("Shenaniganz"));
                expectEquals (juce::String::toHexString (all[0]->uniqueId), juce::String ("eadaa00a"));      // what 0.1.0 has
            }
        }

        beginTest ("A scan leaves no trace");
        expect (load (48000.0, 512) != nullptr);
        wait (50);
        expect (theSlot (link) == nullptr);
        if (load (48000.0, 512) == nullptr)
            return;

        for (const double rate : { 44100.0, 48000.0, 96000.0 })
            for (const int block : { 32, 64, 441, 512, 2048 })
            {
                beginTest ("Passes sound through untouched at " + juce::String (rate) + " Hz in blocks of " + juce::String (block));
                auto p = load (rate, block);
                Song song;
                song.rate = rate;
                p->setPlayHead (&song);
                p->prepareToPlay (rate, block);
                wait (20);
                auto* slot = theSlot (link);
                expect (slot != nullptr);
                expectEquals (p->getLatencySamples(), 0);
                juce::AudioBuffer<float> b (2, block);
                bool same = true;
                const auto before = slot != nullptr ? slot->ring.written.load() : 0;
                for (int n = 0; n < 40; ++n, song.at += block)
                {
                    if (n == 20 && slot != nullptr)
                        slot->sending = 1;
                    through (*p, b, song.at);
                    same = same && isSong (b, song.at);
                }
                expect (same);
                if (slot != nullptr)
                    expectEquals ((juce::int64) (slot->ring.written.load() - before), (juce::int64) 20 * block, "it sends when asked, and not before");
                p.reset();
                wait (20);
                expect (theSlot (link) == nullptr, "its place is free again");
            }

        beginTest ("Bypassed or bouncing, nothing is sent and the sound is untouched");
        {
            auto p = load (48000.0, 256);
            p->prepareToPlay (48000.0, 256);
            wait (20);
            auto* slot = theSlot (link);
            slot->sending = 1;
            juce::AudioBuffer<float> b (2, 256);
            const auto before = slot->ring.written.load();
            if (auto* bypass = p->getBypassParameter())
            {
                bypass->setValue (1.0f);
                for (int n = 0; n < 8; ++n)
                    through (*p, b, n * 256);
                expect (isSong (b, 7 * 256));
                expectEquals ((juce::int64) slot->ring.written.load(), (juce::int64) before);
                bypass->setValue (0.0f);
                through (*p, b, 0);
            }
            p->releaseResources();
            p->setNonRealtime (true);
            p->prepareToPlay (48000.0, 256);
            const auto now = slot->ring.written.load();
            bool same = true;
            for (int n = 0; n < 200; ++n)
            {
                through (*p, b, n * 256);
                same = same && isSong (b, n * 256);
            }
            expect (same);
            expectEquals ((juce::int64) slot->ring.written.load(), (juce::int64) now);
        }

        beginTest ("Remembers its settings, and shrugs at nonsense");
        {
            auto p = load (48000.0, 256);
            p->getParameters()[0]->setValueNotifyingHost (1.0f);
            wait (20);
            juce::MemoryBlock state;
            p->getStateInformation (state);
            auto q = load (48000.0, 256);
            q->setStateInformation (state.getData(), (int) state.getSize());
            wait (20);
            expect (q->getParameters()[0]->getValue() > 0.5f);
            q->setStateInformation ("nonsense", 8);
            juce::MemoryBlock junk (2000, true);
            q->setStateInformation (junk.getData(), 2000);
        }

        beginTest ("Brings the studio's sound in, and only then");
        {
            auto p = load (48000.0, 480);
            p->getParameters()[0]->setValueNotifyingHost (1.0f);
            p->prepareToPlay (48000.0, 480);
            wait (300);
            expectEquals (theSlot (link)->mode.load(), (int) receiveMode);
            juce::AudioBuffer<float> b (2, 480), in (2, 960);
            juce::MidiBuffer midi;
            juce::int64 wrote = 0;
            float loudest = 0.0f, quiet = 0.0f;
            int gaps = 0;
            for (int n = 0; n < 200; ++n)
            {
                if (n % 2 == 0)
                {
                    for (int i = 0; i < 960; ++i)
                        in.setSample (0, i, 0.25f), in.setSample (1, i, 0.25f);
                    writeRing (link->back, in.getReadPointer (0), in.getReadPointer (1), 960, 48000.0, 1920);
                    wrote += 960;
                }
                b.clear();
                p->processBlock (b, midi);
                if (n > 40)
                {
                    loudest = juce::jmax (loudest, b.getMagnitude (0, 480));
                    gaps += b.getMagnitude (0, 480) < 0.2f ? 1 : 0;
                }
            }
            expectWithinAbsoluteError (loudest, 0.25f, 0.001f);
            expectEquals (gaps, 0);
            wait (600);
            for (int n = 0; n < 60; ++n)
            {
                b.clear();
                p->processBlock (b, midi);
                if (n > 40)
                    quiet = juce::jmax (quiet, b.getMagnitude (0, 480));
            }
            expect (juce::exactlyEqual (quiet, 0.0f), "silence when nothing comes");
            juce::ignoreUnused (wrote);
        }

        beginTest ("Thirty-two at once, a thirty-third that waits, and all of them leave");
        {
            std::vector<std::unique_ptr<juce::AudioPluginInstance>> many;
            for (int n = 0; n < 33; ++n)
            {
                many.push_back (load (48000.0, 128));
                many.back()->prepareToPlay (48000.0, 128);
            }
            wait (50);
            int count = 0;
            for (auto& s : link->slots)
                count += s.isAlive() ? 1 : 0;
            expectEquals (count, 32);
            juce::AudioBuffer<float> b (2, 128);
            bool same = true;
            for (auto& p : many)
            {
                through (*p, b, 999);
                same = same && isSong (b, 999);
            }
            expect (same);
            many.erase (many.begin(), many.begin() + 5);
            wait (600);
            count = 0;
            for (auto& s : link->slots)
                count += s.isAlive() ? 1 : 0;
            expectEquals (count, 28, "the one that waited has a place now");
            many.clear();
            wait (30);
            expect (theSlot (link) == nullptr);
        }

        beginTest ("Its window opens and closes, again and again");
        {
            auto p = load (48000.0, 256);
            p->prepareToPlay (48000.0, 256);
            juce::AudioBuffer<float> b (2, 256);
            for (int n = 0; n < 8; ++n)
            {
                std::unique_ptr<juce::AudioProcessorEditor> editor (p->createEditorAndMakeActive());
                expect (editor != nullptr && editor->getWidth() > 300);
                juce::DocumentWindow window ("Soul", juce::Colours::black, 0);
                window.setContentNonOwned (editor.get(), true);
                window.setVisible (true);
                wait (60);
                through (*p, b, 5);
            }
        }

        if (const auto to = juce::SystemStats::getEnvironmentVariable ("SOUL_PICTURE", {}); to.isNotEmpty())
        {
            // What the plugin looks like in use, with the app's side filled in by hand.
            auto p = load (48000.0, 480);
            p->updateTrackProperties ({ "Mix bus", {} });
            p->prepareToPlay (48000.0, 480);
            wait (300);
            link->appBeat = juce::Time::getMillisecondCounter() + 2000;
            link->signedIn = link->online = link->mic = 1;
            link->people = 3;
            link->room.set (juce::String::fromUTF8 ("tone\xe2\x80\x99s Studio"));
            theSlot (link)->sending = 1;
            std::unique_ptr<juce::AudioProcessorEditor> editor (p->createEditorAndMakeActive());
            juce::DocumentWindow window ("Soul", juce::Colours::black, 0);
            window.setContentNonOwned (editor.get(), true);
            window.setVisible (true);
            juce::AudioBuffer<float> b (2, 480);
            for (int n = 0; n < 40; ++n)
            {
                through (*p, b, n * 480);
                wait (10);
            }
            juce::ChildProcess shot;
            shot.start (juce::StringArray { "import", "-window", "root", to });
            shot.waitForProcessToFinish (5000);
            link->appBeat = 0;
            link->room.set ({});
        }

        beginTest ("How much work it is");
        for (const int block : { 64, 512 })
            for (const bool sending : { false, true })
            {
                auto p = load (48000.0, block);
                p->prepareToPlay (48000.0, block);
                wait (20);
                theSlot (link)->sending = sending ? 1 : 0;
                juce::AudioBuffer<float> b (2, block);
                juce::MidiBuffer midi;
                b.clear();
                const int blocks = 480000 / block;
                const auto start = juce::Time::getMillisecondCounterHiRes();
                for (int n = 0; n < blocks; ++n)
                    p->processBlock (b, midi);
                const double percent = (juce::Time::getMillisecondCounterHiRes() - start) / 10000.0 * 100.0;
                logMessage ("  blocks of " + juce::String (block) + (sending ? ", sending: " : ", not sending: ") + juce::String (percent, 3) + "% of one core");
                expect (percent < 2.0);
            }
    }
};

static SharedTests sharedTests;
static ProjectTests projectTests;
static ServerTests serverTests;

/** The ear the DAW tests listen with has to know one place in the song from every other. */
struct EarTests : juce::UnitTest
{
    EarTests() : UnitTest ("The ear of the DAW tests") {}
    void runTest() override
    {
        beginTest ("No place in the song sounds like another one near it");
        for (const double seconds : { 4.0, 30.0 })
        {
            const auto least = Listener (seconds).confusion();
            expect (least > 0.05, "a place differs from one near it by only " + juce::String (least));
        }
    }
};
static EarTests earTests;
static PluginTests pluginTests;

//==============================================================================
/** A DAW with two tracks, the song on one and Soul on both. Says what it hears on the second, one line of JSON a second. */
static int host (double rate, int block, int seconds)
{
    Link link;
    auto out = load (rate, block), in = load (rate, block);
    if (out == nullptr || in == nullptr || ! link)
        return 1;
    Song song;
    song.rate = rate;
    out->setPlayHead (&song);
    in->setPlayHead (&song);
    in->getParameters()[0]->setValueNotifyingHost (1.0f);
    out->updateTrackProperties ({ "Mix bus", {} });
    in->updateTrackProperties ({ "Studio", {} });
    out->prepareToPlay (rate, block);
    in->prepareToPlay (rate, block);
    wait (300);

    struct Audio : juce::Thread
    {
        Audio() : Thread ("Audio") {}
        void run() override
        {
            juce::AudioBuffer<float> a (2, block), b (2, block);
            juce::MidiBuffer midi;
            const auto start = juce::Time::getMillisecondCounterHiRes();
            for (juce::int64 n = 0; ! threadShouldExit(); ++n)
            {
                while (juce::Time::getMillisecondCounterHiRes() - start < (double) (n * block) / song->rate * 1000.0)
                    juce::Thread::sleep (1);
                for (int i = 0; i < block; ++i)
                {
                    // At other rates the song is played through at 48 kHz's pace, sample for sample, only faster or slower.
                    const float v = juce::exactlyEqual (song->rate, 48000.0) ? songAt (song->at + i) : (float) (0.3 * std::sin (juce::MathConstants<double>::twoPi * 440.0 * (double) (song->at + i) / song->rate));
                    a.setSample (0, i, v);
                    a.setSample (1, i, v);
                }
                b.clear();
                const auto before = juce::Time::getMillisecondCounterHiRes();
                out->processBlock (a, midi);
                in->processBlock (b, midi);
                worst = juce::jmax (worst.load(), juce::Time::getMillisecondCounterHiRes() - before);
                heard = juce::jmax (heard.load(), b.getMagnitude (0, block));
                song->at += block;
            }
        }
        juce::AudioPluginInstance *out, *in;
        Song* song;
        int block;
        std::atomic<float> heard { 0.0f };
        std::atomic<double> worst { 0.0 };
    } audio;
    audio.out = out.get();
    audio.in = in.get();
    audio.song = &song;
    audio.block = block;
    audio.startThread (juce::Thread::Priority::highest);
    for (int n = 0; n < seconds * 2; ++n)
    {
        wait (500);
        auto* o = new juce::DynamicObject();
        o->setProperty ("url", link->url.get());
        o->setProperty ("app", link->isAppAlive());
        o->setProperty ("room", link->room.get());
        o->setProperty ("people", link->people.load());
        o->setProperty ("sending", theSlot (link)->sending != 0 || theSlot (link, 1)->sending != 0);
        o->setProperty ("heard", audio.heard.exchange (0.0f));
        o->setProperty ("worst", audio.worst.exchange (0.0));
        std::cout << juce::JSON::toString (juce::var (o), true) << std::endl;
    }
    audio.stopThread (2000);
    return 0;
}

/** Waits for a plugin inside a real DAW that plays our song, turns its sending on and checks what arrives. */
static int watch (const juce::ArgumentList& args)
{
    Listener ear (30.0);
    ear.write (juce::File (args.getValueForOption ("--song")));
    soul::Link link;
    if (! link)
        return 1;
    const auto seconds = juce::jmax (10, args.getValueForOption ("--seconds").getIntValue());
    const soul::Slot* heard = nullptr;
    for (const auto end = juce::Time::getMillisecondCounter() + (juce::uint32) seconds * 1000; juce::Time::getMillisecondCounter() < end && ear.pieces < 400; juce::Thread::sleep (5))
    {
        link->appBeat = juce::jmax (1u, juce::Time::getMillisecondCounter());
        for (auto& slot : link->slots)
            if (heard == nullptr && slot.isAlive() && slot.mode == soul::sendMode)
            {
                heard = &slot;
                std::cout << "  Soul is in " << slot.host.get() << " on \"" << slot.name.get() << "\"\n" << std::flush;
                slot.sending = 1;
                ear.feed.start (slot);
            }
        if (heard != nullptr)
            ear.listen (*heard);
    }
    if (heard == nullptr)
        std::cout << "  No plugin came\n";
    else
        std::cout << "  " << heard->ring.rate << " Hz\n";
    ear.tell();
    return ear.allWell() ? 0 : 1;
}

int main (int argc, char** argv)
{
    juce::JUCEApplicationBase::createInstance = [] () -> juce::JUCEApplicationBase* { return nullptr; };    // JUCE then shrugs off small complaints from X11, as in any app
    juce::ScopedJuceInitialiser_GUI gui;
    const juce::ArgumentList args (argc, argv);
    const auto number = [&] (const char* name, int otherwise) { const auto v = args.getValueForOption (name); return v.isEmpty() ? otherwise : v.getIntValue(); };
    if (args.containsOption ("--watch"))
        return watch (args);
    if (args.containsOption ("--host"))
        return host (number ("--rate", 48000), number ("--block", 512), number ("--seconds", 60));
    struct Runner : juce::UnitTestRunner { void logMessage (const juce::String& m) override { std::cout << m << std::endl; } } runner;
    runner.setAssertOnFailure (false);
    runner.runAllTests();
    int failures = 0;
    for (int i = 0; i < runner.getNumResults(); ++i)
        failures += runner.getResult (i)->failures;
    std::cout << (failures == 0 ? "All passed" : juce::String (failures) + " failed") << std::endl;
    return failures == 0 ? 0 : 1;
}
