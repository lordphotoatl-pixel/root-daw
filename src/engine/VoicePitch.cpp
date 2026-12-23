#include "VoicePitch.h"
#include "devices/Dsp.h"
#include <algorithm>
#include <cmath>

namespace root
{

static float middleOf (std::vector<float> values)
{
    if (values.empty())
        return 0.0f;
    const auto middle = values.begin() + (std::ptrdiff_t) values.size() / 2;
    std::nth_element (values.begin(), middle, values.end());
    return *middle;
}

static std::vector<TunedNote> findNotes (const VoiceTrace& trace)
{
    const auto& pitch = trace.pitch;
    const int count = (int) pitch.size();
    const auto frames = [&] (double seconds) { return juce::jmax (1, (int) std::lround (seconds / trace.hop)); };
    const int shortest = frames (0.07), reach = frames (0.085), settle = frames (0.06), gap = frames (0.02);

    // Averaged over about one turn of a vibrato, so a wavering note still counts as one.
    std::vector<float> smooth (pitch.size(), 0.0f);
    std::vector<std::pair<int, int>> runs;
    for (int i = 0; i < count;)
    {
        if (pitch[(size_t) i] <= 0.0f)
        {
            ++i;
            continue;
        }
        int end = i, silent = 0;
        for (int k = i; k < count && silent <= gap; ++k)
            if (pitch[(size_t) k] > 0.0f)
            {
                end = k + 1;
                silent = 0;
            }
            else
                ++silent;
        for (int k = i; k < end; ++k)
        {
            // The same reach on both sides, so the average doesn't lean at the ends of a phrase.
            const int side = juce::jmin (reach, k - i, end - 1 - k);
            float sum = 0.0f;
            int voiced = 0;
            for (int m = k - side; m <= k + side; ++m)
                if (pitch[(size_t) m] > 0.0f)
                {
                    sum += pitch[(size_t) m];
                    ++voiced;
                }
            smooth[(size_t) k] = voiced > 0 ? sum / (float) voiced : smooth[(size_t) juce::jmax (i, k - 1)];
        }
        runs.emplace_back (i, end);
        i = end;
    }

    std::vector<TunedNote> notes;
    const auto addNote = [&] (int from, int to)
    {
        if (to - from < shortest)
            return;
        std::vector<float> sung;
        const int edge = to - from > shortest * 2 ? (to - from) / 6 : 0;   // the slide in and out doesn't decide the note
        for (int k = from + edge; k < to - edge; ++k)
            if (pitch[(size_t) k] > 0.0f)
                sung.push_back (pitch[(size_t) k]);
        TunedNote note;
        note.start = juce::jmax (0.0, trace.origin + (from - 0.5) * trace.hop);
        note.length = trace.origin + (to - 0.5) * trace.hop - note.start;
        note.sung = note.target = middleOf (std::move (sung));
        if (note.sung > 0.0f)
            notes.push_back (note);
    };

    for (const auto& [from, to] : runs)
    {
        int start = from, away = 0;
        double sum = 0.0;
        int inside = 0;
        for (int k = from; k < to; ++k)
        {
            const float now = smooth[(size_t) k];
            const float centre = inside > 0 ? (float) (sum / inside) : now;
            if (std::abs (now - centre) > 0.6f)
            {
                if (++away >= settle)
                {
                    // A new note. It began where the voice passed the halfway point.
                    const int first = k - away + 1;
                    const float next = smooth[(size_t) k], half = 0.5f * (centre + next);
                    int cut = first;
                    while (cut > start + 1 && (next > centre ? pitch[(size_t) cut] > half : pitch[(size_t) cut] < half && pitch[(size_t) cut] > 0.0f))
                        --cut;
                    while (cut < k && (next > centre ? pitch[(size_t) cut] < half : pitch[(size_t) cut] > half))
                        ++cut;
                    addNote (start, cut);
                    start = cut;
                    sum = next;
                    inside = 1;
                    away = 0;
                }
            }
            else
            {
                away = 0;
                sum += now;
                if (++inside > settle * 4)   // follows a slow drift
                {
                    sum *= 0.5;
                    inside /= 2;
                }
            }
        }
        addNote (start, to);
    }
    return notes;
}

VoiceTracePtr traceVoice (const AudioData& audio)
{
    auto trace = std::make_shared<VoiceTrace>();
    dsp::PitchTracker tracker;
    tracker.prepare (audio.sampleRate);
    const auto& buffer = audio.buffer;
    const int channels = buffer.getNumChannels(), length = buffer.getNumSamples();
    int first = -1, second = -1;
    for (int n = 0; n < length + (int) (tracker.getDelay() * audio.sampleRate); ++n)
    {
        float x = 0.0f;
        if (n < length)
            for (int ch = 0; ch < channels; ++ch)
                x += buffer.getSample (ch, n) / (float) channels;
        if (tracker.push (x))
        {
            if (first < 0)
                first = n;
            else if (second < 0)
                second = n;
            const float hz = tracker.getFrequency();
            trace->pitch.push_back (hz > 0.0f ? dsp::frequencyToNote (hz) : 0.0f);
        }
    }
    if (second > 0)
        trace->hop = (second - first) / audio.sampleRate;
    trace->origin = juce::jmax (0, first) / audio.sampleRate - tracker.getDelay();

    // Now and then one reading lands an octave out. The ones around it know better.
    const auto raw = trace->pitch;
    for (size_t i = 2; i + 2 < raw.size(); ++i)
        if (raw[i] > 0.0f)
        {
            std::vector<float> around;
            for (size_t k = i - 2; k <= i + 2; ++k)
                if (raw[k] > 0.0f)
                    around.push_back (raw[k]);
            if (around.size() < 3)
                trace->pitch[i] = around.size() < 2 ? 0.0f : raw[i];
            else if (const float middle = middleOf (around); std::abs (raw[i] - middle) > 1.5f)
                trace->pitch[i] = middle;
        }
    trace->notes = findNotes (*trace);
    return trace;
}

float shiftOf (const TunedNote& note, float sung)
{
    const float wobble = sung > 0.0f ? juce::jlimit (-3.0f, 3.0f, sung - note.sung) : 0.0f;
    return note.target - note.sung + wobble * (note.wobble - 1.0f);
}

/** Runs of notes with no real gap between them. The voice shifter has to go through each in one breath. */
static std::vector<std::vector<TunedNote>> phrasesOf (const std::vector<TunedNote>& notes)
{
    std::vector<std::vector<TunedNote>> phrases;
    for (const auto& note : notes)
    {
        if (phrases.empty() || note.start - phrases.back().back().end() > 0.08)
            phrases.emplace_back();
        phrases.back().push_back (note);
    }
    return phrases;
}

AudioDataPtr tuneVoice (const AudioData& audio, const VoiceTrace& trace, const std::vector<TunedNote>& notes,
                        const AudioDataPtr& before, const std::vector<TunedNote>& notesBefore)
{
    const double rate = audio.sampleRate;
    const int length = audio.buffer.getNumSamples(), channels = audio.buffer.getNumChannels();
    const int margin = (int) (0.035 * rate);
    const bool reuse = before != nullptr && before->file == audio.file && before->buffer.getNumSamples() == length && std::abs (before->sampleRate - rate) < 0.01;

    auto result = std::make_shared<AudioData>();
    result->file = audio.file;
    result->sampleRate = rate;
    result->buffer = reuse ? before->buffer : audio.buffer;

    const auto rangeOf = [&] (const std::vector<TunedNote>& phrase)
    {
        return std::pair (juce::jlimit (0, length, (int) (phrase.front().start * rate) - margin),
                          juce::jlimit (0, length, (int) (phrase.back().end() * rate) + margin));
    };
    const auto phrases = phrasesOf (notes);
    std::vector<const std::vector<TunedNote>*> work;
    if (reuse)
    {
        const auto old = phrasesOf (notesBefore);
        const auto has = [] (const auto& list, const auto& phrase) { return std::find (list.begin(), list.end(), phrase) != list.end(); };
        for (const auto& phrase : old)
            if (! has (phrases, phrase))
                for (int ch = 0; ch < channels; ++ch)
                {
                    const auto [from, to] = rangeOf (phrase);
                    result->buffer.copyFrom (ch, from, audio.buffer, ch, from, to - from);
                }
        for (const auto& phrase : phrases)
            if (! has (old, phrase))
                work.push_back (&phrase);
    }
    else
        for (const auto& phrase : phrases)
            work.push_back (&phrase);

    dsp::VoiceShifter shifter;
    shifter.prepare (rate);
    const int lag = shifter.latency();
    const float glide = 1.0f - std::exp (-1.0f / (0.008f * (float) rate));

    for (const auto* phrase : work)
    {
        if (std::none_of (phrase->begin(), phrase->end(), [] (const auto& note) { return note.isChanged(); }))
            continue;
        const auto [from, to] = rangeOf (*phrase);
        shifter.reset();
        size_t current = 0;
        float shift = 0.0f, throat = 0.0f, wantedShift = 0.0f, wantedThroat = 0.0f, hz = 0.0f;
        for (int in = from - lag; in < to + lag; ++in)
        {
            const int out = in - lag;
            if ((in & 15) == 0)
            {
                const double time = out / rate;
                while (current + 1 < phrase->size() && time >= (*phrase)[current + 1].start)
                    ++current;
                const auto& note = (*phrase)[current];
                const float sung = trace.at (time);
                hz = sung > 0.0f ? dsp::noteToFrequency (sung) : 0.0f;
                wantedShift = shiftOf (note, sung);
                wantedThroat = note.formant;
                if (out < from)
                {
                    shift = wantedShift;
                    throat = wantedThroat;
                }
            }
            shift += glide * (wantedShift - shift);
            throat += glide * (wantedThroat - throat);
            const bool inside = in >= 0 && in < length;
            float left = inside ? audio.buffer.getSample (0, in) : 0.0f, right = inside && channels > 1 ? audio.buffer.getSample (1, in) : left;
            shifter.process (left, right, std::exp2 (shift / 12.0), std::exp2 (throat / 12.0), hz);
            if (out < from || out >= to)
                continue;
            // Fade from the recording into the tuned voice and back, in the breath around the phrase.
            const float wet = juce::jlimit (0.0f, 1.0f, (float) juce::jmin (out - from, to - 1 - out) / (0.6f * (float) margin));
            result->buffer.setSample (0, out, audio.buffer.getSample (0, out) + wet * (left - audio.buffer.getSample (0, out)));
            if (channels > 1)
                result->buffer.setSample (1, out, audio.buffer.getSample (1, out) + wet * (right - audio.buffer.getSample (1, out)));
        }
    }
    result->peaks.build (result->buffer);
    return result;
}

} // namespace root
