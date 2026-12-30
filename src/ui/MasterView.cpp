#include "MasterView.h"

namespace root
{

using namespace mastering;

static const DeviceInfo& machine()    { static const auto& info = *findDevice (kMastering); return info; }

/** Tone against how loud it all is: 0 at the bottom of the picture and 1 at the top. */
static Analyser::Curve toCurve (const SoundProfile& p)
{
    Analyser::Curve curve;
    for (int i = 0; i < Analyser::kPoints; ++i)
    {
        const float place = (float) i / (Analyser::kPoints - 1), hz = Analyser::frequencyAt (place);
        const float band = juce::jlimit (0.0f, SoundProfile::kBands - 1.001f, (float) (std::log2 (hz / 20.0) * 6.0 - 0.5));
        const auto low = (size_t) band;
        const float db = p.bands[low] + (band - (float) low) * (p.bands[low + 1] - p.bands[low]);
        curve[(size_t) i] = juce::jlimit (0.0f, 1.0f, (db + 42.0f) / 48.0f);
    }
    return curve;
}

//==============================================================================
/** The tone of the song: what's playing, what the controls do to it, and five handles to drag. */
class MasterView::Tone : public juce::Component, private juce::Timer
{
public:
    explicit Tone (MasterView& v) : owner (v)
    {
        setTitle ("The tone of the whole song");
        setHelpText ("Drag a dot sideways to pick where, and up or down for more or less of it. The curve behind it is the sound itself");
        static constexpr std::tuple<int, int, int, const char*> kHandles[] = { { lowCut, -1, -1, "Low cut" }, { lowFrequency, lowGain, -1, "Low" }, { bodyFrequency, bodyGain, bodyWidth, "Body" },
                                                                              { presenceFrequency, presenceGain, presenceWidth, "Presence" }, { airFrequency, airGain, -1, "Air" } };
        for (const auto& [frequency, gain, width, name] : kHandles)
            addAndMakeVisible (handles.add (new Handle (*this, frequency, gain, width, name)));
        startTimerHz (30);
    }

    void refresh (const DeviceState* state)
    {
        values = state != nullptr ? state->values : std::vector<float>();
        for (auto* handle : handles)
        {
            handle->setVisible (state != nullptr);
            handle->setEnabled (state != nullptr);
        }
        place();
        repaint();
    }

    void resized() override    { place(); }

    void paint (juce::Graphics& g) override
    {
        auto area = getLocalBounds().toFloat();
        glass::draw (g, area, 12.0f, glass::Piece::well);
        area = getPlot();
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (getLocalBounds().reduced (2));
        paintFrequencies (g, area, true);
        paintCurve (g, live, area, accent().withMultipliedAlpha (0.7f), true);
        if (owner.other.has_value() && ! owner.other->isSilent())
            paintCurve (g, toCurve (*owner.other), area, Colours::solo, false);
        if (owner.song.has_value() && ! owner.song->isSilent())
            paintCurve (g, toCurve (*owner.song), area, juce::Colours::white, false);
        int x = getWidth() - 10;
        const auto name = [&] (const juce::String& text, juce::Colour colour)
        {
            g.setFont (font (12.0f, Weight::medium));
            const int width = juce::roundToInt (juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), text)) + 4;
            g.setColour (colour);
            g.drawText (text, x - width, 6, width, 15, juce::Justification::centredRight, false);
            x -= width + 10;
        };
        if (owner.other.has_value())
            name ("The other song", Colours::solo);
        if (owner.song.has_value())
            name ("Your song", juce::Colours::white);

        if (values.size() < kCount)
            return;
        juce::Path line;
        const double rate = owner.c.engine.getSampleRate();
        for (float px = 0.0f; px <= area.getWidth(); px += 3.0f)
        {
            const auto point = juce::Point<float> (area.getX() + px, yOf (getToneAt (values, Analyser::frequencyAt (px / area.getWidth()), rate)));
            if (px <= 0.0f)
                line.startNewSubPath (point);
            else
                line.lineTo (point);
        }
        glass::drawGlow (g, line, get (eqOn, values[eqOn]) > 0.5f ? juce::Colours::white : Colours::faint, 2.0f);
    }

