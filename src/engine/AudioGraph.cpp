#include "AudioGraph.h"
#include <numeric>

namespace root
{

void AudioGraph::addChannel (int id, std::vector<int> insertLatencies)
{
    channels.push_back ({ id, std::move (insertLatencies) });
}

int AudioGraph::find (int id) const
{
    const auto found = std::find_if (channels.begin(), channels.end(), [id] (const Channel& c) { return c.id == id; });
    return found != channels.end() ? (int) (found - channels.begin()) : -1;
}

bool AudioGraph::canConnect (int from, int to) const
{
    if (from == to || find (from) < 0)
        return false;
    if (to == kMixBus)
        return true;
    if (find (to) < 0)
        return false;
    // Follow everything the far end plays into. If that leads back, the sound would chase its own tail.
    std::vector<int> ahead { to };
    for (std::size_t i = 0; i < ahead.size(); ++i)
        for (const auto& c : connections)
            if (c.from == ahead[i] && c.to != kMixBus)
            {
                if (c.to == from)
                    return false;
                if (std::find (ahead.begin(), ahead.end(), c.to) == ahead.end())
                    ahead.push_back (c.to);
            }
    return true;
}

bool AudioGraph::connect (Connection c)
{
    if (! canConnect (c.from, c.to))
        return false;
    connections.push_back (c);
    return true;
}

AudioGraph::Plan AudioGraph::compile() const
{
    Plan plan;
    std::vector<int> waitingFor (channels.size(), 0), placeOf (channels.size(), -1), source;
    for (const auto& c : connections)
        if (c.to != kMixBus)
            ++waitingFor[(std::size_t) find (c.to)];

    // Again and again, the first channel that everything it needs has been placed before.
    std::vector<bool> placed (channels.size(), false);
    for (std::size_t n = 0; n < channels.size(); ++n)
        for (std::size_t i = 0; i < channels.size(); ++i)
            if (! placed[i] && waitingFor[i] == 0)
            {
                placed[i] = true;
                placeOf[i] = (int) source.size();
                source.push_back ((int) i);
                plan.order.push_back (channels[i].id);
                for (const auto& c : connections)
                    if (c.from == channels[i].id && c.to != kMixBus)
                        --waitingFor[(std::size_t) find (c.to)];
                break;
            }

    const auto sum = [] (const std::vector<int>& list, std::size_t count) { return std::accumulate (list.begin(), list.begin() + (std::ptrdiff_t) std::min (count, list.size()), 0); };
    plan.latency = sum (mixBus.latencies, mixBus.latencies.size());
    plan.timing.resize (source.size());
    const auto wantedBy = [&] (const Connection& c)
    {
        const int index = c.to == kMixBus ? -1 : find (c.to);
        const int lead = index < 0 ? 0 : plan.timing[(std::size_t) placeOf[(std::size_t) index]].lead;
        return lead - (c.insert > 0 ? sum (at (index).latencies, (std::size_t) c.insert) : 0);
    };
    compensate (source.size(),
                [&] (std::size_t i, auto&& visit)
                {
                    for (const auto& c : connections)
                        if (c.from == plan.order[i])
                            visit (wantedBy (c));
                },
                [&] (std::size_t i) { const auto& own = channels[(std::size_t) source[i]].latencies; return sum (own, own.size()); },
                [&] (std::size_t i, Timing timing) { plan.timing[i] = timing; });
    for (const auto& c : connections)
        plan.delays.push_back (plan.timing[(std::size_t) placeOf[(std::size_t) find (c.from)]].outLead - wantedBy (c));
    return plan;
}

} // namespace root
