#pragma once

#include "../Shared.h"
#include <juce_audio_utils/juce_audio_utils.h>
#include <cmath>
#include <iostream>

/** A song that sounds different at every moment, and an ear that checks what a plugin inside a DAW sends of it: the right sound, at the place it says. */
struct Listener
{
    explicit Listener (double seconds) : song (1, (int) (kRate * seconds))
    {
        for (int n = 0; n < song.getNumSamples(); ++n)
        {
            const double t = n / kRate;
            song.setSample (0, n, 0.5f * (float) std::sin (juce::MathConstants<double>::twoPi * (200.0 + 300.0 * t / seconds) * t));
        }
    }
    void write (const juce::File& file) const
    {
        file.deleteFile();
        std::unique_ptr<juce::OutputStream> stream (file.createOutputStream());
        auto writer = juce::WavAudioFormat().createWriterFor (stream, juce::AudioFormatWriterOptions{}.withSampleRate (kRate).withNumChannels (1).withBitsPerSample (24));
        writer->writeFromAudioSampleBuffer (song, 0, song.getNumSamples());
    }
    /** Takes what has come since the last time. */
    void listen (const soul::Slot& slot)
    {
        while (feed.next (slot, piece))
        {
            const auto at = (int) std::llround (piece.seconds * kRate);
            if (! piece.playing || at < 4800 || at > song.getNumSamples() - 9600)
                continue;
            ++pieces;
            double best = 1.0;
            for (int shift = -960; shift <= 960; ++shift)
            {
                double worst = 0.0;
                for (int n = 0; n < soul::Feed::kPiece; n += 60)
                    worst = juce::jmax (worst, (double) std::abs (piece.sound[n * 2] - song.getSample (0, at + shift + n)));
                if (worst < best)
                {
                    best = worst;
                    off = shift;
                }
            }
            if (pieces % 40 == 1)
                std::cout << "    at " << piece.seconds << " s: " << off << " samples off; by beats at " << (piece.bpm > 0 ? piece.beats * 60.0 / piece.bpm : 0.0) << " s\n";
            right += best < 0.02 ? 1 : 0;       // half a sample's worth, for DAWs running at other rates
            placed += best < 0.02 && std::abs (off) <= 1 ? 1 : 0;
        }
    }
    bool allWell() const    { return pieces > 80 && right > pieces * 0.95 && placed > pieces * 0.95; }
    void tell() const       { std::cout << "  " << pieces << " pieces, " << right << " with the right sound, " << placed << " on their exact place (the last was " << off << " samples off)\n"; }

    static constexpr double kRate = 48000.0;
    juce::AudioBuffer<float> song;
    soul::Feed feed;
    soul::Feed::Piece piece;
    int pieces = 0, right = 0, placed = 0, off = 0;
};
