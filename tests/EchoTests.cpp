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

/** Sung words with gaps between them, some loud and some soft, with as much of everything as a well recorded voice has. */
Buffer phrases (double seconds)
{
    Buffer audio (2, (int) (seconds * kRate));
    const std::array<std::pair<double, double>, 10> shape {{ { 100, 52 }, { 200, 60 }, { 630, 59 }, { 1000, 54 }, { 2000, 52 }, { 4000, 49.5 }, { 8000, 47 }, { 12500, 44 }, { 16000, 41 }, { 24000, 30 } }};
    double phase = 0.0, hz = 175.0;
    std::array<float, 100> amount {};
    for (int n = 0; n < audio.getNumSamples(); ++n)
    {
        const double t = n / kRate, word = std::fmod (t, 0.6);
        if (n % 256 == 0)
        {
            hz = 175.0 + 40.0 * std::sin (t * 1.3) + 4.0 * std::sin (t * 33.0);
            for (int k = 1; k < 100; ++k)
            {
                const double f = k * hz;
                size_t i = 0;
                while (i + 2 < shape.size() && f > shape[i + 1].first)
                    ++i;
                const double along = std::log (f / shape[i].first) / std::log (shape[i + 1].first / shape[i].first), db = shape[i].second + along * (shape[i + 1].second - shape[i].second);
                amount[(size_t) k] = f > 17000.0 ? 0.0f : (float) std::pow (10.0, (db - 75.0 - 10.0 * std::log10 (std::max (1.0, 0.23 * k))) / 20.0);
            }
        }
        phase += hz / kRate;
        phase -= std::floor (phase);
        float x = 0.0f;
        for (int k = 1; k < 100; ++k)
            if (amount[(size_t) k] > 0.0f)
                x += amount[(size_t) k] * (float) std::cos (2.0 * dsp::kPi * std::fmod (phase * k + 0.37 * k * k, 1.0));
        const auto open = (float) std::clamp (std::min (word / 0.03, (0.42 - word) / 0.05), 0.0, 1.0);
        x *= open * (std::fmod (t, 4.8) > 2.4 ? 0.3f : 1.0f);
        audio.setSample (0, n, x);
        audio.setSample (1, n, x);
    }
    return audio;
}

/** The same through something bought at a till: hiss, a hum, a box around it, and nothing at the top. */
Buffer cheap (const Buffer& good, float hissLevel = 0.004f, float humLevel = 0.006f, double top = 6000.0)
{
    auto audio = good;
    dsp::Random random;
    random.seed = 77;
    dsp::Biquad box, thin, dull, dull2;
    box.set (dsp::FilterType::peaking, 450.0, 1.0, 9.0, kRate);
    thin.set (dsp::FilterType::highpass, 220.0, 0.7, 0.0, kRate);
    dull.set (dsp::FilterType::lowpass, top, 0.54, 0.0, kRate);
    dull2.set (dsp::FilterType::lowpass, top, 1.3, 0.0, kRate);
    for (int n = 0; n < audio.getNumSamples(); ++n)
    {
        float hum = 0.0f;
        for (int h = 1; h <= 5; ++h)
            hum += (float) std::sin (2.0 * dsp::kPi * 60.0 * h * n / kRate + h) / (float) h;
        const float x = dull2.process (dull.process (thin.process (box.process (audio.getSample (0, n) * 0.35f, 0), 0), 0), 0) + random.bipolar() * hissLevel + hum * humLevel;
        audio.setSample (0, n, x);
        audio.setSample (1, n, x);
    }
    return audio;
}

/** How loud it is where the words are, or in the gaps. */
double loudness (const Buffer& audio, bool gaps, double from, double to = 1.0e9)
{
    double sum = 0.0;
    int count = 0;
    for (int n = (int) (from * kRate); n < std::min (audio.getNumSamples(), (int) (std::min (to, 1.0e4) * kRate)); ++n)
    {
        const double word = std::fmod (n / kRate, 0.6);
        if (gaps ? word > 0.5 && word < 0.58 : word > 0.05 && word < 0.35)
        {
            sum += std::pow (audio.getSample (0, n), 2.0);
            ++count;
        }
    }
    return 10.0 * std::log10 (sum / count + 1.0e-12);
}

} // namespace

