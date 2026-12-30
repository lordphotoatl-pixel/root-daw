#include "Companion.h"
#include "Inbox.h"
#include "OurFolder.h"
#include <SoulPages.h>

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dpapi.h>
#else
 #include <sys/stat.h>
#endif

namespace soul
{

static juce::var object (std::initializer_list<std::pair<const char*, juce::var>> values)
{
    auto* o = new juce::DynamicObject();
    for (const auto& [name, value] : values)
        o->setProperty (name, value);
    return o;
}
static juce::String write (const juce::var& v)    { return juce::JSON::toString (v, true); }

//==============================================================================
bool writePrivately (const juce::File& file, const juce::String& text)
{
    juce::MemoryBlock data (text.toRawUTF8(), text.getNumBytesAsUTF8());
   #if JUCE_WINDOWS
    DATA_BLOB in { (DWORD) data.getSize(), static_cast<BYTE*> (data.getData()) }, out {};
    if (! CryptProtectData (&in, L"Soul", nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out))
        return false;
    data = juce::MemoryBlock (out.pbData, out.cbData);
    LocalFree (out.pbData);
   #endif
    file.getParentDirectory().createDirectory();
    juce::TemporaryFile temporary (file);
    if (! temporary.getFile().replaceWithData (data.getData(), data.getSize()))
        return false;
   #if ! JUCE_WINDOWS
    chmod (temporary.getFile().getFullPathName().toRawUTF8(), 0600);
   #endif
    return temporary.overwriteTargetFileWithTemporary();
}

juce::String readPrivately (const juce::File& file)
{
    juce::MemoryBlock data;
    if (! file.loadFileAsData (data) || data.isEmpty())
        return {};
   #if JUCE_WINDOWS
    DATA_BLOB in { (DWORD) data.getSize(), static_cast<BYTE*> (data.getData()) }, out {};
    if (! CryptUnprotectData (&in, nullptr, nullptr, nullptr, nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out))
        return {};
    data = juce::MemoryBlock (out.pbData, out.cbData);
    LocalFree (out.pbData);
   #endif
    return data.toString();
}

//==============================================================================
static const char* const kMark = ".soul.json";    // which shared project a folder is a copy of, and which version

juce::File findSong (const juce::File& folder)
{
    const auto usual = folder.getChildFile (folder.getFileName() + ".root");
    if (usual.existsAsFile())
        return usual;
    const auto songs = folder.findChildFiles (juce::File::findFiles, false, "*.root");
    return songs.size() == 1 ? songs[0] : juce::File();
}

static bool belongs (const juce::String& path)
{
    if (path.contains ("..") || path.startsWithChar ('/') || path.containsAnyOf ("\\:*?\"<>|") || path.length() > 200)
        return false;
    const auto kind = path.fromLastOccurrenceOf (".", false, false).toLowerCase();
    if (! path.containsChar ('/'))
        return kind == "root";
    return path.startsWith ("Audio/") && juce::StringArray { "wav", "flac", "aif", "aiff", "ogg", "mp3", "mid", "json" }.contains (kind);
}

juce::String packProject (const juce::File& folder, const juce::File& zip)
{
    const auto song = findSong (folder);
    if (song == juce::File())
        return "That folder isn't a Root project. Pick the folder that has the .root file in it.";
    juce::ZipFile::Builder builder;
    builder.addFile (song, 6, song.getFileName());
    juce::int64 size = song.getSize();
    for (const auto& entry : juce::RangedDirectoryIterator (folder.getChildFile ("Audio"), true, "*", juce::File::findFiles, juce::File::FollowSymlinks::no))
    {
        const auto file = entry.getFile();
        const auto path = file.getRelativePathFrom (folder).replaceCharacter ('\\', '/');
        if (belongs (path) && ! file.isSymbolicLink())
        {
            builder.addFile (file, 3, path);
            size += file.getSize();
        }
    }
    if (size > (juce::int64) 3 << 30)
        return "That project is bigger than 3 GB, which is more than Soul can send.";
    juce::FileOutputStream out (zip);
    if (! out.openedOk() || ! builder.writeToStream (out, nullptr))
        return "The project couldn't be packed. Is the disk full?";
    out.flush();
    return out.getStatus().failed() ? out.getStatus().getErrorMessage() : juce::String();
}

juce::String unpackProject (const juce::File& zipFile, const juce::File& folder)
{
    juce::ZipFile zip (zipFile);
    if (zip.getNumEntries() == 0 || zip.getNumEntries() > 20000)
        return "That version can't be opened.";
    // If everything is inside one folder, as when someone zipped it by hand, that folder is left out.
    juce::String inside = zip.getEntry (0)->filename;
    inside = inside.containsChar ('/') ? inside.upToFirstOccurrenceOf ("/", true, false) : juce::String();
    for (int i = 0; i < zip.getNumEntries() && inside.isNotEmpty(); ++i)
        if (! zip.getEntry (i)->filename.startsWith (inside))
            inside.clear();
    if (inside == "Audio/")
        inside.clear();
    juce::int64 size = 0;
    juce::Array<int> wanted;
    bool song = false;
    for (int i = 0; i < zip.getNumEntries(); ++i)
    {
        const auto* entry = zip.getEntry (i);
        const auto path = entry->filename.substring (inside.length());
        if (! belongs (path) || entry->isSymbolicLink)
            continue;
        song = song || path.endsWithIgnoreCase (".root");
        size += entry->uncompressedSize;
        wanted.add (i);
    }
    if (! song)
        return "There's no Root song in that version.";
    if (size > (juce::int64) 8 << 30 || size + ((juce::int64) 200 << 20) > folder.getParentDirectory().getBytesFreeOnVolume())
        return "There isn't enough room on this disk for that project.";
    if (folder.exists() || ! folder.createDirectory())
        return "Can't make the folder " + folder.getFullPathName();
    for (const int i : wanted)
    {
        const auto* entry = zip.getEntry (i);
        const auto target = folder.getChildFile (entry->filename.substring (inside.length()));
        std::unique_ptr<juce::InputStream> in (zip.createStreamForEntry (i));
        target.getParentDirectory().createDirectory();
        juce::FileOutputStream out (target);
        // Never more than it said it would be.
        if (in == nullptr || ! out.openedOk() || out.writeFromInputStream (*in, entry->uncompressedSize) != entry->uncompressedSize)
            return "That version arrived damaged. Try again.";
    }
    return {};
}

//==============================================================================
juce::File Companion::getSettingsFolder()
{
    const auto other = juce::SystemStats::getEnvironmentVariable ("SOUL_FOLDER", {});
    return other.isNotEmpty() ? juce::File (other) : ourFolder (juce::File::userApplicationDataDirectory);
}

Companion::Companion (const juce::File& settingsFolder, const juce::File& projectsFolder, Shell s)
    : juce::Thread ("Soul"), folder (settingsFolder), projects (projectsFolder), shell (std::move (s)),
      server ({ [this] (const auto& r) { return request (r); }, [] (Line) {}, [this] (Line l) { left (l); },
                [this] (Line l, const juce::String& t) { heard (l, t); }, [this] (Line l, const char* d, size_t n) { gotSound (l, d, n); } })
{
}

Companion::~Companion()
{
    stopThread (3000);
    { const juce::ScopedLock l (lock); choose (0, asked); }
    if (link && pageHere.exchange (false))
        link->online = 0;
    if (link && isStarted)
        link->appBeat = 0;
    hosted.kill();
    jobs.removeAllJobs (true, 5000);
    for (auto& [ticket, parcel] : parcels)
        parcel.zip.deleteFile();
}

bool Companion::start()
{
    if (! link || link->isAppAlive() || ! server.start (47810))
        return false;
    isStarted = true;
    loadSettings();
    link->appBeat = juce::jmax (1u, juce::Time::getMillisecondCounter());
    link->online = link->signedIn = link->people = link->mic = link->talking = link->recording = link->music = 0;
    link->room.set ({});
    link->url.set (server.getAddress());
    doors[0] = link->askMic;
    doors[1] = link->askShow;
    doors[2] = link->askLeave;
    for (auto& slot : link->slots)
        slot.sending = 0;
    programs.start();
    return startThread (juce::Thread::Priority::high);
}

int Companion::countPlugins() const
{
    int count = 0;
    if (link)
        for (auto& slot : link->slots)
            count += slot.isAlive() ? 1 : 0;
    return count;
}

Slot* Companion::find (juce::uint32 id) const
{
    if (id != 0)
        for (auto& slot : link->slots)
            if (slot.owner == id && slot.isAlive())
                return &slot;
    return nullptr;
}

void Companion::say (const juce::var& m)
{
    Line to;
    { const juce::ScopedLock l (lock); to = page; }
    if (to != nullptr)
        to->send (write (m));
}

void Companion::talk (bool on)    { say (object ({ { "t", "talk" }, { "on", on } })); }

void Companion::invite (const juce::String& commandLine)
{
    // Any website can make a browser start this, so it's only ever passed on as words, and the page asks before it does anything with them.
    const juce::String scheme ("soulstudio://join/");
    const auto link = commandLine.trim().unquoted();
    if (link.length() > 300 || ! link.startsWithIgnoreCase (scheme) || ! link.substring (scheme.length()).containsOnly ("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.:/"))
        return;
    { const juce::ScopedLock l (lock); invited = link; }
    say (object ({ { "t", "invited" } }));
}

void Companion::tellPage (const juce::String& name, const juce::var& args)
{
    say (object ({ { "t", "do" }, { "name", name }, { "args", args.isObject() ? args : object ({}) } }));
}

//==============================================================================
void Companion::run()
{
    while (! threadShouldExit())
    {
        link->appBeat = juce::jmax (1u, juce::Time::getMillisecondCounter());
        pump();
        if (juce::Time::getMillisecondCounter() - lastLook > 60)
        {
            lastLook = juce::Time::getMillisecondCounter();
            look();
        }
        wait (4);
    }
}

/** Sound from the chosen plugin to the page. */
void Companion::pump()
{
    static_assert (sizeof (float) == 4 && juce::ByteOrder::isBigEndian() == false);
    for (int pieces = 0; pieces < 16; ++pieces)
    {
        Feed::Piece piece;
        char packet[40 + sizeof (piece.sound)] {};
        Line to;
        {
            const juce::ScopedLock l (lock);
            auto* slot = find (source);
            if (slot == nullptr || page == nullptr || ! feed.next (*slot, piece))
                return;
            to = page;
            const auto put = [&] (int at, auto value) { std::memcpy (packet + at, &value, sizeof (value)); };
            packet[0] = 1;
            packet[1] = piece.playing ? 1 : 0;
            put (4, source);
            put (8, piece.at);
            put (16, piece.seconds);
            put (24, piece.beats);
            put (32, (float) piece.bpm);
        }
        std::memcpy (packet + 40, piece.sound, sizeof (piece.sound));
        to->sendBytes (packet, sizeof (packet));
    }
}

/** What the plugins' own buttons ask for, and who's there. */
void Companion::look()
{
    for (auto& slot : link->slots)
    {
        if (! slot.isAlive())
            continue;
        const int wants = slot.wants.exchange (0);
        if (wants == 1)
            tellPage ("sendDaw", object ({ { "source", (juce::int64) slot.owner.load() } }));
        else if (wants == 2 && slot.sending != 0)
        {
            const juce::ScopedLock l (lock);
            choose (0, asked);
        }
    }
    const auto pressed = [this] (int which, const std::atomic<int>& count) { const int now = count; return std::exchange (doors[which], now) != now; };
    if (pressed (0, link->askMic))
        tellPage ("mic", object ({ { "on", link->mic == 0 } }));
    if (pressed (1, link->askShow) && shell.window)
        shell.window ("show");
    if (pressed (2, link->askLeave))
        tellPage ("leave");
    if (const bool now = link->holdTalk != 0; now != held)
        talk (held = now);
    tellSources();
}

void Companion::tellSources()
{
    juce::Array<juce::var> list;
    bool returning = false;
    for (auto& slot : link->slots)
        if (slot.isAlive())
        {
            const bool receives = slot.mode == receiveMode;
            returning = returning || receives;
            list.add (object ({ { "id", (juce::int64) slot.owner.load() }, { "name", slot.name.get() }, { "host", slot.host.get() },
                                { "mode", receives ? "receive" : "send" }, { "send", slot.sending != 0 } }));
        }
    const auto text = write (object ({ { "t", "sources" }, { "sources", list }, { "returning", returning }, { "n", asked.load() } }));
    Line to;
    {
        const juce::ScopedLock l (lock);
        if (text == lastSources || page == nullptr)
            return;
        lastSources = text;
        to = page;
    }
    to->send (text);
}

/** Call with the lock. */
void Companion::choose (juce::uint32 id, int number)
{
    if (! link)
        return;
    asked = number;
    if (auto* old = find (source); old != nullptr && source != id)
        old->sending = 0;
    source = 0;
    if (auto* slot = find (id); slot != nullptr && slot->mode == sendMode)
    {
        source = id;
        feed.start (*slot);     // nothing from before this moment
        slot->sending = 1;
    }
}

//==============================================================================
void Companion::heard (Line from, const juce::String& text)
{
    const auto m = juce::JSON::parse (text);
    const auto what = m["t"].toString();
    const auto answer = [&] (const juce::var& value) { from->send (write (object ({ { "re", m["id"] }, { "value", value } }))); };
    const auto countViews = [this]
    {
        int count;
        { const juce::ScopedLock l (lock); count = (int) views.size(); }
        say (object ({ { "t", "views" }, { "count", count } }));
    };
    bool isPage, isView;
    {
        const juce::ScopedLock l (lock);
        isPage = page == from;
        isView = std::find (views.begin(), views.end(), from) != views.end();
    }

    if (what == "role" && ! isPage && ! isView)
    {
        from->role = m["role"].toString();
        if (from->role == "main")
        {
            {
                const juce::ScopedLock l (lock);
                page = from;                       // the newest one has the plugins
                lastSources.clear();
                choose (0, 0);
            }
            pageHere = true;
            tellSources();
        }
        else
        {
            const juce::ScopedLock l (lock);
            views.push_back (from);
        }
        countViews();
        if (from->role != "main")
            from->send (write (object ({ { "t", "main" }, { "here", pageHere.load() } })));
        else
        {
            std::vector<Line> all;
            { const juce::ScopedLock l (lock); all = views; }
            for (auto& v : all)
                v->send (write (object ({ { "t", "main" }, { "here", true } })));
        }
        return;
    }
    if (what == "relay")
    {
        std::vector<Line> to;
        {
            const juce::ScopedLock l (lock);
            if (isPage) to = views;
            else if (isView && page != nullptr) to = { page };
        }
        for (auto& line : to)
            line->send (text);
        return;
    }
    if (what == "show" && (isPage || isView) && shell.window)
        return shell.window ("show");
    if (! isPage)
        return;     // the rest is for the window that holds the session

    if (what == "load")
    {
        const juce::ScopedLock l (lock);
        answer (settings["page"].isObject() ? settings["page"] : object ({}));
    }
    else if (what == "save")
    {
        if (m["all"].isObject())
        {
            { const juce::ScopedLock l (lock); settings.getDynamicObject()->setProperty ("page", m["all"]); }
            saveSettings();
        }
        answer (object ({}));
    }
    else if (what == "invited")
    {
        juce::String one;
        { const juce::ScopedLock l (lock); std::swap (one, invited); }
        answer (one);
    }
    else if (what == "send")
    {
        {
            const juce::ScopedLock l (lock);
            choose ((juce::uint32) (juce::int64) m["source"], m["n"]);
        }
        tellSources();
    }
    else if (what == "now")
    {
        const auto* people = m["people"].getArray();
        link->room.set (m["room"].toString());
        link->people = people != nullptr ? people->size() : 0;
        link->online = m["online"] ? 1 : 0;
        link->signedIn = m["signedIn"] ? 1 : 0;
        link->mic = m["mic"] ? 1 : 0;
        link->talking = m["talking"] ? 1 : 0;
        link->recording = m["record"] ? 1 : 0;
        link->music = m["music"] ? 1 : 0;
    }
    else if (what == "programs")
    {
        programs.want (m["on"]);
        programs.again();
    }
    else if (what == "program")
        programs.send (m);
    else if (what == "midi")
        midi.want (m["on"]);
    else if (what == "key" && shell.talkKey)
        shell.talkKey (m["key"].toString());
    else if (what == "window" && shell.window)
        shell.window (m["what"].toString());
    else if (what == "pickProject")
        pickProject (from, m["id"], m);
    else if (what == "projectSaved")
    {
        saved (m);
        answer (object ({}));
    }
    else if (what == "toRoot")
    {
        const auto wrong = Inbox::finish (m["send"].toString(), m["what"]);
        from->send (write (wrong.isEmpty() ? object ({ { "re", m["id"] }, { "value", object ({}) } }) : object ({ { "re", m["id"] }, { "error", wrong } })));
    }
    else if (what == "inRoot")
        answer (Inbox::look (m["sends"]));
    else if (what == "site")
        site.ask (m, [from, id = m["id"]] (const juce::var& value, const juce::String& wrong)
        {
            from->send (write (object ({ { "re", id }, { wrong.isNotEmpty() ? "error" : "value", wrong.isNotEmpty() ? juce::var (wrong) : value } })));
        });
    else if (what == "host")
        jobs.addJob ([this, from, id = m["id"], only = m["only"].toString()]
        {
            const auto got = host (only);
            from->send (write (object ({ { "re", id }, { got.isString() ? "error" : "value", got } })));
        });
    else if (! m["id"].isVoid())
        from->send (write (object ({ { "re", m["id"] }, { "error", "This Soul app is too old for that." } })));
}

void Companion::left (Line line)
{
    {
        const juce::ScopedLock l (lock);
        std::erase (views, line);
        if (page != line)
        {
            if (page != nullptr)
                page->send (write (object ({ { "t", "views" }, { "count", (int) views.size() } })));
            return;
        }
        page = nullptr;
        choose (0, 0);
        for (auto& v : views)
            v->send (write (object ({ { "t", "main" }, { "here", false } })));
    }
    pageHere = false;
    programs.want (false);
    midi.want (false);
    if (link)
    {
        link->online = link->signedIn = link->people = link->mic = link->talking = link->recording = link->music = 0;
        link->room.set ({});
    }
    if (shell.talkKey)
        shell.talkKey ({});
}

/** Everyone else's sound, on its way into the DAW. */
void Companion::gotSound (Line from, const char* data, size_t size)
{
    { const juce::ScopedLock l (lock); if (page != from) return; }
    if (size < 16 || data[0] != 2)
        return;
    const auto frames = juce::jmin ((size - 8) / 8, (size_t) 8192);
    for (auto& side : back)
        side.resize (frames);
    for (size_t i = 0; i < frames; ++i)
        for (size_t ch = 0; ch < 2; ++ch)
        {
            float v;
            std::memcpy (&v, data + 8 + (i * 2 + ch) * 4, 4);
            back[ch][i] = std::isfinite (v) ? juce::jlimit (-4.0f, 4.0f, v) : 0.0f;
        }
    // It says it comes in bigger pieces than it does, because it arrives less evenly than sound from another program.
    writeRing (link->back, back[0].data(), back[1].data(), (int) frames, 48000.0, 1920);
}

//==============================================================================
LocalServer::Answer Companion::request (const LocalServer::Request& r)
{
    if (r.method == "POST")
    {
        if (r.path == "to-root")
        {
            const auto wrong = Inbox::add (r.query["send"], r.query["name"], r.body);
            const auto text = write (wrong.isEmpty() ? object ({}) : object ({ { "error", wrong } }));
            return { wrong.isEmpty() ? 200 : 400, "application/json", juce::MemoryBlock (text.toRawUTF8(), text.getNumBytesAsUTF8()), {} };
        }
        return r.path == "in" ? takeIn (r) : LocalServer::Answer { 404, "text/plain", {}, {} };
    }
    if (r.path.startsWith ("out/"))
    {
        const juce::ScopedLock l (lock);
        const auto found = parcels.find (r.path.substring (4));
        return found == parcels.end() ? LocalServer::Answer { 404, "text/plain", {}, {} } : LocalServer::Answer { 200, "application/zip", {}, found->second.zip };
    }
    const auto name = r.path.isEmpty() ? juce::String ("index.html") : r.path;
    static const std::map<juce::String, const char*> kinds { { "html", "text/html; charset=utf-8" }, { "js", "text/javascript" }, { "css", "text/css" }, { "svg", "image/svg+xml" }, { "jpg", "image/jpeg" }, { "ttf", "font/ttf" } };
    for (int i = 0; i < SoulPages::namedResourceListSize; ++i)
        if (name == SoulPages::originalFilenames[i])
        {
            int size = 0;
            const auto* data = SoulPages::getNamedResource (SoulPages::namedResourceList[i], size);
            const auto kind = kinds.find (name.fromLastOccurrenceOf (".", false, false));
            return { 200, kind != kinds.end() ? kind->second : "application/octet-stream", juce::MemoryBlock (data, (size_t) size), {} };
        }
    return { 404, "text/plain", {}, {} };
}

//==============================================================================
void Companion::pickProject (Line from, int id, const juce::var& m)
{
    const auto project = m["project"].toString();
    const auto go = [this, from, id, project] (juce::File chosen)
    {
        jobs.addJob ([=, this]
        {
            const auto fail = [&] (const juce::String& why) { from->send (write (object ({ { "re", id }, { "error", why } }))); };
            if (chosen == juce::File())
                return fail ("cancelled");
            const auto ticket = juce::Uuid().toString();
            const auto zip = juce::File::createTempFile ("soul.zip");
            if (const auto wrong = packProject (chosen, zip); wrong.isNotEmpty())
            {
                zip.deleteFile();
                return fail (wrong);
            }
            const auto mark = juce::JSON::parse (chosen.getChildFile (kMark));
            {
                const juce::ScopedLock l (lock);
                for (auto& [old, parcel] : parcels)
                    parcel.zip.deleteFile();
                parcels.clear();
                parcels[ticket] = { zip, chosen };
            }
            from->send (write (object ({ { "re", id }, { "value", object ({ { "ticket", ticket }, { "name", findSong (chosen).getFileNameWithoutExtension() }, { "folder", chosen.getFullPathName() },
                { "parent", project.isNotEmpty() && mark["project"].toString() == project ? mark["revision"].toString() : juce::String() } }) } })));
        });
    };
    // A project that was shared or opened here before is still in the same place.
    juce::File known;
    if (project.isNotEmpty())
    {
        const juce::ScopedLock l (lock);
        const auto path = settings["projects"][juce::Identifier (project)].toString();
        if (juce::File::isAbsolutePath (path) && findSong (juce::File (path)) != juce::File())
            known = juce::File (path);
    }
    if (known != juce::File())
        go (known);
    else if (shell.chooseFolder)
        shell.chooseFolder (go);
    else
        go ({});
}

/** The server has it: the folder now holds that version. */
void Companion::saved (const juce::var& m)
{
    juce::File where;
    const auto project = m["project"].toString();
    if (! juce::Identifier::isValidIdentifier (project))
        return;
    {
        const juce::ScopedLock l (lock);
        const auto found = parcels.find (m["ticket"].toString());
        if (found == parcels.end())
            return;
        where = found->second.folder;
        found->second.zip.deleteFile();
        parcels.erase (found);
        settings["projects"].getDynamicObject()->setProperty (project, where.getFullPathName());
    }
    where.getChildFile (kMark).replaceWithText (write (object ({ { "project", project }, { "revision", m["revision"] }, { "number", m["number"] } })));
    saveSettings();
}

/** A version from the server, already fetched by the page. It never lands on top of anything. */
LocalServer::Answer Companion::takeIn (const LocalServer::Request& r)
{
    const auto reply = [] (int status, const juce::var& v) { const auto t = write (v); return LocalServer::Answer { status, "application/json", juce::MemoryBlock (t.toRawUTF8(), t.getNumBytesAsUTF8()), {} }; };
    const auto project = r.query["project"], revision = r.query["revision"];
    auto name = juce::File::createLegalFileName (r.query["name"]).removeCharacters ("%").trim().trimCharactersAtEnd (". ").substring (0, 80);
    if (! juce::Identifier::isValidIdentifier (project) || r.body == juce::File())
        return reply (400, object ({ { "error", "That didn't make sense." } }));
    if (name.isEmpty() || name.startsWithChar ('.'))
        name = "Project";
    projects.createDirectory();
    const auto target = projects.getNonexistentChildFile (name + " v" + juce::String (r.query["number"].getIntValue()), {}, true);
    if (const auto wrong = unpackProject (r.body, target); wrong.isNotEmpty())
        return reply (400, object ({ { "error", wrong } }));
    target.getChildFile (kMark).replaceWithText (write (object ({ { "project", project }, { "revision", revision }, { "number", r.query["number"].getIntValue() } })));
    {
        const juce::ScopedLock l (lock);
        settings["projects"].getDynamicObject()->setProperty (project, target.getFullPathName());
    }
    saveSettings();
    return reply (200, object ({ { "folder", target.getFullPathName() }, { "opened", shell.openInRoot && shell.openInRoot (findSong (target)) } }));
}

//==============================================================================
/** Runs the server on this computer. `only`: just if this address is one of this computer's own. Gives back what the page needs to know, or in words why it didn't work. */
juce::var Companion::host (const juce::String& only)
{
    const auto here = juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory();
   #if JUCE_MAC
    const auto ownNode = here.getSiblingFile ("Helpers/node"), parts = here.getSiblingFile ("Resources/server"), ownTunnel = here.getSiblingFile ("Helpers/cloudflared");
   #else
    const auto parts = here.getChildFile ("server"), ownNode = parts.getChildFile ("node.exe"), ownTunnel = parts.getChildFile ("cloudflared.exe");
   #endif
    const auto place = [] (const char* name, const juce::File& usual) { return juce::File (juce::SystemStats::getEnvironmentVariable (name, usual.getFullPathName())); };
    const auto node = place ("SOUL_NODE", ownNode), script = place ("SOUL_SERVER", parts.getChildFile ("soul-server.mjs")), pages = place ("SOUL_PAGES", parts.getChildFile ("pages")), tunnel = place ("SOUL_TUNNEL", ownTunnel);
    if (! node.existsAsFile() || ! script.existsAsFile())
        return "The server isn't installed with this copy of Soul.";
    juce::String address = "127.0.0.1";
    bool own = only.isEmpty() || only == "127.0.0.1" || only == "localhost";
    for (const auto& ip : juce::IPAddress::getAllAddresses (false))
    {
        const auto text = ip.toString();
        own = own || text == only;
        if (text.startsWith ("192.168.") || text.startsWith ("10.") || (text.startsWith ("172.") && juce::isPositiveAndBelow (text.substring (4).getIntValue() - 16, 16)))
            address = text;
    }
    if (! own)
        return object ({});
    const auto data = folder.getChildFile ("server"), key = data.getChildFile ("host.key");
    const auto answer = [&] { return object ({ { "url", "http://" + address + ":8787" }, { "local", "http://127.0.0.1:8787" }, { "key", tunnel.existsAsFile() ? key.loadFileAsString().trim() : juce::String() } }); };
    const juce::ScopedLock l (hosting);
    if (hosted.isRunning())
        return answer();
    key.deleteFile();
    juce::StringArray line { node.getFullPathName(), script.getFullPathName(), "--host=0.0.0.0", "--port=8787", "--client=" + (pages.isDirectory() ? pages.getFullPathName() : juce::String ("none")),
                             "--data=" + data.getFullPathName(), "--follow=" + juce::String (root::ProcessWatch::ownId()) };
    if (tunnel.existsAsFile())
        line.add ("--tunnel=" + tunnel.getFullPathName());
    // It ends by itself when this program does, however that happens.
    if (! hosted.start (line, 0))
        return "The server couldn't be started.";
    for (int tries = 0; tries < 100; ++tries)
    {
        juce::StreamingSocket knock;
        if (! hosted.isRunning())
            return "The server stopped right away. Is another program using port 8787?";
        if (knock.connect ("127.0.0.1", 8787, 250))
            return answer();
        juce::Thread::sleep (100);
    }
    return "The server didn't answer.";
}

//==============================================================================
void Companion::loadSettings()
{
    settings = juce::JSON::parse (readPrivately (folder.getChildFile ("settings.dat")));
    if (! settings.isObject())
        settings = object ({});
    if (! settings["projects"].isObject())
        settings.getDynamicObject()->setProperty ("projects", object ({}));
}

void Companion::saveSettings()
{
    const juce::ScopedLock saving (savingLock);
    juce::String text;
    { const juce::ScopedLock l (lock); text = write (settings); }
    writePrivately (folder.getChildFile ("settings.dat"), text);
}

} // namespace soul
