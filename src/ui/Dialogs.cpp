#include "Dialogs.h"
#include "Routing.h"
#include "devices/Plugins.h"
#include "engine/Outside.h"

namespace root
{

static juce::DialogWindow* launch (juce::Component& parent, const juce::String& title, std::unique_ptr<juce::Component> content)
{
    juce::DialogWindow::LaunchOptions options;
    options.dialogTitle = title;
    options.dialogBackgroundColour = lookOf (currentApp()).darkest;
    options.content.setOwned (content.release());
    options.componentToCentreAround = &parent;
    options.useNativeTitleBar = true;
    options.resizable = false;
    auto* window = options.launchAsync();
    darkenTitleBar (*window);
    return window;
}

static void closeDialog (juce::Component& inside)
{
    if (auto* window = inside.findParentComponentOfClass<juce::DialogWindow>())
        window->exitModalState (0);
}

//==============================================================================
class ExportOptions : public juce::Component
{
public:
    ExportOptions (juce::PropertiesFile& s, const Project& p, std::function<void (ExportPlan)> callback)
        : settings (s), length (p.getLength()), loopStart (p.loopStart), loopEnd (p.loopEnd), then (std::move (callback))
    {
        const int stems = (int) getStemTracks (p).size(), groups = (int) getStemGroups (p).size();
        hardware = usesHardware (p);
        const bool hasLoop = p.loopEnd > p.loopStart;
        add (what, "What", { "The mix", "A file for each track (" + juce::String (stems) + ")", "A file for each group (" + juce::String (groups) + ")",
                             "The mix and every track", "The mix and every group", "Everything" }, "exportFiles");
        for (const int id : { 3, 5 })
            what.setItemEnabled (id, groups > 0);
        if (groups == 0 && (what.getSelectedId() == 3 || what.getSelectedId() == 5))
            what.setSelectedId (1, juce::dontSendNotification);
        add (through, "Tracks and groups", { "On their own, for mixing elsewhere", "Through the Mix Bus's machines and fader" }, "exportThrough");
        add (range, "How much", { "The whole song", "Just the loop" }, "exportRange");
        range.setItemEnabled (2, hasLoop);
        if (! hasLoop || ! p.loopOn)
            range.setSelectedId (1, juce::dontSendNotification);
        add (format, "Kind of file", { "WAV", "FLAC, smaller with nothing lost", "Ogg Vorbis, small, for sending around" }, "exportFormat");
        add (bits, "Quality", { "24 bit, right for most things", "16 bit, for CDs", "32 bit float, for more mixing" }, "exportBits");
        add (rate, "Sample rate", { "Same as the project", "44.1 kHz", "48 kHz", "96 kHz" }, "exportRate");
        add (loudness, "Loudness", { "As it is", "-14 LUFS, for streaming", "-16 LUFS, for podcasts", "-9 LUFS, loud" }, "exportLoudness");
        add (dither, "Dither", { "On, so quiet endings fade cleanly", "Off" }, "exportDither");
        add (speed, "Speed", { "As it is", "Pulled down 0.1%, for film shown as video", "Pulled up 0.1%, for video shown as film" }, "exportSpeed");
        format.onChange = bits.onChange = what.onChange = [this] { update(); };
        update();

        go.setColour (juce::TextButton::buttonColourId, accent());
        go.setColour (juce::TextButton::textColourOffId, accent().getPerceivedBrightness() > 0.7f ? Colours::ink : Colours::text);
        go.onClick = [this] { finish(); };
        cancel.onClick = [this] { closeDialog (*this); };
        addAndMakeVisible (go);
        addAndMakeVisible (cancel);
        setSize (560, 38 * (int) rows.size() + 134);
    }

