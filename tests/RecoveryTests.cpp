#include "Testing.h"
#include "engine/Recovery.h"
#include "engine/Codecs.h"
#include <map>

using namespace root;

// Files are made, damaged in the ways that files get damaged, and opened again. What comes out has to be the same
// sound in the same places, with silence for what's gone. Never noise.

namespace
{
constexpr double kRate = 44100.0;
constexpr double kSeconds = 12.0;

/** Something like music: chords that change, a beat, and a little noise. Every moment of it is different. */
juce::AudioBuffer<float> tune (int channels)
{
    juce::AudioBuffer<float> buffer (channels, (int) (kRate * kSeconds));
    juce::Random random (7);
    std::array<double, 4> phase {};
    for (int n = 0; n < buffer.getNumSamples(); ++n)
    {
        const double time = n / kRate, beat = std::fmod (time, 0.5);
        const int bar = (int) (time / 0.75);
        double sum = 0.0;
        for (size_t i = 0; i < phase.size(); ++i)
        {
            phase[i] += 110.0 * std::pow (2.0, ((bar * 5 + (int) i * 4) % 31) / 12.0) / kRate;
            sum += 0.1 * std::sin (juce::MathConstants<double>::twoPi * phase[i]);
        }
        const double hit = std::exp (-beat * 25.0) * (0.3 * std::sin (380.0 * std::exp (-beat * 8.0)) + 0.05 * (random.nextDouble() - 0.5));
        for (int ch = 0; ch < channels; ++ch)
            buffer.setSample (ch, n, (float) (sum * (ch == 0 ? 1.0 : 0.6) + hit + 0.002 * (random.nextDouble() - 0.5)));
    }
    return buffer;
}

using Bytes = std::vector<juce::uint8>;

struct Heard { double good = 0.0, silent = 0.0, wrong = 0.0; };

/** Goes through the sound in steps of 50 ms: each is right, silent, or wrong. Wide: it may have moved by seconds. */
Heard compare (const juce::AudioBuffer<float>& made, const juce::AudioBuffer<float>& real, double tolerance, bool wide)
{
    // The kinds that lose something also start a moment later, and after lost bytes the rest may come a little early.
    std::vector<int> lags;
    for (int at : { 20000, 60000, 200000, 330000, 480000 })
    {
        const int reach = wide ? 300000 : 9000;
        int lag = 0;
        double best = -1.0;
        const auto match = [&] (int d, int length, int step)
        {
            double both = 0.0, a = 1.0e-9, b = 1.0e-9;
            for (int n = at; n < at + length; n += step)
            {
                const double x = n + d >= 0 && n + d < made.getNumSamples() ? made.getSample (0, n + d) : 0.0f, y = real.getSample (0, n);
                both += x * y;
                a += x * x;
                b += y * y;
            }
            return both / std::sqrt (a * b);
        };
        for (int d = -reach; d <= reach; ++d)
            if (const double m = match (d, 4000, 40); m > juce::jmax (0.7, best))
                if (const double sure = match (d, 6000, 2); sure > best)
                {
                    best = sure;
                    lag = d;
                }
        if (best > 0.7)
            lags.push_back (lag);
    }
    // With half of it gone, nothing can tell left from right.
    const bool swapped = wide && made.getNumChannels() == 2 && made.getRMSLevel (0, 0, made.getNumSamples()) < made.getRMSLevel (1, 0, made.getNumSamples());
    Heard heard;
    constexpr int step = 2205;
    for (int at = step * 2; at + step * 2 < real.getNumSamples(); at += step)
    {
        double power = 0.0, error = 1.0e9, loud = 1.0e9;
        for (const int lag : lags)
        {
            double wrong = 0.0, level = 0.0;
            power = 0.0;
            for (int n = at; n < at + step; ++n)
                for (int ch = 0; ch < real.getNumChannels(); ++ch)
                {
                    const int from = n + lag - (swapped && ch == 0 ? 1 : 0);
                    const double x = from >= 0 && from < made.getNumSamples() ? made.getSample (juce::jmin (swapped ? 1 - ch : ch, made.getNumChannels() - 1), from) : 0.0, y = real.getSample (ch, n);
                    wrong += (x - y) * (x - y);
                    level += x * x;
                    power += y * y;
                }
            error = juce::jmin (error, wrong);
            loud = juce::jmin (loud, level);
        }
        (error < power * tolerance ? heard.good : loud < power * 1.02 ? heard.silent : heard.wrong) += step / kRate;
        if (juce::SystemStats::getEnvironmentVariable ("ROOT_SHOW", {}) == "2" && error >= power * tolerance)
            std::cout << "      at " << at / kRate << " error " << error / power << " level " << loud / power << "\n";
    }
    return heard;
}

struct Damage
{
    const char* name;
    std::function<void (Bytes&)> apply;
    double least;                    // how much of the 12 seconds should still be heard
};
}

