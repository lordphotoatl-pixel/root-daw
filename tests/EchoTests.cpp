#include "Testing.h"

using namespace root;

namespace
{

using Buffer = juce::AudioBuffer<float>;
constexpr double kRate = 48000.0;

/** Something like a voice: a buzz at the pitch, shaped by three fixed resonances. */
Buffer singer (double seconds, const std::function<double (double)>& hz, double rate = kRate)
{
    Buffer audio (2, (int) (seconds * rate));
    dsp::Biquad mouth[3];
    const double formants[3] { 700.0, 1150.0, 2600.0 };
    for (int f = 0; f < 3; ++f)
        mouth[f].set (dsp::FilterType::bandpass, formants[f], 9.0, 0.0, rate);
    double phase = 0.0;
    for (int n = 0; n < audio.getNumSamples(); ++n)
    {
        const double f = hz (n / rate);
        phase += f / rate;
        phase -= std::floor (phase);
        double pulse = 0.0;   // band-limited buzz
        for (int k = 1; k * f < 5000.0; ++k)
            pulse += std::cos (phase * k * 2.0 * dsp::kPi) / std::sqrt ((double) k);
        float y = 0.0f;
        for (auto& m : mouth)
            y += m.process ((float) pulse * 0.12f, 0);
        audio.setSample (0, n, y);
        audio.setSample (1, n, y);
    }
    return audio;
}

double pitchOf (const Buffer& audio, double from, double to, double rate = kRate)
{
    dsp::PitchTracker tracker;
    tracker.prepare (rate);
    std::vector<double> found;
    for (int n = (int) ((from - 0.05) * rate); n < (int) (to * rate) && n < audio.getNumSamples(); ++n)
        if (tracker.push (audio.getSample (0, std::max (0, n))) && n > (int) (from * rate) && tracker.getFrequency() > 0.0f)
            found.push_back (tracker.getFrequency());
    if (found.empty())
        return 0.0;
    std::nth_element (found.begin(), found.begin() + (int) found.size() / 2, found.end());
    return found[found.size() / 2];
}

double cents (double a, double b)    { return a > 0.0 && b > 0.0 ? 1200.0 * std::log2 (a / b) : 9999.0; }

/** Energy around a frequency. */
double band (const Buffer& audio, double hz, double q, int from)
{
    dsp::Biquad filter;
    filter.set (dsp::FilterType::bandpass, hz, q, 0.0, kRate);
    double sum = 0.0;
    for (int n = from; n < audio.getNumSamples(); ++n)
        sum += std::pow (filter.process (audio.getSample (0, n), 0), 2.0);
    return 10.0 * std::log10 (sum / (audio.getNumSamples() - from) + 1.0e-12);
}

/** Runs a device on a sound, with its delay taken out. Knobs are given in their own units. */
Buffer through (const char* id, std::initializer_list<std::pair<const char*, double>> knobs, Buffer audio, bool playing = true)
{
    const auto* info = findDevice (id);
    CHECK (info != nullptr);
    if (info == nullptr)
        return audio;
    auto state = makeDeviceState (*info);
    for (const auto& [name, value] : knobs)
    {
        const int index = info->findParam (name);
        CHECK (index >= 0);
        if (index >= 0)
            state.values[(size_t) index] = (float) value;
    }
    DeviceNode node (*info, kRate);
    node.apply (state);
    const int late = node.latency(), length = audio.getNumSamples();
    audio.setSize (2, length + late, true, true);
    for (int at = 0; at < audio.getNumSamples(); at += 480)
    {
        NoteBuffer none;
        node.process (audio.getWritePointer (0, at), audio.getWritePointer (1, at), juce::jmin (480, audio.getNumSamples() - at),
                      { kRate, 120.0, at / kRate * 2.0, playing, false }, none);
    }
    Buffer result (2, length);
    for (int ch = 0; ch < 2; ++ch)
        result.copyFrom (ch, 0, audio, ch, late, length);
    return result;
}

} // namespace