    void paint (juce::Graphics& g) override
    {
        paintSheet (g, *this);
        g.setFont (font (15.0f));
        g.setColour (Colours::muted);
        for (const auto& row : rows)
            g.drawText (row.name, 20, row.box->getY(), 140, row.box->getHeight(), juce::Justification::centredLeft, false);
        g.setFont (font (14.0f));
        g.drawFittedText (note, 20, 38 * (int) rows.size() + 20, getWidth() - 40, 54, juce::Justification::topLeft, 3, 1.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (20, 14);
        auto buttons = area.removeFromBottom (32);
        for (auto& row : rows)
            row.box->setBounds (area.removeFromTop (38).withTrimmedLeft (140).withSizeKeepingCentre (area.getWidth() - 140, 28));
        go.setBounds (buttons.removeFromRight (150));
        buttons.removeFromRight (10);
        cancel.setBounds (buttons.removeFromRight (90));
    }

private:
    struct Row { juce::String name; juce::ComboBox* box; const char* key; };

    void add (juce::ComboBox& box, const juce::String& name, const juce::StringArray& choices, const char* key)
    {
        box.addItemList (choices, 1);
        box.setSelectedId (juce::jlimit (1, choices.size(), settings.getIntValue (key, 1)), juce::dontSendNotification);
        box.setTitle (name);
        addAndMakeVisible (box);
        rows.push_back ({ name, &box, key });
    }

    void update()
    {
        const int files = what.getSelectedId();
        const bool ogg = format.getSelectedId() == 3, onlyTracks = files == 2 || files == 3;
        through.setEnabled (files != 1);
        bits.setEnabled (! ogg);
        bits.setItemEnabled (3, format.getSelectedId() == 1);
        if (bits.getSelectedId() == 3 && format.getSelectedId() != 1)
            bits.setSelectedId (1, juce::dontSendNotification);
        dither.setEnabled (! ogg && bits.getSelectedId() != 3);
        loudness.setEnabled (! onlyTracks);
        note = hardware ? "This song goes out to real gear, and a file is made faster than gear can play. To have the gear in it, set a track to record The finished mix and play the song through, then export that track."
             : files == 1 ? "With a loudness chosen, peaks are held under -1 dBTP so nothing clips after it's compressed for streaming."
                                         : "Each track's file is as long as the song and starts at its beginning, so they line up in any other program.";
        repaint();
    }

    void finish()
    {
        for (const auto& row : rows)
            settings.setValue (row.key, row.box->getSelectedId());
        ExportPlan plan;
        const int files = what.getSelectedId();
        plan.mix = files == 1 || files >= 4;
        plan.tracks = files == 2 || files == 4 || files == 6;
        plan.groups = files == 3 || files == 5 || files == 6;
        plan.throughMixBus = through.getSelectedId() == 2;
        auto& e = plan.settings;
        const bool loop = range.getSelectedId() == 2;
        e.start = loop ? loopStart : 0.0;
        e.end = loop ? loopEnd : length;
        e.tail = ! loop || loopEnd >= length;
        e.format = (ExportSettings::Format) (format.getSelectedId() - 1);
        static constexpr int kBits[] = { 24, 16, 32 };
        e.bitsPerSample = kBits[bits.getSelectedId() - 1];
        static constexpr double kRates[] = { 0.0, 44100.0, 48000.0, 96000.0 };
        e.sampleRate = kRates[rate.getSelectedId() - 1];
        e.dither = dither.getSelectedId() == 1;
        static constexpr double kSpeeds[] = { 1.0, ExportSettings::kPullDown, ExportSettings::kPullUp };
        e.speed = kSpeeds[speed.getSelectedId() - 1];
        static constexpr float kLoudness[] = { 0.0f, -14.0f, -16.0f, -9.0f };
        if (const int chosen = loudness.getSelectedId(); chosen > 1)
            e.loudness = kLoudness[chosen - 1];
        const auto callback = then;   // closing deletes this
        closeDialog (*this);
        juce::MessageManager::callAsync ([callback, plan] { callback (plan); });
    }

    juce::PropertiesFile& settings;
    const double length, loopStart, loopEnd;
    std::function<void (ExportPlan)> then;
    juce::ComboBox what, through, range, format, bits, rate, loudness, dither, speed;
    bool hardware = false;
    std::vector<Row> rows;
    juce::String note;
    juce::TextButton go { "Choose a place" }, cancel { "Cancel" };
};

void showExportOptions (juce::Component& parent, juce::PropertiesFile& settings, const Project& project, std::function<void (ExportPlan)> then)
{
    launch (parent, "Export " + project.name, std::make_unique<ExportOptions> (settings, project, std::move (then)));
}

//==============================================================================
/** Which plugins Root has found, and where it looks. */
class PluginPage : public juce::Component, private juce::ChangeListener, private juce::ListBoxModel
{
public:
    PluginPage() : store (PluginStore::get())
    {
        folders.setRowHeight (24);
        folders.setColour (juce::ListBox::backgroundColourId, Colours::ink);
        addAndMakeVisible (folders);
        status.setFont (font (15.0f));
        status.setBorderSize ({});
        status.setJustificationType (juce::Justification::topLeft);
        addAndMakeVisible (status);
        for (auto* button : { &add, &remove, &scan, &retry })
            addAndMakeVisible (button);
        add.onClick = [this]
        {
            chooser = std::make_unique<juce::FileChooser> ("Where else are there VST3 plugins?");
            chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories, [this] (const juce::FileChooser& result)
            {
                if (result.getResult() == juce::File())
                    return;
                auto extra = store.getExtraFolders();
                extra.addIfNotAlreadyThere (result.getResult().getFullPathName());
                store.setExtraFolders (extra);
                store.scan (false);
            });
        };
        remove.onClick = [this]
        {
            auto extra = store.getExtraFolders();
            extra.remove (folders.getSelectedRow() - store.getFolders().size());
            store.setExtraFolders (extra);
        };
        scan.onClick = [this] { store.isScanning() ? store.stopScan() : store.scan (false); };
        retry.onClick = [this] { store.scan (true); };
        retry.setTooltip ("Give plugins that didn't work another chance, after updating them for example");
        store.addChangeListener (this);
        changeListenerCallback (nullptr);
    }

