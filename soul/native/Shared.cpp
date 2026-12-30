#include "Shared.h"

namespace soul
{

Link::Link()
{
    // The number goes up whenever the shape changes, so an old plugin and a new app don't misread each other.
    shared = root::SharedMemory::create ("darktools-soul-1" + juce::SystemStats::getEnvironmentVariable ("SOUL_LINK", {}), sizeof (Memory), false);
    if (shared != nullptr)
        memory = static_cast<Memory*> (shared->data());
}

Slot* Link::claim (juce::uint32 owner) const
{
    if (memory == nullptr)
        return nullptr;
    for (auto& slot : memory->slots)
    {
        auto now = slot.owner.load();
        if ((now == 0 || ! slot.isAlive()) && slot.owner.compare_exchange_strong (now, owner))
        {
            slot.beat = juce::Time::getMillisecondCounter();
            slot.sending = slot.wants = 0;
            slot.level = 0.0f;
            slot.mode = sendMode;
            slot.name.set ({});
            return &slot;
        }
    }
    return nullptr;
}

void writeRing (root::BridgeRing& ring, const float* left, const float* right, int numSamples, double rate, int block) noexcept
{
    ring.rate = rate;
    ring.block = block;
    const auto start = ring.written.load (std::memory_order_relaxed);
    for (int n = 0; n < numSamples; ++n)
    {
        const auto i = (start + (juce::uint64) n) & (root::BridgeRing::kSize - 1);
        ring.sound[0][i] = left[n];
        ring.sound[1][i] = right[n];
    }
    ring.lastWrite = juce::Time::getMillisecondCounter();
    ring.written.store (start + (juce::uint64) numSamples, std::memory_order_release);
}

void Marker::mark (Slot& slot, juce::uint64 at, double rate, double seconds, double beats, double bpm, bool playing) noexcept
{
    const auto since = at - lastAt;
    const double expected = lastSeconds + (lastPlaying ? (double) since / rate : 0.0);
    if (any && since < 2048 && playing == lastPlaying && juce::exactlyEqual (bpm, lastBpm) && std::abs (seconds - expected) * rate < 0.5)
        return;
    any = true;
    lastAt = at;
    lastSeconds = seconds;
    lastBpm = bpm;
    lastPlaying = playing;
    const auto count = slot.markCount.load (std::memory_order_relaxed);
    auto& m = slot.marks[count % Slot::kMarks];
    m.at = at;
    m.seconds = seconds;
    m.beats = beats;
    m.bpm = bpm;
    m.playing = playing ? 1 : 0;
    slot.markCount.store (count + 1, std::memory_order_release);
}

void Feed::start (const Slot& slot) noexcept    { at = (double) slot.ring.written.load (std::memory_order_acquire); }

void Feed::makeFilter (double rate)
{
    // A windowed sinc, cut a little below whichever rate is lower.
    madeFor = rate;
    reach = (int) std::ceil (32.0 * juce::jmax (1.0, rate / 48000.0));     // longer when there's more to leave out
    const double cut = juce::jmin (1.0, 48000.0 / rate) * 0.965;
    const auto bessel = [] (double x) { double sum = 1.0, term = 1.0; for (int k = 1; k < 30; ++k) { term *= (x / (2.0 * k)) * (x / (2.0 * k)); sum += term; } return sum; };
    filter.resize ((size_t) ((kPhases + 1) * reach * 2));
    for (int phase = 0; phase <= kPhases; ++phase)
    {
        double sum = 0.0;
        auto* h = filter.data() + phase * reach * 2;
        for (int i = 0; i < reach * 2; ++i)
        {
            const double x = i - (reach - 1) - (double) phase / kPhases, w = x / reach;
            const double sinc = std::abs (x) < 1.0e-9 ? cut : std::sin (juce::MathConstants<double>::pi * x * cut) / (juce::MathConstants<double>::pi * x);
            const double value = std::abs (w) < 1.0 ? sinc * bessel (9.0 * std::sqrt (1.0 - w * w)) / bessel (9.0) : 0.0;
            h[i] = (float) value;
            sum += value;
        }
        for (int i = 0; i < reach * 2; ++i)
            h[i] = (float) (h[i] / sum);
    }
}

bool Feed::next (const Slot& slot, Piece& piece) noexcept
{
    const auto& ring = slot.ring;
    const auto written = (double) ring.written.load (std::memory_order_acquire);
    const double rate = ring.rate;
    if (rate < 8000.0 || rate > 800000.0)
        return false;
    const bool exact = juce::exactlyEqual (rate, 48000.0);
    if (! exact && ! juce::exactlyEqual (rate, madeFor))
        makeFilter (rate);
    const double step = rate / 48000.0, needed = kPiece * step + (exact ? 0 : reach + 1);
    if (written - at > root::BridgeRing::kSize * 0.75 || at > written)      // this program was held up: go on from the newest
        at = juce::jmax (0.0, std::floor (written - needed));
    if (written - at < needed)
        return false;

    constexpr juce::int64 mask = root::BridgeRing::kSize - 1;
    if (exact)
    {
        const auto from = (juce::int64) at;
        for (int n = 0; n < kPiece; ++n)
            for (int ch = 0; ch < 2; ++ch)
                piece.sound[n * 2 + ch] = ring.sound[ch][(from + n) & mask];
    }
    else
    {
        for (int n = 0; n < kPiece; ++n)
        {
            const double p = at + n * step, whole = std::floor (p), phase = (p - whole) * kPhases;
            const int row = (int) phase;
            const float part = (float) (phase - row);
            const auto* a = filter.data() + row * reach * 2;
            const auto* b = a + reach * 2;
            const auto from = (juce::int64) whole - (reach - 1);
            float left = 0.0f, right = 0.0f;
            for (int i = 0; i < reach * 2; ++i)
            {
                const float h = a[i] + part * (b[i] - a[i]);
                left += h * ring.sound[0][(from + i) & mask];
                right += h * ring.sound[1][(from + i) & mask];
            }
            piece.sound[n * 2] = left;
            piece.sound[n * 2 + 1] = right;
        }
    }

    piece.at = std::round (at / step);
    piece.seconds = piece.beats = piece.bpm = 0.0;
    piece.playing = false;
    const auto count = slot.markCount.load (std::memory_order_acquire);
    for (juce::uint64 back = 1; back <= juce::jmin (count, (juce::uint64) Slot::kMarks - 8); ++back)
    {
        const auto& m = slot.marks[(count - back) % Slot::kMarks];
        const auto markAt = (double) m.at.load();
        if (markAt > at)
            continue;
        piece.playing = m.playing != 0;
        piece.bpm = m.bpm;
        const double ahead = piece.playing ? (at - markAt) / rate : 0.0;
        piece.seconds = m.seconds + ahead;
        piece.beats = m.beats + ahead * piece.bpm / 60.0;
        break;
    }
    at += kPiece * step;
    return true;
}

} // namespace soul
