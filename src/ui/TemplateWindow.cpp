#include "TemplateWindow.h"
#include "Controls.h"
#include "Dialogs.h"
#include "devices/Ranges.h"
#include "devices/Scales.h"

namespace root
{

Preview::~Preview()
{
    onChange = nullptr;
    onError = nullptr;
    stop();
}

void Preview::stop()
{
    signalThreadShouldExit();
    stopThread (20000);
    cancelPendingUpdate();
    engine.playPreview (nullptr);
}

void Preview::start (Project p)
{
    stop();
    project = std::make_shared<const Project> (std::move (p));
    made = nullptr;
    error.clear();
    startThread (Priority::high);
}

/** The first chorus, or else the loop, or else wherever the music begins. */
static juce::Range<double> findBestPart (const Project& project)
{
    const double most = juce::jmin (18.0, 8.0 * project.secondsPerBar()), end = project.getLength();
    double start = 1.0e9;
    for (const auto& track : project.tracks)
        for (const auto& clip : track.clips)
            start = juce::jmin (start, clip.start);
    if (project.loopEnd > project.loopStart && project.loopStart < end)
        start = project.loopStart;
    for (auto marker = project.markers.rbegin(); marker != project.markers.rend(); ++marker)
        if (marker->name.containsIgnoreCase ("hook") || marker->name.containsIgnoreCase ("chorus") || marker->name.containsIgnoreCase ("drop"))
            start = marker->time;
    if (start >= end)
        start = 0.0;
    return { start, juce::jmin (end, start + most) };
}

void Preview::run()
{
    const double rate = engine.getSampleRate();
    const auto place = findBestPart (*project);
    if (place.getLength() < 0.05)
    {
        error = "There's nothing on these tracks to listen to.";
        return triggerAsyncUpdate();
    }
    struct Work { AudioPool pool; std::optional<RenderMix> mix; juce::WaitableEvent ready; };
    const auto work = std::make_shared<Work>();
    for (const auto& track : project->tracks)
        for (const auto& clip : track.clips)
        {
            if (threadShouldExit())
                return;
            juce::String problem;
            if (clip.file != juce::File() && work->pool.get (clip.file) == nullptr)
                if (const auto data = work->pool.loadFile (clip.file, rate, problem))
                    work->pool.put (data);
        }

    juce::MessageManager::callAsync ([work, p = project, rate]    // plugins insist on this thread
    {
        work->mix.emplace (buildMix (*p, work->pool, rate));
        work->ready.signal();
    });
    while (! work->ready.wait (30))
        if (threadShouldExit())
            return;

    const juce::TemporaryFile file (".wav");
    ExportSettings settings { file.getFile(), place.getStart(), place.getEnd() };
    settings.bitsPerSample = 32;
    settings.loudness = -16.0f;
    const auto result = exportMix (std::move (*work->mix), rate, settings, [this] (double) { return ! threadShouldExit(); });
    if (threadShouldExit())
        return;
    if (result.result.failed())
        error = result.result.getErrorMessage();
    else
        made = work->pool.loadFile (file.getFile(), rate, error);
    triggerAsyncUpdate();
}

void Preview::handleAsyncUpdate()
{
    stopThread (2000);
    if (error.isNotEmpty() && onError != nullptr)
        onError (error);
    else if (made != nullptr)
        engine.playPreview (std::exchange (made, nullptr));
    if (onChange != nullptr)
        onChange();
}

//==============================================================================
namespace
{
juce::String describe (const TemplateInfo& t)
{
    static const auto keys = juce::StringArray::fromTokens (kKeyNames, "|", {}), scales = juce::StringArray::fromTokens (kScaleNames, "|", {});
    juce::String text = t.isChanged() ? "Yours, changed" : t.genre;
    text << ", " << juce::String (t.bpm, std::abs (t.bpm - std::round (t.bpm)) < 0.05 ? 0 : 1) << " BPM";
    text << ", " << keys[t.key] << " " << scales[t.scale].toLowerCase();
    return text;
}

void makeMain (juce::TextButton& button)
{
    button.setColour (juce::TextButton::buttonColourId, accent());
    button.setColour (juce::TextButton::textColourOffId, accent().getPerceivedBrightness() > 0.7f ? Colours::ink : Colours::text);
}

/** One line for a track or a part: a tick, its colour, its name, and what's on it. */
class TickRow : public juce::Button
{
public:
    TickRow (const juce::String& name, juce::Colour c, const juce::String& what) : Button (name), colour (c), detail (what)
    {
        setClickingTogglesState (true);
        setWantsKeyboardFocus (false);
    }
    void paintButton (juce::Graphics& g, bool over, bool) override
    {
        auto area = getLocalBounds().toFloat().reduced (1.0f, 2.0f);
        const bool on = getToggleState();
        glass::draw (g, area, 9.0f, glass::Piece::card, juce::Colours::white, over ? 0.16f : on ? 0.11f : 0.04f);
        auto box = area.removeFromLeft (32.0f).withSizeKeepingCentre (17.0f, 17.0f);
        g.setColour (on ? accent() : juce::Colours::white.withAlpha (0.12f));
        g.fillRoundedRectangle (box, 5.0f);
        g.setColour (juce::Colours::white.withAlpha (on ? 0.6f : 0.35f));
        g.drawRoundedRectangle (box, 5.0f, 1.0f);
        if (on)
        {
            juce::Path tick;
            tick.startNewSubPath (box.getX() + 4.4f, box.getCentreY() + 0.4f);
            tick.lineTo (box.getX() + 7.4f, box.getBottom() - 5.2f);
            tick.lineTo (box.getRight() - 4.2f, box.getY() + 5.4f);
            g.setColour (accent().getPerceivedBrightness() > 0.7f ? Colours::ink : juce::Colours::white);
            g.strokePath (tick, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
        glass::drawLight (g, { area.getX() + 6.0f, area.getCentreY() }, 7.0f, colour, on ? 1.0f : 0.4f);
        area = area.withTrimmedLeft (18.0f).withTrimmedRight (10.0f);
        const float width = juce::GlyphArrangement::getStringWidth (font (13.0f), detail) + 8.0f;
        g.setFont (font (13.0f));
        g.setColour (Colours::faint);
        g.drawText (detail, area.removeFromRight (juce::jmin (width, area.getWidth() * 0.5f)), juce::Justification::centredRight, true);
        g.setFont (font (15.0f, Weight::medium));
        g.setColour (on ? Colours::text : Colours::muted);
        g.drawText (getName(), area, juce::Justification::centredLeft, true);
    }

private:
    juce::Colour colour;
    juce::String detail;
};

/** Rows in as many columns as asked, scrolling when there are too many. */
class TickList : public juce::Viewport
{
public:
    explicit TickList (int c) : columns (c)
    {
        setViewedComponent (&inside, false);
        setScrollBarsShown (true, false);
        setScrollBarThickness (10);
    }
    void clear()    { rows.clear(); }
    TickRow& add (const juce::String& name, juce::Colour colour, const juce::String& what)
    {
        auto* row = rows.add (new TickRow (name, colour, what));
        inside.addAndMakeVisible (row);
        return *row;
    }
    void resized() override
    {
        const int down = (rows.size() + columns - 1) / columns, height = down * kRow;
        const int width = getWidth() - (height > getHeight() ? 12 : 0);
        inside.setSize (width, juce::jmax (1, height));
        for (int i = 0; i < rows.size(); ++i)
            rows[i]->setBounds ((i / juce::jmax (1, down)) * (width / columns), (i % juce::jmax (1, down)) * kRow, width / columns - (columns > 1 ? 4 : 0), kRow);
        Viewport::resized();
    }
    juce::OwnedArray<TickRow> rows;

private:
    static constexpr int kRow = 34;
    juce::Component inside;
    const int columns;
};

//==============================================================================
class TemplateWindow : public juce::Component, public juce::KeyListener, private juce::ListBoxModel, private juce::Timer
{
public:
    TemplateWindow (Context context, const juce::File& f, TemplateActions a) : c (context), folder (f), actions (std::move (a)), preview (c.engine)
    {
        search.setFont (font (15.0f));
        search.setIndents (10, 7);
        search.setTextToShowWhenEmpty ("Search 50 templates and your own", Colours::faint);
        search.setTitle ("Search the templates");
        search.onTextChange = [this] { filter(); };
        search.onEscapeKey = [this] { closeDialog (*this); };    // the box keeps the key to itself otherwise
        search.onReturnKey = [this] { if (! shown.empty()) list.selectRow (0); };
        genre.setTooltip ("Show one kind of music");
        genre.onChange = [this] { filter(); };
        list.setRowHeight (46);
        list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        list.setTitle ("Templates");
        listen.setTooltip ("Plays eight bars of the ticked parts. The song itself isn't touched");
        listen.onClick = [this] { toggleListening(); };
        start.setTooltip ("A new song with everything that's ticked. The template stays as it is");
        start.onClick = [this] { finish ([on = actions.onStart, info = *info(), p = getTicked()] { on (info, p); }); };
        add.setTooltip ("Brings the ticked parts into the song that's open, in its tempo and key. Undo takes them out again");
        add.onClick = [this]
        {
            finish ([on = actions.onAdd, info = *info(), p = project, names = getNames(), swap = replace.getToggleState()] { on (info, p, names, swap); });
        };
        edit.setTooltip ("Opens the template itself, to change it and save it. One that comes with Root can always be put back");
        edit.onClick = [this] { finish ([on = actions.onEdit, info = *info()] { on (info); }); };
        more.setTooltip ("Rename or delete one of your own, or put back the original");
        more.onClick = [this] { showMore(); };
        all.setTooltip ("Tick every part, or none");
        all.onClick = [this]
        {
            const bool none = getNames().size() == (size_t) ticks.rows.size();
            for (auto* row : ticks.rows)
                row->setToggleState (! none, juce::sendNotification);
        };
        replace.setButtonText ("Swap out parts with the same name");
        replace.setTooltip ("The new drums take the place of the drums that are there, and so on. Tracks with recordings on them always stay");
        replace.setToggleState (true, juce::dontSendNotification);

        for (juce::Component* child : std::initializer_list<juce::Component*> { &search, &genre, &list, &ticks, &listen, &start, &add, &edit, &more, &all, &replace })
            addAndMakeVisible (child);
        add.setVisible (actions.onAdd != nullptr);
        replace.setVisible (actions.onAdd != nullptr);
        makeMain (actions.onAdd != nullptr ? add : start);
        preview.onChange = [this] { update(); };
        preview.onError = [this] (const juce::String& text) { problem = text; update(); };
        setSize (980, 640);
        load ({});
        startTimerHz (8);
    }
    ~TemplateWindow() override    { preview.stop(); }

    void paint (juce::Graphics& g) override
    {
        paintSheet (g, *this);
        auto area = getDetail();
        glass::draw (g, area.expanded (14, 12).toFloat(), 16.0f, glass::Piece::card, juce::Colours::white, 0.05f);
        const auto* t = info();
        if (t == nullptr)
        {
            g.setColour (Colours::muted);
            g.setFont (font (15.0f));
            g.drawText ("Nothing matches. Try another word.", area, juce::Justification::centred, false);
            return;
        }
        g.setColour (Colours::text);
        g.setFont (font (27.0f, Weight::semibold));
        g.drawText (t->name, area.removeFromTop (34), juce::Justification::centredLeft, true);
        g.setFont (font (15.0f, Weight::medium));
        g.setColour (accent().interpolatedWith (juce::Colours::white, 0.35f));
        g.drawText (describe (*t), area.removeFromTop (22), juce::Justification::centredLeft, true);
        g.setFont (font (15.0f));
        g.setColour (Colours::muted);
        g.drawFittedText (problem.isNotEmpty() ? problem : t->blurb.isNotEmpty() ? t->blurb : juce::String ("One of your own."), area.removeFromTop (24), juce::Justification::centredLeft, 1, 0.9f);
        g.setColour (Colours::text);
        g.setFont (font (16.0f, Weight::semibold));
        g.drawText ("What's in it", area.removeFromTop (38), juce::Justification::centredLeft, false);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (20, 16);
        auto left = area.removeFromLeft (330);
        search.setBounds (left.removeFromTop (34));
        left.removeFromTop (8);
        genre.setBounds (left.removeFromTop (30));
        left.removeFromTop (8);
        list.setBounds (left);

        auto detail = getDetail();
        detail.removeFromTop (34 + 22 + 24);
        all.setBounds (detail.removeFromTop (38).removeFromRight (104).withSizeKeepingCentre (104, 28));
        auto buttons = detail.removeFromBottom (38);
        listen.setBounds (buttons.removeFromLeft (104));
        buttons.removeFromLeft (8);
        edit.setBounds (buttons.removeFromLeft (70));
        buttons.removeFromLeft (8);
        more.setBounds (buttons.removeFromLeft (70));
        if (add.isVisible())
        {
            add.setBounds (buttons.removeFromRight (154));
            buttons.removeFromRight (8);
        }
        start.setBounds (buttons.removeFromRight (146));
        detail.removeFromBottom (10);
        if (replace.isVisible())
            replace.setBounds (detail.removeFromBottom (30));
        ticks.setBounds (detail);
    }

    using Component::keyPressed;
    bool keyPressed (const juce::KeyPress& key, juce::Component*) override
    {
        if (key == juce::KeyPress::spaceKey && ! search.hasKeyboardFocus (true))
            return toggleListening(), true;
        if (search.hasKeyboardFocus (true) && (key == juce::KeyPress::downKey || key == juce::KeyPress::upKey))
            return list.keyPressed (key), true;
        return false;
    }

private:
    const TemplateInfo* info() const    { return juce::isPositiveAndBelow (list.getSelectedRow(), (int) shown.size()) ? &templates[(size_t) shown[(size_t) list.getSelectedRow()]] : nullptr; }
    juce::Rectangle<int> getDetail() const    { return getLocalBounds().withTrimmedLeft (20 + 330 + 28).withTrimmedRight (32).withTrimmedTop (28).withTrimmedBottom (28); }

    void load (const juce::String& choose)
    {
        templates = Templates::getAll (folder);
        const auto was = genre.getText();
        juce::StringArray genres;
        bool own = false;
        for (const auto& t : templates)
            if (t.isOwn())
                own = true;
        for (const auto& t : Templates::getBuiltIn())
            genres.addIfNotAlreadyThere (t.genre);
        genre.clear (juce::dontSendNotification);
        genre.addItem ("All kinds", 1);
        genre.addItem ("Yours", 2);
        genre.setItemEnabled (2, own);
        for (int i = 0; i < genres.size(); ++i)
            genre.addItem (genres[i], i + 3);
        genre.setSelectedId (1, juce::dontSendNotification);
        for (int i = 0; i < genre.getNumItems(); ++i)
            if (genre.getItemText (i) == was && (own || i != 1))
                genre.setSelectedItemIndex (i, juce::dontSendNotification);
        filter();
        for (size_t i = 0; i < shown.size(); ++i)
            if (templates[(size_t) shown[i]].name == choose)
                list.selectRow ((int) i);
    }

    void filter()
    {
        const auto words = juce::StringArray::fromTokens (search.getText().toLowerCase(), true);
        const auto wanted = genre.getText();
        shown.clear();
        for (size_t i = 0; i < templates.size(); ++i)
        {
            const auto& t = templates[i];
            const auto kind = t.number >= 0 ? Templates::getBuiltIn()[(size_t) t.number].genre : t.genre;
            if (genre.getSelectedId() == 2 ? ! t.isOwn() : genre.getSelectedId() > 2 && kind != wanted)
                continue;
            const auto text = (t.name + " " + kind + " " + describe (t) + " " + t.blurb).toLowerCase();
            if (std::all_of (words.begin(), words.end(), [&] (const juce::String& word) { return text.contains (word); }))
                shown.push_back ((int) i);
        }
        list.deselectAllRows();
        list.updateContent();
        list.repaint();
        if (shown.empty())
            choose();
        else
            list.selectRow (0);
    }

    /** Reads the one that's selected and lists its parts. */
    void choose()
    {
        preview.stop();
        problem.clear();
        ticks.clear();
        project = {};
        if (const auto* t = info())
        {
            if (const auto read = Templates::read (*t, project); read.failed())
                problem = read.getErrorMessage();
            for (const auto& part : Templates::getParts (project))
            {
                const int size = (int) part.tracks.size();
                auto& row = ticks.add (part.name, juce::Colour (part.colour), ! part.hasMusic ? (part.group != 0 && size > 1 ? juce::String (size) + " tracks to record on" : "empty") : part.group != 0 ? juce::String (size) + (size == 1 ? " track" : " tracks") : "");
                row.setToggleState (true, juce::dontSendNotification);
                row.setTooltip ("Tick what you want to hear, start with, or bring into your song");
                row.onClick = [this] { preview.stop(); update(); };
                row.onStateChange = [this] { updateButtons(); };
            }
        }
        ticks.resized();
        ticks.setViewPosition (0, 0);
        update();
    }

    std::vector<juce::String> getNames() const
    {
        std::vector<juce::String> names;
        for (const auto* row : ticks.rows)
            if (row->getToggleState())
                names.push_back (row->getName());
        return names;
    }
    /** The whole template, or a song with only the ticked parts of it. */
    Project getTicked() const
    {
        const auto names = getNames();
        if (names.size() == (size_t) ticks.rows.size())
            return project;
        Project some;
        Templates::addParts (some, project, names, false);
        return some;
    }

    void toggleListening()
    {
        if (info() == nullptr)
            return;
        problem.clear();
        if (preview.isPreparing() || c.engine.isPreviewing())
            preview.stop();
        else
        {
            c.session.stopTransport();
            preview.start (getTicked());
        }
        update();
    }

    void update()
    {
        updateButtons();
        repaint();
    }
    void updateButtons()
    {
        const auto names = getNames();
        const bool any = info() != nullptr && ! names.empty();
        listen.setButtonText (preview.isPreparing() ? "Loading..." : c.engine.isPreviewing() ? "Stop" : "Listen");
        listen.setEnabled (any);
        start.setEnabled (any);
        add.setEnabled (any);
        edit.setEnabled (info() != nullptr);
        more.setEnabled (info() != nullptr && info()->isOwn());
        all.setEnabled (info() != nullptr);
        all.setButtonText (names.size() == (size_t) ticks.rows.size() ? "Tick none" : "Tick all");
    }
    void timerCallback() override    { updateButtons(); }

    void showMore()
    {
        const auto t = *info();
        juce::PopupMenu menu;
        menu.addItem ("Rename...", ! t.isChanged(), false, [safe = SafePointer<TemplateWindow> (this), t]
        {
            askForText (safe, "Name the template", t.name, "Rename", [safe, t] (const juce::String& name)
            {
                if (safe == nullptr)
                    return;
                const auto result = Session::renameTemplate (t.file, name);
                safe->load (result.wasOk() ? name.trim() : t.name);
                safe->problem = result.getErrorMessage();
                safe->update();
            });
        });
        menu.addItem (t.isChanged() ? "Put back the original" : "Delete it", [safe = SafePointer<TemplateWindow> (this), t]
        {
            if (safe == nullptr)
                return;
            safe->preview.stop();
            const bool gone = Session::removeTemplate (t.file);
            safe->load (t.name);
            safe->problem = ! gone ? "It couldn't be removed. Something may be using it." : t.isChanged() ? "This is the one that came with Root again. Your version is in the recycle bin." : t.name + " is in the recycle bin.";
            safe->update();
        });
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (more).withDeletionCheck (*this));
    }

    void finish (std::function<void()> then)
    {
        preview.stop();
        juce::MessageManager::callAsync (std::move (then));
        closeDialog (*this);
    }

    int getNumRows() override    { return (int) shown.size(); }
    juce::String getNameForRow (int row) override    { return juce::isPositiveAndBelow (row, (int) shown.size()) ? templates[(size_t) shown[(size_t) row]].name : juce::String(); }
    juce::String getTooltipForRow (int row) override    { return juce::isPositiveAndBelow (row, (int) shown.size()) ? templates[(size_t) shown[(size_t) row]].blurb : juce::String(); }
    void selectedRowsChanged (int) override    { choose(); }
    void listBoxItemDoubleClicked (int, const juce::MouseEvent&) override    { toggleListening(); }
    void paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool selected) override
    {
        if (! juce::isPositiveAndBelow (row, (int) shown.size()))
            return;
        const auto& t = templates[(size_t) shown[(size_t) row]];
        if (selected)
            glass::draw (g, juce::Rectangle<int> (width - 10, height).toFloat().reduced (1.0f), 11.0f, glass::Piece::pill, accent(), 0.4f);
        auto area = juce::Rectangle<int> (width - 10, height).reduced (12, 5);
        g.setColour (Colours::text);
        g.setFont (font (15.5f, Weight::medium));
        g.drawText (t.name, area.removeFromTop (19), juce::Justification::centredLeft, true);
        g.setColour (Colours::muted);
        g.setFont (font (13.0f));
        g.drawText (describe (t), area, juce::Justification::centredLeft, true);
    }

