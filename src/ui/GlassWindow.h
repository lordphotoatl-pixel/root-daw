#pragma once

#include "Cursor.h"
#include "Guide.h"
#include "Magnets.h"
#include "Theme.h"
#include <functional>

namespace root
{

class Fleet;
class GlassWindow;

/** One of the four points that a window holds on to others with. It lights up while it does, and lets go when it's clicked. */
class MagnetPoint : public juce::Component, public juce::SettableTooltipClient
{
public:
    enum class State { idle, pulling, joined };
    explicit MagnetPoint (magnets::Side s) : side (s)    { setRepaintsOnMouseActivity (true); }
    void setState (State);
    bool isJoined() const    { return state == State::joined; }
    std::function<void()> onRelease;

    bool hitTest (int x, int y) override    { return state == State::joined && getLocalBounds().getCentre().getDistanceFrom ({ x, y }) < 12; }
    void mouseUp (const juce::MouseEvent& e) override;
    void paint (juce::Graphics&) override;

    static constexpr int kSize = 36;

private:
    const magnets::Side side;
    State state = State::idle;
};

//==============================================================================
/** What fills a window: one program's background with sheets of glass on it. Everything on it is lit by that program. */
class GlassView : public juce::Component, public juce::DragAndDropContainer
{
public:
    explicit GlassView (App);
    ~GlassView() override;
    App getApp() const    { return program; }
    /** Whose light falls on what belongs to no window, such as menus: the program that was used last. */
    static void setActive (App);

    /** Shows how the window hangs together with others. Places are along the sides, from the top or the left, in this view's own size. */
    struct Points { bool shown = false; std::array<MagnetPoint::State, 4> states {}; std::array<int, 4> places { -1, -1, -1, -1 }; };
    void showPoints (const Points&);
    std::function<void (magnets::Side)> onRelease;
    std::function<bool (const juce::KeyPress&)> onKey;
    std::function<void()> onKeyState;

    /** Clicking an empty place gives the keyboard to the shortcuts, not to the first text box there is. */
    std::unique_ptr<juce::ComponentTraverser> createKeyboardFocusTraverser() override
    {
        struct Traverser : juce::KeyboardFocusTraverser { juce::Component* getDefaultComponent (juce::Component*) override { return nullptr; } };
        return std::make_unique<Traverser>();
    }
    bool keyPressed (const juce::KeyPress& key) override    { return onKey && onKey (key); }
    bool keyStateChanged (bool) override                    { if (onKeyState) onKeyState(); return false; }
    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;

    /** A tooltip stays behind when the mouse goes to another window. Call this now and then. */
    void hideStrayTooltip();

    static constexpr int kEdge = 9;    // of the background, round the window
    /** Where the keyboard is. */
    ControlCursor controls { *this };
    /** Says what everything is. */
    Guide guide { *this };

protected:
    void setApp (App now)    { program = now; }
    bool fillsScreen() const;
    /** Lays out the sheets again: the window's own, then the ones added, then finish. Live, while something's being dragged. */
    void startGlass();
    void paintRecording (juce::Graphics&);
    void addSlabs (const juce::Component& on, const std::vector<glass::Slab>&);
    void finishGlass (bool live);
    std::vector<glass::Slab> slabs;

private:
    void placePoints();
    App program;
    Points points;
    std::array<std::unique_ptr<MagnetPoint>, 4> dots;
    glass::Backdrop backdrop;
    juce::TooltipWindow tooltips { this, 500 };
    bool coarse = false;
    juce::uint32 lastLayout = 0;
    juce::Rectangle<int> lastSize;
    /** Draws the sharp picture once the window stops changing size. */
    struct Settle : juce::Timer { std::function<void()> then; void timerCallback() override { stopTimer(); then(); } } settle;
};

//==============================================================================
/** The very top of a window: three lights, a program's logo and name, and room to drag it by. */
class WindowBar : public juce::Component
{
public:
    /** Which light is here: 1 closes the window, 2 puts it away, 3 fills the screen. 0 is none. */
    static int lightAt (juce::Point<float> inBar);
    /** Whether dragging here moves the window. */
    bool isEmptyAt (juce::Point<int> inBar);

    void paint (juce::Graphics&) override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;

    static constexpr int kHeight = 40;

private:
    GlassWindow* getWindow() const;
    bool overLights = false, dragging = false;
};

//==============================================================================
/** Root draws its windows itself, title bar and all. What's in one is drawn smaller once the window is too small for it. */
class GlassWindow : public juce::DocumentWindow
{
public:
    GlassWindow (const juce::String& name, juce::Point<int> smallestView);
    ~GlassWindow() override;
    /** Call this once, at the start. The window owns the view. */
    void setView (GlassView* view, WindowBar* bar);
    GlassView* getView() const    { return view; }

    juce::BorderSize<int> getBorderThickness() const override           { return {}; }
    juce::BorderSize<int> getContentComponentBorder() const override    { return {}; }
    /** Tells Windows which part is which, so that snapping, tiling and resizing work as in any other window. */
    WindowControlKind findControlAtPoint (juce::Point<float>) const override;
    int getDesktopWindowStyleFlags() const override;
    void moved() override;
    void resized() override;
    void activeWindowStatusChanged() override;
    void minimisationStateChanged (bool) override;
    void maximiseButtonPressed() override;
    /** The program's logo in the taskbar, and rounded corners. After it has become visible. */
    void dress();
    float getScale() const;
    juce::Point<int> getSmallest() const;

    Fleet* fleet = nullptr;
    int number = 0;       // in the fleet

private:
    juce::Rectangle<int> beforeFull;    // where it was before it filled the screen
    class Holder;
    const juce::Point<int> smallestView;
    Holder* holder = nullptr;
    GlassView* view = nullptr;
    WindowBar* bar = nullptr;
};

//==============================================================================
/** The windows that are out, and the magnets between them. Joined ones move together, share their sides and come to the
    front together. The first, number 0, is Root's own: putting that away puts all of them away. */
class Fleet
{
public:
    void add (GlassWindow&, int number);
    void remove (int number);
    int size() const    { return (int) windows.size(); }
    /** They've stopped moving. */
    std::function<void()> onSettled;

    void startDrag (GlassWindow&, juce::Point<int> mouse);
    void drag (juce::Point<int> mouse);
    void endDrag();
    void release (int number, magnets::Side);
    void tile (juce::Rectangle<int> area);
    /** Works out afresh what's joined. */
    void settle();
    /** Tells the fleet now and then whether Root is the program in front. */
    void tick (bool rootInFront);
    const magnets::Joints& getJoints() const    { return joints; }

    // From the windows.
    void changed (GlassWindow&);
    void activated (GlassWindow&);
    void minimised (GlassWindow&, bool);

private:
    static bool isOut (const GlassWindow&);
    void apply (const magnets::Places&);
    void showPoints (const magnets::Joints& close);
    std::map<int, GlassWindow*> windows;
    magnets::Places places, atStart;
    magnets::Joints joints;
    std::set<int> moving;
    juce::Point<int> mouseAtStart;
    int lastActive = -1;
    bool busy = false, away = false;    // away: Root's window has been put away, and the rest with it
};

} // namespace root
