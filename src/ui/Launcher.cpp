#include "Launcher.h"
#include "engine/Session.h"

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
    create.setColour (juce::TextButton::textColourOffId, Colours::ink);
    create.onClick = [this] { onCreate (getProjectsFolder(), name.getText(), templates[start.getSelectedItemIndex() - 1]); };
    start.setTooltip ("What the new project begins with. Save one of your songs as a template from its menu");
    addAndMakeVisible (start);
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

    templates = getTemplatesFolder().findChildFiles (juce::File::findFiles, false, "*" + juce::String (Session::kTemplateSuffix));
    templates.sort();
    start.clear (juce::dontSendNotification);
    start.addItem ("Start with an empty song", 1);
    for (int i = 0; i < templates.size(); ++i)
        start.addItem ("Start from " + templates[i].getFileNameWithoutExtension(), i + 2);
    start.setSelectedId (1, juce::dontSendNotification);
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
    recentTitle.setText (recents.isEmpty() ? "Open something you made before" : "Recent projects", juce::dontSendNotification);
    resized();
    repaint();
}

void Launcher::showError (const juce::String& message)
{
    error.setText (message, juce::dontSendNotification);
}

void Launcher::paint (juce::Graphics& g)
{
    auto title = titleArea.toFloat();
    drawLogoTile (g, App::root, title.removeFromLeft (title.getHeight()));
    title.removeFromLeft (26.0f);
    g.setColour (Colours::text);
    g.setFont (font (78.0f, Weight::semibold));
    g.drawText ("Root", title.removeFromTop (78.0f), juce::Justification::centredLeft, false);
    g.setFont (font (18.0f));
    g.setColour (Colours::text.withAlpha (0.75f));
    g.drawText ("Record, arrange and mix. Wordsmith by Shenaniganz.", title, juce::Justification::centredLeft, false);

    static constexpr std::array<std::pair<App, const char*>, 3> kPrograms { { { App::kiln, "Instruments, effects and plugins" }, { App::echo, "Tuning, takes and vocal sound" }, { App::stomp, "Pedals, amps and things to play" } } };
    const float width = ((float) moduleArea.getWidth() - 2.0f * 12.0f) / 3.0f;
    for (size_t i = 0; i < kPrograms.size(); ++i)
    {
        const auto& [app, purpose] = kPrograms[i];
        auto cell = moduleArea.toFloat().withX ((float) moduleArea.getX() + (width + 12.0f) * (float) i).withWidth (width).reduced (16.0f, 14.0f);
        drawLogoTile (g, app, cell.removeFromLeft (cell.getHeight()));
        cell.removeFromLeft (14.0f);
        g.setColour (Colours::text);
        g.setFont (font (20.0f, Weight::semibold));
        g.drawText (lookOf (app).name, cell.removeFromTop (cell.getHeight() * 0.52f), juce::Justification::bottomLeft, false);
        g.setColour (Colours::muted);
        g.setFont (font (14.0f));
        g.drawFittedText (purpose, cell.toNearestInt(), juce::Justification::topLeft, 2, 0.9f);
    }
}

void Launcher::resized()
{
    slabs.clear();
    auto area = getLocalBounds().withSizeKeepingCentre (juce::jmin (940, getWidth() - 40), juce::jmin (640, getHeight() - 20));
    titleArea = area.removeFromTop (112);
    area.removeFromTop (30);
    moduleArea = area.removeFromBottom (84);
    area.removeFromBottom (14);
    const int third = (moduleArea.getWidth() - 24) / 3;
    for (int i = 0; i < 3; ++i)
        slabs.push_back ({ glass::Slab::panel, moduleArea.withX (moduleArea.getX() + (third + 12) * i).withWidth (third).toFloat(), 20.0f });

    auto left = area.removeFromLeft (area.getWidth() / 2 - 6);
    area.removeFromLeft (12);
    for (auto* panel : { &left, &area })
    {
        slabs.push_back ({ glass::Slab::panel, panel->toFloat(), 22.0f });
        *panel = panel->reduced (24, 22);
    }
    newTitle.setBounds (left.removeFromTop (26));
    left.removeFromTop (12);
    name.setBounds (left.removeFromTop (42));
    left.removeFromTop (10);
    start.setBounds (left.removeFromTop (32));
    left.removeFromTop (12);
    folderLabel.setBounds (left.removeFromTop (20));
    left.removeFromTop (16);
    auto buttons = left.removeFromTop (38);
    create.setBounds (buttons.removeFromLeft (150));
    buttons.removeFromLeft (10);
    change.setBounds (buttons.removeFromLeft (140));
    left.removeFromTop (14);
    error.setBounds (left);

    open.setBounds (area.removeFromBottom (38).removeFromLeft (150));
    area.removeFromBottom (12);
    recentTitle.setBounds (area.removeFromTop (26));
    area.removeFromTop (10);
    for (auto* button : recents)
    {
        button->setBounds (area.removeFromTop (34));
        area.removeFromTop (6);
        button->setVisible (button->getBottom() < open.getY() - 4);
    }
}

} // namespace root
