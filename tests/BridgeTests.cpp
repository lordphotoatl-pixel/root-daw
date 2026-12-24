#include "Testing.h"
#include "devices/Plugins.h"

using namespace root;

static constexpr double kBridgeRate = 48000.0;

void setBridgeName (const juce::String& name)
{
   #if JUCE_WINDOWS
    _putenv_s ("ROOT_BRIDGE", name.toRawUTF8());
   #else
    setenv ("ROOT_BRIDGE", name.toRawUTF8(), 1);
   #endif
}

/** Sound the two sides pass to each other, on clocks that differ. Gives what was heard, and whether it stayed exact. */
static std::vector<float> passAlong (Bridge& from, Bridge& to, int lane, double writeRate, int writeBlock, double readRate, int readBlock, double seconds, bool& exact)
{
    BridgeReader reader;
    std::vector<float> heard, block ((size_t) writeBlock), left ((size_t) readBlock), right ((size_t) readBlock);
    double writeTime = 0.0, readTime = 0.0;
    juce::int64 sent = 0;
    exact = true;
    while (readTime < seconds)
        if (writeTime <= readTime)
        {
            for (auto& s : block)
                s = 0.5f * (float) std::sin (juce::MathConstants<double>::twoPi * 440.0 * (double) sent++ / 48000.0);
            CHECK (from.write (Bridge::toRoot, lane, block.data(), block.data(), writeBlock, std::round (writeRate / 100.0) * 100.0));
            writeTime += writeBlock / writeRate;
        }
        else
        {
            if (reader.read (to.getRing (Bridge::toRoot, lane), left.data(), right.data(), readBlock, std::round (readRate / 100.0) * 100.0))
            {
                heard.insert (heard.end(), left.begin(), left.end());
                exact = exact && reader.isExact();
            }
            else if (! heard.empty())
                heard.push_back (99.0f);    // a gap
            readTime += readBlock / readRate;
        }
    return heard;
}

/** The furthest a sound is from a pure tone: the size of what's left of it after its own second difference is taken out. */
static float roughness (const std::vector<float>& sound, size_t from)
{
    const float c = 2.0f * std::cos (juce::MathConstants<float>::twoPi * 440.0f / 48000.0f);
    float worst = 0.0f;
    for (size_t n = from + 2; n < sound.size(); ++n)
        worst = std::max (worst, std::abs (sound[n] - c * sound[n - 1] + sound[n - 2]));
    return worst;
}

void testBridge (const juce::File& folder)
{
    setBridgeName ("-test-" + juce::String::toHexString (juce::Random::getSystemRandom().nextInt()));
    const auto one = Bridge::open(), two = Bridge::open();
    CHECK (one != nullptr && two != nullptr);
    if (one == nullptr || two == nullptr)
        return;

    // The same clock: every sample arrives as it was, whatever the blocks.
    bool exact = false;
    int lane = 0;
    for (const auto& [writeBlock, readBlock] : { std::pair (64, 480), std::pair (2048, 32), std::pair (441, 512) })
    {
        const auto heard = passAlong (*one, *two, lane++, 48000.0, writeBlock, 48000.0, readBlock, 3.0, exact);
        CHECK (exact && heard.size() > 100000 && roughness (heard, 200) < 1.0e-5f);
    }
    // Clocks 0.02% apart for five minutes, either way: no gaps and no clicks.
    for (const double drift : { 1.0002, 0.9998 })
    {
        const auto heard = passAlong (*one, *two, lane++, 48000.0 * drift, 256, 48000.0, 480, 300.0, exact);
        CHECK (! exact && heard.size() > 14000000 && roughness (heard, 200) < 0.004f);
    }
    // Only one program may write to a lane, until it stops.
    std::array<float, 64> quiet {};
    CHECK (one->write (Bridge::fromRoot, 7, quiet.data(), quiet.data(), 64, kBridgeRate));
    CHECK (! two->write (Bridge::fromRoot, 7, quiet.data(), quiet.data(), 64, kBridgeRate));
    juce::Thread::sleep (600);
    CHECK (two->write (Bridge::fromRoot, 7, quiet.data(), quiet.data(), 64, kBridgeRate));

    // Root's side: a track goes out on lane 2, and another one hears lane 7.
    Engine engine;
    engine.prepare (kBridgeRate, 0);
    engine.openBridge();
    Session session (engine);
    CHECK (session.createProject (folder, "Bridge").wasOk());
    session.edit ([] (Project& p)
    {
        auto& t = p.tracks[0];
        t.input = Outside::kBridge + 12;
        t.stereoInput = true;
        t.monitor = true;
        t.output = DirectOut::to (Outside::kBridge + 2);
    });
    FakeDevice audio (engine, 128);
    BridgeReader reader;
    std::vector<float> back, left (128), right (128);
    int sent = 0;
    for (int i = 0; i < 500; ++i)
    {
        for (int n = 0; n < 128; ++n, ++sent)
        {
            left[(size_t) n] = 0.5f * (float) std::sin (juce::MathConstants<double>::twoPi * 440.0 * sent / 48000.0);
            right[(size_t) n] = -left[(size_t) n];
        }
        CHECK (one->write (Bridge::toRoot, 6, left.data(), right.data(), 128, kBridgeRate));
        audio.run (1);
        if (reader.read (one->getRing (Bridge::fromRoot, 1), left.data(), right.data(), 128, kBridgeRate))
            for (size_t n = 0; n < 128; ++n)
            {
                back.push_back (left[n]);
                CHECK (near (left[n], -right[n], 1e-6));
            }
    }
    CHECK (engine.isBridgeAlive (6) && ! engine.isBridgeAlive (5));
    CHECK (back.size() > 40000 && roughness (back, 2000) < 1.0e-5f && *std::max_element (back.begin() + 2000, back.end()) > 0.49f);
}

