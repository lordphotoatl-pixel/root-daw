#pragma once

#include <algorithm>
#include <array>
#include <atomic>

namespace root
{

/** The last moments of a sound, for the screen to draw. The thread that plays writes it and the screen reads it, with
    no locks between them. Nothing is written unless something has looked lately, so it costs nothing out of sight. */
class Scope
{
public:
    static constexpr int kLength = 4096;     // frames, a power of two

    /** Audio thread: some more of the sound, as one channel before and one after a machine, or left and right. */
    void write (const float* first, const float* second, int count) noexcept
    {
        const int left = interest.load (std::memory_order_relaxed);
        if (left <= 0)
            return;
        interest.store (left - count, std::memory_order_relaxed);
        auto at = head.load (std::memory_order_relaxed);
        for (int n = 0; n < count; ++n, ++at)
        {
            a[at & (kLength - 1)].store (first[n], std::memory_order_relaxed);
            b[at & (kLength - 1)].store (second[n], std::memory_order_relaxed);
        }
        head.store (at, std::memory_order_release);
    }

    /** Screen: the newest frames, oldest first. Asking keeps the sound coming for another second or so.
        Returns how many frames have gone by in all, to tell whether anything is new. */
    unsigned read (float* first, float* second, int count) noexcept
    {
        interest.store (100000, std::memory_order_relaxed);
        const auto end = head.load (std::memory_order_acquire);
        for (int n = 0; n < count; ++n)
        {
            const auto at = (end - (unsigned) count + (unsigned) n) & (kLength - 1);
            if (first != nullptr)   first[n]  = a[at].load (std::memory_order_relaxed);
            if (second != nullptr)  second[n] = b[at].load (std::memory_order_relaxed);
        }
        return end;
    }

private:
    std::array<std::atomic<float>, (size_t) kLength> a {}, b {};
    std::atomic<unsigned> head { 0 };
    std::atomic<int> interest { 0 };
};

} // namespace root
