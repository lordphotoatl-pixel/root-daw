#include "Codecs.h"
#include <iostream>
using namespace root;
int main()
{
    juce::ScopedJuceInitialiser_GUI gui;
    int bad = 0;
    for (const auto& [rate, kbps] : { std::pair (48000, 192), std::pair (44100, 96) })
    {
        const auto file = juce::File::createTempFile (".m4a");
        std::cout << "can make: " << canMake (FileKind::aac) << "\n";
        FileEncoder::Options o; o.kind = FileKind::aac; o.rate = rate; o.kbps = kbps;
        const int length = rate * 12;
        juce::AudioBuffer<float> in (2, length);
        for (int n = 0; n < length; ++n)
        {
            in.setSample (0, n, n < rate ? 0.0f : 0.4f * (float) std::sin (n * 440.0 * juce::MathConstants<double>::twoPi / rate));
            in.setSample (1, n, n < rate ? 0.0f : 0.2f * (float) std::sin (n * 1000.0 * juce::MathConstants<double>::twoPi / rate));
        }
        auto e = FileEncoder::create (file, o);
        bool ok = e != nullptr;
        for (int at = 0; ok && at < length; at += 4096)
            ok = e->write (in.getReadPointer (0, at), in.getReadPointer (1, at), juce::jmin (4096, length - at));
        ok = ok && e->finish();
        e.reset();
        std::cout << rate << ": made " << ok << ", " << file.getSize() << " bytes\n";
        juce::AudioFormatManager formats;
        formats.registerFormat (new OpusFormat(), false);
        formats.registerBasicFormats();
        formats.registerFormat (new AlacFormat(), false);
        std::unique_ptr<juce::AudioFormatReader> r (formats.createReaderFor (file));
        if (r == nullptr) { std::cout << "NOT READ\n"; ++bad; continue; }
        juce::AudioBuffer<float> out ((int) r->numChannels, (int) r->lengthInSamples);
        r->read (&out, 0, out.getNumSamples(), 0, true, true);
        int first = 0;
        while (first < out.getNumSamples() && std::abs (out.getSample (0, first)) < 0.1f) ++first;
        std::cout << "read: " << r->getFormatName() << ", " << r->numChannels << " channels, " << r->sampleRate << " Hz, " << out.getNumSamples() - length << " longer, starts " << first - rate << " late, rms "
                  << out.getRMSLevel (0, rate * 2, rate) << " " << out.getRMSLevel (1, rate * 2, rate) << " (0.283 0.141)\n";
        bad += ! ok || std::abs (out.getNumSamples() - length) > 3000 || std::abs (out.getRMSLevel (0, rate * 2, rate) - 0.283f) > 0.01f || std::abs (out.getRMSLevel (1, rate * 2, rate) - 0.141f) > 0.01f;
    }
    return bad;
}