private:
    struct Handle : juce::Component, juce::SettableTooltipClient, KeyTarget, juce::Timer
    {
        Handle (Tone& t, int f, int g, int w, const char* n) : tone (t), frequency (f), gain (g), width (w), name (n)
        {
            setTitle (name);
            setMouseCursor (gain >= 0 ? juce::MouseCursor::UpDownLeftRightResizeCursor : juce::MouseCursor::LeftRightResizeCursor);
            setRepaintsOnMouseActivity (true);
        }
        float at (int knob) const    { return get (knob, tone.values[(size_t) knob]); }
        bool isOn() const            { return ! tone.values.empty() && get (eqOn, tone.values[eqOn]) > 0.5f; }
        void refresh()
        {
            const float hz = at (frequency);
            auto text = name + ", " + (hz >= 1000.0f ? juce::String (hz / 1000.0f, 1) + " kHz" : juce::String (juce::roundToInt (hz)) + " Hz");
            if (gain >= 0)
                text << ", " << (at (gain) > 0.0f ? "+" : "") << juce::String (at (gain), 1) << " dB";
            else if (hz < 10.5f)
                text = name + ", off";
            setTooltip (text + (width >= 0 ? ". Drag it, turn the wheel to make it wider or narrower, double-click to reset" : ". Drag it, double-click to reset"));
            repaint();
        }
        void paint (juce::Graphics& g) override
        {
            const auto centre = getLocalBounds().toFloat().getCentre();
            glass::drawLight (g, centre, isMouseOverOrDragging() ? 15.0f : 12.0f, isOn() ? accent().brighter (0.3f) : Colours::faint, isOn() ? 1.0f : 0.2f);
        }
        void move (float hz, float db)
        {
            tone.owner.c.session.adjust ([&, id = tone.owner.device] (Project& p)
            {
                if (auto* d = p.findDeviceState (id); d != nullptr && d->values.size() == kCount)
                {
                    d->values[(size_t) frequency] = put (frequency, hz);
                    if (gain >= 0)
                        d->values[(size_t) gain] = put (gain, db);
                }
            });
        }
        void widen (float by)
        {
            if (width < 0)
                return;
            begin();
            tone.owner.c.session.adjust ([&, id = tone.owner.device] (Project& p)
            {
                if (auto* d = p.findDeviceState (id); d != nullptr && d->values.size() == kCount)
                    d->values[(size_t) width] = put (width, at (width) * by);
            });
        }
        /** A run of small moves is one step to undo. */
        void begin()
        {
            if (! isTimerRunning())
                tone.owner.c.session.beginGesture();
            startTimer (700);
        }
        void timerCallback() override    { stopTimer(); }
        void reset()
        {
            const int id = tone.owner.device;
            tone.owner.c.session.edit ([&] (Project& p)
            {
                if (auto* d = p.findDeviceState (id); d != nullptr && d->values.size() == kCount)
                    for (const int k : { frequency, gain, width })
                        if (k >= 0)
                            d->values[(size_t) k] = machine().params[(size_t) k].initial;
            });
        }
        void mouseDown (const juce::MouseEvent& e) override
        {
            if (e.mods.isPopupMenu())
            {
                juce::PopupMenu menu;
                menu.addSectionHeader (name);
                const bool free = ! tone.owner.c.session.isRecording();
                if (gain >= 0)
                    menu.addItem ("Automate how much", free, false, [this] { automate (tone.owner.c, Project::kMaster, Control::device (tone.owner.device, gain)); });
                menu.addItem ("Automate where", free, false, [this] { automate (tone.owner.c, Project::kMaster, Control::device (tone.owner.device, frequency)); });
                menu.addItem ("Reset    double-click", [this] { reset(); });
                return menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
            }
            stopTimer();
            tone.owner.c.session.beginGesture();
            from = getBounds().getCentre().toFloat();
            dragging = true;
        }
        void mouseDrag (const juce::MouseEvent& e) override
        {
            if (! dragging)
                return;
            const auto to = from + e.getOffsetFromDragStart().toFloat() * (e.mods.isShiftDown() ? 0.2f : 1.0f);
            const auto area = tone.getPlot();
            move (Analyser::frequencyAt (juce::jlimit (0.0f, 1.0f, (to.x - area.getX()) / area.getWidth())), tone.dbOf (to.y));
        }
        void mouseUp (const juce::MouseEvent&) override               { dragging = false; }
        void mouseDoubleClick (const juce::MouseEvent& e) override    { if (! e.mods.isPopupMenu()) reset(); }
        void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
        {
            if (width >= 0)
                widen (std::exp2 (-wheel.deltaY));
            else
                Component::mouseWheelMove (e, wheel);
        }
        bool pressKey (const juce::KeyPress& key) override
        {
            const int code = key.getKeyCode();
            const bool fine = key.getModifiers().isShiftDown();
            const int across = code == juce::KeyPress::rightKey ? 1 : code == juce::KeyPress::leftKey ? -1 : 0, up = code == juce::KeyPress::upKey ? 1 : code == juce::KeyPress::downKey ? -1 : 0;
            if (code == '0')
                return reset(), true;
            if (width >= 0 && (code == juce::KeyPress::pageUpKey || code == juce::KeyPress::pageDownKey))
                return widen (code == juce::KeyPress::pageUpKey ? 0.8f : 1.25f), true;
            if (across == 0 && (up == 0 || gain < 0))
                return false;
            begin();
            move (at (frequency) * std::exp2 ((float) across * (fine ? 0.02f : 0.125f)), gain >= 0 ? at (gain) + (float) up * (fine ? 0.1f : 0.5f) : 0.0f);
            return true;
        }

        Tone& tone;
        const int frequency, gain, width;
        const juce::String name;
        juce::Point<float> from;
        bool dragging = false;
    };

    juce::Rectangle<float> getPlot() const    { return getLocalBounds().toFloat().reduced (3.0f); }
    float yOf (float db) const                { const auto a = getPlot(); return a.getCentreY() - juce::jlimit (-16.0f, 16.0f, db) / 15.0f * (a.getHeight() * 0.5f - 12.0f); }
    float dbOf (float y) const                { const auto a = getPlot(); return juce::jlimit (-12.0f, 12.0f, (a.getCentreY() - y) * 15.0f / (a.getHeight() * 0.5f - 12.0f)); }

    void place()
    {
        if (values.size() < kCount)
            return;
        const auto area = getPlot();
        for (auto* h : handles)
        {
            const float x = area.getX() + area.getWidth() * juce::jmax (0.0f, Analyser::placeOf (h->at (h->frequency)));
            h->setBounds (juce::Rectangle<int> (26, 26).withCentre (juce::Point<float> (x, yOf (h->gain >= 0 ? h->at (h->gain) : 0.0f)).toInt()).constrainedWithin (getLocalBounds()));
            h->refresh();
        }
    }

    void timerCallback() override
    {
        if (! isShowing())
            return;
        std::array<float, Analyser::kSize> left, right;
        const auto now = owner.c.session.getScope().read (left.data(), right.data(), Analyser::kSize);
        if (std::exchange (seen, now) == now)
            left.fill (0.0f), right.fill (0.0f);
        for (size_t i = 0; i < left.size(); ++i)
            left[i] = 0.5f * (left[i] + right[i]);
        still = std::all_of (left.begin(), left.end(), [] (float x) { return std::abs (x) < 1.0e-5f; }) ? still + 1 : 0;
        if (still > 60)
            return;
        analyser.update (left.data(), owner.c.engine.getSampleRate(), live);
        repaint();
    }

    MasterView& owner;
    std::vector<float> values;
    juce::OwnedArray<Handle> handles;
    Analyser analyser;
    Analyser::Curve live {};
    unsigned seen = 0;
    int still = 0;
};

