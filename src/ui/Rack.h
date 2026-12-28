#pragma once

#include "Controls.h"

namespace root
{

class DevicePanel;

/** The look each module gives its devices. */
struct ModuleStyle
{
    juce::Colour accent, plate, plateEdge, ink;
};
const ModuleStyle& styleOf (const juce::String& module);

/** A module's machines, searchable. Double-click one to add it, or drag it where it should go. */
class Catalogue : public juce::Component,
                  private juce::ChangeListener,
                  private juce::ListBoxModel
{
public:
    const juce::String module;
    explicit Catalogue (const juce::String& module);
    ~Catalogue() override;
    std::function<void (const juce::String& type)> onChosen;
    std::function<void()> onPlugins;
    void showInstruments();
    /** To type in, and to go on from with the arrows. */
    juce::TextEditor& getSearch()    { return search; }
    juce::String getInvitation() const;
    /** Whether a machine belongs in a module's list. Echo also offers Kiln's vocal machines. */
    static bool offers (const juce::String& module, const DeviceInfo& info)
    {
        return info.module == module || (module == "echo" && info.section == "Vocal") || (module == "kiln" && info.module == "root");
    }

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    int getNumRows() override    { return (int) shown.size(); }
    void paintListBoxItem (int row, juce::Graphics&, int width, int height, bool selected) override;
    void listBoxItemDoubleClicked (int row, const juce::MouseEvent&) override;
    void returnKeyPressed (int row) override;
    juce::var getDragSourceDescription (const juce::SparseSet<int>& rows) override;
    bool mayDragToExternalWindows() const override    { return true; }    // onto a track in Root, while this is in a window of its own
    juce::String getTooltipForRow (int row) override;
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { collect(); filter(); }
    void collect();
    void fillSections();
    void filter();
    static constexpr int kFirstSection = 10;
    static constexpr const char* kPluginSection = "Your plugins";

    juce::TextEditor search;
    juce::ComboBox section;
    juce::TextButton plugins { "Plugins" };
    struct List : juce::ListBox, KeyTarget
    {
        using ListBox::ListBox;
        bool pressKey (const juce::KeyPress& key) override
        {
            if (getSelectedRow() < 0 && key.getKeyCode() == juce::KeyPress::downKey)
                return selectRow (0), true;
            return ListBox::keyPressed (key);
        }
    };
    List list { {}, this };
    struct Offer
    {
        const DeviceInfo* info;
        juce::String name, text;   // in lower case, to look for words in
    };
    std::vector<Offer> all;
    juce::StringArray sections;    // what the headings after the first few show
    std::vector<const DeviceInfo*> shown;
};

/** Puts machines in a menu: all together when there are few, or else in a menu for each section. */
void addMachinesTo (juce::PopupMenu&, const std::vector<const DeviceInfo*>&, std::function<void (const DeviceInfo&)> chosen, bool enabled = true);

/** The device chain of the selected track, in the order the sound passes through it. */
class Rack : public juce::Component,
             public juce::DragAndDropTarget,
             private juce::ChangeListener,
             private juce::Timer
{
public:
    /** As cards, or with every knob. What's chosen in the catalogue goes on the end of the chain. */
    Rack (Context context, Catalogue& catalogue, bool cards);
    ~Rack() override;

    static constexpr const char *kAddId = "root-device:", *kMoveId = "root-device-move:";

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;

    bool isInterestedInDragSource (const SourceDetails&) override;
    void itemDragEnter (const SourceDetails& details) override    { itemDragMove (details); }
    void itemDragMove (const SourceDetails&) override;
    void itemDragExit (const SourceDetails&) override              { dropIndex = -1; repaint(); }
    void itemDropped (const SourceDetails&) override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    int indexAt (int x) const;
    int xOfGap (int index) const;
    void add (const juce::String& type, int index);
    void showChains();

    class Content;
    const int gap;   // between devices
    const bool showCards;
    Context c;
    Catalogue& catalogue;
    std::unique_ptr<Content> contentHolder;
    juce::Component& content;
    juce::Viewport viewport;
    juce::TextButton chains { "Chains" }, around { "Go around" };
    std::set<int> silenced;      // what Go around switched off, to bring just those back
    TrackPicker picker { c, true };
    std::vector<std::unique_ptr<DevicePanel>> panels;
    int shownTrack = 0, dropIndex = -1;
};

/** One machine of the selected track, as large as there's room for: the one that was clicked last, or the first that fits. */
class Feature : public juce::Component,
                private juce::ChangeListener,
                private juce::Timer
{
public:
    /** With nothing to show there's an invitation, and buttons that add a machine: its type and what the button says. */
    Feature (Context context, std::function<bool (const DeviceInfo&)> fits, const juce::String& invitation, std::vector<std::pair<juce::String, juce::String>> offers = {});
    ~Feature() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override    { if (isVisible()) changeListenerCallback (nullptr); }

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;

    Context c;
    const std::function<bool (const DeviceInfo&)> fits;
    const juce::String invitation;
    std::vector<std::unique_ptr<juce::TextButton>> buttons;
    std::unique_ptr<DevicePanel> panel;
};

} // namespace root
