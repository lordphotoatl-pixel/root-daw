#include "Remote.h"
#include "devices/SharedMemory.h"
#include <random>

#if ! JUCE_WINDOWS
 #include <csignal>
 #include <fcntl.h>
 #include <unistd.h>
#endif

namespace root
{

static std::string toLine (const juce::var& message)
{
    return (juce::JSON::toString (message, juce::JSON::FormatOptions {}.withSpacing (juce::JSON::Spacing::none).withMaxDecimalPlaces (4)) + "\n").toStdString();
}

/** Takes as long whichever letter is wrong. */
static bool isSame (const juce::String& a, const juce::String& b)
{
    int different = a.length() ^ b.length();
    for (int i = 0; i < juce::jmin (a.length(), b.length()); ++i)
        different |= (int) (a[i] ^ b[i]);
    return different == 0;
}

Remote::Remote (const juce::File& f, std::function<void (const juce::var&, const Answer&)> callback)
    : Thread ("Root remote"), file (f), onLine (std::move (callback))
{
}

Remote::~Remote()
{
    signalThreadShouldExit();
    // Only this one's: another Root may have written its own by now.
    if (listening && juce::JSON::parse (file)["token"].toString() == token)
        file.deleteFile();
    listener.close();
    {
        const juce::ScopedLock sl (lock);
        for (auto& client : clients)
            client->socket->close();
    }
    stopThread (4000);
    masterReference.clear();
}

juce::File Remote::getUsualFile()
{
    auto folder = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory);
   #if JUCE_MAC
    folder = folder.getChildFile ("Application Support");
   #endif
    return folder.getChildFile ("Shenaniganz").getChildFile ("Root").getChildFile ("remote.json");
}

bool Remote::start()
{
   #if ! JUCE_WINDOWS
    signal (SIGPIPE, SIG_IGN);       // or a program that leaves while it's being told something takes Root along
   #endif
    self = this;
    std::random_device secret;           // the system's own, which can't be guessed from the time
    token.clear();
    for (int i = 0; i < 4; ++i)
        token += juce::String::toHexString ((juce::int64) (0x100000000ull | (secret() & 0xffffffffu))).getLastCharacters (8);
    if (! listener.createListener (0, "127.0.0.1") || listener.getBoundPort() <= 0 || ! writeFile())
    {
        listener.close();
        return false;
    }
    listening = true;
    return startThread();
}

