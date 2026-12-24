#include "Testing.h"
#include "devices/Mastering.h"
#include "engine/MixCheck.h"

using namespace root;
using namespace mastering;

namespace
{
constexpr double kRate = 48000.0;
using Values = std::vector<float>;

/** The machine by itself, with a block size that isn't a round number. */
juce::AudioBuffer<float> run (const Values& values, juce::AudioBuffer<float> sound, std::array<float, 5>* shown = nullptr)
{
    const auto machine = findDevice (kMastering)->create (kRate);
    machine->reset();
    for (int at = 0; at < sound.getNumSamples(); at += 377)
        machine->process (sound.getWritePointer (0, at), sound.getWritePointer (1, at), juce::jmin (377, sound.getNumSamples() - at), values.data(), nullptr, {});
    if (shown != nullptr)
        for (int i = 0; i < 5; ++i)
            (*shown)[(size_t) i] = machine->shown[(size_t) i].load();
    return sound;
}

Values flat()
{
    Values v;
    for (const auto& p : findDevice (kMastering)->params)
        v.push_back (p.initial);
    return v;
}
void set (Values& v, int knob, float to)    { v[(size_t) knob] = put (knob, to); }

float levelDb (const juce::AudioBuffer<float>& b, int ch = 0)
{
    const int from = b.getNumSamples() / 2;
    return juce::Decibels::gainToDecibels (b.getRMSLevel (ch, from, b.getNumSamples() - from), -120.0f);
}

/** Drums, a bass and a chord, a bit different on each side. */
juce::AudioBuffer<float> music (double seconds, float loud = 0.3f)
{
    juce::Random random (11);
    juce::AudioBuffer<float> b (2, (int) (seconds * kRate));
    for (int n = 0; n < b.getNumSamples(); ++n)
    {
        const double t = n / kRate, beat = std::fmod (t, 0.5);
        const double drum = std::sin (340.0 * std::exp (-beat * 20.0) * beat) * std::exp (-beat * 9.0) + 0.3 * (random.nextDouble() * 2.0 - 1.0) * std::exp (-std::fmod (t + 0.25, 0.5) * 30.0), bass = 0.5 * std::sin (t * 2.0 * 3.14159265 * 55.0);
        for (int ch = 0; ch < 2; ++ch)
            b.setSample (ch, n, loud * (float) (drum + bass + 0.2 * std::sin (t * 2.0 * 3.14159265 * (ch == 0 ? 440.0 : 554.4)) + 0.05 * std::sin (t * 2.0 * 3.14159265 * 6000.0)));
    }
    return b;
}

SoundProfile sumUp (const juce::AudioBuffer<float>& b, double rate = kRate)
{
    Profiler profiler (rate);
    profiler.process (b.getReadPointer (0), b.getReadPointer (1), b.getNumSamples());
    return profiler.finish();
}
}