//==============================================================================
/** The other song's waveform. Click to hear it from there. */
class MasterView::Wave : public juce::Component, public juce::SettableTooltipClient, public KeyTarget
{
public:
    explicit Wave (MasterView& v) : owner (v)    { setTooltip ("Click where the other song should play from"); setTitle ("The other song"); }
    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        glass::draw (g, area, 10.0f, glass::Piece::well);
        const auto data = owner.otherData;
        if (data == nullptr)
            return;
        const auto length = (double) data->buffer.getNumSamples();
        const float at = (float) ((double) owner.c.engine.referencePosition.load() / length) * area.getWidth(), middle = area.getCentreY();
        for (int x = 4; x < getWidth() - 4; ++x)
        {
            const auto range = data->peaks.getRange (data->buffer, (juce::int64) (x * length / getWidth()), (juce::int64) ((x + 1) * length / getWidth()));
            g.setColour (Colours::solo.withAlpha ((float) x < at ? 0.95f : 0.5f));
            const float top = juce::jlimit (0.0f, 1.0f, range.getEnd()) * (middle - 4.0f), bottom = juce::jlimit (0.0f, 1.0f, -range.getStart()) * (middle - 4.0f);
            g.fillRect ((float) x, middle - top, 1.0f, juce::jmax (1.0f, top + bottom));
        }
        g.setColour (juce::Colours::white);
        g.fillRect (juce::jlimit (3.0f, area.getWidth() - 4.0f, at), 3.0f, 1.5f, area.getHeight() - 6.0f);
    }
    void mouseDown (const juce::MouseEvent& e) override    { go ((double) e.x / juce::jmax (1, getWidth())); }
    void mouseDrag (const juce::MouseEvent& e) override    { go ((double) e.x / juce::jmax (1, getWidth())); }
    bool pressKey (const juce::KeyPress& key) override
    {
        const int by = key.isKeyCode (juce::KeyPress::rightKey) ? 1 : key.isKeyCode (juce::KeyPress::leftKey) ? -1 : 0;
        if (by == 0 || owner.otherData == nullptr)
            return false;
        go ((double) owner.c.engine.referencePosition.load() / owner.otherData->buffer.getNumSamples() + by * 5.0 / owner.otherData->getLengthSeconds());
        return true;
    }

private:
    void go (double place)
    {
        if (owner.otherData != nullptr)
            owner.c.engine.referencePosition = (juce::int64) (juce::jlimit (0.0, 0.999, place) * owner.otherData->buffer.getNumSamples());
        repaint();
    }
    MasterView& owner;
};