/** The plugin that goes into other DAWs, with a stand-in for Root at the other end. */
void testBridgePlugin()
{
    setBridgeName ("-plugin-" + juce::String::toHexString (juce::Random::getSystemRandom().nextInt()));
    juce::File bundle (ROOT_BRIDGE_PLUGIN);
    while (bundle.getParentDirectory() != bundle && ! (bundle.isDirectory() && bundle.hasFileExtension ("vst3")))
        bundle = bundle.getParentDirectory();
    juce::AudioPluginFormatManager formats;
    juce::addDefaultFormatsToManager (formats);
    juce::OwnedArray<juce::PluginDescription> types;
    for (auto* format : formats.getFormats())
        if (format->getName() == "VST3")
            format->findAllTypesForFile (types, bundle.getFullPathName());
    CHECK (types.size() == 1 && types[0]->name == "Root Bridge" && types[0]->manufacturerName == "Shenaniganz");
    if (types.size() != 1)
        return;
    juce::String error;
    const auto plugin = PluginProcessor::open (formats, *types[0], kBridgeRate, false, error);
    const auto root = Bridge::open();
    CHECK (plugin != nullptr && root != nullptr);
    if (plugin == nullptr || root == nullptr)
        return;
    const auto knob = [&] (const char* name) -> juce::AudioProcessorParameter*
    {
        for (auto* p : plugin->getInstance()->getParameters())
            if (p->getName (50) == name)
                return p;
        return nullptr;
    };
    NoteBuffer notes;
    BridgeReader reader;
    std::array<float, 256> left, right, inL, inR;
    float outNow = 0.0f, rootHears = 0.0f;
    // Root sends back three quarters of what it hears.
    const auto run = [&] (int blocks, float level, int lane, bool rootThere)
    {
        for (int i = 0; i < blocks; ++i)
        {
            left.fill (level);
            right.fill (level);
            plugin->processWhole (left.data(), right.data(), 256, notes, {});
            outNow = left[255];
            if (rootThere)
            {
                reader.read (root->getRing (Bridge::toRoot, lane), inL.data(), inR.data(), 256, kBridgeRate);
                rootHears = inL[255];
                for (auto* s : { &inL, &inR })
                    for (auto& x : *s)
                        x *= 0.75f;
                root->write (Bridge::fromRoot, lane, inL.data(), inR.data(), 256, kBridgeRate);
            }
        }
    };
    run (50, 0.4f, 0, true);
    CHECK (near (rootHears, 0.4, 1e-5) && near (outNow, 0.4, 1e-5));     // sending leaves the sound alone
    knob ("Mode")->setValue (0.5f);
    run (50, 0.0f, 0, true);
    knob ("Mode")->setValue (1.0f);
    knob ("Lane")->setValue (4.0f / 7.0f);
    run (20, 0.4f, 4, false);
    CHECK (near (outNow, 0.4, 1e-5));                                    // an insert with no Root lets the sound by
    run (50, 0.4f, 4, true);
    CHECK (near (rootHears, 0.4, 1e-5) && near (outNow, 0.3, 1e-5));

    // It works out how late the way through Root is.
    CHECK (plugin->latency() == 0);
    knob ("Measure delay")->setValue (1.0f);
    for (int i = 0; i < 300 && plugin->latency() == 0; ++i)
    {
        run (2, 0.4f, 4, true);
        juce::MessageManager::getInstance()->runDispatchLoopUntil (2);
    }
    const int late = plugin->latency();
    CHECK (late > 256 && late < 4096);
    juce::MessageManager::getInstance()->runDispatchLoopUntil (50);
    run (50, 0.0f, 4, true);
    std::vector<float> heard;
    for (int i = 0; i < 40; ++i)
    {
        left.fill (0.0f);
        right.fill (0.0f);
        if (i == 0)
            left[0] = right[0] = 0.8f;
        plugin->processWhole (left.data(), right.data(), 256, notes, {});
        heard.insert (heard.end(), left.begin(), left.end());
        reader.read (root->getRing (Bridge::toRoot, 4), inL.data(), inR.data(), 256, kBridgeRate);
        for (auto* s : { &inL, &inR })
            for (auto& x : *s)
                x *= 0.75f;
        root->write (Bridge::fromRoot, 4, inL.data(), inR.data(), 256, kBridgeRate);
    }
    const auto loudest = std::max_element (heard.begin(), heard.end());
    CHECK (near (*loudest, 0.6, 1e-4) && loudest - heard.begin() == late);
}
