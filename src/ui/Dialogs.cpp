#include "Dialogs.h"
#include "Pages.h"
#include "Routing.h"
#include "devices/Plugins.h"
#include "engine/Outside.h"

namespace root
{

/** A window that has to be closed before going on. Its light, Escape, Alt+F4 and Ctrl+W all do. */
class Dialog : public juce::DialogWindow, private juce::Timer
{
public:
    Dialog (juce::Component& parent, const juce::String& title, std::unique_ptr<juce::Component> content)
        : DialogWindow (title, lookOf (currentApp()).darkest, true, false, juce::Component::getApproximateScaleFactorForComponent (&parent))
    {
        drawOwnTitleBar (*this);
        // The window itself gets the keyboard, so what has keys of its own has to listen there.
        if (auto* keys = dynamic_cast<juce::KeyListener*> (content.get()))
            addKeyListener (keys);
        setContentOwned (content.release(), true);
        centreAroundComponent (&parent, getWidth(), getHeight());
        setResizable (false, false);
        Component::addToDesktop (getDesktopWindowStyleFlags());    // now that it has its size
        enterModalState (true, nullptr, true);
        roundCorners (*this);
        startTimer (60);
    }

    void closeButtonPressed() override    { exitModalState (0); }
    bool escapeKeyPressed() override      { closeButtonPressed(); return true; }
    bool keyPressed (const juce::KeyPress& key) override
    {
        if (key == juce::KeyPress ('w', juce::ModifierKeys::commandModifier, 0) || key == juce::KeyPress (juce::KeyPress::F4Key, juce::ModifierKeys::altModifier, 0))
            return closeButtonPressed(), true;
        return DialogWindow::keyPressed (key);
    }
    WindowControlKind findControlAtPoint (juce::Point<float> at) const override    { return withoutSystemButtons (DialogWindow::findControlAtPoint (at)); }

private:
    /** The system may not give the keyboard to a window that has only just appeared, and then Escape would do nothing.
        So it's asked for until it's here, for the first two seconds. */
    void timerCallback() override
    {
        if (hasKeyboardFocus (true) || ++asked > 32)
        {
            stopTimer();
            // What's to be typed in first says so by its name. It's got all of its text chosen, so typing replaces it.
            if (auto* content = getContentComponent(); content != nullptr && hasKeyboardFocus (false))
                if (auto* first = dynamic_cast<juce::TextEditor*> (content->findChildWithID ("first")))
                {
                    first->grabKeyboardFocus();
                    first->selectAll();
                }
        }
        else if (isCurrentlyModal() && juce::Process::isForegroundProcess())
            toFront (true);
    }
    int asked = 0;
};

void launchDialog (juce::Component& parent, const juce::String& title, std::unique_ptr<juce::Component> content)
{
    new Dialog (parent, title, std::move (content));    // deletes itself once it's closed
}

void closeDialog (juce::Component& inside)
{
    if (auto* window = inside.findParentComponentOfClass<juce::DialogWindow>())
        window->exitModalState (0);
}

//==============================================================================
class ExportOptions : public juce::Component
{
public:
    ExportOptions (juce::PropertiesFile& s, const Project& p, double rateNow, std::function<void (ExportPlan)> callback)
        : settings (s), songRate (rateNow), length (p.getLength()), loopStart (p.loopStart), loopEnd (p.loopEnd), then (std::move (callback))
    {
        stems = (int) getStemTracks (p).size();
        groups = (int) getStemGroups (p).size();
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
        addRow (format, "Kind of file");
        addRow (quality, "Quality");
        format.setTooltip ("How large each kind will be is worked out from the length of the song");
        chosenKind = (FileKind) (juce::jlimit (1, (int) getFileKinds().size(), settings.getIntValue ("exportFormat", 1)) - 1);
        if (! canMake (chosenKind))
            chosenKind = FileKind::mp3;
        add (rate, "Sample rate", { "Same as the project", "44.1 kHz", "48 kHz", "96 kHz" }, "exportRate");
        add (loudness, "Loudness", { "As it is", "-14 LUFS, for streaming", "-16 LUFS, for podcasts", "-9 LUFS, loud" }, "exportLoudness");
        add (dither, "Dither", { "On, so quiet endings fade cleanly", "Off" }, "exportDither");
        add (speed, "Speed", { "As it is", "Pulled down 0.1%, for film shown as video", "Pulled up 0.1%, for video shown as film" }, "exportSpeed");
        format.onChange = [this] { chosenKind = (FileKind) (format.getSelectedId() - 1); update(); };
        quality.onChange = [this] { settings.setValue (qualityKey(), quality.getSelectedId()); update(); };
        what.onChange = range.onChange = rate.onChange = [this] { update(); };
        update();

        go.setColour (juce::TextButton::buttonColourId, accent());
        go.setColour (juce::TextButton::textColourOffId, accent().getPerceivedBrightness() > 0.7f ? Colours::ink : Colours::text);
        go.onClick = [this] { finish(); };
        cancel.onClick = [this] { closeDialog (*this); };
        addAndMakeVisible (go);
        addAndMakeVisible (cancel);
        setSize (620, 38 * (int) rows.size() + 162);
    }

