#include "GlassWindow.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dwmapi.h>
#elif JUCE_MAC
 #include "MacWindow.h"
#endif

namespace root
{

void MagnetPoint::setState (State now)
{
    if (std::exchange (state, now) == now)
        return;
    setTooltip (state == State::joined ? "Click to let go of this side. Hold Shift while you drag a window to pull it off the others" : juce::String());
    setMouseCursor (state == State::joined ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
    repaint();
}

void MagnetPoint::mouseUp (const juce::MouseEvent& e)
{
    if (contains (e.getPosition()) && state == State::joined && onRelease)
        onRelease();
}

void MagnetPoint::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    const auto centre = area.getCentre();
    const auto light = accent();
    if (state != State::idle)
    {
        // Light reaches across to the other window.
        juce::Path bridge;
        bridge.startNewSubPath (centre);
        const float across = (float) GlassView::kEdge + 1.0f;
        bridge.lineTo (centre.translated (side == magnets::left ? -across : side == magnets::right ? across : 0.0f, side == magnets::top ? -across : side == magnets::bottom ? across : 0.0f));
        glass::drawGlow (g, bridge, state == State::joined ? light : juce::Colours::white, 3.0f);
    }
    const float size = state == State::idle ? 11.0f : isMouseOver() ? 15.0f : 13.0f;
    glass::drawLight (g, centre, size, state == State::pulling ? juce::Colours::white : light, state == State::idle ? 0.55f : 1.0f);
}

//==============================================================================
static App activeApp = App::root;

void GlassView::setActive (App app)
{
    activeApp = app;
    setCurrentApp (app);
}

GlassView::GlassView (App app) : program (app)
{
    setWantsKeyboardFocus (true);
    settle.then = [this] { coarse = false; repaint(); };
    for (const auto side : { magnets::left, magnets::top, magnets::right, magnets::bottom })
    {
        auto& dot = dots[(size_t) side];
        dot = std::make_unique<MagnetPoint> (side);
        dot->setAlwaysOnTop (true);
        dot->onRelease = [this, side] { if (onRelease) onRelease (side); };
        addChildComponent (*dot);
    }
}

GlassView::~GlassView() = default;

bool GlassView::fillsScreen() const
{
    const auto* window = dynamic_cast<const juce::ResizableWindow*> (getTopLevelComponent());
    return window != nullptr && window->isFullScreen();
}

void GlassView::showPoints (const Points& now)
{
    points = now;
    for (size_t i = 0; i < dots.size(); ++i)
        dots[i]->setState (points.states[i]);
    placePoints();
}

void GlassView::placePoints()
{
    const int inset = kEdge + 1, size = MagnetPoint::kSize;
    for (const auto side : { magnets::left, magnets::top, magnets::right, magnets::bottom })
    {
        const bool sideways = side == magnets::left || side == magnets::right;
        const int length = sideways ? getHeight() : getWidth(), place = points.places[(size_t) side];
        const int along = juce::jlimit (30, juce::jmax (30, length - 30), place >= 0 ? place : length / 2);
        const juce::Point<int> centre (sideways ? (side == magnets::left ? inset : getWidth() - inset) : along, sideways ? along : side == magnets::top ? inset : getHeight() - inset);
        auto& dot = *dots[(size_t) side];
        dot.setBounds (juce::Rectangle<int> (size, size).withCentre (centre));
        dot.setVisible (points.shown && ! fillsScreen());
    }
}

void GlassView::resized()    { placePoints(); }

void GlassView::paint (juce::Graphics& g)
{
    setCurrentApp (program);    // until everything on this view has been drawn
    backdrop.paint (g, getLocalBounds(), slabs, coarse);
}

void GlassView::hideStrayTooltip()
{
    const auto* under = juce::Desktop::getInstance().getMainMouseSource().getComponentUnderMouse();
    if (tooltips.isVisible() && (under == nullptr || under->getPeer() != getPeer()))
        tooltips.hideTip();
}

void GlassView::paintRecording (juce::Graphics& g)
{
    if (slabs.empty())
        return;
    const auto& window = slabs.front();
    juce::Path edge;
    edge.addRoundedRectangle (window.area, window.radius);
    glass::drawGlow (g, edge, Colours::record, 2.0f);
}

void GlassView::paintOverChildren (juce::Graphics&)    { setCurrentApp (activeApp); }

void GlassView::startGlass()
{
    slabs.clear();
    const bool filled = fillsScreen();
    slabs.push_back ({ glass::Slab::window, getLocalBounds().toFloat().reduced (filled ? 4.0f : (float) kEdge), filled ? 16.0f : 24.0f });
}

void GlassView::addSlabs (const juce::Component& on, const std::vector<glass::Slab>& all)
{
    for (auto slab : all)
    {
        slab.area += on.getPosition().toFloat();
        slabs.push_back (slab);
    }
}

void GlassView::finishGlass (bool live)
{
    // Changes of size close together mean the window is being dragged: rough pictures until it stops.
    const auto now = juce::Time::getMillisecondCounter();
    const bool sameSize = std::exchange (lastSize, getLocalBounds()) == getLocalBounds();
    if (! sameSize || live)
        coarse = live || (now - std::exchange (lastLayout, now) < 180 && isShowing());
    if (coarse)
        settle.startTimer (160);
    repaint();
}

//==============================================================================
static constexpr float kLight = 13.0f, kLightGap = 21.0f, kFirstLight = 20.0f;

GlassWindow* WindowBar::getWindow() const    { return dynamic_cast<GlassWindow*> (getTopLevelComponent()); }

int WindowBar::lightAt (juce::Point<float> at)
{
    for (int i = 0; i < 3; ++i)
        if (at.getDistanceFrom ({ kFirstLight + kLightGap * (float) i, kHeight * 0.5f }) < 10.0f)
            return i + 1;
    return 0;
}

bool WindowBar::isEmptyAt (juce::Point<int> at)
{
    return getLocalBounds().contains (at) && lightAt (at.toFloat()) == 0 && getComponentAt (at) == this;
}

void WindowBar::mouseMove (const juce::MouseEvent& e)
{
    const bool now = e.x < (int) (kFirstLight + kLightGap * 2.0f) + 12;
    if (std::exchange (overLights, now) != now)
        repaint (0, 0, 80, getHeight());
}

void WindowBar::mouseExit (const juce::MouseEvent&)
{
    if (std::exchange (overLights, false))
        repaint (0, 0, 80, getHeight());
}

void WindowBar::mouseDown (const juce::MouseEvent& e)
{
    auto* window = getWindow();
    dragging = lightAt (e.position) == 0 && window != nullptr && window->fleet != nullptr && ! window->isFullScreen();
    if (dragging)
        window->fleet->startDrag (*window, e.getScreenPosition());
}

void WindowBar::mouseDrag (const juce::MouseEvent& e)
{
    if (auto* window = getWindow(); dragging && window != nullptr && window->fleet != nullptr)
        window->fleet->drag (e.getScreenPosition());
}

void WindowBar::mouseUp (const juce::MouseEvent& e)
{
    auto* window = getWindow();
    if (window == nullptr)
        return;
    if (std::exchange (dragging, false))
    {
        if (window->fleet != nullptr)
            window->fleet->endDrag();
        return;
    }
    const int light = lightAt (e.position);
    if (light == 0 || light != lightAt (e.mouseDownPosition))
        return;
    if (light == 1)       window->closeButtonPressed();
    else if (light == 2)  window->minimiseButtonPressed();
    else                  window->maximiseButtonPressed();
}

void WindowBar::mouseDoubleClick (const juce::MouseEvent& e)
{
    if (auto* window = getWindow(); window != nullptr && lightAt (e.position) == 0)
        window->maximiseButtonPressed();
}

void WindowBar::paint (juce::Graphics& g)
{
    static const juce::Colour lights[] = { juce::Colour (0xffff5a52), juce::Colour (0xffffbd3a), juce::Colour (0xff36cf55) };
    for (int i = 0; i < 3; ++i)
    {
        const juce::Point<float> centre (kFirstLight + kLightGap * (float) i, kHeight * 0.5f);
        glass::drawLight (g, centre, kLight, lights[i], 0.9f);
        if (! overLights)
            continue;
        g.setColour (juce::Colours::black.withAlpha (0.65f));
        const float r = 2.7f;
        if (i == 0)
        {
            g.drawLine (centre.x - r, centre.y - r, centre.x + r, centre.y + r, 1.4f);
            g.drawLine (centre.x + r, centre.y - r, centre.x - r, centre.y + r, 1.4f);
        }
        else
        {
            g.drawLine (centre.x - r - 0.5f, centre.y, centre.x + r + 0.5f, centre.y, 1.4f);
            if (i == 2)
                g.drawLine (centre.x, centre.y - r - 0.5f, centre.x, centre.y + r + 0.5f, 1.4f);
        }
    }
    const auto app = currentApp();
    drawLogo (g, app, { 88.0f, 9.0f, 22.0f, 22.0f }, lookOf (app).accent);
    g.setColour (Colours::text);
    g.setFont (font (18.0f, Weight::semibold));
    g.drawText (lookOf (app).name, 116, 0, 120, getHeight(), juce::Justification::centredLeft, false);
}

//==============================================================================
/** Holds the view, and draws it smaller in a window that's too small for it. */
class GlassWindow::Holder : public juce::Component
{
public:
    Holder (GlassWindow& w, GlassView* v) : window (w), view (v)
    {
        addAndMakeVisible (*view);
        if (! juce::Desktop::getInstance().supportsBorderlessNonClientResize())    // then the system doesn't ask findControlAtPoint
        {
            edges = std::make_unique<juce::ResizableBorderComponent> (&window, window.getConstrainer());
            edges->setBorderThickness (juce::BorderSize<int> (6));
            edges->setAlwaysOnTop (true);
            addAndMakeVisible (*edges);
        }
    }