//==============================================================================
MasterView::MasterView (Context context) : c (context)
{
    for (const auto& style : getStyles())
    {
        auto* button = styles.add (new juce::TextButton (style.name));
        button->setTooltip (juce::String (style.blurb) + ", brought to " + juce::String (juce::roundToInt (style.loudness)) + " LUFS");
        button->onClick = [this, &style] { apply (style); };
        addAndMakeVisible (button);
    }
    tone = std::make_unique<Tone> (*this);
    wave = std::make_unique<Wave> (*this);
    addAndMakeVisible (*tone);
    addAndMakeVisible (*wave);
    knobs.resize (kCount);
    makeKnobs();

    for (const auto& [button, knob, tip] : { std::tuple (&eq, eqOn, "The five handles in the picture"), std::tuple (&even, evenOn, "Evens out the lows, the middle and the highs, each by themselves"),
                                             std::tuple (&colour, colourOn, "Adds a little of what tape and tubes do, and sets how wide each part is"), std::tuple (&limit, limitOn, "Turns the song up and keeps every peak under the ceiling") })
    {
        button->setTooltip (tip);
        button->onClick = [this, b = button, k = knob]
        {
            c.session.edit ([&, id = device] (Project& p) { if (auto* d = p.findDeviceState (id)) d->values[(size_t) k] = b->getToggleState() ? 1.0f : 0.0f; });
        };
        addAndMakeVisible (button);
    }
    start.setTooltip ("Puts the mastering machine on the Mix Bus with nothing turned yet");
    start.onClick = [this] { apply (getStyles().front()); };
    addChildComponent (start);

    int id = 1;
    for (const auto* text : { "-14 LUFS, streaming", "-16 LUFS, podcasts", "-11 LUFS, CDs", "-9 LUFS, loud", "-8 LUFS, clubs", "Like the other song" })
        target.addItem (text, id++);
    target.setSelectedId (1, juce::dontSendNotification);
    target.setTitle ("How loud it should be");
    target.setTooltip ("How loud the whole song should be. Spotify, YouTube and Apple Music play everything at about the same level, so louder than they ask for only costs punch");
    addAndMakeVisible (target);
    measure.setTooltip ("Listens to the whole song without playing it, and shows how loud it is and how its tone is spread");
    measure.onClick = [this] { check.isRunning() ? (check.stop(), status = "Stopped", repaint(), changeListenerCallback (nullptr)) : listen ({}); };
    reach.setTooltip ("Turns the limiter's level until the whole song is as loud as you chose");
    reach.onClick = [this] { listen (getTarget()); };
    exportNow.setTooltip (keys ("Make a file of the finished song (Ctrl+E)"));
    exportNow.onClick = [this] { if (onExport) onExport(); };
    for (auto* button : { &measure, &reach, &exportNow })
        addAndMakeVisible (button);

    choose.setTooltip ("Pick a finished song you like the sound of. It's copied into the project, only to compare with, and is never in what you export");
    choose.onClick = [this] { chooseReference(); };
    forget.setTooltip ("Take the other song out");
    forget.onClick = [this] { c.session.setReference ({}); };
    mine.setTooltip ("Hear your own song");
    theirs.setTooltip ("Hear the other song at the same loudness as yours, so louder doesn't just seem better");
    mine.onClick = [this] { c.engine.hearReference = false; changeListenerCallback (nullptr); };
    theirs.onClick = [this] { c.engine.hearReference = true; changeListenerCallback (nullptr); };
    for (auto* button : { &choose, &forget, &mine, &theirs })
        addAndMakeVisible (button);

    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    changeListenerCallback (nullptr);
    startTimerHz (20);
}

MasterView::~MasterView()
{
    c.engine.hearReference = false;
    worker.removeAllJobs (true, 20000);
    c.session.removeChangeListener (this);
}

const DeviceState* MasterView::find() const
{
    for (const auto& d : c.session.getProject().masterDevices)
        if (d.type == kMastering)
            return &d;
    return nullptr;
}

void MasterView::makeKnobs()
{
    for (const int k : { evenLow, evenMid, evenHigh, ratio, attack, release, evenGain, splitLow, splitHigh, warmth, widthLow, widthMid, widthHigh, level, ceiling, limitRelease })
    {
        auto knob = std::make_unique<Knob> (machine().params[(size_t) k], accent());
        if (device != 0)
            connectSlider (c, *knob, [] { return (int) Project::kMaster; }, Control::device (device, k));
        knob->setValue (machine().params[(size_t) k].initial, juce::dontSendNotification);
        knob->setEnabled (device != 0);
        addAndMakeVisible (*knob);
        knobs[(size_t) k] = std::move (knob);
    }
    keepKeyboardFree (*this);
}