    void paint (juce::Graphics& g) override
    {
        paintSheet (g, *this);
        g.setFont (font (15.0f));
        g.setColour (Colours::muted);
        for (const auto& row : rows)
            g.drawText (row.name, 20, row.box->getY(), 140, row.box->getHeight(), juce::Justification::centredLeft, false);
        g.setFont (font (14.0f));
        g.drawFittedText (note, 20, 38 * (int) rows.size() + 48, getWidth() - 40, 54, juce::Justification::topLeft, 3, 1.0f);
        g.setFont (font (16.0f, Weight::semibold));
        g.setColour (Colours::text);
        g.drawText (size, 20, 38 * (int) rows.size() + 20, getWidth() - 40, 22, juce::Justification::centredLeft, true);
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
    const FileKindInfo& kind() const    { return getFileKind (chosenKind); }
    bool isLossy() const                { return ! kind().qualities.empty(); }
    juce::String qualityKey() const     { return isLossy() ? "exportQuality" + juce::String (kind().name).removeCharacters (" ") : juce::String ("exportBitDepth"); }
    double getRate() const              { return fitRate (chosenKind, kRates[rate.getSelectedId() - 1] > 0.0 ? kRates[rate.getSelectedId() - 1] : songRate); }
    double getSeconds() const           { return range.getSelectedId() == 2 ? loopEnd - loopStart : length; }
    int getQuality (const FileKindInfo& of) const
    {
        const bool lossy = ! of.qualities.empty();
        const auto& all = lossy ? of.qualities : of.bits;
        const int saved = settings.getIntValue (lossy ? "exportQuality" + juce::String (of.name).removeCharacters (" ") : juce::String ("exportBitDepth"), all.front());
        return std::find (all.begin(), all.end(), saved) != all.end() ? saved : all.front();
    }
    double getSize (const FileKindInfo& of, int q) const
    {
        const double at = fitRate (of.kind, kRates[rate.getSelectedId() - 1] > 0.0 ? kRates[rate.getSelectedId() - 1] : songRate);
        return estimateFileSize (of.kind, getSeconds(), at, q, q);
    }

    void add (juce::ComboBox& box, const juce::String& name, const juce::StringArray& choices, const char* key)
    {
        rows.push_back ({ name, &box, key });
        box.addItemList (choices, 1);
        box.setSelectedId (juce::jlimit (1, choices.size(), settings.getIntValue (key, 1)), juce::dontSendNotification);
        box.setTitle (name);
        addAndMakeVisible (box);
    }
    void addRow (juce::ComboBox& box, const juce::String& name)
    {
        rows.push_back ({ name, &box, nullptr });
        box.setTitle (name);
        addAndMakeVisible (box);
    }

    void update()
    {
        const int files = what.getSelectedId();
        const bool onlyTracks = files == 2 || files == 3;
        format.clear (juce::dontSendNotification);
        for (const auto k : { FileKind::wav, FileKind::aiff, FileKind::flac, FileKind::alac, FileKind::mp3, FileKind::aac, FileKind::ogg, FileKind::opus })
            if (const auto& info = getFileKind (k); canMake (k))
                format.addItem (juce::String (info.name) + ", " + describeSize (getSize (info, getQuality (info))) + ": " + info.blurb, (int) k + 1);
        format.setSelectedId ((int) chosenKind + 1, juce::dontSendNotification);
        const int now = getQuality (kind());
        quality.clear (juce::dontSendNotification);
        for (const int q : isLossy() ? kind().qualities : kind().bits)
            quality.addItem ((isLossy() ? juce::String (q) + " kbps" + (q == kind().qualities.front() ? ", the best" : q == 128 ? ", good for sending around" : q == 64 ? ", for speech" : "")
                                        : q == 24 ? "24 bit, right for most things" : q == 16 ? "16 bit, for CDs" : "32 bit float, for more mixing") + ", " + describeSize (getSize (kind(), q)), q);
        quality.setSelectedId (now, juce::dontSendNotification);
        for (int id = 2; id <= 4; ++id)
            rate.setItemEnabled (id, std::abs (fitRate (chosenKind, kRates[id - 1]) - kRates[id - 1]) < 1.0);
        rate.setEnabled (kind().rates.size() != 1);
        if (! rate.isItemEnabled (rate.getSelectedId()))
            rate.setSelectedId (1, juce::dontSendNotification);
        const int count = (files == 1 || files >= 4 ? 1 : 0) + (files == 2 || files == 4 || files == 6 ? stems : 0) + (files == 3 || files == 5 || files == 6 ? groups : 0);
        size = "About " + describeSize (getSize (kind(), now) * count) + (count > 1 ? " for all " + juce::String (count) + " files" : juce::String())
                 + ", at " + juce::String (getRate() / 1000.0, std::fmod (getRate(), 1000.0) > 0.0 ? 1 : 0) + " kHz";
        through.setEnabled (files != 1);
        dither.setEnabled (! isLossy() && now != 32);
        loudness.setEnabled (! onlyTracks);
        note = hardware ? "This song goes out to real gear, and a file is made faster than gear can play. To have the gear in it, set a track to record The finished mix and play the song through, then export that track."
             : files == 1 ? "With a loudness chosen, peaks are held under -1 dBTP so nothing clips after it's compressed for streaming."
                                         : "Each track's file is as long as the song and starts at its beginning, so they line up in any other program.";
        repaint();
    }

    void finish()
    {
        for (const auto& row : rows)
            if (row.key != nullptr)
                settings.setValue (row.key, row.box->getSelectedId());
        settings.setValue ("exportFormat", (int) chosenKind + 1);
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
        e.kind = chosenKind;
        if (isLossy())
            e.kbps = quality.getSelectedId();
        else
            e.bitsPerSample = quality.getSelectedId();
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
    static constexpr double kRates[] = { 0.0, 44100.0, 48000.0, 96000.0 };
    const double songRate, length, loopStart, loopEnd;
    std::function<void (ExportPlan)> then;
    juce::ComboBox what, through, range, format, quality, rate, loudness, dither, speed;
    FileKind chosenKind = FileKind::wav;
    int stems = 0, groups = 0;
    juce::String size;
    bool hardware = false;
    std::vector<Row> rows;
    juce::String note;
    juce::TextButton go { "Choose a place" }, cancel { "Cancel" };
};

void showExportOptions (juce::Component& parent, juce::PropertiesFile& settings, const Project& project, double rate, std::function<void (ExportPlan)> then)
{
    launchDialog (parent, "Export " + project.name, std::make_unique<ExportOptions> (settings, project, rate, std::move (then)));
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
        g.drawText ("Version " JUCE_APPLICATION_VERSION_STRING ROOT_STAGE ", Wordsmith by Shenaniganz", area.removeFromTop (26), juce::Justification::centredLeft, false);
        area.removeFromTop (14);
        g.setColour (Colours::text);
        g.drawFittedText ("Free software for creators. What you make with it is yours.\n\n"
                          "Root is shared under the GNU Affero General Public License, version 3. You may use it, study it, change it and pass it on under the same terms. It comes with no warranty.",
                          area.removeFromTop (84), juce::Justification::topLeft, 7, 1.0f);
        area.removeFromTop (56);
        g.setColour (Colours::faint);
        g.setFont (font (14.0f));
        g.drawFittedText ("Made with JUCE. MP3 files are made with LAME, Opus files with Opus, and Apple Lossless files with Apple's own code. Damaged files are read with minimp3, dr_wav and FAAD2. Code from FAAD2 is copyright (c) Nero AG, www.nero.com. Their licences are in Root's folder. Lettering in Inter, by The Inter Project Authors. VST and ASIO are trademarks of Steinberg Media Technologies GmbH.", area.removeFromTop (100), juce::Justification::topLeft, 5, 1.0f);
    }

private:
    juce::HyperlinkButton licence { "Read the licence", juce::URL ("https://www.gnu.org/licenses/agpl-3.0.html") };
};

/** How Root looks and moves, and how often it opens. */
class LookPage : public juce::Component
{
public:
    explicit LookPage (juce::PropertiesFile& settings) : extra (settings.getBoolValue (kExtraKey))
    {
        lively.setButtonText ("Moving liquid");
        lively.setToggleState (glass::isLively(), juce::dontSendNotification);
        lively.onClick = [this, &settings]
        {
            glass::setLively (lively.getToggleState());
            settings.setValue ("lively", glass::isLively());
        };
        addAndMakeVisible (lively);
        once.setButtonText ("Open only once");
        once.setToggleState (settings.getBoolValue (kOpenOnceKey, true), juce::dontSendNotification);
        once.setEnabled (! extra);
        once.onClick = [this, &settings]
        {
            settings.setValue (kOpenOnceKey, once.getToggleState());
            settings.saveIfNeeded();    // the next Root that's started looks in the file
        };
        addAndMakeVisible (once);
    }
    void resized() override
    {
        lively.setBounds (20, 18, 300, 28);
        once.setBounds (20, 118, 300, 28);
    }
    void paint (juce::Graphics& g) override
    {
        g.setColour (Colours::muted);
        g.setFont (font (14.5f));
        g.drawFittedText ("The drops in the pictures move with the sound. Turn this off if Root feels slow on this computer. The sound itself is the same either way.",
                          juce::Rectangle<int> (24, 50, getWidth() - 48, 60), juce::Justification::topLeft, 3, 1.0f);
        g.drawFittedText (extra ? "This is an extra Root. It doesn't remember its settings, so change this in the one you opened first."
                                : "Starting Root, Kiln, Echo or Stomp again brings the open window to the front. Turn this off to have several open. Only the first one remembers its settings and works with Soul.",
                          juce::Rectangle<int> (24, 150, getWidth() - 48, 60), juce::Justification::topLeft, 3, 1.0f);
    }

private:
    const bool extra;
    juce::ToggleButton lively, once;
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
    /** The pages, and a plain way out under them. */
    struct Pages : juce::Component
    {
        explicit Pages (std::unique_ptr<Sheet> s) : sheet (std::move (s))
        {
            addAndMakeVisible (*sheet);
            addAndMakeVisible (done);
            done.onClick = [this] { closeDialog (*this); };
            setSize (580, 588);
        }
        void paint (juce::Graphics& g) override    { paintSheet (g, *this); }
        void resized() override
        {
            auto area = getLocalBounds();
            done.setBounds (area.removeFromBottom (48).removeFromRight (124).reduced (12, 8));
            sheet->setBounds (area);
        }
        std::unique_ptr<Sheet> sheet;
        juce::TextButton done { "Done" };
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
    tabs->setCurrentTabIndex (page);
    launchDialog (parent, "Settings", std::make_unique<Pages> (std::move (tabs)));
}

//==============================================================================
class ShortcutList : public juce::Component, public juce::KeyListener
{
public:
    ShortcutList()
    {
        setSize (1010, 640);
        addAndMakeVisible (views);
        views.show (0);
        views.onChosen = [this] (int) { repaint(); };
    }
    void resized() override    { views.setBounds (getLocalBounds().removeFromTop (54).withSizeKeepingCentre (views.getIdealWidth(), 30)); }
    using Component::keyPressed;
    bool keyPressed (const juce::KeyPress& key, juce::Component*) override
    {
        if (views.pressKey (key))
            return true;
        if (key != juce::KeyPress (juce::KeyPress::F1Key))
            return false;
        closeDialog (*this);
        return true;
    }
    void paint (juce::Graphics& g) override
    {
        paintSheet (g, *this);
        if (views.getChosen() == 0)
            paintShortcuts (g);
        else
            paintPlaying (g);
    }

private:
    using Keys = std::vector<std::pair<const char*, const char*>>;
    struct Group { const char* title; Keys keys; };