    void resized() override
    {
        const auto least = window.smallestView;
        const float fits = juce::jmin ((float) getWidth() / (float) least.x, (float) getHeight() / (float) least.y);
        scale = fits >= 1.0f ? 1.0f : juce::jmax (0.5f, std::floor (fits * 20.0f) / 20.0f);    // in steps, because every size of glass is a picture to keep
        view->setTransform (juce::AffineTransform::scale (scale));
        view->setBounds (0, 0, (int) std::ceil ((float) getWidth() / scale), (int) std::ceil ((float) getHeight() / scale));
        if (edges != nullptr)
        {
            edges->setBounds (getLocalBounds());
            edges->setVisible (! window.isFullScreen());
        }
    }

    float scale = 1.0f;

private:
    GlassWindow& window;
    std::unique_ptr<GlassView> view;
    std::unique_ptr<juce::ResizableBorderComponent> edges;
};

GlassWindow::GlassWindow (const juce::String& name, juce::Point<int> least) : DocumentWindow (name, juce::Colours::black, 0), smallestView (least)
{
    setUsingNativeTitleBar (false);
    setTitleBarHeight (0);
    setDropShadowEnabled (true);
    setResizable (true, false);
    setResizeLimits (getSmallest().x, getSmallest().y, 10000, 10000);
}

GlassWindow::~GlassWindow()
{
    fleet = nullptr;
    view = nullptr;
    bar = nullptr;
    holder = nullptr;
    clearContentComponent();
}

void GlassWindow::setView (GlassView* v, WindowBar* b)
{
    view = v;
    bar = b;
    holder = new Holder (*this, v);
    holder->setSize (getWidth(), getHeight());
    setContentOwned (holder, false);
}

juce::Point<int> GlassWindow::getSmallest() const    { return { smallestView.x * 6 / 10, smallestView.y * 6 / 10 }; }
float GlassWindow::getScale() const                  { return holder != nullptr ? holder->scale : 1.0f; }

void GlassWindow::dress()
{
   #if ! JUCE_MAC    // which shows the program's own icon in the Dock, and none on a window
    juce::Image logo (juce::Image::ARGB, 64, 64, true, juce::SoftwareImageType());
    if (view != nullptr)
    {
        juce::Graphics g (logo);
        drawLogoTile (g, view->getApp(), logo.getBounds().toFloat().reduced (2.0f), 0.16f);
    }
    if (auto* peer = getPeer())
        peer->setIcon (logo);
   #endif
   #if JUCE_WINDOWS
    const int round = 2;    // DWMWCP_ROUND: Windows 11 rounds the corners, and older ones ignore it
    if (auto* handle = getWindowHandle())
        DwmSetWindowAttribute ((HWND) handle, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &round, sizeof (round));
   #endif
}

juce::Component::WindowControlKind GlassWindow::findControlAtPoint (juce::Point<float> at) const
{
    using Kind = WindowControlKind;
    const auto size = getLocalBounds().toFloat();
    if (! isFullScreen())
    {
        if (dynamic_cast<const MagnetPoint*> (const_cast<GlassWindow*> (this)->getComponentAt (at.roundToInt())) != nullptr)
            return Kind::client;
        constexpr float edge = 6.0f, corner = 14.0f;
        const bool left = at.x < edge, right = at.x > size.getWidth() - edge, top = at.y < edge, bottom = at.y > size.getHeight() - edge;
        const bool nearLeft = at.x < corner, nearRight = at.x > size.getWidth() - corner, nearTop = at.y < corner, nearBottom = at.y > size.getHeight() - corner;
        if ((top && nearLeft) || (left && nearTop))            return Kind::sizeTopLeft;
        if ((top && nearRight) || (right && nearTop))          return Kind::sizeTopRight;
        if ((bottom && nearLeft) || (left && nearBottom))      return Kind::sizeBottomLeft;
        if ((bottom && nearRight) || (right && nearBottom))    return Kind::sizeBottomRight;
        if (left)      return Kind::sizeLeft;
        if (right)     return Kind::sizeRight;
        if (top)       return Kind::sizeTop;
        if (bottom)    return Kind::sizeBottom;
    }
    // While other windows are out, the fleet moves this one, so that the magnets work.
    if (bar == nullptr || getNumCurrentlyModalComponents() > 0 || (fleet != nullptr && fleet->size() > 1 && ! isFullScreen()))
        return Kind::client;
    const auto inside = bar->getLocalPoint (this, at);
    return bar->isEmptyAt (inside.roundToInt()) ? Kind::caption : Kind::client;
}

int GlassWindow::getDesktopWindowStyleFlags() const
{
    int style = DocumentWindow::getDesktopWindowStyleFlags();
   #if JUCE_MAC
    // The lights are Root's own, but a Mac only minimises and fills the screen with windows that say they can.
    style |= juce::ComponentPeer::windowHasMinimiseButton | juce::ComponentPeer::windowHasMaximiseButton;
   #endif
    return style;
}

void GlassWindow::moved()
{
    DocumentWindow::moved();
    if (fleet != nullptr)
        fleet->changed (*this);
}

void GlassWindow::resized()
{
    DocumentWindow::resized();
   #if JUCE_MAC
    mac::roundCorners (*this, isFullScreen() ? 0.0f : 12.0f);
   #endif
    if (fleet != nullptr)
        fleet->changed (*this);
}

void GlassWindow::activeWindowStatusChanged()
{
    DocumentWindow::activeWindowStatusChanged();
    if (! isActiveWindow() || view == nullptr)
        return;
    GlassView::setActive (view->getApp());
    if (fleet != nullptr)
        fleet->activated (*this);
}

void GlassWindow::minimisationStateChanged (bool away)
{
    DocumentWindow::minimisationStateChanged (away);
    if (fleet != nullptr)
        fleet->minimised (*this, away);
}

void GlassWindow::maximiseButtonPressed()
{
   #if JUCE_MAC
    // A Mac takes a moment to fill the screen or to come back, and remembers by itself where the window was.
    setFullScreen (! isFullScreen());
   #else
    const auto* display = juce::Desktop::getInstance().getDisplays().getDisplayForRect (getBounds());
    const auto area = display != nullptr ? display->userBounds.toNearestInt() : getBounds();
    // Not every system remembers that a window fills the screen, or where it was before.
    if (! isFullScreen() && ! getBounds().contains (area))
    {
        beforeFull = getBounds();
        setFullScreen (true);
    }
    else
    {
        setFullScreen (false);
        if (getBounds().contains (area))
            setBounds (beforeFull.isEmpty() ? area.reduced (area.getWidth() / 8, area.getHeight() / 8) : beforeFull);
    }
    if (fleet != nullptr)
        fleet->settle();
   #endif
}

//==============================================================================
bool Fleet::isOut (const GlassWindow& window)    { return window.isVisible() && ! window.isFullScreen() && ! window.isMinimised(); }

void Fleet::add (GlassWindow& window, int number)
{
    windows[number] = &window;
    window.number = number;
    window.fleet = this;
    if (auto* view = window.getView())
        view->onRelease = [this, number] (magnets::Side side) { release (number, side); };
    settle();
}

void Fleet::remove (int number)
{
    if (const auto found = windows.find (number); found != windows.end())
    {
        found->second->fleet = nullptr;
        windows.erase (found);
    }
    moving.erase (number);
    if (lastActive == number)
        lastActive = -1;
    settle();
}

void Fleet::settle()
{
    places.clear();
    for (const auto& [number, window] : windows)
        if (isOut (*window))
            places[number] = window->getBounds();
    joints = magnets::findJoints (places);
    showPoints ({});
}

void Fleet::showPoints (const magnets::Joints& close)
{
    for (const auto& [number, window] : windows)
    {
        auto* view = window->getView();
        if (view == nullptr)
            continue;
        GlassView::Points points;
        points.shown = windows.size() > 1;
        std::array<int, 4> longest {};
        const auto mark = [&, n = number, w = window] (const magnets::Joints& all, MagnetPoint::State state)
        {
            for (const auto& joint : all)
            {
                if (joint.a != n && joint.b != n)
                    continue;
                const auto side = joint.a == n ? joint.side : magnets::opposite (joint.side);
                const auto mine = places[n], theirs = places[joint.a == n ? joint.b : joint.a];
                const bool sideways = side == magnets::left || side == magnets::right;
                // Opposite the other window's point: in the middle of the stretch they have in common, or of the longest.
                const int from = sideways ? juce::jmax (mine.getY(), theirs.getY()) - mine.getY() : juce::jmax (mine.getX(), theirs.getX()) - mine.getX();
                const int to = sideways ? juce::jmin (mine.getBottom(), theirs.getBottom()) - mine.getY() : juce::jmin (mine.getRight(), theirs.getRight()) - mine.getX();
                if (to - from <= longest[(size_t) side])
                    continue;
                longest[(size_t) side] = to - from;
                const int middle = (from + to) / 2;
                points.states[(size_t) side] = state;
                points.places[(size_t) side] = juce::roundToInt ((float) middle / w->getScale());
            }
        };
        mark (joints, MagnetPoint::State::joined);
        mark (close, MagnetPoint::State::pulling);
        view->showPoints (points);
    }
}

void Fleet::apply (const magnets::Places& now)
{
    const juce::ScopedValueSetter<bool> guard (busy, true);
    for (const auto& [number, place] : now)
        if (const auto found = windows.find (number); found != windows.end() && found->second->getBounds() != place)
            found->second->setBounds (place);
}

void Fleet::startDrag (GlassWindow& window, juce::Point<int> mouse)
{
    settle();
    // Shift takes this window away from the ones it hangs together with.
    moving = juce::ModifierKeys::currentModifiers.isShiftDown() ? std::set<int> { window.number } : magnets::groupOf (window.number, joints);
    atStart = places;
    mouseAtStart = mouse;
}

void Fleet::drag (juce::Point<int> mouse)
{
    if (moving.empty())
        return;
    auto now = atStart;
    for (const int number : moving)
        now[number] += mouse - mouseAtStart;
    const auto extra = magnets::pull (now, moving);
    for (const int number : moving)
        now[number] += extra;
    magnets::Places mine;
    for (const int number : moving)
        mine[number] = now[number];
    apply (mine);
    places = now;
    magnets::Joints close;
    for (const auto& joint : magnets::findJoints (places))
        if (moving.contains (joint.a) != moving.contains (joint.b))
            close.push_back (joint);
    showPoints (close);
}

void Fleet::endDrag()
{
    moving.clear();
    settle();
    if (onSettled)
        onSettled();
}

void Fleet::release (int number, magnets::Side side)
{
    apply (magnets::release (places, joints, number, side));
    settle();
    if (onSettled)
        onSettled();
}

void Fleet::tile (juce::Rectangle<int> area)
{
    std::vector<int> all;
    {
        const juce::ScopedValueSetter<bool> guard (busy, true);
        for (const auto& [number, window] : windows)
        {
            window->setMinimised (false);
            window->setFullScreen (false);
            all.push_back (number);
        }
    }
    apply (magnets::tile (all, area));
    settle();
    if (onSettled)
        onSettled();
}

void Fleet::changed (GlassWindow& window)
{
    if (busy || ! moving.empty() || ! windows.contains (window.number))
        return;
    const auto before = places.find (window.number);
    if (isOut (window) && before != places.end() && before->second.getWidth() * before->second.getHeight() > 0
         && (before->second.getWidth() != window.getWidth() || before->second.getHeight() != window.getHeight()))
    {
        std::map<int, juce::Point<int>> smallest;
        for (const auto& [number, other] : windows)
            smallest[number] = other->getSmallest();
        auto now = magnets::resize (places, joints, window.number, window.getBounds(), smallest);
        now.erase (window.number);
        apply (now);
    }
    settle();
}

void Fleet::activated (GlassWindow& window)
{
    const auto group = magnets::groupOf (window.number, joints);
    const int before = std::exchange (lastActive, window.number);
    if ((before >= 0 && group.contains (before)) || busy || group.size() < 2)
        return;
    const juce::ScopedValueSetter<bool> guard (busy, true);
    for (const int number : group)
        if (number != window.number && windows.contains (number))
            windows[number]->toFront (false);
    window.toFront (false);
}

void Fleet::minimised (GlassWindow& window, bool now)
{
    if (busy)
        return;
    if (window.number == 0 && std::exchange (away, now) != now)
    {
        const juce::ScopedValueSetter<bool> guard (busy, true);
        for (const auto& [number, other] : windows)
            if (number != 0 && other->isMinimised() != now)
                other->setMinimised (now);
    }
    settle();
}

void Fleet::tick (bool rootInFront)
{
    if (! rootInFront)
        lastActive = -1;
    // Not every system says so when a window is put away.
    if (const auto found = windows.find (0); found != windows.end() && found->second->isMinimised() != away)
        minimised (*found->second, ! away);
}

} // namespace root