void testEcho (const juce::File& folder)
{
    const float a = 9.0f / 11.0f, chromatic = 1.0f, hard = 0.0f;

    // Doing nothing changes nothing, except that breath and consonants pass exactly.
    {
        dsp::Random random;
        Buffer breath (2, 48000);
        for (int n = 0; n < 48000; ++n)
            for (int ch = 0; ch < 2; ++ch)
                breath.setSample (ch, n, random.bipolar() * 0.1f);
        const auto out = through ("echo.tune", {}, breath);
        float worst = 0.0f;
        for (int n = 4800; n < 40000; ++n)
            worst = juce::jmax (worst, std::abs (out.getSample (0, n) - breath.getSample (0, n)));
        CHECK (worst < 0.002f);
    }

    // A voice 40 cents flat of A3 comes out on A3, from low men to high women.
    for (const double hz : { 82.4, 110.0, 220.0, 440.0, 880.0 })
    {
        const auto voice = singer (1.5, [hz] (double) { return hz * std::exp2 (-40.0 / 1200.0); });
        const auto tuned = through ("echo.tune", { { "scale", chromatic }, { "speed", hard }, { "human", 0.0 } }, voice);
        const double off = cents (pitchOf (tuned, 0.5, 1.4), hz);
        CHECK (std::abs (off) < 4.0);
        if (std::abs (off) >= 4.0)
            std::cout << "    tuning " << hz << " Hz lands " << off << " cents out\n";
        const double change = juce::Decibels::gainToDecibels (tuned.getRMSLevel (0, 24000, 40000) / voice.getRMSLevel (0, 24000, 40000));
        CHECK (std::abs (change) < 1.5);
        if (std::abs (change) >= 1.5)
            std::cout << "    tuning " << hz << " Hz changes the level by " << change << " dB\n";
    }
    {
        // In A major a C goes to C sharp or B, never stays.
        const auto tuned = through ("echo.tune", { { "key", a }, { "scale", 0.0 }, { "speed", hard }, { "human", 0.0 } }, singer (1.2, [] (double) { return 261.63 * 1.01; }));
        CHECK (std::abs (cents (pitchOf (tuned, 0.5, 1.1), 277.18)) < 5.0);
    }

    // An octave up moves the pitch but leaves the mouth where it was. Throat does the opposite.
    {
        const auto voice = singer (1.5, [] (double) { return 175.0; });
        const auto up = through ("echo.tune", { { "amount", 0.0 }, { "shift", 1.0 } }, voice);
        CHECK (std::abs (cents (pitchOf (up, 0.5, 1.4), 350.0)) < 5.0);
        // Moving everything up would put the resonance at 700 up at 1400.
        const double kept = band (up, 700.0, 3.0, 24000) - band (up, 1400.0, 3.0, 24000), was = band (voice, 700.0, 3.0, 24000) - band (voice, 1400.0, 3.0, 24000);
        CHECK (std::abs (kept - was) < 4.0);
        if (std::abs (kept - was) >= 4.0)
            std::cout << "    the mouth changes by " << kept - was << " dB with the pitch\n";
        const auto small = through ("echo.tune", { { "amount", 0.0 }, { "formant", 1.0 } }, voice);
        CHECK (std::abs (cents (pitchOf (small, 0.5, 1.4), 175.0)) < 5.0);
        const double before = band (voice, 1700.0, 2.0, 24000) - band (voice, 750.0, 2.0, 24000);
        const double after = band (small, 1700.0, 2.0, 24000) - band (small, 750.0, 2.0, 24000);
        CHECK (after > before + 3.0);
        if (after <= before + 3.0)
            std::cout << "    throat moves the resonances by only " << after - before << " dB\n";
    }

    // A third above in C major: C gets E, D gets F.
    for (const auto& [sung, third] : { std::pair (261.63, 329.63), std::pair (293.66, 349.23) })
    {
        const auto out = through ("echo.harmony", { { "voice2", 0.0 }, { "lead", 0.0 }, { "human", 0.0 }, { "spread", 0.0 }, { "level", 1.0 } },
                                  singer (1.2, [hz = sung] (double) { return hz; }));
        CHECK (std::abs (cents (pitchOf (out, 0.5, 1.1), third)) < 6.0);
    }

    // The channel strip: esses come down, vowels don't, and the gate closes in the gaps.
    {
        const auto hiss = [] (float level)
        {
            Buffer audio (2, 24000);
            dsp::Random random;
            dsp::Biquad filter;
            filter.set (dsp::FilterType::bandpass, 6500.0, 1.5, 0.0, kRate);
            for (int n = 0; n < audio.getNumSamples(); ++n)
            {
                const float x = filter.process (random.bipolar(), 0) * level;
                audio.setSample (0, n, x);
                audio.setSample (1, n, x);
            }
            return audio;
        };
        const std::initializer_list<std::pair<const char*, double>> off { { "deess", 0.0 }, { "comp", 0.0 } }, on { { "deess", 0.8 }, { "comp", 0.0 } };
        const double reduced = band (through ("echo.channel", on, hiss (0.6f)), 6500.0, 1.0, 4800) - band (through ("echo.channel", off, hiss (0.6f)), 6500.0, 1.0, 4800);
        CHECK (reduced < -6.0 && reduced > -30.0);
        const auto vowel = singer (0.5, [] (double) { return 200.0; });
        CHECK (std::abs (band (through ("echo.channel", on, vowel), 700.0, 1.0, 4800) - band (through ("echo.channel", off, vowel), 700.0, 1.0, 4800)) < 0.7);
        const auto quiet = through ("echo.channel", { { "gate", 1.0 }, { "comp", 0.0 }, { "deess", 0.0 } }, hiss (0.02f));
        CHECK (quiet.getRMSLevel (0, 12000, 12000) < 0.05f * hiss (0.02f).getRMSLevel (0, 12000, 12000));
        // Compression evens out loud and soft.
        const auto spread = [&] (double amount)
        {
            auto loud = vowel, soft = vowel;
            soft.applyGain (0.18f);
            return band (through ("echo.channel", { { "comp", amount }, { "deess", 0.0 } }, loud), 700.0, 1.0, 12000)
                     - band (through ("echo.channel", { { "comp", amount }, { "deess", 0.0 } }, soft), 700.0, 1.0, 12000);
        };
        CHECK (spread (1.0) < spread (0.0) - 5.0);
    }

    // The space: echoes land on the beat and duck under the voice.
    {
        Buffer click (2, 96000);
        click.clear();
        for (int n = 0; n < 20; ++n)
            for (int ch = 0; ch < 2; ++ch)
                click.setSample (ch, n, 0.5f);
        const auto out = through ("echo.space", { { "room", 0.0 }, { "echoes", 1.0 }, { "duck", 0.0 }, { "drift", 0.0 } }, click);
        CHECK (out.getMagnitude (23900, 300) > 0.05f && out.getMagnitude (4000, 19000) < 0.005f && out.getMagnitude (47900, 300) > 0.01f);
    }

    // Tuning a clip in a song doesn't make it late: an early-running track lines up to the sample.
    {
        Engine engine;
        engine.prepare (kRate, 0);
        Session session (engine);
        CHECK (session.createProject (folder, "Echo").wasOk());
        const auto file = folder.getChildFile ("breath.wav");
        Buffer burst (1, 48000);
        burst.clear();
        dsp::Random random;
        for (int n = 12000; n < 36000; ++n)
            burst.setSample (0, n, random.bipolar() * 0.3f);
        writeWav (file, burst, kRate);
        const int plain = session.getProject().tracks[0].id;
        session.importFiles ({ file }, plain, 0.0);
        for (int i = 0; i < 500 && session.isLoading(); ++i)
            juce::MessageManager::getInstance()->runDispatchLoopUntil (10);
        session.edit ([&] (Project& p) { p.addDevice (plain, "echo.tune"); p.loopStart = 0.3; p.loopEnd = 0.5; });
        FakeDevice device (engine, 256);
        for (const bool loop : { false, true })
        {
            session.adjust ([&] (Project& p) { p.loopOn = loop; });
            engine.seek (loop ? 14400 : 0);
            engine.play();
            const auto heard = device.run (120);
            engine.stop();
            device.run (40);
            float worst = 0.0f;
            for (int n = 600; n < 30000; ++n)
            {
                const int source = loop ? 14400 + n % 9600 : n;
                if (loop && n % 9600 < 600)
                    continue;   // the short fade that hides the jump
                worst = juce::jmax (worst, std::abs (heard.getSample (0, n) - burst.getSample (0, source)));
            }
            CHECK (worst < 0.01f);
            if (worst >= 0.01f)
                std::cout << "    " << (loop ? "looped" : "straight") << " playback is off by " << worst << "\n";
        }
    }
}