void MasterView::changeListenerCallback (juce::ChangeBroadcaster*)
{
    const auto* state = find();
    if (std::exchange (device, state != nullptr ? state->id : 0) != (state != nullptr ? state->id : 0))
    {
        makeKnobs();
        resized();
    }
    const bool some = state != nullptr;
    tone->refresh (state);
    start.setVisible (! some);
    for (const auto& [button, knob] : { std::pair (&eq, eqOn), std::pair (&even, evenOn), std::pair (&colour, colourOn), std::pair (&limit, limitOn) })
    {
        button->setEnabled (some);
        button->setToggleState (some && state->values[(size_t) knob] > 0.5f, juce::dontSendNotification);
    }
    if (! some)
        chosenStyle.clear();
    for (auto* button : styles)
    {
        const bool on = button->getButtonText() == chosenStyle;
        button->setColour (juce::TextButton::buttonColourId, on ? accent() : juce::Colours::white.withAlpha (0.0f));
        button->setToggleState (on, juce::dontSendNotification);
    }

    const auto file = c.session.getProject().reference;
    const auto data = c.session.getReference();
    if (data != otherData)
    {
        otherData = data;
        other.reset();
        if (data != nullptr)
            worker.addJob ([weak = juce::WeakReference<MasterView> (this), data]
            {
                Profiler profiler (data->sampleRate);
                const int channels = data->buffer.getNumChannels(), length = data->buffer.getNumSamples();
                for (int at = 0; at < length; at += 4096)
                    profiler.process (data->buffer.getReadPointer (0, at), data->buffer.getReadPointer (channels - 1, at), juce::jmin (4096, length - at));
                juce::MessageManager::callAsync ([weak, data, profile = profiler.finish()]
                {
                    if (weak != nullptr && weak->otherData == data)
                    {
                        weak->other = profile;
                        weak->changeListenerCallback (nullptr);
                    }
                });
            });
    }
    otherName = file.getFileNameWithoutExtension();
    const bool has = file != juce::File();
    if (! has)
        c.engine.hearReference = false;
    choose.setButtonText (has ? "Change" : "Choose a song");
    for (auto* component : std::initializer_list<juce::Component*> { &forget, wave.get(), &mine, &theirs })
        component->setVisible (has);
    theirs.setEnabled (data != nullptr);
    const bool hearing = c.engine.hearReference;
    mine.setToggleState (! hearing, juce::dontSendNotification);
    theirs.setToggleState (hearing, juce::dontSendNotification);
    mine.setColour (juce::TextButton::buttonColourId, hearing ? juce::Colours::white.withAlpha (0.0f) : accent());
    theirs.setColour (juce::TextButton::buttonColourId, hearing ? Colours::solo : juce::Colours::white.withAlpha (0.0f));
    target.setItemEnabled (6, other.has_value() && ! other->isSilent());
    if (target.getSelectedId() == 6 && ! target.isItemEnabled (6))
        target.setSelectedId (1, juce::dontSendNotification);
    measure.setButtonText (check.isRunning() ? "Stop" : "Measure");
    reach.setEnabled (! check.isRunning());
    resized();
    repaint();
}

float MasterView::getTarget() const
{
    static constexpr float kTargets[] = { -14.0f, -16.0f, -11.0f, -9.0f, -8.0f };
    const int id = target.getSelectedId();
    return id == 6 && other.has_value() ? other->loudness : kTargets[(size_t) juce::jlimit (1, 5, id) - 1];
}

float MasterView::getMixLoudness() const
{
    if (song.has_value() && ! song->isSilent())
        return song->loudness;
    const auto& now = c.session.getLoudness();
    return now.getIntegrated();
}

//==============================================================================
void MasterView::apply (const Style& style)
{
    if (c.session.isRecording())
        return;
    check.stop();
    const bool had = find() != nullptr;
    bool full = false;
    c.session.edit ([&] (Project& p)
    {
        DeviceState* its = nullptr;
        for (auto& d : p.masterDevices)
            if (d.type == kMastering)
                its = &d;
        if (its == nullptr)
            its = p.findDeviceState (p.addDevice (Project::kMaster, kMastering));
        full = its == nullptr;
        if (full)
            return;
        its->values = getValues (style);
        its->bypass = false;
    });
    if (full)
        return c.session.onMessage ("The Mix Bus has " + juce::String (Project::kMaxDevices) + " machines already. Take one off first.");
    // The invitation only puts it there. A style goes all the way.
    chosenStyle = had || style.settings.size() > 0 ? juce::String (style.name) : juce::String();
    if (chosenStyle.isNotEmpty())
    {
        for (int id = 1; id <= 5; ++id)
        {
            target.setSelectedId (id, juce::dontSendNotification);
            if (std::abs (getTarget() - style.loudness) < 1.1f)
                break;
        }
        listen (style.loudness);
    }
    changeListenerCallback (nullptr);
}