bool Remote::writeFile()
{
    if (file.getParentDirectory().createDirectory().failed())
        return false;
    auto* about = new juce::DynamicObject();
    const juce::var all (about);
    about->setProperty ("v", kVersion);
    about->setProperty ("port", listener.getBoundPort());
    about->setProperty ("token", token);
    about->setProperty ("pid", ProcessWatch::ownId());
    const auto text = toLine (all);
    const auto fresh = file.getSiblingFile (file.getFileName() + ".new");
    fresh.deleteFile();
   #if JUCE_WINDOWS
    // Everything in a person's AppData folder is for them alone.
    if (! fresh.replaceWithData (text.data(), text.size()))
        return false;
   #else
    const int handle = ::open (fresh.getFullPathName().toRawUTF8(), O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (handle < 0)
        return false;
    const bool done = ::write (handle, text.data(), text.size()) == (ssize_t) text.size();
    ::close (handle);
    if (! done)
        return false;
   #endif
    return fresh.moveFileTo (file);
}

//==============================================================================
void Remote::sendState (const juce::var& message)
{
    auto line = toLine (message);
    const juce::ScopedLock sl (lock);
    if (line == lastState)
        return;
    lastState = std::move (line);
    for (auto& client : clients)
        if (client->known)
            client->state = lastState;
}

void Remote::sendLevels (const juce::var& message)
{
    const auto line = toLine (message);
    const juce::ScopedLock sl (lock);
    for (auto& client : clients)
        if (client->known)
            client->levels = line;
}

void Remote::answer (int id, const juce::var& message)
{
    const juce::ScopedLock sl (lock);
    for (auto& client : clients)
        if (client->id == id && client->answers.size() < 16)
            client->answers.push_back (toLine (message));
}

//==============================================================================
void Remote::run()
{
    while (! threadShouldExit())
    {
        // Listening is also what sets the pace.
        if (listener.waitUntilReady (true, 15) > 0)
            accept();
        else if (! listener.isConnected())
            return;
        for (auto& client : clients)
        {
            read (*client);
            write (*client);
        }
        const juce::ScopedLock sl (lock);
        std::erase_if (clients, [] (const auto& client) { return client->gone; });
        numClients = (int) std::count_if (clients.begin(), clients.end(), [] (const auto& client) { return client->known; });
    }
}

void Remote::accept()
{
    std::unique_ptr<juce::StreamingSocket> socket (listener.waitForNextConnection());
    if (socket == nullptr || (int) clients.size() >= kMostClients || ! socket->isLocal())
        return;
    auto client = std::make_unique<Client>();
    client->socket = std::move (socket);
    client->since = juce::Time::getMillisecondCounter();
    client->id = ++lastId;
    const juce::ScopedLock sl (lock);
    clients.push_back (std::move (client));
}

void Remote::read (Client& client)
{
    char block[4096];
    for (int times = 0; times < 32 && ! client.gone; ++times)
    {
        const int ready = client.socket->waitUntilReady (true, 0);
        if (ready == 0)
            break;
        const int size = ready < 0 ? -1 : client.socket->read (block, sizeof (block), false);
        if (size <= 0)
        {
            client.gone = true;
            return;
        }
        client.received.append (block, (size_t) size);
        for (size_t end; ! client.gone && (end = client.received.find ('\n')) != std::string::npos;)
        {
            const auto line = client.received.substr (0, end);
            client.received.erase (0, end + 1);
            if (line.size() > (client.known ? kLongestLine : kLongestHello))
                client.gone = true;
            else
                heard (client, line);
        }
        if (client.received.size() > (client.known ? kLongestLine : kLongestHello))
            client.gone = true;
    }
    if (! client.known && juce::Time::getMillisecondCounter() - client.since > 3000)
        client.gone = true;
}

void Remote::heard (Client& client, const std::string& text)
{
    if (! juce::CharPointer_UTF8::isValidString (text.data(), (int) text.size()))
    {
        client.gone = true;
        return;
    }
    juce::var line;
    if (juce::JSON::parse (juce::String::fromUTF8 (text.data(), (int) text.size()), line).failed() || ! line.isObject())
    {
        client.gone = ! client.known;        // one that's been let in may make a mistake
        return;
    }
    if (! client.known)
    {
        if (! line["hello"].isString() || (int) line["v"] != kVersion || ! isSame (line["token"].toString(), token))
        {
            client.gone = true;
            return;
        }
        const juce::ScopedLock sl (lock);
        client.known = true;
        client.state = lastState;
        return;
    }
    juce::MessageManager::callAsync ([safe = self, line, id = client.id]
    {
        if (safe != nullptr)
            safe->onLine (line, [safe, id] (const juce::var& message)
            {
                if (safe != nullptr)
                    safe->answer (id, message);
            });
    });
}

void Remote::write (Client& client)
{
    std::string out;
    {
        const juce::ScopedLock sl (lock);
        if (client.gone || ! client.known || (client.answers.empty() && client.state.empty() && client.levels.empty()) || client.socket->waitUntilReady (false, 0) <= 0)
            return;
        for (const auto& each : client.answers)
            out += each;
        out += client.state + client.levels;
        client.answers.clear();
        client.state.clear();
        client.levels.clear();
    }
    for (size_t at = 0; at < out.size();)
    {
        const int sent = client.socket->write (out.data() + at, (int) (out.size() - at));
        if (sent <= 0)
        {
            client.gone = true;
            return;
        }
        at += (size_t) sent;
    }
}

} // namespace root
