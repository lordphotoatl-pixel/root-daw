#pragma once

#include "Glass.h"
#include "Theme.h"

namespace root
{

/** The first screen: start a project, open one, or go back to a recent one. */
class Launcher : public juce::Component
{
public:
    explicit Launcher (juce::PropertiesFile& settings);

    std::function<void (const juce::File& folder, const juce::String& name)> onCreate;
    std::function<void()> onTemplates;
    juce::File getProjectsFolder() const;
    juce::File getTemplatesFolder() const    { return getProjectsFolder().getChildFile ("Templates"); }
    /** What's typed as the name of a new project. */
    juce::String getTypedName() const        { return name.getText().trim(); }
    std::function<void (const juce::File&)> onOpen;

    void focusName()    { name.grabKeyboardFocus(); }
    void remember (const juce::File& project);
    void refresh();
    void showError (const juce::String& message);

    /** The panels it lies on, which the window draws. */
    const std::vector<glass::Slab>& getSlabs() const    { return slabs; }

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void chooseFolder();
    void chooseProject();

    juce::PropertiesFile& settings;
    juce::Label newTitle { {}, "New project" }, recentTitle { {}, "Recent projects" }, folderLabel, error;
    juce::TextEditor name;
    juce::TextButton create { "Create project" }, templates { "Start from a template" }, change { "Change folder" }, open { "Open a project" };
    juce::OwnedArray<juce::TextButton> recents;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::Rectangle<int> titleArea, moduleArea;
    std::vector<glass::Slab> slabs;
};

} // namespace root
