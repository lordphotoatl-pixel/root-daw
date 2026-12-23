#include "Launcher.h"

namespace root
{

static constexpr const char* kRecent = "recentProjects";
static constexpr const char* kFolder = "projectsFolder";

Launcher::Launcher (juce::PropertiesFile& s) : settings (s)
{
    for (auto* title : { &newTitle, &recentTitle })
    {
        title->setFont (font (18.0f, Weight::semibold));
        title->setBorderSize ({});
        addAndMakeVisible (title);
    }
    name.setFont (font (18.0f));
    name.setIndents (10, 9);
    name.setTextToShowWhenEmpty ("Project name", Colours::faint);
    name.onReturnKey = [this] { create.triggerClick(); };
    addAndMakeVisible (name);

    folderLabel.setFont (font (14.0f));
    folderLabel.setBorderSize ({});
    folderLabel.setColour (juce::Label::textColourId, Colours::muted);
    folderLabel.setMinimumHorizontalScale (0.8f);
    addAndMakeVisible (folderLabel);
    error.setFont (font (15.0f));
    error.setBorderSize ({});
    error.setColour (juce::Label::textColourId, Colours::record.brighter (0.4f));
    error.setJustificationType (juce::Justification::topLeft);
    addAndMakeVisible (error);

    create.setColour (juce::TextButton::buttonColourId, Colours::text);
    create.setColour (juce::TextButton::textColourOffId, Colours::ground);
    create.onClick = [this] { onCreate (getProjectsFolder(), name.getText()); };
    change.onClick = [this] { chooseFolder(); };
    open.onClick = [this] { chooseProject(); };
    for (auto* button : { &create, &change, &open })
        addAndMakeVisible (button);
    refresh();
}

juce::File Launcher::getProjectsFolder() const
{
    const auto saved = settings.getValue (kFolder);
    return saved.isNotEmpty() ? juce::File (saved)
                              : juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Root Projects");
}

void Launcher::chooseFolder()
{
    chooser = std::make_unique<juce::FileChooser> ("Where should Root keep your projects?", getProjectsFolder());
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories, [this] (const juce::FileChooser& result)
    {
        if (result.getResult() != juce::File())
        {
            settings.setValue (kFolder, result.getResult().getFullPathName());
            refresh();
        }
    });
}

void Launcher::chooseProject()
{
    chooser = std::make_unique<juce::FileChooser> ("Open a Root project", getProjectsFolder(), "*.root");
    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles, [this] (const juce::FileChooser& result)
    {
        if (result.getResult() != juce::File())
            onOpen (result.getResult());
    });
}

void Launcher::remember (const juce::File& project)
{
    auto list = juce::StringArray::fromLines (settings.getValue (kRecent));
    list.removeString (project.getFullPathName());
    list.insert (0, project.getFullPathName());
    list.removeEmptyStrings();
    list.removeRange (6, list.size());
    settings.setValue (kRecent, list.joinIntoString ("\n"));
    settings.saveIfNeeded();
}

void Launcher::refresh()
{
    error.setText ({}, juce::dontSendNotification);
    folderLabel.setText ("Saved in " + getProjectsFolder().getFullPathName(), juce::dontSendNotification);

    recents.clear();
    for (const auto& path : juce::StringArray::fromLines (settings.getValue (kRecent)))
    {
        const juce::File file (path);
        if (path.isEmpty() || ! file.existsAsFile())
            continue;
        auto* button = recents.add (new juce::TextButton (file.getFileNameWithoutExtension()));
        button->setTooltip (path);
        // Later, because opening a project rebuilds these buttons.
        button->onClick = [safe = juce::Component::SafePointer<Launcher> (this), file]
        {
            juce::MessageManager::callAsync ([safe, file] { if (safe != nullptr) safe->onOpen (file); });
        };
        addAndMakeVisible (button);
    }
    recentTitle.setVisible (! recents.isEmpty());
    resized();
    repaint();
}

void Launcher::showError (const juce::String& message)
{
    error.setText (message, juce::dontSendNotification);
}

void Launcher::paint (juce::Graphics& g)
{
    g.fillAll (Colours::ground);

    // The wordmark sits on a waveform that grows down from it like a root.
    g.setColour (Colours::text);
    g.setFont (font (92.0f, Weight::semibold));
    g.drawText ("Root", titleArea, juce::Justification::topLeft, false);
    g.setFont (font (18.0f));
    g.setColour (Colours::muted);
    g.drawText ("Dark Tools", titleArea.translated (0, -26).withHeight (26), juce::Justification::centredLeft, false);
    g.drawText ("Record, arrange and mix.", titleArea.withTrimmedTop (92), juce::Justification::topLeft, false);

    const std::tuple<juce::Colour, const char*, const char*> modules[] = {
        { Colours::kiln,  "Kiln",  "Instruments, effects and plugins" },
        { Colours::echo,  "Echo",  "Tuning and vocal sound" },
        { Colours::stomp, "Stomp", "Pedals, amps and instruments" } };
    auto row = moduleArea;
    const int width = (row.getWidth() - 24) / 3;
    for (const auto& [colour, title, purpose] : modules)
    {
        auto cell = row.removeFromLeft (width);
        row.removeFromLeft (12);
        g.setColour (colour.withAlpha (0.55f));
        g.fillRect (cell.removeFromTop (2));
        cell.removeFromTop (10);
        g.setColour (colour);
        g.setFont (font (18.0f, Weight::semibold));
        g.drawText (title, cell.removeFromTop (22), juce::Justification::centredLeft);
        g.setColour (Colours::muted);
        g.setFont (font (14.0f));
        g.drawText (purpose, cell.removeFromTop (18), juce::Justification::centredLeft);
    }
}

void Launcher::resized()
{
    auto area = getLocalBounds().withSizeKeepingCentre (juce::jmin (860, getWidth() - 60), juce::jmin (590, getHeight() - 30));
    titleArea = area.removeFromTop (136);
    moduleArea = area.removeFromBottom (84);
    area.removeFromTop (18);

    auto left = area.removeFromLeft (area.getWidth() / 2 - 24);
    area.removeFromLeft (48);
    newTitle.setBounds (left.removeFromTop (26));
    left.removeFromTop (8);
    name.setBounds (left.removeFromTop (40));
    left.removeFromTop (8);
    folderLabel.setBounds (left.removeFromTop (20));
    left.removeFromTop (12);
    auto buttons = left.removeFromTop (36);
    create.setBounds (buttons.removeFromLeft (150));
    buttons.removeFromLeft (10);
    change.setBounds (buttons.removeFromLeft (130));
    left.removeFromTop (12);
    error.setBounds (left.removeFromTop (60));

    if (! recents.isEmpty())
    {
        recentTitle.setBounds (area.removeFromTop (26));
        area.removeFromTop (8);
        for (auto* button : recents)
        {
            button->setBounds (area.removeFromTop (32));
            area.removeFromTop (6);
        }
        area.removeFromTop (6);
    }
    else
        area.removeFromTop (34);
    open.setBounds (area.removeFromTop (36).removeFromLeft (150));
}

} // namespace root