void testMastering (const juce::File& folder)
{
    const auto& info = *findDevice (kMastering);
    CHECK (info.params.size() == (size_t) kCount);
    for (int k = 0; k < kCount; ++k)
        CHECK (near (put (k, get (k, 0.3f)), 0.3, 0.001) || info.params[(size_t) k].choices > 1);

    // Flat is really flat: the same sound, only as late as it says.
    const auto song = music (6.0);
    const int late = info.create (kRate)->latency();
    {
        const auto same = run (flat(), song);
        float most = 0.0f;
        for (int ch = 0; ch < 2; ++ch)
            for (int n = late; n < same.getNumSamples(); ++n)
                most = juce::jmax (most, std::abs (same.getSample (ch, n) - song.getSample (ch, n - late)));
        CHECK (most < 1.0e-4f);
    }

    // The tone controls do what the picture shows, at every place on it.
    {
        auto v = flat();
        set (v, eqOn, 1.0f);
        set (v, lowCut, 40.0f);
        set (v, lowGain, 5.0f);
        set (v, bodyFrequency, 350.0f);
        set (v, bodyGain, -6.0f);
        set (v, presenceGain, 4.0f);
        set (v, airGain, 6.0f);
        for (const double hz : { 25.0, 60.0, 120.0, 350.0, 900.0, 3000.0, 6000.0, 14000.0 })
        {
            const auto in = sine (hz, kRate, 1.0, 0.05f, 2);
            CHECK (near (levelDb (run (v, in)) - levelDb (in), getToneAt (v, hz, kRate), 0.15));
        }
        set (v, eqOn, 0.0f);
        const auto in = sine (350.0, kRate, 1.0, 0.05f, 2);
        CHECK (near (levelDb (run (v, in)), levelDb (in), 0.02));
    }

    // The compressor evens out one part of the range and leaves the others.
    {
        auto v = flat();
        set (v, evenOn, 1.0f);
        set (v, evenLow, -30.0f);
        set (v, ratio, 4.0f);
        std::array<float, 5> shown {};
        const auto low = sine (60.0, kRate, 2.0, 0.5f, 2), high = sine (9000.0, kRate, 2.0, 0.5f, 2);
        const float down = levelDb (low) - levelDb (run (v, low, &shown));
        CHECK (down > 10.0f && down < 22.0f && near (shown[downLow], down, 2.0) && shown[downHigh] < 0.1f);
        CHECK (near (levelDb (run (v, high)), levelDb (high), 0.1));
    }

    // Width: nothing left of the sides at 0, twice as much at 200%, and what both sides share stays.
    {
        juce::AudioBuffer<float> sides (2, (int) kRate);
        for (int n = 0; n < sides.getNumSamples(); ++n)
            for (int ch = 0; ch < 2; ++ch)
                sides.setSample (ch, n, 0.1f * (float) std::sin (n * 0.13) * (ch == 0 ? 1.0f : -1.0f));
        const auto middle = sine (1000.0, kRate, 1.0, 0.1f, 2);
        for (const float wide : { 0.0f, 2.0f })
        {
            auto v = flat();
            set (v, colourOn, 1.0f);
            for (const int k : { widthLow, widthMid, widthHigh })
                set (v, k, wide);
            CHECK (near (levelDb (run (v, middle)), levelDb (middle), 0.05));
            const float after = levelDb (run (v, sides));
            CHECK (wide > 0.0f ? near (after, levelDb (sides) + 6.02, 0.1) : after < -80.0f);
            std::array<float, 5> shown {};
            run (v, sides, &shown);
            CHECK (wide > 0.0f ? shown[alike] < -0.9f : shown[alike] > -0.1f);
        }
    }

    // The limiter holds every peak, also between the samples.
    for (const float push : { 6.0f, 18.0f })
    {
        auto v = flat();
        set (v, limitOn, 1.0f);
        set (v, level, push);
        set (v, ceiling, -1.0f);
        const auto after = sumUp (run (v, song));
        CHECK (after.truePeakDb < -0.9f && after.truePeakDb > -2.5f && after.loudness > sumUp (song).loudness + 3.0f);
    }

    // Every style gives sensible sound, and pushing every knob to either end gives no nonsense.
    for (const auto& style : getStyles())
    {
        const auto v = getValues (style);
        CHECK (v.size() == (size_t) kCount && style.loudness <= -7.0f && style.loudness >= -18.0f);
        const auto after = sumUp (run (v, song));
        CHECK (after.loudness > -35.0f && after.truePeakDb < 0.0f);
    }
    juce::Random random (5);
    for (int turn = 0; turn < 60; ++turn)
    {
        Values v ((size_t) kCount);
        for (auto& x : v)
            x = turn == 0 ? 0.0f : turn == 1 ? 1.0f : random.nextBool() ? (float) random.nextInt (2) : random.nextFloat();
        const auto out = run (v, music (0.5, 1.0f));
        bool fine = true;
        for (int ch = 0; ch < 2; ++ch)
            for (int n = 0; n < out.getNumSamples(); ++n)
                fine = fine && std::isfinite (out.getSample (ch, n)) && std::abs (out.getSample (ch, n)) < 1000.0f;
        CHECK (fine);
    }

    // Summing up a song: how loud, and where in the range.
    {
        const auto tone = sumUp (sine (1000.0, kRate, 5.0, 0.1f, 2)), quieter = sumUp (sine (1000.0, kRate, 5.0, 0.01f, 2));
        CHECK (near (tone.loudness, -20.0, 0.3) && near (quieter.loudness, -40.0, 0.3) && near (tone.truePeakDb, -20.0, 0.2));
        const auto top = std::max_element (tone.bands.begin(), tone.bands.end()) - tone.bands.begin();
        CHECK (near (std::log2 (SoundProfile::frequencyOf ((int) top) / 1000.0), 0.0, 0.17));
        CHECK (near (tone.bands[(size_t) top], quieter.bands[(size_t) top], 0.2));      // the same tone, however loud
        CHECK (sumUp (juce::AudioBuffer<float> (2, 0)).isSilent());
        juce::AudioBuffer<float> nothing (2, 96000);
        nothing.clear();
        CHECK (sumUp (nothing).isSilent());
    }

    // The song to compare with: copied in, saved, not undone, heard only at the output, and gone when it's taken out.
    const auto place = folder.getChildFile ("mastering");
    place.createDirectory();
    const auto other = place.getChildFile ("Somebody else.wav"), mine = place.getChildFile ("mine.wav");
    writeWav (other, sine (2000.0, kRate, 3.0, 0.4f, 2), kRate);
    writeWav (mine, sine (200.0, kRate, 3.0, 0.1f, 2), kRate);
    Engine engine;
    engine.prepare (kRate, 0);
    juce::File projectFile;
    const auto at = [] (const juce::AudioBuffer<float>& b, double hz)
    {
        double re = 0.0, im = 0.0;
        for (int n = 0; n < b.getNumSamples(); ++n)
        {
            re += b.getSample (0, n) * std::cos (2.0 * 3.14159265358979 * hz * n / kRate);
            im += b.getSample (0, n) * std::sin (2.0 * 3.14159265358979 * hz * n / kRate);
        }
        return 2.0 * std::sqrt (re * re + im * im) / b.getNumSamples();
    };
    {
        Session session (engine);
        CHECK (session.createProject (place, "Compared").wasOk());
        projectFile = session.getProjectFile();
        session.importFiles ({ mine }, session.getProject().tracks[0].id, 0.0);
        waitForSession (session);
        session.setReference (other);
        waitForSession (session);
        const auto file = session.getProject().reference;
        CHECK (file.existsAsFile() && file != other && file.isAChildOf (projectFile.getParentDirectory()) && session.getReference() != nullptr);
        session.edit ([] (Project& p) { p.addDevice (Project::kMaster, kMastering); });
        CHECK (session.undo() && session.getProject().reference == file && session.getProject().masterDevices.empty());

        FakeDevice device (engine, 480);
        engine.play();
        device.run (10);
        auto out = device.run (50);
        const double normal = at (out, 200.0);
        CHECK (normal > 0.05 && at (out, 2000.0) < 0.001);
        std::array<float, 2048> l, r;
        engine.mixScope.read (l.data(), r.data(), (int) l.size());                 // asking is what turns it on
        engine.referenceGain = 0.5f;
        engine.hearReference = true;
        device.run (10);
        out = device.run (50);
        CHECK (at (out, 200.0) < 0.001 && near (at (out, 2000.0), 0.2, 0.01));
        engine.mixScope.read (l.data(), r.data(), (int) l.size());                 // the meters still show the mix
        CHECK (near (*std::max_element (l.begin(), l.end()), normal, 0.01));
        CHECK (engine.referencePosition.load() > 0);
        engine.hearReference = false;
        device.run (10);
        CHECK (at (device.run (50), 2000.0) < 0.001);
        engine.hearReference = true;                                                // left on, it's still never in an export
        ExportSettings settings { place.getChildFile ("out.wav"), 0.0, 2.0 };
        CHECK (exportMix (buildMix (session.getProject(), session.getPool(), kRate), kRate, settings, [] (double) { return true; }).result.wasOk());
        juce::String error;
        const auto made = session.getPool().loadFile (settings.file, kRate, error);
        CHECK (made != nullptr && at (made->buffer, 2000.0) < 0.001 && at (made->buffer, 200.0) > 0.05);
        engine.hearReference = false;
        session.stopTransport();
        device.run (10);

        // Listening to the whole song beside it
        MixCheck check;
        std::optional<SoundProfile> heard;
        check.start (buildMix (session.getProject(), session.getPool(), kRate), kRate, session.getProject().getLength(), [&] (const SoundProfile& p) { heard = p; });
        for (int i = 0; i < 500 && ! heard.has_value(); ++i)
            juce::MessageManager::getInstance()->runDispatchLoopUntil (10);
        CHECK (heard.has_value() && near (heard->loudness, sumUp (sine (200.0, kRate, 3.0, 0.1f, 2)).loudness, 0.3));
        heard.reset();
        check.start (buildMix (session.getProject(), session.getPool(), kRate), kRate, 3000.0, [&] (const SoundProfile& p) { heard = p; });
        check.stop();
        juce::MessageManager::getInstance()->runDispatchLoopUntil (100);
        CHECK (! heard.has_value() && ! check.isRunning());

        CHECK (session.save().wasOk() && session.saveCopy (place, "Its copy").wasOk());
    }
    {
        Session session (engine);
        CHECK (session.openProject (place.getChildFile ("Its copy").getChildFile ("Its copy.root")).wasOk());
        waitForSession (session);
        CHECK (session.getReference() != nullptr && session.getProject().reference.isAChildOf (place.getChildFile ("Its copy")));
        CHECK (session.openProject (projectFile).wasOk());
        waitForSession (session);
        CHECK (session.getReference() != nullptr);
        session.setReference ({});
        CHECK (session.getReference() == nullptr && session.getProject().reference == juce::File());
        session.setReference (place.getChildFile ("not there.wav"));
        waitForSession (session);
        CHECK (session.getReference() == nullptr);
    }
}