void testRecovery (const juce::File& folder)
{
    const auto show = juce::SystemStats::getEnvironmentVariable ("ROOT_SHOW", {}).isNotEmpty();
    AudioPool pool;
    juce::String error;
    const auto place = folder.getChildFile ("damaged");
    place.createDirectory();

    std::map<juce::String, juce::File> files;
    const auto stereo = tune (2);
    const auto make = [&] (const juce::String& name, FileKind kind, int bits)
    {
        FileEncoder::Options options;
        options.kind = kind;
        options.rate = kind == FileKind::opus ? 48000.0 : kRate;
        options.bits = bits;
        options.kbps = 160;
        options.title = "A song";
        const auto file = place.getChildFile (name);
        auto encoder = FileEncoder::create (file, options);
        const auto sound = resample (stereo, kRate, options.rate);
        CHECK (encoder != nullptr && encoder->write (sound.getReadPointer (0), sound.getReadPointer (1), sound.getNumSamples()) && encoder->finish());
        encoder.reset();
        files[name] = file;
    };
    make ("16.wav", FileKind::wav, 16);
    make ("24.wav", FileKind::wav, 24);
    make ("32.wav", FileKind::wav, 32);
    make ("16.aiff", FileKind::aiff, 16);
    make ("24.aiff", FileKind::aiff, 24);
    make ("16.flac", FileKind::flac, 16);
    make ("24.flac", FileKind::flac, 24);
    make ("song.ogg", FileKind::ogg, 16);
    make ("song.mp3", FileKind::mp3, 16);
    make ("song.opus", FileKind::opus, 16);
    make ("lossless.m4a", FileKind::alac, 16);
    if (canMake (FileKind::aac))
        make ("song.m4a", FileKind::aac, 16);
   #if JUCE_LINUX
    if (juce::File ("/usr/bin/ffmpeg").exists() || juce::File ("/usr/local/bin/ffmpeg").exists())
        for (const auto* name : { "song.m4a", "song.aac" })
        {
            const auto file = place.getChildFile (name);
            juce::ChildProcess other;
            other.start (juce::StringArray { "ffmpeg", "-y", "-v", "error", "-i", files["16.wav"].getFullPathName(), "-c:a", "aac", "-b:a", "160k", file.getFullPathName() });
            other.waitForProcessToFinish (30000);
            files[name] = file;
        }
   #endif

    const auto cut = [] (Bytes& b)      { b.resize (b.size() * 6 / 10); };
    const auto zeros = [] (Bytes& b)    { std::fill_n (b.begin() + (std::ptrdiff_t) (b.size() / 2), 4096, (juce::uint8) 0); };
    const auto noise = [] (Bytes& b)
    {
        juce::Random random (3);
        for (size_t i = 0; i < 4096; ++i)
            b[b.size() / 2 + i] = (juce::uint8) random.nextInt (256);
    };
    const auto lose = [] (Bytes& b)     { b.erase (b.begin() + (std::ptrdiff_t) (b.size() / 2), b.begin() + (std::ptrdiff_t) (b.size() / 2 + 3001)); };
    const auto junk = [] (Bytes& b)     { b.insert (b.begin(), 1000, (juce::uint8) 0x55); };
    const auto wipe = [] (Bytes& b)     { std::fill_n (b.begin(), 64, (juce::uint8) 0); };
    const auto half = [] (Bytes& b)     { b.erase (b.begin(), b.begin() + (std::ptrdiff_t) (b.size() / 2)); };
    const Damage damages[] = {
        { "whole", [] (Bytes&) {}, 11.6 }, { "cut short", cut, 6.5 }, { "zeros inside", zeros, 11.0 }, { "noise inside", noise, 11.0 },
        { "bytes lost", lose, 11.0 }, { "junk in front", junk, 11.5 }, { "start wiped", wipe, 11.0 }, { "first half gone", half, 5.0 },
    };

    const auto only = juce::SystemStats::getEnvironmentVariable ("ROOT_ONLY", {});
    for (const auto& [name, file] : files)
    {
        if (only.isNotEmpty() && ! name.contains (only))
            continue;
        const auto kind = file.getFileExtension();
        const bool lossy = name.startsWith ("song"), plain = kind == ".wav" || kind == ".aiff", pages = kind == ".ogg" || kind == ".opus";
        juce::MemoryBlock original;
        file.loadFileAsData (original);
        const auto reference = pool.loadFile (file, kRate, error);
        CHECK (reference != nullptr);
        if (reference == nullptr)
        {
            std::cout << "  " << name << ": " << error << "\n";
            continue;
        }
        for (const auto& damage : damages)
        {
            const juce::String what (damage.name);
            Bytes bytes ((const juce::uint8*) original.getData(), (const juce::uint8*) original.getData() + original.getSize());
            damage.apply (bytes);
            const auto damaged = place.getChildFile ("x" + kind);
            damaged.replaceWithData (bytes.data(), bytes.size());
            AudioPool::Repair repair;
            const auto began = juce::Time::getMillisecondCounterHiRes();
            const auto data = pool.loadFile (damaged, kRate, error, &repair);
            const auto took = juce::Time::getMillisecondCounterHiRes() - began;
            const auto heard = data != nullptr ? compare (repair.what.contains ("speed") ? repair.sound : data->buffer, reference->buffer, lossy ? 0.05 : 0.002, what == "first half gone") : Heard();
            if (show)
                std::cout << "    " << name.paddedRight (' ', 14) << what.paddedRight (' ', 17) << (data == nullptr ? "NOTHING " + error : juce::String (data->getLengthSeconds(), 2) + " s, good " + juce::String (heard.good, 2) + ", silent " + juce::String (heard.silent, 2)
                                + ", wrong " + juce::String (heard.wrong, 2) + ", " + juce::String (took, 0) + " ms. " + repair.what) << std::endl;
            // The names of Vorbis' sounds are in its first pages. Without those nothing can be read.
            if (kind == ".ogg" && (what == "first half gone" || what == "start wiped"))
            {
                CHECK (data == nullptr && error.contains ("no sound"));
                continue;
            }
            // A page of Ogg holds up to a second, and one that's damaged is gone.
            // macOS leaves room in front of the sound for its table, so less of it is in the first part of the file.
            static constexpr char kMark[] = "mdat";
            const auto start = std::search (bytes.begin(), bytes.end(), kMark, kMark + 4) - bytes.begin();
            const bool later = kind == ".m4a" && what == "cut short" && start > 4096 && start < (std::ptrdiff_t) bytes.size();
            const double least = later ? 12.0 * (double) ((std::ptrdiff_t) bytes.size() - start) / (double) ((std::ptrdiff_t) original.getSize() - start) - 0.7 : damage.least - (pages && damage.least > 10.0 && what.containsAnyOf ("sl") && what != "whole" ? 1.5 : pages && what == "first half gone" ? 1.0 : 0.0);
            // Plain samples have nothing in them to tell that some were changed.
            const double most = plain && (what == "noise inside" || what == "bytes lost") ? 0.16 : 0.01;
            const bool right = data != nullptr && heard.good >= least && heard.wrong <= most;
            CHECK (right);
            if (! right)
                std::cout << "    " << name << ", " << what << ": good " << heard.good << ", silent " << heard.silent << ", wrong " << heard.wrong << "\n";
            CHECK (what != "whole" || repair.what.isEmpty());
            CHECK (what != "cut short" || kind == ".aac" || repair.what.isNotEmpty());
        }
        // Small damage all over, again and again. It has to come through, and never louder than sound can be.
        juce::Random random (11);
        for (int round = 0; round < 12; ++round)
        {
            Bytes bytes ((const juce::uint8*) original.getData(), (const juce::uint8*) original.getData() + original.getSize());
            for (int i = 0; i < 1 << (round % 6); ++i)
            {
                const auto at = (size_t) random.nextInt ((int) bytes.size());
                const auto count = juce::jmin (bytes.size() - at, (size_t) random.nextInt (300));
                for (size_t n = 0; n < count; ++n)
                    bytes[at + n] = round % 2 == 0 ? (juce::uint8) random.nextInt (256) : (juce::uint8) 0;
                if (i % 5 == 4)
                    bytes.erase (bytes.begin() + (std::ptrdiff_t) at, bytes.begin() + (std::ptrdiff_t) (at + count));
            }
            const auto damaged = place.getChildFile ("x" + kind);
            damaged.replaceWithData (bytes.data(), bytes.size());
            const auto data = pool.loadFile (damaged, kRate, error);
            CHECK (data != nullptr || kind == ".ogg");
            bool sane = true;
            for (int ch = 0; data != nullptr && ch < data->buffer.getNumChannels(); ++ch)
                for (int n = 0; n < data->buffer.getNumSamples(); ++n)
                    sane = sane && std::abs (data->buffer.getSample (ch, n)) <= 64.0f;
            CHECK (sane);
        }
    }
    if (only.isNotEmpty())
        return;

    const auto open = [&] (const juce::String& name, const Bytes& bytes, AudioPool::Repair* repair = nullptr)
    {
        const auto file = place.getChildFile (name);
        file.deleteFile();
        file.create();
        file.appendData (bytes.data(), bytes.size());
        error.clear();
        return pool.loadFile (file, kRate, error, repair);
    };
    const auto read = [&] (const juce::String& name)
    {
        juce::MemoryBlock all;
        files[name].loadFileAsData (all);
        return Bytes ((const juce::uint8*) all.getData(), (const juce::uint8*) all.getData() + all.getSize());
    };

    // A name that's wrong, or gone.
    for (const auto& [name, file] : files)
        for (const auto* wrong : { "wrong.wav", "wrong.mp3", "wrong.flac", "wrong.m4a", "wrong" })
        {
            const auto data = open (wrong, read (name));
            CHECK (data != nullptr && near (data->getLengthSeconds(), kSeconds, 0.1));
            CHECK (pool.canRead (place.getChildFile (wrong)));
            if (data == nullptr)
                std::cout << "    " << name << " as " << wrong << ": " << error << "\n";
        }

    // A recording that was never finished: the header says it's empty.
    {
        auto bytes = read ("24.wav");
        const std::string name ("data");
        const auto data = std::search (bytes.begin(), bytes.end(), name.begin(), name.end());
        CHECK (data != bytes.end());
        if (data == bytes.end())
            return;
        std::fill_n (data + 4, 4, (juce::uint8) 0);
        AudioPool::Repair repair;
        const auto heard = open ("unfinished.wav", bytes, &repair);
        CHECK (heard != nullptr && near (heard->getLengthSeconds(), kSeconds, 0.01) && repair.what.isNotEmpty());
        const auto file = place.getChildFile ("rescued.wav");
        CHECK (repair.save (file));
        const auto again = pool.loadFile (file, kRate, error);
        CHECK (again != nullptr && again->buffer.getNumSamples() == heard->buffer.getNumSamples());
    }

    // One byte gone from the notes at the start of a FLAC file, so that where its sound begins is written down wrong.
    {
        auto bytes = read ("16.flac");
        bytes.erase (bytes.begin() + 43);
        const auto heard = open ("notes.flac", bytes);
        CHECK (heard != nullptr && near (heard->getLengthSeconds(), kSeconds, 0.01));
    }

    // Kinds of WAV that JUCE doesn't take, and low quality. Written out here: 8 bits per sample or less, and more than anyone needs.
    const auto wav = [&] (int tag, int bits, int rate, int align, int bytesPerSecond, const std::vector<juce::uint8>& extra, const Bytes& samples)
    {
        juce::MemoryOutputStream to;
        to.write ("RIFF", 4);
        to.writeInt ((int) (4 + 8 + 16 + extra.size() + 8 + samples.size()));
        to.write ("WAVEfmt ", 8);
        to.writeInt ((int) (16 + extra.size()));
        to.writeShort ((short) tag);
        to.writeShort (1);
        to.writeInt (rate);
        to.writeInt (bytesPerSecond);
        to.writeShort ((short) align);
        to.writeShort ((short) bits);
        to.write (extra.data(), extra.size());
        to.write ("data", 4);
        to.writeInt ((int) samples.size());
        to.write (samples.data(), samples.size());
        return Bytes ((const juce::uint8*) to.getData(), (const juce::uint8*) to.getData() + to.getDataSize());
    };
    const auto tone = sine (200.0, 8000.0, 2.0, 0.5f);
    const auto isTone = [&] (const AudioDataPtr& data, float level)
    {
        return data != nullptr && near (data->getLengthSeconds(), 2.0, 0.1) && near (data->buffer.getMagnitude (0, 8820, 44100), level, 0.05);
    };
    {
        Bytes mu, eight, sixtyFour, packed;
        for (int n = 0; n < tone.getNumSamples(); ++n)
        {
            const float value = tone.getSample (0, n);
            const int level = juce::jmin (32635, (int) std::abs (value * 32768.0f)) + 132;
            int power = 7;
            while (power > 0 && (level & (0x80 << power)) == 0)
                --power;
            mu.push_back ((juce::uint8) ~((value < 0 ? 0x80 : 0) | power << 4 | (level >> (power + 3) & 15)));
            eight.push_back ((juce::uint8) (128 + juce::roundToInt (value * 127.0f)));
            const double wide = value;
            const auto* raw = reinterpret_cast<const juce::uint8*> (&wide);
            sixtyFour.insert (sixtyFour.end(), raw, raw + 8);
        }
        CHECK (isTone (open ("mu.wav", wav (7, 8, 8000, 1, 8000, {}, mu)), 0.5f));
        CHECK (isTone (open ("eight.wav", wav (1, 8, 8000, 1, 8000, {}, eight)), 0.5f));
        CHECK (isTone (open ("double.wav", wav (3, 64, 8000, 8, 64000, {}, sixtyFour)), 0.5f));
        // A header that contradicts itself about the speed, and one that lost the number of channels.
        CHECK (isTone (open ("speed.wav", wav (3, 64, 77777777, 8, 64000, {}, sixtyFour)), 0.5f));
        auto channels = read ("16.wav");
        const std::string name ("fmt ");
        const auto about = std::search (channels.begin(), channels.end(), name.begin(), name.end());
        std::fill_n (about + 10, 2, (juce::uint8) 0);
        AudioPool::Repair repair;
        const auto heard = open ("channels.wav", channels, &repair);
        CHECK (heard != nullptr && heard->buffer.getNumChannels() == 2 && near (heard->getLengthSeconds(), kSeconds, 0.01));
    }

    // What has no sound in it is still turned away, with a reason.
    {
        const juce::String words = juce::String::repeatedString ("This is a letter and not a song. ", 3000);
        for (const auto* name : { "letter.wav", "letter.mp3", "letter.flac", "letter.m4a", "letter" })
            CHECK (open (name, Bytes (words.toRawUTF8(), words.toRawUTF8() + words.length())) == nullptr && error.contains ("no sound"));
        CHECK (open ("blank.wav", Bytes (100000, 0)) == nullptr && error.contains ("blank"));
        CHECK (open ("nothing.wav", {}) == nullptr && error.contains ("is empty"));
        CHECK (pool.loadFile (place.getChildFile ("nowhere.wav"), kRate, error) == nullptr && error.contains ("found"));
        juce::Random random (5);
        Bytes noise2 (300000);
        for (auto& b : noise2)
            b = (juce::uint8) random.nextInt (256);
        for (const auto* name : { "noise.wav", "noise.mp3", "noise.aac", "noise.m4a", "noise.ogg" })
            CHECK (open (name, noise2) == nullptr);
    }

    // Into a song: a repaired copy goes in, and the file it came from stays as it is.
    {
        Engine engine;
        Session session (engine);
        juce::String said;
        session.onMessage = [&] (const juce::String& text)    { said = text; };
        CHECK (session.createProject (folder, "Rescue").wasOk());
        auto bytes = read ("16.flac");
        bytes.resize (bytes.size() / 2);
        const auto source = place.getChildFile ("Old tape.flac");
        source.replaceWithData (bytes.data(), bytes.size());
        session.importFiles ({ source }, 0, 1.0);
        waitForSession (session);
        CHECK (said.contains ("Old tape.flac was damaged") && said.contains ("end is missing"));
        const auto clips = session.getProject().tracks.empty() ? std::vector<Clip>() : session.getProject().tracks.back().clips;
        CHECK (clips.size() == 1 && clips[0].file.getFileName() == "Old tape (repaired).wav" && clips[0].file.isAChildOf (session.getAudioFolder()) && clips[0].length > 5.0);
        CHECK (source.getSize() == (juce::int64) bytes.size());
        said.clear();
        session.importFiles ({ files["song.mp3"] }, 0, 1.0);
        waitForSession (session);
        CHECK (said.isEmpty() && session.getProject().tracks.back().clips.back().file.getFileName() == "song.mp3");
    }
}