void MasterView::listen (std::optional<float> toReach)
{
    if (c.session.isRecording())
        return;
    if (c.session.isLoading() || c.session.getProject().getLength() <= 0.0)
    {
        status = c.session.isLoading() ? "Still loading the song" : "There's no music yet";
        return repaint();
    }
    if (toReach.has_value() && find() == nullptr)
        c.session.edit ([] (Project& p) { p.addDevice (Project::kMaster, kMastering); });
    // The limiter has to have the last word, so the fader after it goes to 0 dB, unless it's moving by itself.
    if (const auto& p = c.session.getProject(); toReach.has_value() && std::abs (p.masterDb) > 0.01f && p.findLane (Project::kMaster, Control::volume()) == nullptr)
    {
        c.session.adjust ([] (Project& project) { project.masterDb = 0.0f; });
        c.session.onMessage ("The Mix Bus fader went to 0 dB, so the limiter has the last word on how loud it is.");
    }
    if (const auto* state = find(); toReach.has_value() && state != nullptr && (state->values[limitOn] < 0.5f || state->bypass))
        c.session.edit ([id = state->id] (Project& p) { auto* d = p.findDeviceState (id); d->values[limitOn] = 1.0f; d->bypass = false; });
    wanted = toReach;
    tries = 0;
    c.session.capturePlugins();
    askedRevision = c.session.getRevision();
    const double rate = c.engine.getSampleRate();
    check.start (buildMix (c.session.getProject(), c.session.getPool(), rate), rate, c.session.getProject().getLength(), [this] (const SoundProfile& p) { heard (p); });
    status = "Listening";
    changeListenerCallback (nullptr);
}

void MasterView::heard (const SoundProfile& p)
{
    song = p;
    measuredRevision = askedRevision;
    const auto* state = find();
    const auto finish = [&] (const juce::String& text)
    {
        wanted.reset();
        status = text;
        changeListenerCallback (nullptr);
    };
    if (p.isSilent())
        return finish ("The song is silent");
    if (! wanted.has_value() || state == nullptr)
        return finish ("Measured");
    if (askedRevision != c.session.getRevision())
        return finish ("Stopped, because the song changed");
    const float missing = *wanted - p.loudness, now = get (level, state->values[level]);
    if (std::abs (missing) < 0.25f)
        return finish ("It's there");
    const float next = juce::jlimit (-12.0f, 18.0f, now + missing * (missing > 0.0f && tries > 0 ? 1.5f : 1.0f));    // the limiter takes some of it back
    if (++tries > 6 || std::abs (next - now) < 0.02f)
        return finish (missing > 0.0f ? "As loud as it can go and still sound good" : "As close as it gets");
    const auto turn = [&, id = state->id] (Project& project) { project.findDeviceState (id)->values[level] = put (level, next); };
    if (tries == 1)
        c.session.edit (turn);
    else
        c.session.adjust (turn);
    askedRevision = c.session.getRevision();
    const double rate = c.engine.getSampleRate();
    check.start (buildMix (c.session.getProject(), c.session.getPool(), rate), rate, c.session.getProject().getLength(), [this] (const SoundProfile& q) { heard (q); });
}

//==============================================================================
void MasterView::chooseReference()
{
    chooser = std::make_unique<juce::FileChooser> ("Which song do you want to compare with?", juce::File::getSpecialLocation (juce::File::userMusicDirectory), c.session.getPool().getWildcard());
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this] (const juce::FileChooser& result)
    {
        if (result.getResult() != juce::File())
            c.session.setReference (result.getResult());
    });
}

bool MasterView::isInterestedInFileDrag (const juce::StringArray& files)
{
    return files.size() == 1 && c.session.getPool().canRead (juce::File (files[0]));
}

void MasterView::filesDropped (const juce::StringArray& files, int, int)
{
    dropping = false;
    c.session.setReference (juce::File (files[0]));
}

void MasterView::visibilityChanged()
{
    if (isVisible())
        changeListenerCallback (nullptr);
    else if (c.engine.hearReference)
    {
        c.engine.hearReference = false;       // nobody should wonder why their song sounds like someone else's
        changeListenerCallback (nullptr);
    }
}