    Context c;
    const juce::File folder;
    const TemplateActions actions;
    std::vector<TemplateInfo> templates;
    std::vector<int> shown;
    Project project;
    juce::String problem;
    juce::TextEditor search;
    juce::ComboBox genre;
    juce::ListBox list { {}, this };
    TickList ticks { 2 };
    juce::TextButton listen { "Listen" }, start { "Start a new song" }, add { "Add to this song" }, edit { "Edit" }, more { "More" }, all { "Tick none" };
    juce::ToggleButton replace;
    Preview preview;
};

//==============================================================================
class SaveTemplate : public juce::Component
{
public:
    SaveTemplate (Context context, const juce::File& f, std::function<void (const juce::Result&, const juce::String&)> callback) : c (context), folder (f), then (std::move (callback))
    {
        const auto& project = c.session.getProject();
        name.setFont (font (17.0f));
        name.setIndents (10, 8);
        name.setText (project.name, false);
        name.setTextToShowWhenEmpty ("Name of the template", Colours::faint);
        name.setTitle ("Name of the template");
        name.setComponentID ("first");
        name.onTextChange = [this] { update(); };
        name.onEscapeKey = [this] { closeDialog (*this); };
        name.onReturnKey = [this] { save.triggerClick(); };
        const auto kept = Templates::suggestKept (project);
        for (const auto& track : project.tracks)
        {
            if (track.isGroup)
                continue;
            int notes = 0, sounds = 0;
            for (const auto& clip : track.clips)
                ++(clip.file == juce::File() ? notes : sounds);
            const auto count = [] (int n, const char* one, const char* many) { return juce::String (n) + " " + (n == 1 ? one : many); };
            auto& row = ticks.add (track.name, juce::Colour (track.colour), track.clips.empty() ? juce::String ("empty")
                                   : notes > 0 && sounds > 0 ? count (notes + sounds, "clip", "clips") : notes > 0 ? count (notes, "clip of notes", "clips of notes") : count (sounds, "recording", "recordings"));
            row.setToggleState (kept.contains (track.id), juce::dontSendNotification);
            row.setEnabled (! track.clips.empty());
            row.setTooltip ("Ticked: what's on this track comes back every time you use the template. Not ticked: the track is there with its machines, but empty");
            ids.push_back (track.id);
        }
        makeMain (save);
        save.onClick = [this] { finish(); };
        cancel.onClick = [this] { closeDialog (*this); };
        for (juce::Component* child : std::initializer_list<juce::Component*> { &name, &ticks, &save, &cancel })
            addAndMakeVisible (child);
        setSize (560, juce::jlimit (300, 600, 206 + 34 * (int) ids.size()));
        update();
    }
    void paint (juce::Graphics& g) override
    {
        paintSheet (g, *this);
        g.setColour (Colours::text);
        g.setFont (font (16.0f, Weight::semibold));
        g.drawText ("Keep what's on these tracks", 20, 66, getWidth() - 40, 22, juce::Justification::centredLeft, false);
        g.setColour (Colours::muted);
        g.setFont (font (14.0f));
        g.drawText ("The others come along empty, with their machines, ready to record on.", 20, 88, getWidth() - 40, 20, juce::Justification::centredLeft, true);
        if (taken)
            g.drawFittedText ("There's a template with that name. It will be replaced.", 20, getHeight() - 48, getWidth() - 40 - 240, 32, juce::Justification::centredLeft, 2, 0.9f);
    }
    void resized() override
    {
        auto area = getLocalBounds().reduced (20, 16);
        name.setBounds (area.removeFromTop (38));
        area.removeFromTop (62);
        auto buttons = area.removeFromBottom (32);
        save.setBounds (buttons.removeFromRight (130));
        buttons.removeFromRight (8);
        cancel.setBounds (buttons.removeFromRight (90));
        area.removeFromBottom (12);
        ticks.setBounds (area);
    }

private:
    void update()
    {
        const auto typed = name.getText().trim();
        taken = typed.isNotEmpty() && Templates::getFileFor (folder, typed).existsAsFile();
        save.setEnabled (juce::File::createLegalFileName (typed).isNotEmpty());
        save.setButtonText (taken ? "Replace it" : "Save template");
        repaint();
    }
    void finish()
    {
        std::set<int> kept;
        for (int i = 0; i < ticks.rows.size(); ++i)
            if (ticks.rows[i]->getToggleState())
                kept.insert (ids[(size_t) i]);
        const auto typed = name.getText().trim();
        auto result = folder.createDirectory();
        if (result.wasOk())
            result = c.session.saveTemplate (folder, typed, kept);
        juce::MessageManager::callAsync ([then = then, result, typed] { then (result, typed); });
        closeDialog (*this);
    }

    Context c;
    const juce::File folder;
    std::function<void (const juce::Result&, const juce::String&)> then;
    std::vector<int> ids;
    juce::TextEditor name;
    TickList ticks { 1 };
    juce::TextButton save { "Save template" }, cancel { "Cancel" };
    bool taken = false;
};
} // namespace

void showTemplates (juce::Component& parent, Context& c, const juce::File& folder, TemplateActions actions)
{
    launchDialog (parent, "Templates", std::make_unique<TemplateWindow> (c, folder, std::move (actions)));
}

void showSaveTemplate (juce::Component& parent, Context& c, const juce::File& folder, std::function<void (const juce::Result&, const juce::String&)> then)
{
    launchDialog (parent, "Save as a template", std::make_unique<SaveTemplate> (c, folder, std::move (then)));
}

} // namespace root
