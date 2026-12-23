#include "Bridge.h"
#include <cmath>

namespace root
{

bool BridgeReader::read (const BridgeRing& ring, float* left, float* right, int numSamples, double rate) noexcept
{
    std::fill_n (left, numSamples, 0.0f);
    std::fill_n (right, numSamples, 0.0f);
    const auto written = ring.written.load (std::memory_order_acquire);
    const double theirs = ring.rate, natural = theirs > 0.0 ? theirs / rate : 1.0;
    if (written == 0 || ! ring.isAlive())
    {
        running = false;
        return false;
    }

    // Enough for the largest gap between two of their blocks and two of ours, and some more for a busy computer.
    const double needed = numSamples * natural;
    const double target = std::floor (1.5 * (needed + ring.block) + 64.0);
    distance = (int) std::ceil (target / natural);
    if (! running)
    {
        if ((double) written < target || target > BridgeRing::kSize / 2)
            return false;
        running = true;
        nudging = finishing = false;
        at = std::floor ((double) written - target);
        average = settled = 0.0;
        fadeIn = 0;
    }

    const double fill = (double) written - at;
    if (fill < needed * 1.01 + 4.0 || fill > BridgeRing::kSize - 2 * ring.block)   // it stopped, or this side did
    {
        running = false;
        return false;
    }
    // It goes up and down with every block, so what counts is the average, next to what that was in the first two seconds.
    constexpr double kSettle = 2.0;
    const double time = numSamples / rate;
    settled += time;
    average += (settled < kSettle ? time / settled : juce::jmin (1.0, time)) * (fill - average);
    if (settled < kSettle)
        usual = average;
    const double off = average - usual;
    if (! nudging && std::abs (off) > target * 0.25)
        nudging = true;
    else if (nudging && std::abs (off) < target * 0.05)
        finishing = true;
    speed = natural * (nudging ? 1.0 + (off > 0.0 ? 0.001 : -0.001) : 1.0);

    constexpr juce::int64 mask = BridgeRing::kSize - 1;
    if (isExact())
    {
        for (int n = 0; n < numSamples; ++n)
        {
            const auto i = ((juce::int64) at + n) & mask;
            left[n] = ring.sound[0][i];
            right[n] = ring.sound[1][i];
        }
        at += numSamples;
    }
    else
        for (int n = 0; n < numSamples; ++n, at += speed)
        {
            const auto i = (juce::int64) std::floor (at);
            const float t = (float) (at - (double) i);
            const auto between = [&] (const float* s)
            {
                const float a = s[(i - 1) & mask], b = s[i & mask], c = s[(i + 1) & mask], d = s[(i + 2) & mask];
                return b + 0.5f * t * (c - a + t * (2.0f * a - 5.0f * b + 4.0f * c - d + t * (3.0f * (b - c) + d - a)));
            };
            left[n] = between (ring.sound[0]);
            right[n] = between (ring.sound[1]);
            if (finishing && std::abs (at - std::round (at)) <= 0.001)    // back in step with a whole sample, so without a click
            {
                at = std::round (at);
                speed = natural;
                nudging = finishing = false;
            }
        }
    for (int n = 0; n < numSamples && fadeIn < 128; ++n, ++fadeIn)
    {
        left[n] *= (float) fadeIn / 128.0f;
        right[n] *= (float) fadeIn / 128.0f;
    }
    return true;
}

//==============================================================================
std::unique_ptr<Bridge> Bridge::open()
{
    std::unique_ptr<Bridge> bridge (new Bridge());
    // The number goes up if what's shared ever changes shape, so an old plugin and a new Root don't misread each other.
    bridge->memory = SharedMemory::create ("root-bridge-1" + juce::SystemStats::getEnvironmentVariable ("ROOT_BRIDGE", {}), sizeof (Shared), false);
    if (bridge->memory == nullptr)
        return nullptr;
    bridge->shared = static_cast<Shared*> (bridge->memory->data());
    bridge->self = (juce::uint32) juce::Random::getSystemRandom().nextInt ({ 1, 0x7fffffff });
    return bridge;
}

bool Bridge::write (Way way, int lane, const float* left, const float* right, int numSamples, double rate) noexcept
{
    auto& ring = shared->rings[way][lane];
    auto owner = ring.writer.load();
    if (owner != self)
    {
        if (owner != 0 && ring.isAlive())
            return false;
        if (! ring.writer.compare_exchange_strong (owner, self))
            return false;
    }
    ring.rate = rate;
    ring.block = numSamples;
    const auto start = ring.written.load (std::memory_order_relaxed);
    for (int n = 0; n < numSamples; ++n)
    {
        const auto i = (start + (juce::uint64) n) & (BridgeRing::kSize - 1);
        ring.sound[0][i] = left[n];
        ring.sound[1][i] = right[n];
    }
    ring.lastWrite = juce::Time::getMillisecondCounter();
    ring.written.store (start + (juce::uint64) numSamples, std::memory_order_release);
    return true;
}

} // namespace root