void MasterView::timerCallback()
{
    if (! isVisible())
        return;
    if (other.has_value())
    {
        const float mix = getMixLoudness();
        // Matched to the mix, but never pushed into clipping.
        const float gain = other->isSilent() || mix <= Loudness::kSilence + 0.1f ? 0.0f : juce::jmin (mix - other->loudness, juce::jmax (0.0f, -other->truePeakDb));
        c.engine.referenceGain = juce::Decibels::decibelsToGain (gain);
    }
    if (check.isRunning())
        status = (wanted.has_value() ? juce::String (tries > 0 ? "Turning and listening again, " : "Listening, ") : juce::String ("Listening, ")) + juce::String (juce::roundToInt (check.getProgress() * 100.0)) + "%";
    const auto* state = find();
    for (int k = 0; k < kCount && state != nullptr; ++k)
        if (auto* knob = knobs[(size_t) k].get())
        {
            const auto control = Control::device (device, k);
            const bool moves = c.session.getProject().findLane (Project::kMaster, control) != nullptr;
            knob->setAutomated (moves);
            if (! knob->isMouseButtonDown())
                knob->setValue (moves ? c.session.getControlNow (Project::kMaster, control) : state->values[(size_t) k], juce::dontSendNotification);
        }
    for (size_t i = 0; i < shown.size(); ++i)
    {
        const float now = state != nullptr && ! state->bypass ? c.session.getShown (device, i) : i == alike ? 1.0f : 0.0f;
        shown[i] += (now > shown[i] || i == alike ? 0.6f : 0.25f) * (now - shown[i]);
    }
    for (const auto& panel : panels)
        repaint (panel);
    if (c.engine.isPlaying() && c.engine.hearReference)
        wave->repaint();
}

//==============================================================================
void MasterView::resized()
{
    auto area = getLocalBounds();
    // The styles, on as many lines as they need.
    const int across = juce::jmin (styles.size(), juce::jmax (5, area.getWidth() / 88)), lines = (styles.size() + across - 1) / across;
    auto top = area.removeFromTop (lines * 30);
    for (int i = 0; i < styles.size(); ++i)
    {
        const auto row = top.withTrimmedTop ((i / across) * 30).withHeight (26);
        const int left = row.getX() + (i % across) * row.getWidth() / across, right = row.getX() + (i % across + 1) * row.getWidth() / across;
        styles[i]->setBounds (left + 2, row.getY(), right - left - 4, 26);
    }
    area.removeFromTop (6);

    const bool has = wave->isVisible();
    comparePanel = area.removeFromBottom (has ? 88 : 48);
    area.removeFromBottom (8);
    auto compare = comparePanel.reduced (10, 8);
    auto row = compare.removeFromTop (28);
    choose.setBounds (row.removeFromRight (has ? 76 : 120));
    if (has)
    {
        row.removeFromRight (6);
        forget.setBounds (row.removeFromRight (76));
        mine.setBounds (row.removeFromLeft (92));
        row.removeFromLeft (4);
        theirs.setBounds (row.removeFromLeft (92));
        compare.removeFromTop (6);
        wave->setBounds (compare);
    }

    // Two rows of knobs, in columns that are all the same width: five for the compressor, two and two for the others.
    const int knobRow = juce::jlimit (62, 84, area.getHeight() / 5), controls = 34 + 2 * knobRow + 8;
    auto lower = area.removeFromBottom (controls);
    area.removeFromBottom (8);
    auto loud = area.removeFromRight (juce::jlimit (176, 230, area.getWidth() / 4));
    area.removeFromRight (8);
    panels[3] = loud;
    eq.setBounds (area.getX() + 6, area.getY() + 5, 76, 22);
    tone->setBounds (area);
    eq.toFront (false);
    start.setBounds (area.withSizeKeepingCentre (210, 32));
    start.toFront (false);

    auto inside = loud.reduced (10, 8);
    exportNow.setBounds (inside.removeFromBottom (28));
    inside.removeFromBottom (6);
    auto buttons = inside.removeFromBottom (28);
    reach.setBounds (buttons.removeFromRight (buttons.getWidth() * 2 / 5));
    buttons.removeFromRight (6);
    measure.setBounds (buttons);
    inside.removeFromBottom (6);
    target.setBounds (inside.removeFromBottom (28));

    const int gap = 8, unit = (lower.getWidth() - 2 * gap) / 9;
    panels[0] = lower.removeFromLeft (unit * 5);
    lower.removeFromLeft (gap);
    panels[1] = lower.removeFromLeft (unit * 2);
    lower.removeFromLeft (gap);
    panels[2] = lower;
    const auto fill = [&] (juce::Rectangle<int> panel, juce::ToggleButton& heading, const std::vector<std::vector<int>>& rows)
    {
        auto in = panel.reduced (6, 6);
        heading.setBounds (in.removeFromTop (24));
        in.removeFromTop (2);
        const int height = in.getHeight() / 2;
        for (const auto& line : rows)
        {
            auto strip = in.removeFromTop (height);
            const int width = strip.getWidth() / (int) line.size();
            for (const int k : line)
                knobs[(size_t) k]->setBounds (strip.removeFromLeft (width).reduced (1, 0));
        }
    };
    fill (panels[0], even, { { evenLow, evenMid, evenHigh, ratio, evenGain }, { splitLow, splitHigh, attack, release } });
    fill (panels[1], colour, { { warmth, widthLow }, { widthMid, widthHigh } });
    fill (panels[2], limit, { { level, ceiling }, { limitRelease } });
    even.setSize (120, even.getHeight());
    limit.setSize (96, limit.getHeight());
}

