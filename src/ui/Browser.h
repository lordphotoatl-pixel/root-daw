#pragma once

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
    juce::FileTreeComponent tree { contents };
    juce::File shownProject;
    juce::Time audioFolderChanged;
};

} // namespace root