    static int paintGroup (juce::Graphics& g, const Group& group, int x, int y, int keyWidth, int width)
    {
        g.setColour (Colours::text);
        g.setFont (font (16.5f, Weight::semibold));
        g.drawText (group.title, x, y, width, 22, juce::Justification::centredLeft, false);
        y += 26;
        for (const auto& [key, meaning] : group.keys)
        {
            g.setFont (font (14.0f, Weight::medium));
            g.setColour (Colours::text);
            g.drawText (keys (key), x, y, keyWidth, 21, juce::Justification::centredLeft, false);
            g.setFont (font (14.0f));
            g.setColour (Colours::muted);
            g.drawText (meaning, x + keyWidth, y, width - keyWidth, 21, juce::Justification::centredLeft, true);
            y += 21;
        }
        return y + 13;
    }

    static void paintShortcuts (juce::Graphics& g)
    {
        static const std::array<std::vector<Group>, 3> columns {{
            { { "Playing the song", { { "Space", "Play or stop" }, { "R", "Record" }, { "Home, End", "Start or end of the song" }, { "Left, Right", "A beat back or on. Shift: a bar" }, { "L", "Loop on or off" }, { "K", "Metronome" },
                                      { "A", "Write automation" }, { "M", "Drop a marker" }, { ", and .", "Marker before or after" } } },
              { "Any control", { { "Tab, Shift+Tab", "Next or last control" }, { "Ctrl+Tab", "Next panel" }, { "Arrows", "Turn it, or go to one nearby" }, { "Shift+arrows", "Turn it in fine steps" }, { "Page Up, Down", "Turn it a long way" }, { "0", "Back to its normal value" },
                                 { "Enter", "Press it, open it or type in it" }, { "Shift+Enter", "Its right-click menu" }, { "Esc", "Let go of it" } } } },
            { { "The chosen track", { { "Up, Down", "The track above or below" }, { "Shift+Up, Down", "Volume" }, { "Shift+M, S", "Mute, solo" }, { "Shift+R", "Arm for recording" }, { "Shift+I", "Listen to its input" }, { "Shift+A", "Show its automation" }, { "Ctrl+Left, Right", "Machine before or after" },
                                      { "Ctrl+R", "Rename it" }, { "Ctrl+Shift+D", "Duplicate it" }, { "Ctrl+Delete", "Delete it" }, { "Ctrl+T, G", "New track, new group" } } },
              { "Clips and notes", { { "S", "Split at the playhead" }, { "Ctrl+C, X, V", "Copy, cut, paste" }, { "Ctrl+D", "Duplicate" }, { "Ctrl+A", "Select all" }, { "Delete", "Delete" }, { "Arrows", "Move the chosen notes" }, { "Q", "Notes onto the grid" }, { "Alt+drag", "Ignore the grid" } } } },
            { { "Windows", { { "F5 to F8", "Root, Kiln, Echo, Stomp" }, { "Shift+F6 to F8", "Take it out, or put it back" }, { "F9", "All side by side, or all in one" }, { "F11", "Fill the screen" }, { "Ctrl+W", "Close this window or the song" }, { "Ctrl+B", "Side bar" }, { "Ctrl+M", "Mixer and notes" }, { "1 to 5", "Mixer, Notes, Kiln, Echo, Stomp" }, { "6", "Mastering" } } },
              { "The project", { { "Ctrl+Z, Y", "Undo, redo" }, { "Ctrl+S", "Save" }, { "Ctrl+E", "Export" }, { "Ctrl+F", "Find a machine" }, { "F10", "Menu" }, { "Ctrl+P", "Settings" }, { "F1", "These pages. Shift: help" }, { "F3", "Templates" }, { "F4", "Guide on or off" }, { "F2", "Play from the keyboard" }, { "+ and -", "Zoom" }, { "Ctrl+wheel", "Zoom at the mouse" }, { "F", "See the whole song" } } } }
        }};
        int x = 28;
        for (const auto& column : columns)
        {
            int y = 62;
            for (const auto& group : column)
                y = paintGroup (g, group, x, y, 122, 306);
            x += 326;
        }
       #if JUCE_MAC
        g.setColour (Colours::muted);
        g.setFont (font (14.0f));
        g.drawText ("On a MacBook, hold fn for the F keys, and fn with an arrow for Home, End, Page Up and Page Down.", 28, 596, 940, 22, juce::Justification::centredLeft, true);
       #endif
    }