/** One press for a cheap microphone. */
void testPoor (const juce::File&)
{
    const auto good = phrases (12.0), bad = cheap (good), fixed = through ("echo.poor", {}, bad);
    const auto save = [] (const char* name, const Buffer& sound)
    {
        const auto folder = juce::SystemStats::getEnvironmentVariable ("ROOT_POOR_WAVS", {});
        if (folder.isEmpty())
            return;
        const auto file = juce::File (folder).getChildFile (juce::String (name) + ".wav");
        file.deleteFile();
        std::unique_ptr<juce::OutputStream> stream = file.createOutputStream();
        if (auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions().withSampleRate (kRate).withNumChannels (2).withBitsPerSample (24)))
            writer->writeFromAudioSampleBuffer (sound, 0, sound.getNumSamples());
    };
    save ("good", good);
    save ("bad", bad);
    save ("fixed", fixed);
    // Anything else to try it on, to listen to by hand.
    if (const auto name = juce::SystemStats::getEnvironmentVariable ("ROOT_POOR_IN", {}); name.isNotEmpty())
    {
        juce::AudioFormatManager formats;
        formats.registerBasicFormats();
        if (std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (juce::File (name))); reader != nullptr)
        {
            Buffer own (2, (int) reader->lengthInSamples);
            reader->read (&own, 0, own.getNumSamples(), 0, true, true);
            save ("own", own);
            const auto start = juce::Time::getMillisecondCounterHiRes();
            save ("own fixed", through ("echo.poor", {}, own));
            std::cout << "    your own file: " << own.getNumSamples() / kRate << " s took " << (juce::Time::getMillisecondCounterHiRes() - start) / 1000.0 << " s\n";
        }
    }
    const auto ratio = [] (const Buffer& a) { return loudness (a, false, 4.0) - loudness (a, true, 4.0); };
    std::cout << "    voice over noise: " << ratio (bad) << " dB before, " << ratio (fixed) << " after\n";
    CHECK (ratio (fixed) > ratio (bad) + 20.0);
    // The level: louder altogether, and the soft words nearer to the loud ones.
    const auto spread = [] (const Buffer& a) { return loudness (a, false, 4.85, 7.15) - loudness (a, false, 7.25, 9.55); };
    std::cout << "    loud over soft words: " << spread (bad) << " dB before, " << spread (fixed) << " after. Words at " << loudness (bad, false, 4.0) << " dB before, " << loudness (fixed, false, 4.0) << " after\n";
    CHECK (spread (fixed) < spread (bad) - 4.0 && loudness (fixed, false, 4.0) > -23.0 && loudness (fixed, false, 4.0) < -13.0);
    CHECK (fixed.getMagnitude (0, fixed.getNumSamples()) < 0.96f);
    // The tone: less box, and highs where there were none.
    const auto against = [] (const Buffer& a, double hz)
    {
        const auto only = [&a] (double f)
        {
            auto part = a;
            dsp::Biquad narrow;
            narrow.set (dsp::FilterType::bandpass, f, 2.0, 0.0, kRate);
            for (int n = 0; n < part.getNumSamples(); ++n)
                part.setSample (0, n, narrow.process (part.getSample (0, n), 0));
            return band (part, f, 2.0, 192000);
        };
        return only (hz) - only (1150.0);
    };
    double wasOff = 0.0, isOff = 0.0;
    for (const double hz : { 200.0, 450.0, 700.0, 2600.0, 5000.0, 8000.0, 12000.0 })
    {
        const double right = against (good, hz), was = against (bad, hz), is = against (fixed, hz);
        std::cout << "    " << hz << " Hz: " << right << " good, " << was << " cheap, " << is << " fixed\n";
        wasOff += std::pow (was - right, 2.0) / 7.0;
        isOff += std::pow (is - right, 2.0) / 7.0;
    }
    std::cout << "    tone off by " << std::sqrt (wasOff) << " dB before, " << std::sqrt (isOff) << " after\n";
    CHECK (std::sqrt (isOff) < 0.5 * std::sqrt (wasOff));

    // A hum and nothing else, and hiss and nothing else, all but disappear.
    Buffer nothing (2, (int) (10 * kRate));
    nothing.clear();
    const auto hum = cheap (nothing, 0.0f, 0.02f), hiss = cheap (nothing, 0.01f, 0.0f);
    const auto end = (int) (7 * kRate), count = (int) (2.5 * kRate);
    const auto less = [&] (const Buffer& a) { return juce::Decibels::gainToDecibels (through ("echo.poor", {}, a).getRMSLevel (0, end, count) / a.getRMSLevel (0, end, count)); };
    std::cout << "    hum alone: " << less (hum) << " dB, hiss alone: " << less (hiss) << " dB\n";
    CHECK (less (hum) < -30.0f && less (hiss) < -25.0f);
    CHECK (through ("echo.poor", {}, nothing).getMagnitude (0, nothing.getNumSamples()) < 1.0e-6f);

    // At nothing it changes nothing, and it says exactly how late it is.
    const auto same = through ("echo.poor", { { "strength", 0.0 } }, good);
    double off = 0.0;
    for (int n = 48000; n < 240000; ++n)
        off += std::pow (same.getSample (0, n) - good.getSample (0, n), 2.0);
    std::cout << "    at 0%: " << 10.0 * std::log10 (off / 192000.0 + 1.0e-14) - loudness (good, false, 1.0, 5.0) << " dB off\n";
    CHECK (10.0 * std::log10 (off / 192000.0 + 1.0e-14) - loudness (good, false, 1.0, 5.0) < -90.0);

    // A good recording isn't spoiled: the voice stays where it is, and a long held note isn't taken for noise.
    const auto kept = through ("echo.poor", {}, good);
    for (const double hz : { 200.0, 450.0, 700.0, 2600.0, 5000.0, 8000.0, 12000.0 })
        std::cout << "    clean voice, " << hz << " Hz: " << against (good, hz) << " to " << against (kept, hz) << "\n";
    for (const double hz : { 200.0, 450.0, 700.0, 2600.0, 5000.0, 8000.0, 12000.0 })
        CHECK (std::abs (against (kept, hz) - against (good, hz)) < 4.0);
    const auto note = singer (9.0, [] (double t) { return 220.0 + 2.0 * std::sin (t * 34.0); });
    const auto heldNote = through ("echo.poor", { { "level", 0.0 }, { "tone", 0.0 }, { "shine", 0.0 } }, note);
    const float lost = juce::Decibels::gainToDecibels (heldNote.getRMSLevel (0, 336000, 48000) / note.getRMSLevel (0, 336000, 48000));
    std::cout << "    a note held for 8 seconds loses " << lost << " dB\n";
    CHECK (std::abs (lost) < 3.0f);
}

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

