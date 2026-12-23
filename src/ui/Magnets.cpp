#include "Magnets.h"
#include <functional>

namespace root::magnets
{

static bool isSideways (Side side)    { return side == left || side == right; }
static int lineOf (juce::Rectangle<int> r, Side side)
{
    return side == left ? r.getX() : side == right ? r.getRight() : side == top ? r.getY() : r.getBottom();
}
/** How much of the two sides runs next to each other. */
static int shared (juce::Rectangle<int> a, juce::Rectangle<int> b, Side side)
{
    return isSideways (side) ? juce::jmin (a.getBottom(), b.getBottom()) - juce::jmax (a.getY(), b.getY())
                             : juce::jmin (a.getRight(), b.getRight()) - juce::jmax (a.getX(), b.getX());
}

Joints findJoints (const Places& places)
{
    Joints joints;
    for (auto a = places.begin(); a != places.end(); ++a)
        for (auto b = std::next (a); b != places.end(); ++b)
            for (const auto side : { left, top, right, bottom })
                if (lineOf (a->second, side) == lineOf (b->second, opposite (side)) && shared (a->second, b->second, side) >= kHold)
                    joints.push_back ({ a->first, b->first, side });
    return joints;
}

std::set<int> groupOf (int id, const Joints& joints)
{
    std::set<int> group { id };
    for (bool grew = true; std::exchange (grew, false);)
        for (const auto& joint : joints)
            if (group.contains (joint.a) != group.contains (joint.b))
            {
                group.insert ({ joint.a, joint.b });
                grew = true;
            }
    return group;
}

/** Everything that's joined to that side of this one. */
static std::vector<int> neighbours (int id, Side side, const Joints& joints)
{
    std::vector<int> found;
    for (const auto& joint : joints)
    {
        if (joint.a == id && joint.side == side)
            found.push_back (joint.b);
        else if (joint.b == id && joint.side == opposite (side))
            found.push_back (joint.a);
    }
    return found;
}

bool isJoined (int id, Side side, const Joints& joints)    { return ! neighbours (id, side, joints).empty(); }

juce::Point<int> pull (const Places& places, const std::set<int>& moving, int reach)
{
    juce::Point<int> best;
    int closest = reach + 1;
    for (const auto& [id, mine] : places)
    {
        if (! moving.contains (id))
            continue;
        for (const auto& [other, theirs] : places)
        {
            if (moving.contains (other))
                continue;
            for (const auto side : { left, top, right, bottom })
            {
                const int gap = lineOf (theirs, opposite (side)) - lineOf (mine, side);
                if (std::abs (gap) >= closest || shared (mine, theirs, side) < kHold - reach)
                    continue;
                // Along the side: the points in the middle, or either end, whichever is nearest.
                const bool sideways = isSideways (side);
                const int offsets[] = { sideways ? theirs.getCentreY() - mine.getCentreY() : theirs.getCentreX() - mine.getCentreX(),
                                        sideways ? theirs.getY() - mine.getY() : theirs.getX() - mine.getX(),
                                        sideways ? theirs.getBottom() - mine.getBottom() : theirs.getRight() - mine.getRight() };
                int along = reach + 1;
                for (const int offset : offsets)
                    if (std::abs (offset) < std::abs (along))
                        along = offset;
                if (std::abs (along) > reach)
                    along = 0;
                const auto offset = sideways ? juce::Point<int> (gap, along) : juce::Point<int> (along, gap);
                if (shared (mine + offset, theirs, side) < kHold)
                    continue;
                closest = std::abs (gap);
                best = offset;
            }
        }
    }
    return best;
}

Places resize (Places places, const Joints& joints, int id, juce::Rectangle<int> now, const std::map<int, juce::Point<int>>& smallest)
{
    const auto before = places[id];
    places[id] = now;
    std::set<int> done { id };

    // A side of one has moved from one line to another: whatever was against it follows, and so does what was against that.
    std::function<void (int, Side, int)> follow = [&] (int from, Side side, int moved)
    {
        if (moved == 0)
            return;
        for (const int next : neighbours (from, side, joints))
        {
            if (! done.insert (next).second)
                continue;
            auto& place = places[next];
            const auto least = smallest.contains (next) ? smallest.at (next) : juce::Point<int> (1, 1);
            const auto was = place;
            switch (side)
            {
                case right:
                    place.setLeft (juce::jmin (was.getX() + moved, was.getRight()));
                    if (place.getWidth() < least.x)
                        place = was.withX (was.getX() + moved).withWidth (least.x);
                    break;
                case left:
                    place.setRight (juce::jmax (was.getRight() + moved, was.getX()));
                    if (place.getWidth() < least.x)
                        place = was.withWidth (least.x).withRightX (was.getRight() + moved);
                    break;
                case bottom:
                    place.setTop (juce::jmin (was.getY() + moved, was.getBottom()));
                    if (place.getHeight() < least.y)
                        place = was.withY (was.getY() + moved).withHeight (least.y);
                    break;
                case top:
                    place.setBottom (juce::jmax (was.getBottom() + moved, was.getY()));
                    if (place.getHeight() < least.y)
                        place = was.withHeight (least.y).withBottomY (was.getBottom() + moved);
                    break;
            }
            follow (next, side, lineOf (place, side) - lineOf (was, side));    // pushed, so its far side moved too
        }
    };
    for (const auto side : { left, top, right, bottom })
        follow (id, side, lineOf (now, side) - lineOf (before, side));
    return places;
}

Places release (Places places, const Joints& joints, int id, Side side, int distance)
{
    // What still hangs together without the joints on this side stays put. If that's everything, only the nearest go.
    Joints rest;
    for (const auto& joint : joints)
        if (! ((joint.a == id && joint.side == side) || (joint.b == id && joint.side == opposite (side))))
            rest.push_back (joint);
    const auto stay = groupOf (id, rest);
    std::set<int> go;
    for (const int next : neighbours (id, side, joints))
    {
        if (stay.contains (next))
            go.insert (next);
        else
            go.merge (groupOf (next, rest));
    }
    const juce::Point<int> by (side == left ? -distance : side == right ? distance : 0, side == top ? -distance : side == bottom ? distance : 0);
    for (const int next : go)
        places[next] += by;
    return places;
}

Places tile (const std::vector<int>& ids, juce::Rectangle<int> area)
{
    Places places;
    const int count = (int) ids.size(), columns = count > 1 ? 2 : 1, rows = (count + columns - 1) / columns;
    for (int i = 0; i < count; ++i)
    {
        const int row = i / columns, column = i % columns;
        const bool last = i == count - 1 && column == 0;    // an odd one gets the whole row
        const int y = area.getY() + area.getHeight() * row / rows, x = area.getX() + area.getWidth() * column / columns;
        const int endY = area.getY() + area.getHeight() * (row + 1) / rows, endX = last ? area.getRight() : area.getX() + area.getWidth() * (column + 1) / columns;
        places[ids[(size_t) i]] = juce::Rectangle<int>::leftTopRightBottom (x, y, endX, endY);
    }
    return places;
}

} // namespace root::magnets