    ~PluginPage() override    { store.removeChangeListener (this); }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Colours::text);
        g.setFont (font (16.0f, Weight::semibold));
        g.drawText ("Folders with VST3 plugins", 20, 14, 400, 22, juce::Justification::centredLeft, false);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (20, 14);
        area.removeFromTop (28);
        folders.setBounds (area.removeFromTop (120));
        area.removeFromTop (8);
        auto row = area.removeFromTop (30);
        add.setBounds (row.removeFromLeft (120));
        row.removeFromLeft (8);
        remove.setBounds (row.removeFromLeft (120));
        area.removeFromTop (18);
        row = area.removeFromTop (30);
        scan.setBounds (row.removeFromLeft (160));
        row.removeFromLeft (8);
        retry.setBounds (row.removeFromLeft (190));
        area.removeFromTop (12);
        status.setBounds (area);
    }

private:
    juce::StringArray getRows() const
    {
        auto all = store.getFolders();
        all.addArray (store.getExtraFolders());
        return all;
    }
    int getNumRows() override    { return getRows().size(); }
    void paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool selected) override
    {
        if (selected)
            g.fillAll (Colours::raised);
        g.setFont (font (14.5f));
        g.setColour (row < store.getFolders().size() ? Colours::muted : Colours::text);
        g.drawText (getRows()[row], 8, 0, width - 16, height, juce::Justification::centredLeft, true);
    }
    void selectedRowsChanged (int row) override    { remove.setEnabled (row >= store.getFolders().size() && ! store.isScanning()); }

    void changeListenerCallback (juce::ChangeBroadcaster*) override
    {
        const bool busy = store.isScanning();
        folders.updateContent();
        folders.repaint();
        add.setEnabled (! busy);
        remove.setEnabled (! busy && folders.getSelectedRow() >= store.getFolders().size());
        scan.setButtonText (busy ? "Stop" : "Look for plugins");
        const auto failed = store.getFailed();
        retry.setEnabled (! busy && ! failed.isEmpty());
        const int count = (int) store.getAll().size();
        status.setText (busy ? store.getProgress() + "\n\nEach plugin is tried in a separate copy of Root first, so one that crashes can't take your song with it."
                             : (count == 0 ? juce::String ("No plugins yet. Root runs " ROOT_PLUGIN_KINDS " plugins, 64 bit.") : juce::String (count) + (count == 1 ? " plugin is" : " plugins are") + " ready to use, in Kiln under Your plugins.")
                                 + (failed.isEmpty() ? juce::String() : "\n\nThese didn't work and are left alone: " + failed.joinIntoString (", ")),
                        juce::dontSendNotification);
    }

    PluginStore& store;
    juce::ListBox folders { {}, this };
    juce::Label status;
    juce::TextButton add { "Add a folder" }, remove { "Remove" }, scan { "Look for plugins" }, retry { "Try the failed ones again" };
    std::unique_ptr<juce::FileChooser> chooser;
};

