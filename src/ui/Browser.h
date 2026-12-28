#pragma once

#include "Cursor.h"
#include "View.h"

namespace root
{

/** Files on the computer and in the project. Drag them onto the timeline, or double-click. */
class Browser : public juce::Component,
                private juce::FileBrowserListener,
                private juce::ChangeListener
{
public:
    explicit Browser (Context context);
    ~Browser() override;

    std::function<void (const juce::File&)> onChosen;
    static constexpr const char* kDragId = "root-files";
    juce::Array<juce::File> getSelectedFiles() const;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void selectionChanged() override {}
    void fileClicked (const juce::File&, const juce::MouseEvent&) override {}
    void fileDoubleClicked (const juce::File&) override;
    void browserRootChanged (const juce::File&) override {}
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void showPlace (int index);

    Context c;
    juce::ComboBox places;
    juce::Array<juce::File> placeFolders;
    juce::WildcardFileFilter filter;
    juce::TimeSliceThread scanner { "Root file browser" };
    juce::DirectoryContentsList contents { &filter, scanner };
    struct Tree : juce::FileTreeComponent, KeyTarget
    {
        using FileTreeComponent::FileTreeComponent;
        std::function<void (const juce::File&)> onUse;
        bool pressKey (const juce::KeyPress& key) override
        {
            if (key.getKeyCode() == juce::KeyPress::returnKey && getNumSelectedItems() > 0 && getSelectedFile().existsAsFile())
                return onUse (getSelectedFile()), true;
            if (getNumSelectedItems() == 0 && key.getKeyCode() == juce::KeyPress::downKey && getNumRowsInTree() > 0)
                return getItemOnRow (0)->setSelected (true, true), true;
            return TreeView::keyPressed (key);
        }
    };
    Tree tree { contents };
    juce::File shownProject;
    juce::Time audioFolderChanged;
};

} // namespace root
