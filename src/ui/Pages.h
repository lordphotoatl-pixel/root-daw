#pragma once

#include "Echo.h"
#include "Inspector.h"
#include "MasterView.h"
#include "Mixer.h"
#include "Notes.h"
#include "PitchEditor.h"
#include "Rack.h"
#include "Stomp.h"
#include "Timeline.h"

namespace root
{

/** One program's page: panels of glass, and what lies on them. The window draws the glass. */
class Page : public juce::Component
{
public:
    const std::vector<glass::Slab>& getSlabs() const    { return slabs; }
    /** The panels have moved. Live, while a bar between them is being dragged. */
    std::function<void (bool live)> onLayout;
    /** Editing keys, for the panel that was clicked last. False if nothing here has a use for this one. */
    virtual bool handleKey (const juce::KeyPress&, juce::Component* clicked)    { juce::ignoreUnused (clicked); return false; }

    /** Where to type to find a machine, if there's a list of them here. */
    virtual juce::TextEditor* getSearch()    { return nullptr; }

    static constexpr int kGap = 8;

protected:
    /** Lays a panel of glass there, and gives back the room on it. */
    juce::Rectangle<int> addPanel (juce::Rectangle<int> area, int inset = 10)
    {
        slabs.push_back ({ glass::Slab::panel, area.toFloat(), 18.0f });
        return area.reduced (inset);
    }
    std::vector<glass::Slab> slabs;
};

/** The space between two panels, to drag. */
class Divider : public juce::Component
{
public:
    explicit Divider (bool upAndDown) : vertical (upAndDown)
    {
        setTitle ("A divider");
        setHelpText ("Drag it to give one side more room");
        setMouseCursor (upAndDown ? juce::MouseCursor::UpDownResizeCursor : juce::MouseCursor::LeftRightResizeCursor);
        setRepaintsOnMouseActivity (true);
    }
    std::function<void (int distance, bool live)> onMove;
    std::function<void()> onStart;
    void mouseDown (const juce::MouseEvent&) override      { onStart(); }
    void mouseDrag (const juce::MouseEvent& e) override    { onMove (distance (e), true); }
    void mouseUp (const juce::MouseEvent& e) override      { onMove (distance (e), false); }
    void paint (juce::Graphics& g) override
    {
        if (! isMouseOverOrDragging())
            return;
        g.setColour (juce::Colours::white.withAlpha (0.4f));
        g.fillRoundedRectangle (getLocalBounds().toFloat().withSizeKeepingCentre (vertical ? 64.0f : 3.0f, vertical ? 3.0f : 64.0f), 1.5f);
    }

private:
    int distance (const juce::MouseEvent& e) const
    {
        const auto moved = e.getScreenPosition() - e.getMouseDownScreenPosition();
        return vertical ? moved.y : moved.x;
    }
    const bool vertical;
};

/** Two or three words on a strip of glass, one of them lit. */
class Switch : public juce::Component, public KeyTarget
{
public:
    struct Item { juce::String name, tooltip; };
    explicit Switch (const std::vector<Item>& items);
    std::function<void (int)> onChosen;
    void show (int which);
    bool pressKey (const juce::KeyPress&) override;
    int getChosen() const          { return chosen; }
    int getIdealWidth() const;
    void paint (juce::Graphics&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseMove (const juce::MouseEvent& e) override    { over = itemAt (e.x); repaint(); }
    void mouseExit (const juce::MouseEvent&) override      { over = -1; repaint(); }

private:
    int itemAt (int x) const    { return juce::jlimit (0, (int) items.size() - 1, x * (int) items.size() / juce::jmax (1, getWidth())); }
    const std::vector<Item> items;
    int chosen = 0, over = -1;
};

//==============================================================================
/** Root's own page: the song, the mixer or the notes under it, and the inspector. */
class SongPage : public Page
{
public:
    explicit SongPage (Context context);
    void showDock (int which);
    int getDock() const    { return dockShown ? tabs.getChosen() : -1; }
    void toggleDock()           { dockShown = ! dockShown; resized(); }
    bool isDockShown() const    { return dockShown; }
    bool handleKey (const juce::KeyPress&, juce::Component*) override;
    void resized() override;

    Timeline timeline;
    std::function<void()> onExport;

private:
    Context c;
    void place (bool live);
    Mixer mixer;
    NoteEditor notes;
    Inspector inspector;
    Switch tabs { { { "Mixer", "Levels, pan and meters (1)" }, { "Notes", "Piano roll for the selected note clip (2)" }, { "Mastering", "Finish the song: tone, loudness, and a song to compare with (6)" } } };
    MasterView master;
    Divider divider { true };
    int dockHeight = 336, heightBefore = 0;
    bool dockShown = true;
};

/** Every machine Kiln has, the chosen one large, the chain it's in, and a keyboard. */
class KilnPage : public Page
{
public:
    explicit KilnPage (Context context);
    void showInstruments()    { catalogue.showInstruments(); }
    void resized() override;
    juce::TextEditor* getSearch() override    { return &catalogue.getSearch(); }

private:
    Catalogue catalogue { "kiln" };
    Feature feature;
    Rack rack;
    std::unique_ptr<juce::Component> keys;
};

/** Where one of Echo's machines goes on a track: tuning comes first and the room last, wherever the others are. */
int findPlaceInVoice (const std::vector<DeviceState>& chain, const juce::String& type);

/** The sliders a singer reaches for first, whichever machine they belong to. */
class VoicePanel : public juce::Component, private juce::ChangeListener, private juce::Timer
{
public:
    explicit VoicePanel (Context context);
    ~VoicePanel() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct Row
    {
        juce::String name, type, param;
        MenuSlider slider;
        juce::String value;
        juce::Rectangle<int> caption;
        int device = 0;
        bool always = false;     // even when there's no room for all of them
    };
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { refresh(); }
    void timerCallback() override;
    void refresh();
    void pressPoor();

    Context c;
    juce::TextButton poor { "Poor" };
    std::vector<std::unique_ptr<Row>> rows;
};

/** The voice: its pitch, its space, the first sliders to reach for, every take, and all the machines. */
class EchoPage : public Page, private juce::ChangeListener
{
public:
    explicit EchoPage (Context context);
    ~EchoPage() override;
    void visibilityChanged() override;
    void showTakes()    { choose (0); }
    void showPitch()    {}
    bool handleKey (const juce::KeyPress&, juce::Component*) override;
    void resized() override;
    juce::TextEditor* getSearch() override    { choose (1); return &catalogue.getSearch(); }

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void choose (int view);
    Context c;
    PitchEditor pitch;
    Feature space;
    TrackPicker picker;
    juce::ComboBox clips;
    VoicePanel voice;
    TakeList takes;
    Catalogue catalogue { "echo" };
    Rack rack;
    Switch views { { { "Takes", "Everything recorded on this track, to pick the best parts from" }, { "Machines", "Everything the voice goes through" } } };
};

/** The board of pedals, an amp, and something to play. */
class StompPage : public Page
{
public:
    explicit StompPage (Context context);
    void resized() override;
    juce::TextEditor* getSearch() override    { return &catalogue.getSearch(); }

private:
    Catalogue catalogue { "stomp" };
    Rack board;
    Feature amp;
    PlayView play;
};

} // namespace root