void MasterView::paint (juce::Graphics& g)
{
    for (const auto& panel : { panels[0], panels[1], panels[2], panels[3], comparePanel })
        glass::draw (g, panel.toFloat(), 14.0f, glass::Piece::card, juce::Colours::white, 0.06f);

    // How far each part is being turned down
    const auto meter = [&] (juce::Rectangle<int> area, float down, const juce::String& name)
    {
        g.setFont (font (11.0f));
        g.setColour (Colours::faint);
        g.drawText (name, area.removeFromTop (12), juce::Justification::centred, false);
        const auto tube = area.toFloat().withSizeKeepingCentre ((float) area.getWidth(), 6.0f);
        g.setColour (juce::Colours::black.withAlpha (0.35f));
        g.fillRoundedRectangle (tube, 3.0f);
        g.setColour (accent());
        if (const float part = juce::jlimit (0.0f, 1.0f, down / 12.0f); part > 0.01f)
            g.fillRoundedRectangle (tube.withWidth (juce::jmax (6.0f, tube.getWidth() * part)), 3.0f);
    };
    auto head = panels[0].reduced (12, 6).withHeight (24);
    for (const auto& [index, name] : { std::pair (downHigh, "High"), std::pair (downMid, "Mid"), std::pair (downLow, "Low") })
    {
        meter (head.removeFromRight (40), shown[(size_t) index], name);
        head.removeFromRight (6);
    }
    meter (panels[2].reduced (12, 6).withHeight (24).removeFromRight (juce::jmin (60, panels[2].getWidth() - 110)), shown[downLimit], "-" + juce::String (juce::jmax (0.0f, shown[downLimit]), 1) + " dB");

    // How loud it is
    const auto& now = c.session.getLoudness();
    const bool playing = c.engine.isPlaying();
    const bool whole = song.has_value() && ! playing;
    auto area = panels[3].reduced (12, 9);
    area.setBottom (target.getY() - 4);
    g.setFont (font (13.0f, Weight::semibold));
    g.setColour (Colours::text);
    g.drawText (whole ? "The whole song" : "Loudness", area.removeFromTop (16), juce::Justification::centredLeft, false);
    const auto number = [] (float v) { return v <= Loudness::kSilence + 0.1f ? juce::String ("--") : juce::String (v, 1); };
    auto big = area.removeFromTop (juce::jmin (34, juce::jmax (22, area.getHeight() / 2)));
    g.setFont (font ((float) big.getHeight() * 0.9f, Weight::semibold));
    const auto text = number (whole ? song->loudness : now.getIntegrated());
    g.drawText (text, big, juce::Justification::centredLeft, false);
    const int wide = juce::roundToInt (juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), text));
    g.setFont (font (12.5f));
    g.setColour (Colours::muted);
    g.drawText ("LUFS", big.withTrimmedLeft (wide + 6).withTrimmedTop (big.getHeight() / 3), juce::Justification::centredLeft, false);
    std::vector<juce::String> lines { "Highest peak " + number (whole ? song->truePeakDb : now.getTruePeak()) + " dB" };
    if (status.isNotEmpty())
        lines.push_back (status + (status == "Measured" && measuredRevision != c.session.getRevision() ? ", before your last change" : ""));
    if (! whole)
        lines.push_back ("Last 3 seconds " + number (now.getShortTerm()));
    lines.push_back (shown[alike] < -0.2f ? "Left and right cancel out in mono" : shown[alike] < 0.3f ? "Very wide" : "Fine in mono");
    for (const auto& line : lines)
        if (area.getHeight() >= 15)
            g.drawText (line, area.removeFromTop (16), juce::Justification::centredLeft, true);

    // The other song
    auto words = comparePanel.reduced (10, 8).withHeight (28);
    g.setFont (font (14.0f));
    words.setRight ((forget.isVisible() ? forget.getX() : choose.getX()) - 10);
    if (theirs.isVisible())
        words.setLeft (theirs.getRight() + 12);
    juce::String line = dropping ? "Let go to compare with this song" : "Compare with a song you like: choose one, or drop a file here.";
    if (theirs.isVisible() && ! dropping)
        line = otherData == nullptr ? (c.session.isMissing (c.session.getProject().reference) ? otherName + " is missing" : "Loading " + otherName)
             : ! other.has_value() ? "Listening to " + otherName : otherName + ", " + number (other->loudness) + " LUFS, played " + (std::abs (c.engine.referenceGain - 1.0f) < 0.01f ? "as it is" : "as loud as yours");
    g.setColour (Colours::muted);
    g.drawText (line, words, juce::Justification::centredLeft, true);
}

} // namespace root
