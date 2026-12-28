#include "Browser.h"

namespace root
{

Browser::Browser (Context context)
    : c (context), filter (context.session.getPool().getWildcard(), "*", "Audio files")
{
    setTitle ("Sounds and files");
    setHelpText ("Drag a sound onto a track, or double-click it to add it at the playhead");
    scanner.startThread (juce::Thread::Priority::low);

    places.setTooltip ("Where to look for audio files");
    places.onChange = [this] { showPlace (places.getSelectedItemIndex()); };
    addAndMakeVisible (places);

    tree.setDragAndDropDescription (kDragId);
    tree.onUse = [this] (const juce::File& file) { fileDoubleClicked (file); };
    tree.setMultiSelectEnabled (true);
    tree.setItemHeight (22);
    tree.setIndentSize (14);
    tree.addListener (this);
    addAndMakeVisible (tree);

    c.session.addChangeListener (this);
    changeListenerCallback (nullptr);
}

Browser::~Browser()
{
    c.session.removeChangeListener (this);
    tree.removeListener (this);
}

void Browser::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (shownProject == c.session.getProjectFile())
    {
        // Pick up new takes and imports.
        const auto changed = c.session.getAudioFolder().getLastModificationTime();
        if (places.getSelectedItemIndex() == 0 && std::exchange (audioFolderChanged, changed) != changed)
            contents.refresh();
        return;
    }
    shownProject = c.session.getProjectFile();
    if (! c.session.isOpen())
        return;

    places.clear (juce::dontSendNotification);
    placeFolders.clear();
    const auto add = [this] (const juce::String& name, const juce::File& folder)
    {
        if (folder.isDirectory())
        {
            placeFolders.add (folder);
            places.addItem (name, placeFolders.size());
        }
    };
    using F = juce::File;
    const auto home = F::getSpecialLocation (F::userHomeDirectory);
    add ("This project", c.session.getAudioFolder());
    add ("Music", F::getSpecialLocation (F::userMusicDirectory));
    add ("Downloads", home.getChildFile ("Downloads"));
    add ("Desktop", F::getSpecialLocation (F::userDesktopDirectory));
    add ("Documents", F::getSpecialLocation (F::userDocumentsDirectory));
    juce::Array<F> drives;
    F::findFileSystemRoots (drives);
    for (const auto& drive : drives)
        add ("Drive " + drive.getFullPathName(), drive);

    // A new project has no audio of its own, so open on the person's music instead.
    const bool empty = c.session.getAudioFolder().getNumberOfChildFiles (F::findFiles) == 0;
    places.setSelectedItemIndex (empty && placeFolders.size() > 1 ? 1 : 0, juce::dontSendNotification);
    showPlace (places.getSelectedItemIndex());
}

void Browser::showPlace (int index)
{
    if (juce::isPositiveAndBelow (index, placeFolders.size()))
        contents.setDirectory (placeFolders[index], true, true);
}

juce::Array<juce::File> Browser::getSelectedFiles() const
{
    juce::Array<juce::File> files;
    for (int i = 0; i < tree.getNumSelectedFiles(); ++i)
        if (const auto file = tree.getSelectedFile (i); file.existsAsFile())
            files.add (file);
    return files;
}

void Browser::fileDoubleClicked (const juce::File& file)
{
    if (file.existsAsFile() && onChosen)
        onChosen (file);
}

void Browser::paint (juce::Graphics& g)
{
    g.setColour (Colours::text);
    g.setFont (font (16.0f, Weight::semibold));
    g.drawText ("Files", 6, 2, 100, 24, juce::Justification::centredLeft);
    g.setColour (Colours::faint);
    g.setFont (font (13.0f));
    if (getHeight() > 220)
        g.drawFittedText ("Drag onto a track, or double-click to add at the playhead.",
                      getLocalBounds().removeFromBottom (44).reduced (6, 2), juce::Justification::centredLeft, 2, 1.0f);
}

void Browser::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop (28);
    places.setBounds (area.removeFromTop (26).reduced (2, 0));
    area.removeFromTop (6);
    area.removeFromBottom (getHeight() > 220 ? 44 : 0);
    tree.setBounds (area);
}

} // namespace root
