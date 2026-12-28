#include "Testing.h"
#include "ui/Magnets.h"

using namespace root;
using R = juce::Rectangle<int>;

/** The windows' magnets: what snaps, what hangs together, and what happens when one is given another size. */
void testMagnets()
{
    using namespace magnets;
    // A window dropped near another ends up against it, point to point.
    {
        Places places { { 0, R (100, 100, 1000, 800) }, { 1, R (1115, 190, 800, 600) } };
        const auto by = pull (places, { 1 });
        CHECK (by == juce::Point<int> (-15, 10));                     // to its side, and to the same middle
        places[1] += by;
        const auto joints = findJoints (places);
        CHECK (joints.size() == 1 && isJoined (0, magnets::right, joints) && isJoined (1, magnets::left, joints) && ! isJoined (0, magnets::left, joints));
        CHECK ((groupOf (1, joints) == std::set<int> { 0, 1 }));
        places[1] = R (1090, 115, 800, 600);
        CHECK (pull (places, { 1 }) == juce::Point<int> (10, -15));   // the corners are nearer here
        places[1] = R (1140, 200, 800, 600);
        CHECK (pull (places, { 1 }).isOrigin());                      // too far off
        places[1] = R (1105, 900, 800, 600);
        CHECK (pull (places, { 1 }).isOrigin());                      // only corner to corner
        // Every side pulls.
        for (const auto& [place, wanted] : { std::pair (R (90, 890, 1000, 300), juce::Point<int> (10, 10)), std::pair (R (112, -190, 1000, 300), juce::Point<int> (-12, -10)),
                                             std::pair (R (-711, 100, 800, 800), juce::Point<int> (11, 0)) })
        {
            places[1] = place;
            CHECK (pull (places, { 1 }) == wanted);
        }
    }
    const R screen (0, 0, 1921, 1041);    // odd sizes leave no gaps
    const auto four = tile ({ 0, 1, 2, 3 }, screen);
    const auto joints = findJoints (four);
    CHECK (joints.size() == 4 && groupOf (3, joints).size() == 4);
    CHECK (four.at (0).getUnion (four.at (3)) == screen && four.at (1).getRight() == screen.getRight());
    CHECK (tile ({ 0, 2 }, screen).at (2) == R::leftTopRightBottom (960, 0, 1921, 1041));
    CHECK (tile ({ 0, 1, 2 }, screen).at (2).getWidth() == screen.getWidth());

    // Two in a joined pair share the room between them, down to their smallest.
    const std::map<int, juce::Point<int>> smallest { { 0, { 700, 420 } }, { 1, { 580, 380 } }, { 2, { 580, 380 } }, { 3, { 580, 380 } } };
    {
        auto now = resize (four, joints, 0, four.at (0).withRight (1200), smallest);
        CHECK (now[1] == four.at (1).withLeft (1200) && now[2] == four.at (2) && now[3] == four.at (3));
        now = resize (four, joints, 0, four.at (0).withRight (1500), smallest);
        CHECK (now[1].getX() == 1500 && now[1].getWidth() == 580);    // pushed over the edge rather than squashed
        now = resize (four, joints, 0, four.at (0).withBottom (600), smallest);
        CHECK (now[2] == four.at (2).withTop (600) && now[1] == four.at (1));
        now = resize (four, joints, 3, four.at (3).withLeft (800).withTop (480), smallest);
        CHECK (now[2].getRight() == 800 && now[1].getBottom() == 480 && now[0] == four.at (0));
    }
    // A row of three: the last is pushed by the middle one.
    {
        const Places row { { 0, R (0, 0, 800, 600) }, { 1, R (800, 0, 600, 600) }, { 2, R (1400, 0, 900, 600) } };
        const auto now = resize (row, findJoints (row), 0, row.at (0).withRight (1000), smallest);
        CHECK (now.at (1) == R (1000, 0, 580, 600) && now.at (2) == R::leftTopRightBottom (1580, 0, 2300, 600));
        // Letting go takes along whatever hangs on the other side.
        const auto apart = release (row, findJoints (row), 0, magnets::right);
        CHECK (apart.at (0) == row.at (0) && apart.at (1).getX() == 840 && apart.at (2).getX() == 1440 && findJoints (apart).size() == 1);
    }
    // In a square, letting go of one side can only move the one next to it.
    {
        const auto apart = release (four, joints, 0, magnets::right);
        CHECK (apart.at (1).getX() == four.at (1).getX() + 40 && apart.at (2) == four.at (2) && apart.at (3) == four.at (3));
        CHECK (! isJoined (0, magnets::right, findJoints (apart)) && isJoined (0, magnets::bottom, findJoints (apart)));
    }
    // A group moves as one and is pulled as one.
    {
        const Places places { { 0, R (0, 0, 800, 600) }, { 1, R (820, 0, 600, 600) }, { 2, R (1420, 0, 600, 600) } };
        CHECK (pull (places, { 1, 2 }) == juce::Point<int> (-20, 0));
        CHECK (pull (places, { 0, 1, 2 }).isOrigin());
    }
}
