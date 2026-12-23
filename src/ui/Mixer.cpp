#include "Mixer.h"

namespace root
{

static constexpr int kStripWidth = 92, kMasterWidth = 112;

/** One channel of the mixer. Track id 0 is the master. */
class ChannelStrip : public juce::Component
{
public:
    ChannelStrip (Context context, int track) : trackId (track), c (context), meter (true)
    {
        fader.setSliderStyle (juce::Slider::LinearVertical);
        fader.setRange (-60.0, 6.0, 0.1);
        fader.setSkewFactorFromMidPoint (-12.0);
        fader.setDoubleClickReturnValue (true, 0.0);
        fader.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        fader.setTitle ("Volume");
        addAndMakeVisible (fader);
        connect (fader, [this] (Project& p, double value)
        {
            const auto db = value <= -60.0 ? -100.0f : (float) value;
            if (trackId == 0)
                p.masterDb = db;
            else if (auto* t = p.findTrack (trackId))
                t->gainDb = db;
        });

        level.setFont (font (14.0f, Weight::medium));
        level.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (level);
        addAndMakeVisible (meter);

        if (trackId == 0)
            return;

        pan.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        pan.setRange (-1.0, 1.0, 0.01);
        pan.setDoubleClickReturnValue (true, 0.0);
        pan.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
        pan.setPopupDisplayEnabled (true, true, nullptr);
        pan.setTitle ("Pan");
        pan.textFromValueFunction = [] (double value)
        {
            const int amount = juce::roundToInt (std::abs (value) * 100.0);
            return amount == 0 ? juce::String ("Centre") : juce::String (amount) + (value < 0.0 ? " left" : " right");
        };
        addAndMakeVisible (pan);
        connect (pan, [this] (Project& p, double value) { if (auto* t = p.findTrack (trackId)) t->pan = (float) value; });

        const auto hook = [this] (LetterButton& button, bool Track::* field)
        {
            addAndMakeVisible (button);
            button.onClick = [this, &button, field]
            {
                const bool on = button.getToggleState();
                c.session.setSwitch (trackId, [=] (Track& t) { t.*field = on; });
            };
        };
        hook (arm, &Track::armed);
        hook (mute, &Track::mute);
        hook (solo, &Track::solo);
    }

    void refresh()
    {
        const auto& p = c.session.getProject();
        const auto* track = p.findTrack (trackId);
        const float db = track != nullptr ? track->gainDb : p.masterDb;
        fader.setValue (juce::jmax (-60.0f, db), juce::dontSendNotification);
        level.setText (formatDb (db), juce::dontSendNotification);
        if (track != nullptr)
        {
            pan.setValue (track->pan, juce::dontSendNotification);
            pan.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (track->colour));
            arm.setToggleState (track->armed, juce::dontSendNotification);
            arm.setEnabled (! c.session.isRecording());
            mute.setToggleState (track->mute, juce::dontSendNotification);
            solo.setToggleState (track->solo, juce::dontSendNotification);
        }
        repaint();
    }

    void updateMeter()
    {
        const auto levels = trackId == 0 ? c.session.getMasterLevels() : c.session.getLevels (trackId);
        meter.update (levels.left, levels.right);
    }

    void mouseDown (const juce::MouseEvent&) override
    {
        if (trackId != 0)
            c.view.select (trackId, 0);
    }

    void paint (juce::Graphics& g) override
    {
        const auto* track = c.session.getProject().findTrack (trackId);
        const bool selected = trackId != 0 && c.view.selectedTrack == trackId;
        g.fillAll (selected ? Colours::raised : Colours::panel);
        g.setColour (Colours::line);
        g.fillRect (getWidth() - 1, 0, 1, getHeight());

        auto top = getLocalBounds().removeFromTop (28);
        if (track != nullptr)
        {
            g.setColour (juce::Colour (track->colour));
            g.fillRect (top.removeFromTop (3).withTrimmedRight (1));
        }
        g.setColour (Colours::text);
        g.setFont (font (14.0f, Weight::medium));
        g.drawText (track != nullptr ? track->name : "Master", top.reduced (6, 0), juce::Justification::centred, true);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (8, 0);
        area.removeFromTop (32);
        if (trackId != 0)
        {
            auto buttons = area.removeFromTop (22);
            const int width = (buttons.getWidth() - 6) / 3;
            for (auto* button : { &arm, &mute, &solo })
            {
                button->setBounds (buttons.removeFromLeft (width));
                buttons.removeFromLeft (3);
            }
            area.removeFromTop (5);
            pan.setBounds (area.removeFromTop (38).withSizeKeepingCentre (38, 38));
        }
        level.setBounds (area.removeFromBottom (24));
        area.removeFromTop (4);
        auto meterArea = area.removeFromRight (trackId == 0 ? 26 : 18);
        meter.setBounds (meterArea);
        fader.setBounds (area);
    }

    const int trackId;

private:
    void connect (juce::Slider& slider, std::function<void (Project&, double)> apply)
    {
        slider.onDragStart = [this] { dragging = true; c.session.beginGesture(); };
        slider.onDragEnd   = [this] { dragging = false; };
        slider.onValueChange = [this, &slider, apply]
        {
            const double value = slider.getValue();
            if (! dragging)
                c.session.beginGesture();   // the mouse wheel or a double-click
            c.session.adjust ([&] (Project& p) { apply (p, value); });
        };
    }

    Context c;
    juce::Slider fader, pan;
    juce::Label level;
    Meter meter;
    LetterButton arm { "R", "Arm for recording", Colours::record }, mute { "M", "Mute", Colours::mute }, solo { "S", "Solo", Colours::solo };
    bool dragging = false;
};

//==============================================================================
Mixer::Mixer (Context context) : c (context)
{
    viewport.setViewedComponent (&content, false);
    viewport.setScrollBarsShown (false, true);
    viewport.setScrollBarThickness (9);
    addAndMakeVisible (viewport);
    master = std::make_unique<ChannelStrip> (c, 0);
    addAndMakeVisible (*master);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    changeListenerCallback (nullptr);
    startTimerHz (30);
}

Mixer::~Mixer()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Mixer::changeListenerCallback (juce::ChangeBroadcaster*)
{
    const auto& tracks = c.session.getProject().tracks;
    bool same = tracks.size() == strips.size();
    for (size_t i = 0; same && i < tracks.size(); ++i)
        same = strips[i]->trackId == tracks[i].id;

    if (! same)
    {
        strips.clear();
        for (const auto& track : tracks)
        {
            strips.push_back (std::make_unique<ChannelStrip> (c, track.id));
            content.addAndMakeVisible (*strips.back());
        }
        resized();
        keepKeyboardFree (*this);
    }
    for (auto& strip : strips)
        strip->refresh();
    master->refresh();
}

void Mixer::timerCallback()
{
    if (! isShowing())
        return;
    for (auto& strip : strips)
        strip->updateMeter();
    master->updateMeter();
}

void Mixer::paint (juce::Graphics& g)
{
    g.fillAll (Colours::ground);
}

void Mixer::resized()
{
    auto area = getLocalBounds();
    master->setBounds (area.removeFromRight (kMasterWidth));
    area.removeFromRight (2);
    viewport.setBounds (area);
    const int width = (int) strips.size() * kStripWidth;
    const int height = area.getHeight() - (width > area.getWidth() ? viewport.getScrollBarThickness() : 0);
    content.setSize (juce::jmax (1, width), juce::jmax (1, height));
    for (size_t i = 0; i < strips.size(); ++i)
        strips[i]->setBounds ((int) i * kStripWidth, 0, kStripWidth, height);
}

} // namespace root
