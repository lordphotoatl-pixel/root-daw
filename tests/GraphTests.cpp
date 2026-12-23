#include "Testing.h"
#include "engine/AudioGraph.h"

using namespace root;

void testGraph()
{
    // Track A straight to the Mix Bus, track B through 512 samples of plugins: A waits exactly 512.
    {
        AudioGraph graph;
        graph.addChannel (1);
        graph.addChannel (2, { 500, 12 });
        CHECK (graph.connect ({ 1 }) && graph.connect ({ 2 }));
        const auto plan = graph.compile();
        CHECK (plan.order == std::vector<int> ({ 1, 2 }) && plan.latency == 0);
        // A runs on time and B 512 samples early, so nothing has to be held back and playback starts at once.
        CHECK (plan.timing[0].lead == 0 && plan.timing[1].lead == 512 && plan.timing[1].outLead == 0);
        CHECK (plan.delays == std::vector<int> ({ 0, 0 }));
    }
    // One track with a dry way out and a parallel way through a slow group: the dry one is held back.
    {
        AudioGraph graph;
        graph.addChannel (7, { 64 });
        graph.addChannel (3);                        // the group, made before the track that feeds it
        graph.addChannel (5, { 512 });
        CHECK (graph.connect ({ 3 }) && graph.connect ({ 3, 5 }) && graph.connect ({ 5, 7 }) && graph.connect ({ 7 }));
        const auto plan = graph.compile();
        CHECK (plan.order == std::vector<int> ({ 3, 5, 7 }));
        CHECK (plan.timing[0].lead == 576 && plan.timing[1].lead == 576 && plan.timing[2].lead == 64);
        CHECK (plan.delays == std::vector<int> ({ 576, 0, 0, 0 }));
    }
    // A sidechain has to arrive when the insert that listens to it does, not when its track starts.
    {
        AudioGraph graph;
        graph.addChannel (1);
        graph.addChannel (2, { 100, 30, 7 });
        CHECK (graph.connect ({ 1 }) && graph.connect ({ 2 }) && graph.connect ({ 1, 2, 1 }));
        const auto plan = graph.compile();
        CHECK (plan.timing[0].lead == 37 && plan.timing[1].lead == 137);
        CHECK (plan.delays == std::vector<int> ({ 37, 0, 0 }));
    }
    // One into the Mix Bus's third insert may come later than the mix itself.
    {
        AudioGraph graph;
        graph.setMixBusInserts ({ 200, 50, 5 });
        graph.addChannel (1);
        CHECK (graph.connect ({ 1 }) && graph.connect ({ 1, AudioGraph::kMixBus, 2 }));
        const auto plan = graph.compile();
        CHECK (plan.latency == 255 && plan.timing[0].lead == 0 && plan.delays == std::vector<int> ({ 0, 250 }));
    }
    // Circles are refused, whichever way they'd close.
    {
        AudioGraph graph;
        for (const int id : { 1, 2, 3 })
            graph.addChannel (id);
        CHECK (graph.connect ({ 1, 2 }) && graph.connect ({ 2, 3, 0 }));
        CHECK (! graph.connect ({ 3, 1 }) && ! graph.connect ({ 1, 1 }) && ! graph.connect ({ 3, 1, 0 }));
        CHECK (! graph.connect ({ 9 }) && ! graph.connect ({ 1, 9 }) && ! graph.connect ({ AudioGraph::kMixBus, 1 }));
        CHECK (graph.canConnect (1, 3) && graph.connect ({ 3 }));
        CHECK (graph.compile().order == std::vector<int> ({ 1, 2, 3 }));
    }
    // A big one: many tracks through chains of groups, each path adding up to the same.
    {
        AudioGraph graph;
        juce::Random random (11);
        std::vector<AudioGraph::Connection> made;
        std::vector<int> latency (200);
        for (int id = 1; id < 200; ++id)
            graph.addChannel (id, { latency[(size_t) id] = random.nextInt (3000) });
        for (int id = 1; id < 200; ++id)
            for (int k = 0; k < 3; ++k)
                if (const AudioGraph::Connection c { id, random.nextInt (200) }; graph.connect (c))
                    made.push_back (c);
        const auto plan = graph.compile();
        CHECK (plan.order.size() == 199 && made.size() > 250);
        std::vector<int> place (200, -1);
        for (size_t i = 0; i < plan.order.size(); ++i)
            place[(size_t) plan.order[i]] = (int) i;
        bool right = true;
        for (size_t i = 0; i < made.size(); ++i)
        {
            const auto& from = plan.timing[(size_t) place[(size_t) made[i].from]];
            const int wanted = made[i].to == 0 ? 0 : plan.timing[(size_t) place[(size_t) made[i].to]].lead;
            right = right && plan.delays[i] >= 0 && from.outLead - plan.delays[i] == wanted && (made[i].to == 0 || place[(size_t) made[i].from] < place[(size_t) made[i].to]);
        }
        CHECK (right);
    }
}