    /** One key as it is on the keyboard: its letter, and what it does. */
    static void paintKey (juce::Graphics& g, juce::Rectangle<float> area, juce::StringRef letter, const juce::String& does, juce::Colour colour)
    {
        area = area.reduced (2.5f);
        const bool used = does.isNotEmpty(), dark = used && colour.getPerceivedBrightness() < 0.5f;
        g.setColour (used ? colour : juce::Colours::white.withAlpha (0.05f));
        g.fillRoundedRectangle (area, 8.0f);
        g.setColour (juce::Colours::white.withAlpha (used ? 0.55f : 0.18f));
        g.drawRoundedRectangle (area, 8.0f, 1.0f);
        const auto ink = ! used ? Colours::faint : dark ? juce::Colours::white : juce::Colours::black.withAlpha (0.88f);
        g.setColour (ink);
        g.setFont (font (16.0f, Weight::semibold));
        g.drawText (letter, area.reduced (7.0f, 4.0f), used ? juce::Justification::topLeft : juce::Justification::centred, false);
        g.setFont (font (11.5f, Weight::medium));
        g.setColour (ink.withMultipliedAlpha (0.85f));
        g.drawFittedText (does, area.reduced (4.0f, 3.0f).withTrimmedTop (18.0f).toNearestInt(), juce::Justification::centredBottom, 2, 0.8f);
    }

