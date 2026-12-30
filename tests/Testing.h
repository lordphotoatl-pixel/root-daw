#pragma once

#include "engine/Export.h"
#include <atomic>
#include <cmath>
#include <iostream>
#include <thread>

inline std::atomic<int> failures = 0, checks = 0;

#define CHECK(condition) \
    do { ++checks; if (! (condition)) { ++failures; std::cout << "  FAILED line " << __LINE__ << ": " #condition "\n"; } } while (false)

inline bool near (double a, double b, double tolerance)    { return std::abs (a - b) <= tolerance; }

/** Every machine that fits, several at once, as the engine plays them. ROOT_ONLY names the ones to look at, with commas between. */
inline int eachDevice (const std::function<bool (const root::DeviceInfo&)>& fits, const std::function<void (const root::DeviceInfo&)>& look)
{
    const auto only = juce::StringArray::fromTokens (juce::SystemStats::getEnvironmentVariable ("ROOT_ONLY", {}), ",", {});
    std::vector<const root::DeviceInfo*> all;
    for (const auto& info : root::deviceCatalogue())
        if (fits (info) && (only.isEmpty() || only.contains (info.id)))
            all.push_back (&info);
    std::atomic<size_t> next { 0 };
    std::vector<std::thread> threads;
    for (int i = 0; i < juce::jmax (1, juce::SystemStats::getNumCpus()); ++i)
        threads.emplace_back ([&]
        {
            juce::ScopedNoDenormals noDenormals;
            for (size_t at; (at = next++) < all.size();)
                look (*all[at]);
        });
    for (auto& thread : threads)
        thread.join();
    return only.isEmpty() ? (int) all.size() : -1;
}

/** Other random knobs than usual, for looking further than the usual run does. */
inline int extraSeed()    { return juce::SystemStats::getEnvironmentVariable ("ROOT_SEED", "0").getIntValue(); }

inline juce::AudioBuffer<float> sine (double frequency, double rate, double seconds, float level = 0.5f, int channels = 1)
{
    juce::AudioBuffer<float> buffer (channels, (int) (rate * seconds));
    for (int ch = 0; ch < channels; ++ch)
        for (int n = 0; n < buffer.getNumSamples(); ++n)
            buffer.setSample (ch, n, level * (float) std::sin (juce::MathConstants<double>::twoPi * frequency * n / rate));
    return buffer;
}

inline void writeWav (const juce::File& file, const juce::AudioBuffer<float>& buffer, double rate)
{
    file.deleteFile();
    std::unique_ptr<juce::OutputStream> stream (file.createOutputStream());
    auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions{}
                      .withSampleRate (rate).withNumChannels (buffer.getNumChannels()).withBitsPerSample (24));
    writer->writeFromAudioSampleBuffer (buffer, 0, buffer.getNumSamples());
}

/** Runs the engine as an audio device would, optionally wiring its output back to its input after a delay. */
struct FakeDevice
{
    FakeDevice (root::Engine& e, int block, int loopbackDelay = 0) : engine (e), blockSize (block), delay (loopbackDelay) {}

    juce::AudioBuffer<float> run (int numBlocks)
    {
        juce::AudioBuffer<float> result (2, numBlocks * blockSize);
        for (int b = 0; b < numBlocks; ++b)
        {
            juce::AudioBuffer<float> in (2, blockSize), out (2, blockSize);
            in.clear();
            for (int n = 0; n < blockSize; ++n)
            {
                const auto from = (juce::int64) played.size() - delay + n;
                if (delay > 0 && from >= 0 && from < (juce::int64) played.size())
                    in.setSample (0, n, played[(size_t) from]);
            }
            engine.process (in.getArrayOfReadPointers(), 2, out.getArrayOfWritePointers(), 2, blockSize);
            for (int ch = 0; ch < 2; ++ch)
                result.copyFrom (ch, b * blockSize, out, ch, 0, blockSize);
            for (int n = 0; n < blockSize; ++n)
                played.push_back (out.getSample (0, n));
        }
        return result;
    }

    root::Engine& engine;
    int blockSize, delay;
    std::vector<float> played;
};

void testCatalogue();
void testEveryEffect();
void testEffectAccuracy();
void testInstruments();
void testNoteMachines();
void testNotes (const juce::File& folder);
void testEcho (const juce::File& folder);
void testPoor (const juce::File& folder);
void testInbox (const juce::File& folder);
void testPitchEditor (const juce::File& folder);
void testTakes (const juce::File& folder);
void testStomp();
void testChords();
void testRacks (const juce::File& folder);
void testGroups (const juce::File& folder);
void testGroupTiming (const juce::File& folder);
void testAutomation (const juce::File& folder);
void testWritingAutomation (const juce::File& folder);
void testBackups (const juce::File& folder);
void testLoudness (const juce::File& folder);
void testMastering (const juce::File& folder);
void testTemplates (const juce::File& folder);
void testAutoMix (const juce::File& folder);
void measureTemplates (const juce::File& folder, const juce::String& only);
void playSounds (const juce::File& folder);
void testRecovery (const juce::File& folder);
void waitForSession (root::Session& session);
void testPlugins (const juce::File& folder);
void testPresets (const juce::File& folder);
void testSeparatePlugins (const juce::File& folder);
void testAudioUnits (const juce::File& folder);
void testMonoPlugins (const juce::File& folder);
void testShells (const juce::File& folder);
void setBridgeName (const juce::String& name);
void testBridge (const juce::File& folder);
void testBridgePlugin();
void testRemote (const juce::File& folder);
int scanPretendShell (const juce::StringArray& arguments);
void testGraph();
void testDraggingThePlayhead (const juce::File& folder);
void testMovingClips (const juce::File& folder);
void testSidechain (const juce::File& folder);
void testVcas (const juce::File& folder);
void testDirectOuts (const juce::File& folder);
void testLowLatency (const juce::File& folder);
void testLatePlaying (const juce::File& folder);
void testHardwareInsert (const juce::File& folder);
void testPrinting (const juce::File& folder);
void testMeters (const juce::File& folder);
void testMagnets();
/** The windows themselves. Goes round everything, or only the parts that are named. */
int testUi (const juce::File& folder, const juce::StringArray& only);
void testRealTime (const juce::File& folder);