class AboutPage : public juce::Component
{
public:
    AboutPage()
    {
        licence.setFont (font (15.0f), false, juce::Justification::centredLeft);
        licence.setColour (juce::HyperlinkButton::textColourId, Colours::listen);
        addAndMakeVisible (licence);
    }
    void resized() override    { licence.setBounds (20, 222, 400, 24); }
    void paint (juce::Graphics& g) override
    {
        auto area = getLocalBounds().reduced (24, 20);
        auto title = area.removeFromTop (54);
        drawLogoTile (g, App::root, title.removeFromLeft (54).toFloat());
        g.setColour (Colours::text);
        g.setFont (font (44.0f, Weight::semibold));
        g.drawText ("Root", title.withTrimmedLeft (14), juce::Justification::centredLeft, false);
        g.setFont (font (16.0f));
        g.setColour (Colours::muted);
        g.drawText ("Version " JUCE_APPLICATION_VERSION_STRING ROOT_STAGE ", by Dark Tools", area.removeFromTop (26), juce::Justification::centredLeft, false);
        area.removeFromTop (14);
        g.setColour (Colours::text);
        g.drawFittedText ("Free software for creators. What you make with it is yours.\n\n"
                          "Root is shared under the GNU Affero General Public License, version 3. You may use it, study it, change it and pass it on under the same terms. It comes with no warranty.",
                          area.removeFromTop (84), juce::Justification::topLeft, 7, 1.0f);
        area.removeFromTop (56);
        g.setColour (Colours::faint);
        g.setFont (font (14.0f));
        g.drawFittedText ("Made with JUCE. Lettering in Inter, by The Inter Project Authors. VST and ASIO are trademarks of Steinberg Media Technologies GmbH.", area.removeFromTop (40), juce::Justification::topLeft, 2, 1.0f);
    }

private:
    juce::HyperlinkButton licence { "Read the licence", juce::URL ("https://www.gnu.org/licenses/agpl-3.0.html") };
};

/** How Root looks and moves. */
class LookPage : public juce::Component
{
public:
    explicit LookPage (juce::PropertiesFile& settings)
    {
        lively.setButtonText ("Moving liquid");
        lively.setToggleState (glass::isLively(), juce::dontSendNotification);
        lively.onClick = [this, &settings]
        {
            glass::setLively (lively.getToggleState());
            settings.setValue ("lively", glass::isLively());
        };
        addAndMakeVisible (lively);
    }
    void resized() override    { lively.setBounds (20, 18, 300, 28); }
    void paint (juce::Graphics& g) override
    {
        g.setColour (Colours::muted);
        g.setFont (font (14.5f));
        g.drawFittedText ("The drops in the pictures move with the sound. Turn this off if Root feels slow on this computer. The sound itself is the same either way.",
                          juce::Rectangle<int> (24, 50, getWidth() - 48, 60), juce::Justification::topLeft, 3, 1.0f);
    }

private:
    juce::ToggleButton lively;
};