static double level (const Buffer& b, double from, double to)
{
    return juce::Decibels::gainToDecibels (b.getRMSLevel (0, (int) (from * kRate), (int) ((to - from) * kRate)));
}

static void waitFor (Session& session)
{
    for (int i = 0; i < 1000 && session.isLoading(); ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil (10);
    juce::MessageManager::getInstance()->runDispatchLoopUntil (20);
}

/** A voice singing a run of notes, each with a vibrato, joined up or with gaps. */
static Buffer sing (const std::vector<std::tuple<double, double, double>>& notes, double seconds, double vibrato = 0.0)
{
    Buffer out (1, (int) (seconds * kRate));
    out.clear();
    double phase = 0.0, note = 60.0;
    for (int n = 0; n < out.getNumSamples(); ++n)
    {
        const double t = n / kRate;
        double level = 0.0;
        for (const auto& [start, end, pitch] : notes)
            if (t >= start && t < end)
            {
                level = juce::jmin (1.0, (t - start) / 0.01, (end - t) / 0.01);
                note += (pitch - note) * 0.002;   // slides in a few milliseconds
            }
        phase += 440.0 * std::exp2 ((note + vibrato * std::sin (t * 5.5 * juce::MathConstants<double>::twoPi) - 69.0) / 12.0) / kRate;
        double x = 0.0;
        for (int h = 1; h <= 12; ++h)
            x += std::cos (phase * h * juce::MathConstants<double>::twoPi) / h;
        out.setSample (0, n, (float) (0.12 * level * x));
    }
    return out;
}

static double pitchAround (const Buffer& buffer, double from, double to)
{
    dsp::PitchTracker tracker;
    tracker.prepare (kRate);
    std::vector<float> found;
    for (int n = (int) (from * kRate); n < (int) (to * kRate); ++n)
        if (tracker.push (buffer.getSample (0, n)) && n > (int) ((from + 0.05) * kRate) && tracker.getFrequency() > 0.0f)
            found.push_back (dsp::frequencyToNote (tracker.getFrequency()));
    if (found.empty())
        return 0.0;
    std::sort (found.begin(), found.end());
    return found[found.size() / 2];
}

void testPitchEditor (const juce::File& folder)
{
    Engine engine;
    engine.prepare (kRate, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Pitch").wasOk());
    // Four notes: two joined up, a gap, then two of the same with a breath between. The second is 40 cents sharp.
    const auto file = folder.getChildFile ("song.wav");
    writeWav (file, sing ({ { 0.2, 0.7, 57.0 }, { 0.7, 1.2, 60.4 }, { 1.5, 2.0, 64.0 }, { 2.1, 2.6, 64.0 } }, 3.0, 0.3), kRate);
    session.importFiles ({ file }, session.getProject().tracks[0].id, 1.0);
    waitFor (session);
    const auto clip = session.getProject().tracks[0].clips[0];
    CHECK (session.getVoice (clip.file) == nullptr);
    waitFor (session);
    const auto voice = session.getVoice (clip.file);
    CHECK (voice != nullptr && voice->notes.size() == 4);
    if (voice == nullptr || voice->notes.size() != 4)
        return;
    const double starts[] { 0.2, 0.7, 1.5, 2.1 }, pitches[] { 57.0, 60.4, 64.0, 64.0 };
    for (size_t i = 0; i < 4; ++i)
    {
        const auto& note = voice->notes[i];
        const bool good = near (note.start, starts[i], 0.03) && near (note.end(), starts[i] + 0.5, 0.03) && near (note.sung, pitches[i], 0.12);
        CHECK (good);
        if (! good)
            std::cout << "    note " << i << ": " << note.start << " to " << note.end() << " at " << note.sung << "\n";
    }

    // Pull the sharp note onto pitch and flatten its vibrato. Nothing else may change.
    const auto change = [&] (const std::function<void (std::vector<TunedNote>&)>& apply)
    {
        session.edit ([&] (Project& p)
        {
            auto& c = p.tracks[0].clips[0];
            if (c.tuning.empty())
                c.tuning = voice->notes;
            apply (c.tuning);
        });
    };
    const auto dry = session.getAudio (clip.file);
    change ([] (auto& notes) { notes[1].target = 60.0f; notes[1].wobble = 0.0f; });
    CHECK (session.isLoading());
    waitFor (session);
    auto sound = session.getSound (session.getProject().tracks[0].clips[0]);
    CHECK (sound != dry && near (pitchAround (sound->buffer, 0.8, 1.15), 60.0, 0.05));
    CHECK (near (pitchAround (sound->buffer, 0.25, 0.65), 57.0, 0.1));
    float moved = 0.0f, untouched = 0.0f;
    for (int n = 0; n < sound->buffer.getNumSamples(); ++n)
    {
        const float difference = std::abs (sound->buffer.getSample (0, n) - dry->buffer.getSample (0, n));
        (n > (int) (1.3 * kRate) || n < (int) (0.1 * kRate) ? untouched : moved) = juce::jmax (n > (int) (1.3 * kRate) || n < (int) (0.1 * kRate) ? untouched : moved, difference);
    }
    CHECK (moved > 0.05f && near (untouched, 0.0, 1.0e-6));
    CHECK (near (level (sound->buffer, 0.8, 1.1), level (dry->buffer, 0.8, 1.1), 2.0));

    // Working out only what changed gives the same sound as starting over.
    change ([] (auto& notes) { notes[2].target = 67.0f; });
    waitFor (session);
    sound = session.getSound (session.getProject().tracks[0].clips[0]);
    CHECK (near (pitchAround (sound->buffer, 1.6, 1.95), 67.0, 0.08));
    const auto whole = tuneVoice (*dry, *voice, session.getProject().tracks[0].clips[0].tuning);
    float apart = 0.0f;
    for (int n = 0; n < whole->buffer.getNumSamples(); ++n)
        apart = juce::jmax (apart, std::abs (whole->buffer.getSample (0, n) - sound->buffer.getSample (0, n)));
    CHECK (near (apart, 0.0, 1.0e-6));

    // The engine plays the tuned version, splitting keeps it, and undo brings the recording back.
    const auto listen = [&]
    {
        FakeDevice device (engine, 480);
        engine.seek ((juce::int64) (2.5 * kRate));
        engine.play();
        auto heard = device.run (50);
        engine.stop();
        device.run (20);
        return pitchAround (heard, 0.1, 0.45);
    };
    CHECK (near (listen(), 67.0, 0.08));
    session.edit ([&] (Project& p) { p.splitClip (p.tracks[0].clips[0].id, 2.3); });
    CHECK (! session.isLoading() && near (listen(), 67.0, 0.08));
    CHECK (session.save().wasOk());
    const auto saved = session.getProject().tracks[0].clips[1].tuning;
    CHECK (session.openProject (session.getProjectFile()).wasOk());
    waitFor (session);
    const auto& loaded = session.getProject().tracks[0].clips[1].tuning;
    CHECK (loaded.size() == 4 && near (loaded[2].target, saved[2].target, 1.0e-4) && near (loaded[1].wobble, 0.0, 1.0e-4) && near (listen(), 67.0, 0.08));

    // Silence and noise have no notes, and tuning them does no harm.
    AudioData quiet;
    quiet.sampleRate = kRate;
    quiet.buffer.setSize (1, 100);
    quiet.buffer.clear();
    const auto none = traceVoice (quiet);
    CHECK (none->notes.empty() && tuneVoice (quiet, *none, {})->buffer.getNumSamples() == 100);
}

void testTakes (const juce::File& folder)
{
    // A click track goes out, comes back 700 samples late, and is recorded while going round a loop.
    constexpr int latency = 700;
    Buffer clicks (1, 144000);
    clicks.clear();
    for (const int at : { 30000, 50000, 80000, 95900 })
        clicks.setSample (0, at, 0.8f);
    const auto source = folder.getChildFile ("loop clicks.wav");
    writeWav (source, clicks, kRate);

    Engine engine;
    engine.prepare (kRate, latency);
    Session session (engine);
    CHECK (session.createProject (folder, "Takes").wasOk());
    session.importFiles ({ source }, session.getProject().tracks[0].id, 0.0);
    waitFor (session);
    int vox = 0;
    session.edit ([&] (Project& p) { vox = p.addTrack ("Vox").id; p.loopOn = true; p.loopStart = 1.0; p.loopEnd = 2.0; });
    session.setSwitch (vox, [] (Track& t) { t.armed = true; });
    FakeDevice device (engine, 256, latency);
    engine.seek (24000);
    device.run (1);
    CHECK (session.startRecording (0).wasOk());
    double start = 0.0;
    size_t longest = 0;
    for (int i = 0; i < 72; ++i)   // 72 x 10 x 256 = 184320 samples: the run-up and 1 second, 2 rounds, then a bit
    {
        device.run (10);
        session.pump();
        longest = juce::jmax (longest, session.getLiveWaveform (vox).size());
        if (i % 8 == 0)
            juce::Thread::sleep (2);
        if (i == 30)
            session.adjust ([] (Project& p) { p.loopEnd = 1.7; });   // must not disturb the recording
    }
    CHECK (session.getRecordingStart (start) && near (start, 1.0, 1.0e-9) && longest <= 47);
    session.stopTransport();
    device.run (4);
    session.pump();

    {
        const auto& track = *session.getProject().findTrack (vox);
        CHECK (track.takes.size() == 4 && track.clips.size() == 2);
        if (track.takes.size() != 4 || track.clips.size() != 2)
            return;
        CHECK (near (track.takes[0].start, 0.5, 1.0e-9) && near (track.takes[0].end(), 2.0, 1.0e-9) && near (track.takes[1].start, 1.0, 1.0e-9) && near (track.takes[2].end(), 2.0, 1.0e-9));
        for (const auto& take : track.takes)
            for (const int at : { 30000, 50000, 80000 })
            {
                if (at < take.start * kRate || at >= take.end() * kRate)
                    continue;
                const auto audio = session.getAudio (take.file);
                CHECK (audio != nullptr && near (audio->buffer.getSample (0, (int) std::llround (at + (take.offset - take.start) * kRate)), 0.8, 0.001));
            }
        // On the track: the run-up from the first, then the last one that got at least halfway.
        CHECK (near (track.clips[0].start, 0.5, 1.0e-9) && near (track.clips[0].end(), 1.0, 1.0e-9) && near (track.clips[1].offset, track.takes[2].offset, 1.0e-9));
    }

    // Use the middle of an earlier take. The clip on the track gives way, and all of it is one undo step.
    const auto takes = session.getProject().findTrack (vox)->takes;
    session.edit ([&] (Project& p) { CHECK (p.useTake (vox, takes[1].id, 1.2, 1.6) != 0 && p.useTake (vox, takes[1].id, 5.0, 6.0) == 0); });
    CHECK (session.getProject().findTrack (vox)->clips.size() == 4);
    session.edit ([&] (Project& p) { p.useTake (vox, takes[2].id, 1.2, 1.4); p.useTake (vox, takes[2].id, 1.4, 1.6); });   // back again: the cuts heal
    CHECK (session.getProject().findTrack (vox)->clips.size() == 2 && near (session.getProject().findTrack (vox)->clips[1].length, 1.0, 1.0e-9));
    CHECK (session.save().wasOk() && session.openProject (session.getProjectFile()).wasOk());
    waitFor (session);
    CHECK (session.getProject().tracks[1].takes.size() == 4 && session.getAudio (session.getProject().tracks[1].takes[1].file) != nullptr);

    // Where two takes meet there's no dip and no click: a steady tone cut between two files stays steady.
    const auto toneA = folder.getChildFile ("a.wav"), toneB = folder.getChildFile ("b.wav");
    writeWav (toneA, sine (440.0, kRate, 3.0, 0.4f), kRate);
    writeWav (toneB, sine (440.0, kRate, 3.0, 0.4f), kRate);
    Project p;
    const int id = p.addTrack().id;
    AudioPool pool;
    juce::String error;
    for (const auto& file : { toneA, toneB })
    {
        pool.put (pool.loadFile (file, kRate, error));
        Clip take;
        take.id = p.nextId++;
        take.file = file;
        take.length = 3.0;
        p.tracks[0].takes.push_back (take);
    }
    p.useTake (id, p.tracks[0].takes[0].id, 0.0, 3.0);
    p.useTake (id, p.tracks[0].takes[1].id, 1.0, 2.0);
    const auto mixed = folder.getChildFile ("mixed.wav");
    CHECK (exportMix (buildMix (p, pool, kRate), kRate, { mixed, 0.0, 3.0, 24, false }, [] (double) { return true; }).result.wasOk());
    const auto heard = pool.loadFile (mixed, kRate, error);
    CHECK (heard != nullptr);
    float quietest = 1.0f, loudest = 0.0f;
    for (int n = 4800; heard != nullptr && n < 139000; n += 220)
    {
        const float peak = heard->buffer.getMagnitude (0, n, 220);
        quietest = juce::jmin (quietest, peak);
        loudest = juce::jmax (loudest, peak);
    }
    CHECK (quietest > 0.39f && loudest < 0.58f);   // the same tone twice adds up, two different takes keep their level
}