    static void paintPlaying (juce::Graphics& g)
    {
        const auto ivory = juce::Colour (0xffeef2f1), ebony = juce::Colour (0xff15191a), chord = lookOf (App::root).accent, own = lookOf (App::kiln).accent;
        g.setColour (Colours::text);
        g.setFont (font (16.5f, Weight::semibold));
        g.drawText ("Piano, synths, guitar and bass", 28, 62, 600, 22, juce::Justification::centredLeft, false);
        g.drawText ("Drums and pads", 712, 62, 270, 22, juce::Justification::centredLeft, false);

        constexpr float size = 52.0f;
        struct Key { const char* letter; const char* does; int kind; };    // 0 nothing, 1 white, 2 black, 3 chord, 4 its own job
        static const std::array<std::vector<Key>, 4> rows {{
            { { "1", "chord 1", 3 }, { "2", "chord 2", 3 }, { "3", "chord 3", 3 }, { "4", "chord 4", 3 }, { "5", "chord 5", 3 }, { "6", "chord 6", 3 }, { "7", "chord 7", 3 }, { "8", "", 0 }, { "9", "", 0 }, { "0", "", 0 }, { "-", "softer", 4 }, { "=", "harder", 4 } },
            { { "Q", "", 0 }, { "W", "C#", 2 }, { "E", "D#", 2 }, { "R", "", 0 }, { "T", "F#", 2 }, { "Y", "G#", 2 }, { "U", "A#", 2 }, { "I", "", 0 }, { "O", "C#", 2 }, { "P", "D#", 2 } },
            { { "A", "C", 1 }, { "S", "D", 1 }, { "D", "E", 1 }, { "F", "F", 1 }, { "G", "G", 1 }, { "H", "A", 1 }, { "J", "B", 1 }, { "K", "C", 1 }, { "L", "D", 1 }, { ";", "E", 1 }, { "'", "F", 1 } },
            { { "Z", "octave down", 4 }, { "X", "octave up", 4 }, { "C", "softer", 4 }, { "V", "harder", 4 }, { "B", "hold", 4 }, { "N", "", 0 }, { "M", "", 0 } } }};
        static constexpr std::array<float, 4> kShift { 0.0f, 0.5f, 0.75f, 1.25f };
        for (size_t row = 0; row < rows.size(); ++row)
            for (size_t i = 0; i < rows[row].size(); ++i)
            {
                const auto& key = rows[row][i];
                const auto colour = key.kind == 1 ? ivory : key.kind == 2 ? ebony : key.kind == 3 ? chord : own;
                paintKey (g, { 28.0f + ((float) i + kShift[row]) * size, 94.0f + (float) row * size, size, size }, key.letter, key.does, colour);
            }

        for (int i = 0; i < 16; ++i)
        {
            const auto colour = juce::Colour (std::array { 0xffff6a4du, 0xffffb340u, 0xff8fd44au, 0xff6fb7ffu }[(size_t) (i / 4)]);
            paintKey (g, { 712.0f + (float) (i % 4) * 66.0f, 94.0f + (float) (3 - i / 4) * size, 66.0f, size }, juce::String::charToString ((juce::juce_wchar) Typist::kPads[i]).toUpperCase(), kKitPads[(size_t) i].second, colour);
        }

        static const Group how { "How it works", { { "F2", "Play from the keyboard, or go back to shortcuts. The piano button at the top does it too" }, { "Shift", "Held down, notes are hit harder" }, { "Page Up, Page Down", "An octave up or down, on pads as well" },
                                                   { "- and =", "Softer or harder, on pads as well" }, { "B", "Hold: notes ring on after you let go" }, { "Up, Down", "Another track, so another instrument" }, { "R, then Space", "Record what you play, on an armed track" } } };
        int y = paintGroup (g, how, 28, 326, 160, 930);
        g.setColour (Colours::muted);
        g.setFont (font (14.0f));
        g.drawFittedText (keys ("The letters also show on the keys and pads in Kiln and Stomp. The chords are the seven of the song's key: pick it at the top of Root. While the keyboard plays, Space, Tab, the arrows, Enter, the F keys and everything with Ctrl work as always, and typing in a box only types."),
                          28, y, 940, 44, juce::Justification::topLeft, 3, 1.0f);
    }

    Switch views { { { "Shortcuts", "What every key does" }, { "Playing instruments", "Notes, drums and chords" } } };
};

void showShortcuts (juce::Component& parent)
{
    launchDialog (parent, "Keyboard shortcuts", std::make_unique<ShortcutList>());
}

} // namespace root
