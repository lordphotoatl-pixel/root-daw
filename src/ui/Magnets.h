#pragma once

#include <juce_graphics/juce_graphics.h>
#include <map>
#include <set>
#include <vector>

namespace root
{

/** How windows hold on to each other. Each has a point in the middle of its four sides. Only the arithmetic is here, on
    rectangles with numbers: Fleet does it to real windows. */
namespace magnets
{
    enum Side { left, top, right, bottom };
    constexpr Side opposite (Side side)    { return (Side) ((side + 2) % 4); }

    using Places = std::map<int, juce::Rectangle<int>>;
    struct Joint
    {
        int a, b;
        Side side;    // of a, that b is on
        bool operator== (const Joint&) const = default;
    };
    using Joints = std::vector<Joint>;

    /** Where they pull from. */
    static constexpr int kReach = 28;
    /** Sides shorter than this in common don't hold. */
    static constexpr int kHold = 60;

    /** Every two that are side against side. */
    Joints findJoints (const Places&);
    /** This one, and everything that hangs on to it. */
    std::set<int> groupOf (int id, const Joints&);
    bool isJoined (int id, Side, const Joints&);

    /** How much further the moving ones go to meet another: side to side first, and then point to point or corner to corner. */
    juce::Point<int> pull (const Places&, const std::set<int>& moving, int reach = kReach);

    /** One has been given another size. What was joined to the sides that moved goes along, taking up the room or giving it
        away, and is only pushed once it can't get any smaller. */
    Places resize (Places, const Joints&, int id, juce::Rectangle<int> now, const std::map<int, juce::Point<int>>& smallest);

    /** Moves the ones on that side of this one away, so that they come apart. */
    Places release (Places, const Joints&, int id, Side, int distance = 40);

    /** All of them at once, sharing the room there is: two by two, or side by side when there are two. */
    Places tile (const std::vector<int>& ids, juce::Rectangle<int> area);
}

} // namespace root
