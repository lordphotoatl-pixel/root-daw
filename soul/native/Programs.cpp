#include "Programs.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
#else
 #include <csignal>
#endif

namespace soul
{

static juce::var message (std::initializer_list<std::pair<const char*, juce::var>> values)
{
    auto* o = new juce::DynamicObject();
    o->setProperty ("t", "programs");
    for (const auto& [name, value] : values)
        o->setProperty (name, value);
    return o;
}

static constexpr int kLongest = 65536;

juce::File Programs::getNote()
{
    const auto other = juce::SystemStats::getEnvironmentVariable ("SOUL_ROOT_NOTE", {});
    if (other.isNotEmpty())
        return juce::File (other);
    auto place = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory);
   #if JUCE_MAC
    place = place.getChildFile ("Application Support");
   #endif
    return place.getChildFile ("Shenaniganz").getChildFile ("Root").getChildFile ("remote.json");
}

Programs::Programs (std::function<void (const juce::var&)> t) : juce::Thread ("Soul programs"), tell (std::move (t)) {}
Programs::~Programs()               { stopThread (2000); }

void Programs::want (bool on)
{
    if (wanted.exchange (on) != on)
        notify();
}

void Programs::send (const juce::var& m)
{
    static const juce::StringArray known { "play", "stop", "record", "tempo", "track.volume", "track.mute", "track.solo", "track.arm", "track.select", "echo.record", "echo.stop",
        "echo.undoTake", "echo.monitor", "echo.tune", "echo.space", "kiln.on", "kiln.amount", "stomp.on", "stomp.gain", "show" };
    const auto name = m["do"].toString();
    if (! known.contains (name))
        return;
   #if JUCE_WINDOWS
    if (name == "show")
        AllowSetForegroundWindow ((DWORD) process.load());      // or Windows keeps Root's window behind this one
   #endif
    auto* o = new juce::DynamicObject();
    o->setProperty ("do", name);
    for (const auto* key : { "id", "value" })
        if (const auto& v = m[key]; v.isString() || v.isInt() || v.isInt64() || v.isDouble() || v.isBool())
            o->setProperty (key, v);
    const auto line = juce::JSON::toString (juce::var (o), true);
    if (line.length() > 1000)
        return;
    const juce::ScopedLock l (lock);
    if (waiting.size() < 200)
        waiting.add (line);
}

void Programs::closed()
{
    last = juce::var();
    { const juce::ScopedLock l (lock); waiting.clear(); }
    if (isOpen || ! isSaid || fresh.exchange (false))
        tell (message ({ { "open", false } }));
    isOpen = false;
    isSaid = true;
}

void Programs::run()
{
   #if ! JUCE_WINDOWS
    // Root may close while something is on its way there. That's an error to see here, not a reason to end.
    sigset_t quiet;
    sigemptyset (&quiet);
    sigaddset (&quiet, SIGPIPE);
    pthread_sigmask (SIG_BLOCK, &quiet, nullptr);
   #endif
    while (! threadShouldExit())
    {
        if (wanted)
        {
            const auto note = juce::JSON::parse (getNote());
            const int port = note["port"];
            const auto token = note["token"].toString();
            if (! ((int) note["v"] == 1 && port > 0 && port < 65536 && token.length() >= 16 && token.length() <= 128 && (process = (int) note["pid"], talk (port, token))))
                closed();
        }
        wait (wanted ? 1200 : 5000);
    }
}

/** Stays until the line ends. False if it never got anywhere. */
bool Programs::talk (int port, const juce::String& token)
{
    juce::StreamingSocket socket;
    if (! socket.connect ("127.0.0.1", port, 700))
        return false;
    const auto put = [&socket] (const juce::String& line)
    {
        const auto text = line + "\n";
        const int size = (int) text.getNumBytesAsUTF8();
        return socket.write (text.toRawUTF8(), size) == size;
    };
    auto* hello = new juce::DynamicObject();
    hello->setProperty ("hello", "soul");
    hello->setProperty ("v", 1);
    hello->setProperty ("token", token);
    if (! put (juce::JSON::toString (juce::var (hello), true)))
        return false;
    std::string text;
    std::vector<char> piece (16384);
    bool heard = false;
    const auto began = juce::Time::getMillisecondCounter();
    while (! threadShouldExit() && wanted)
    {
        juce::StringArray going;
        { const juce::ScopedLock l (lock); going.swapWith (waiting); }
        for (const auto& line : going)
            if (! put (line))
                return closed(), true;
        if (fresh.exchange (false) && isOpen)
            tell (message ({ { "open", true }, { "state", last } }));
        const int ready = socket.waitUntilReady (true, 12);
        if (ready < 0)
            break;
        if (ready == 0)
        {
            if (! heard && juce::Time::getMillisecondCounter() - began > 4000)
                break;                                          // something else has that port now
            continue;
        }
        const int got = socket.read (piece.data(), (int) piece.size(), false);
        if (got <= 0)
            break;
        text.append (piece.data(), (size_t) got);
        for (size_t end; (end = text.find ('\n')) != std::string::npos; text.erase (0, end + 1))
        {
            const auto m = juce::JSON::parse (juce::String::fromUTF8 (text.data(), (int) end));
            if (m["state"].isObject())
            {
                heard = isOpen = isSaid = true;
                last = m["state"];
                tell (message ({ { "open", true }, { "state", last } }));
            }
            else if (isOpen && m["levels"].isObject())
                tell (message ({ { "open", true }, { "levels", m["levels"] } }));
            else if (isOpen && m["error"].isString())
                tell (message ({ { "open", true }, { "error", m["error"].toString().substring (0, 200) }, { "did", m["do"].toString().substring (0, 40) } }));
        }
        if (text.size() > (size_t) kLongest)
            break;
    }
    closed();
    return true;
}

} // namespace soul