//==============================================================================
static constexpr const char *kFloatKey = "recordFloat", *kLimitKey = "lowLatencyLimit", *kOutputKey = "mainOutput";

void applyRecordingSettings (Context& c, juce::PropertiesFile& settings)
{
    c.session.recordFloat = settings.getBoolValue (kFloatKey, false);
    c.session.setLowLatencyLimit (settings.getIntValue (kLimitKey, 128));
    c.engine.mainOutput = juce::jlimit (0, Outside::kInterface - 2, settings.getIntValue (kOutputKey, 0));
}

/** How recordings are made, and which outputs the mix plays on. */
class RecordingPage : public juce::Component
{
public:
    RecordingPage (Context context, juce::PropertiesFile& s) : c (context), settings (s)
    {
        add (depth, "Recordings", "32 bit float can't clip inside the computer, however loud it gets. The files are a third bigger.");
        depth.addItem ("24 bit", 1);
        depth.addItem ("32 bit float", 2);
        depth.setSelectedId (c.session.recordFloat ? 2 : 1, juce::dontSendNotification);
        add (limit, "Low latency", "With Delay lit in the top bar, machines slower than this step aside on the tracks you're recording.");
        for (const int samples : { 32, 64, 128, 256, 512 })
            limit.addItem (juce::String (samples) + " samples", samples);
        limit.setSelectedId (c.session.getLowLatencyLimit(), juce::dontSendNotification);
        add (output, "The mix plays on", "Any other outputs of your interface are free for headphones, real gear and tracks that go straight out.");
        const auto names = getChannelNames (c, false);
        for (int i = 0; i + 1 < names.size(); i += 2)
            output.addItem (getPairName (i, false) + "    " + names[i], i + 1);
        output.setTextWhenNoChoicesAvailable ("This device has no pair of outputs");
        output.setSelectedId (c.engine.mainOutput + 1, juce::dontSendNotification);
        depth.onChange = limit.onChange = output.onChange = [this]
        {
            settings.setValue (kFloatKey, depth.getSelectedId() == 2);
            settings.setValue (kLimitKey, limit.getSelectedId());
            if (output.getSelectedId() > 0)
                settings.setValue (kOutputKey, output.getSelectedId() - 1);
            applyRecordingSettings (c, settings);
        };
    }
    void resized() override
    {
        int y = 20;
        for (auto& row : rows)
        {
            row.box->setBounds (170, y, getWidth() - 200, 28);
            y += 84;
        }
    }
    void paint (juce::Graphics& g) override
    {
        for (const auto& row : rows)
        {
            g.setFont (font (15.0f, Weight::medium));
            g.setColour (Colours::text);
            g.drawText (row.name, 24, row.box->getY(), 140, 28, juce::Justification::centredLeft, false);
            g.setFont (font (14.0f));
            g.setColour (Colours::muted);
            g.drawFittedText (row.note, 172, row.box->getBottom() + 5, getWidth() - 200, 38, juce::Justification::topLeft, 2, 1.0f);
        }
    }

private:
    struct Row { juce::ComboBox* box; juce::String name, note; };
    void add (juce::ComboBox& box, const char* name, const char* note)
    {
        box.setTitle (name);
        addAndMakeVisible (box);
        rows.push_back ({ &box, name, note });
    }
    Context c;
    juce::PropertiesFile& settings;
    juce::ComboBox depth, limit, output;
    std::vector<Row> rows;
};

