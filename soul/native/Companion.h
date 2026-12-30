#pragma once
// Everything the Soul app does apart from its window: the line between the DAW's plugins and the page, settings, Root projects, and a server on this computer.
#include "LocalServer.h"
#include "Midi.h"
#include "Programs.h"
#include "Shared.h"
#include "Site.h"
#include <map>

namespace soul
{

class Companion : private juce::Thread
{
public:
    /** Things only a window can do. These arrive on threads that aren't the message thread. */
    struct Shell
    {
        std::function<void (const juce::String& what)> window;            // close, min, max, drag, show
        /** Lets the person pick a project's folder. Gives back an empty file if they changed their mind. */
        std::function<void (std::function<void (juce::File)>)> chooseFolder;
        /** True if Root is here and was started with this. */
        std::function<bool (const juce::File&)> openInRoot;
        std::function<void (const juce::String& key)> talkKey;
    };

    Companion (const juce::File& settingsFolder, const juce::File& projectsFolder, Shell);
    ~Companion() override;

    /** False if this is the second Soul on this computer, or if it couldn't start. */
    bool start();
    juce::String getAddress() const    { return server.getAddress(); }
    int countPlugins() const;
    /** A page of the app's own is open, in a window or a browser. */
    bool hasPage() const               { return pageHere; }
    void talk (bool on);
    /** Tells the page to do something, as if its own button had been pressed. */
    void tellPage (const juce::String& name, const juce::var& args = {});

    /** An invite somebody clicked in their browser. The page asks for it when it's ready. Anything that doesn't look like one is left alone. */
    void invite (const juce::String& commandLine);

    static juce::File getSettingsFolder();

private:
    using Line = std::shared_ptr<LocalServer::Line>;

    void run() override;
    void pump();
    void look();
    LocalServer::Answer request (const LocalServer::Request&);
    void heard (Line, const juce::String&);
    void gotSound (Line, const char*, size_t);
    void left (Line);
    void say (const juce::var&);
    void tellSources();
    void choose (juce::uint32 id, int number);
    Slot* find (juce::uint32 id) const;

    void pickProject (Line, int id, const juce::var&);
    void saved (const juce::var&);
    LocalServer::Answer takeIn (const LocalServer::Request&);
    juce::var host (const juce::String& only);

    void loadSettings();
    void saveSettings();

    const juce::File folder, projects;
    Shell shell;
    Link link;

    juce::CriticalSection lock;            // guards what's below, and is never held while sending or waiting
    Line page;
    std::vector<Line> views;
    std::atomic<bool> pageHere { false };
    juce::String invited;                  // waiting for the page
    juce::var settings;                    // { page: what the page keeps, projects: { id: folder } }
    struct Parcel { juce::File zip, folder; };
    std::map<juce::String, Parcel> parcels;

    juce::uint32 source = 0;               // the plugin whose sound goes to the page
    std::atomic<int> asked { 0 };
    Feed feed;
    juce::String lastSources;
    int doors[3] {};
    bool held = false;
    juce::uint32 lastLook = 0;
    std::vector<float> back[2];
    juce::ChildProcess hosted;
    juce::ThreadPool jobs { 2 };
    juce::CriticalSection hosting, savingLock;
    bool isStarted = false;
    Programs programs { [this] (const juce::var& m) { say (m); } };      // Root and what's open in it
    MidiKeys midi { [this] (const juce::var& m) { say (m); } };
    Site site { folder.getChildFile ("site.dat") };      // Google and Discord
    LocalServer server;                    // last, so that it's the first to go: its threads use everything above
};

/** Packs a Root project: the song and its sound files, not its backups. Says what's wrong, or nothing. */
juce::String packProject (const juce::File& folder, const juce::File& zip);
/** Unpacks one into a folder that doesn't exist yet, taking only the kinds of files a project is made of. */
juce::String unpackProject (const juce::File& zip, const juce::File& folder);
juce::File findSong (const juce::File& folder);

/** Keeps a file for this person's eyes: on Windows only their own account can open it again. */
bool writePrivately (const juce::File&, const juce::String&);
juce::String readPrivately (const juce::File&);

} // namespace soul
