#pragma once

#include <algorithm>
#include <optional>
#include <vector>

namespace root
{

/** When a channel takes sound in and puts it out, in samples ahead of the moment it's heard at the Mix Bus.
    Negative means behind, for what has to wait for the Mix Bus's own inserts. */
struct Timing { int lead = 0, outLead = 0; };

/** Delay compensation, in one pass from the end of the graph to its start. Channels are numbered in playing order.

    A channel runs as early as its slowest way out needs. Its other ways out are then held back by the difference,
    so whichever way a sound goes, it arrives on the same sample. Allocates nothing, so the audio thread can use it.

    waysOut (i, visit) calls visit (t) for each way out of channel i, with how early it wants the sound.
    ownLatency (i) is how late the channel's own inserts make it. store (i, Timing) keeps the answer. */
template <typename WaysOut, typename OwnLatency, typename Store>
void compensate (std::size_t numChannels, WaysOut&& waysOut, OwnLatency&& ownLatency, Store&& store) noexcept
{
    for (auto i = numChannels; i-- > 0;)
    {
        bool any = false;
        int earliest = 0;
        waysOut (i, [&] (int wanted)
        {
            earliest = any ? std::max (earliest, wanted) : wanted;
            any = true;
        });
        store (i, Timing { earliest + ownLatency (i), earliest });
    }
}

/** Who plays into whom, as a directed graph without circles. The project uses it to decide what may be connected and
    in which order to play. Message thread only: what comes out of it goes to the audio thread inside a RenderState. */
class AudioGraph
{
public:
    static constexpr int kMixBus = 0;                // always there, and always last

    struct Connection
    {
        int from = 0, to = kMixBus;
        int insert = -1;                             // a sidechain into this insert, or -1 for the channel itself
    };

    /** Latencies are those of the channel's inserts, in order. */
    void addChannel (int id, std::vector<int> insertLatencies = {});
    void setMixBusInserts (std::vector<int> insertLatencies)    { mixBus.latencies = std::move (insertLatencies); }

    /** False if either end is missing, or if it would make a circle. Then nothing changes. */
    bool connect (Connection);
    bool canConnect (int from, int to) const;

    struct Plan
    {
        std::vector<int> order;                      // channel ids, everything before what it plays into. The Mix Bus isn't listed
        std::vector<Timing> timing;                  // in the same order
        std::vector<int> delays;                     // how long each connection is held back, in the order they were made
        int latency = 0;                             // from the Mix Bus's input to its output
    };
    Plan compile() const;

private:
    struct Channel { int id = 0; std::vector<int> latencies; };
    int find (int id) const;
    const Channel& at (int index) const    { return index < 0 ? mixBus : channels[(std::size_t) index]; }

    Channel mixBus;
    std::vector<Channel> channels;
    std::vector<Connection> connections;
};

} // namespace root