void showSettingsWindow (juce::Component& parent, Context& c, juce::PropertiesFile& settings, int page)
{
    struct Sheet : juce::TabbedComponent
    {
        Sheet() : TabbedComponent (juce::TabbedButtonBar::TabsAtTop) {}
        void paint (juce::Graphics& g) override    { paintSheet (g, *this); }
    };
    auto tabs = std::make_unique<Sheet>();
    tabs->setTabBarDepth (34);
    tabs->setOutline (0);
    tabs->setColour (juce::TabbedComponent::backgroundColourId, juce::Colours::transparentBlack);
    auto* audio = new juce::AudioDeviceSelectorComponent (c.devices, 0, Outside::kInterface, 1, Outside::kInterface, true, false, false, false);
    tabs->addTab ("Audio", juce::Colours::transparentBlack, audio, true);
    tabs->addTab ("Recording", juce::Colours::transparentBlack, new RecordingPage (c, settings), true);
    tabs->addTab ("Plugins", juce::Colours::transparentBlack, new PluginPage(), true);
    tabs->addTab ("Look", juce::Colours::transparentBlack, new LookPage (settings), true);
    tabs->addTab ("About Root", juce::Colours::transparentBlack, new AboutPage(), true);
    tabs->setSize (580, 540);
    tabs->setCurrentTabIndex (page);
    launch (parent, "Settings", std::move (tabs));
}

//==============================================================================
class ShortcutList : public juce::Component
{
public:
    ShortcutList()    { setSize (700, 440); }
    void paint (juce::Graphics& g) override
    {
        paintSheet (g, *this);
        struct Group { const char* title; std::vector<std::pair<const char*, const char*>> keys; };
        static const std::vector<Group> left {
            { "Playing", { { "Space", "Play or stop" }, { "R", "Record" }, { "Home", "Back to the start" }, { "L", "Loop on or off" }, { "K", "Metronome" }, { "A", "Write automation while playing" } } },
            { "Finding your way", { { "M", "Drop a marker" }, { ", and .", "To the marker before or after" }, { "+ and -", "Zoom" }, { "Ctrl+wheel", "Zoom at the mouse" }, { "Shift+wheel", "Move along the song" }, { "F", "See the whole song" }, { "1 to 5", "Mixer, Notes, Kiln, Echo, Stomp" } } } };
        static const std::vector<Group> right {
            { "Editing", { { "S", "Split at the playhead" }, { "Ctrl+C, X, V", "Copy, cut, paste at the playhead" }, { "Ctrl+D", "Duplicate" }, { "Ctrl+A", "Select every clip" }, { "Ctrl+click", "Add a clip to the selection" }, { "Delete", "Delete" }, { "Alt while dragging", "Ignore the grid" }, { "Shift on a knob", "Fine steps" } } },
            { "The project", { { "Ctrl+T", "Add a track" }, { "Ctrl+G", "Add a group" }, { "Ctrl+Z, Ctrl+Y", "Undo, redo" }, { "Ctrl+S", "Save" }, { "Ctrl+E", "Export" } } } };
        const auto column = [&] (const std::vector<Group>& groups, int x)
        {
            int y = 18;
            for (const auto& group : groups)
            {
                g.setColour (Colours::text);
                g.setFont (font (17.0f, Weight::semibold));
                g.drawText (group.title, x, y, 300, 24, juce::Justification::centredLeft, false);
                y += 30;
                for (const auto& [key, meaning] : group.keys)
                {
                    g.setFont (font (14.5f, Weight::medium));
                    g.setColour (Colours::text);
                    g.drawText (keys (key), x, y, 116, 24, juce::Justification::centredLeft, false);
                    g.setFont (font (14.5f));
                    g.setColour (Colours::muted);
                    g.drawText (meaning, x + 118, y, 200, 24, juce::Justification::centredLeft, true);
                    y += 25;
                }
                y += 16;
            }
        };
        column (left, 24);
        column (right, 364);
    }
};

void showShortcuts (juce::Component& parent)
{
    launch (parent, "Keyboard shortcuts", std::make_unique<ShortcutList>());
}

} // namespace root
