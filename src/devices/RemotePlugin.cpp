#include "RemotePlugin.h"
#include <execinfo.h>
#include <unistd.h>
#include <csignal>

namespace root
{

namespace
{

// What the two sides say to each other over the pipe. Sound goes through shared memory instead.
enum class Say : juce::uint8 { hello, setup, state, ask, show, hide, quit,        // to the plugin
                               reply, edited, moves, broken };                    // to Root

juce::MemoryBlock compose (Say what, const std::function<void (juce::MemoryOutputStream&)>& fill = {})
{
    juce::MemoryOutputStream stream;
    stream.writeByte ((char) what);
    if (fill)
        fill (stream);
    return stream.getMemoryBlock();
}

juce::String memoryName (const juce::String& id)    { return "root-plugin-" + id; }
juce::String askName (const juce::String& id)       { return "root-ask-" + id; }
juce::String answerName (const juce::String& id)    { return "root-answer-" + id; }
juce::String pipeName (const juce::String& id)      { return "root-pipe-" + id; }

FILE* tmpLog = stderr;
constexpr int kStuck = 10000, kLongestStart = 60000;

} // namespace

RemotePlugin::RemotePlugin (const juce::File& program, const juce::PluginDescription& description, double rate, bool offline)
    : InterprocessConnection (false, 0x52504c47), name (description.name), isOffline (offline)
{
    const auto id = juce::String::toHexString (juce::Random::getSystemRandom().nextInt64());
    memory   = SharedMemory::create (memoryName (id), sizeof (PluginExchange), true);
    toPlugin = SharedSignal::create (askName (id));
    toRoot   = SharedSignal::create (answerName (id));
    started  = juce::Time::getMillisecondCounter();
    if (memory != nullptr && toPlugin != nullptr && toRoot != nullptr && createPipe (pipeName (id), -1, true))
    {
        exchange = new (memory->data()) PluginExchange();
        const auto details = description.createXml()->toString (juce::XmlElement::TextFormat().singleLine());
        send (compose (Say::setup, [&] (auto& s) { s.writeString (details); s.writeDouble (rate); s.writeBool (offline); }));
        const juce::ScopedLock l (processLock);
        if (! process.start ({ program.getFullPathName(), PluginHostProcess::kArgument, id, juce::String (ProcessWatch::ownId()) }, 0))
            exchange = nullptr;
    }
    if (exchange == nullptr)
    {
        stopWith (name + " couldn't be started.");
        return;
    }
    while (isOffline && ! exchange->ready && ! failed)
    {
        juce::Thread::sleep (2);
        watch();
    }
}

RemotePlugin::~RemotePlugin()
{
    if (exchange != nullptr)
    {
        exchange->closing = true;   // its process takes care of the rest, and ends within a few seconds whatever the plugin does
        toPlugin->set();
    }
    disconnect();
}

bool RemotePlugin::isRunning()
{
    const juce::ScopedLock l (processLock);
    return process.isRunning();
}

void RemotePlugin::stopWith (const juce::String& what)
{
    problem = what;
    (exchange != nullptr && exchange->ready ? crashed : failed) = true;
    const juce::ScopedLock l (processLock);
    if (exchange != nullptr && process.isRunning())
        process.kill();
}

/** Looks after the plugin's process, from the message thread. */
void RemotePlugin::watch()
{
    if (crashed || failed)
        return;
    const auto now = juce::Time::getMillisecondCounter();
    {
        const juce::ScopedLock l (lock);
        if (openError.isNotEmpty())
            return stopWith (name + " couldn't be opened. " + openError);
    }
    if (! isRunning())
        return stopWith (exchange->ready ? name + " stopped working. The song carries on without it. Restart it to get it back with the settings it had."
                                         : name + " stopped working while it was being opened.");
    if (! exchange->ready)
    {
        if (now - started > kLongestStart)
            stopWith (name + " took too long to open.");
        return;
    }
    const auto asked = exchange->asked.load();
    if (asked == exchange->answered && exchange->statesSent == exchange->statesSet)
        stuckSince = 0;
    else if (stuckSince == 0 || stuckAt != asked)
    {
        stuckSince = juce::jmax<juce::uint32> (1, now);
        stuckAt = asked;
    }
    else if (now - stuckSince > kStuck)
        stopWith (name + " stopped answering. The song carries on without it. Restart it to get it back with the settings it had.");
}

juce::String RemotePlugin::takeProblem()
{
    watch();
    return std::exchange (problem, {});
}

void RemotePlugin::send (const juce::MemoryBlock& message)
{
    const juce::ScopedLock l (lock);
    if (connected)
        sendMessage (message);
    else
        waiting.push_back (message);
}

/** On a thread of its own. */
void RemotePlugin::messageReceived (const juce::MemoryBlock& message)
{
    juce::MemoryInputStream stream (message, false);
    const auto what = (Say) stream.readByte();
    const juce::ScopedLock l (lock);
    if (what == Say::hello)
    {
        connected = true;
        for (const auto& one : std::exchange (waiting, {}))
            sendMessage (one);
    }
    else if (what == Say::reply)
    {
        replies = stream.readInt();
        known = stream.readString();
        replied.signal();
    }
    else if (what == Say::edited)
    {
        known = stream.readString();
        edited = true;
    }
    else if (what == Say::moves)
    {
        for (int count = stream.readInt(); --count >= 0 && moves.size() < 4096;)
        {
            const auto kind = (Move::Kind) stream.readByte();
            const int index = stream.readInt();
            moves.push_back ({ kind, index, stream.readFloat() });
        }
    }
    else if (what == Say::broken)
        openError = stream.readString();
}

/** Asks for its settings and waits for the answer, and so for everything that was said before. */
bool RemotePlugin::ask (int milliseconds)
{
    int number = 0;
    {
        const juce::ScopedLock l (lock);
        if (asks != replies)
            return false;   // it's still busy with the last one
        number = ++asks;
        replied.reset();
    }
    send (compose (Say::ask, [&] (auto& s) { s.writeInt (number); }));
    const auto began = juce::Time::getMillisecondCounter();
    while (juce::Time::getMillisecondCounter() - began < (juce::uint32) milliseconds)
    {
        if (replied.wait (50))
        {
            const juce::ScopedLock l (lock);
            if (replies == number)
                return true;
        }
        if (! isRunning())
            break;
    }
    return false;
}

juce::String RemotePlugin::getState()
{
    if (isReady() && ! crashed)
        ask (2000);
    const juce::ScopedLock l (lock);
    return known;
}

void RemotePlugin::setState (const juce::String& state)
{
    if (exchange == nullptr || crashed || failed)
        return;
    {
        const juce::ScopedLock l (lock);
        if (state == known)
            return;
        known = state;
        moves.clear();
        edited = false;
    }
    ++exchange->statesSent;
    send (compose (Say::state, [&] (auto& s) { s.writeString (state); }));
    while (isOffline && exchange->statesSent != exchange->statesSet && ! crashed && ! failed)
    {
        juce::Thread::sleep (1);
        watch();
    }
}

bool RemotePlugin::takeEdited()
{
    const juce::ScopedLock l (lock);
    return std::exchange (edited, false);
}

std::vector<HostedPlugin::Move> RemotePlugin::takeMoves()
{
    const juce::ScopedLock l (lock);
    return std::exchange (moves, {});
}

void RemotePlugin::showWindow (const juce::String& title)    { send (compose (Say::show, [&] (auto& s) { s.writeString (title); })); }
void RemotePlugin::hideWindow()                              { send (compose (Say::hide)); }

//==============================================================================
void RemotePlugin::automate (int index, float value) noexcept
{
    for (int i = 0; i < numPending; ++i)
        if (pending[(size_t) i].first == index)
        {
            pending[(size_t) i].second = value;
            return;
        }
    if (numPending < (int) pending.size())
        pending[(size_t) numPending++] = { index, value };
}

void RemotePlugin::processWhole (float* left, float* right, int numSamples, const NoteBuffer& notes, const PlayContext& context) noexcept
{
    if (exchange == nullptr || crashed || failed)
        return;
    auto& x = *exchange;
    if (! x.ready || x.asked != x.answered || x.statesSent != x.statesSet)
    {
        lostNotes = lostNotes || notes.count > 0;
        return;   // busy or late: the sound goes by without it
    }

    std::copy_n (left, numSamples, x.sound[0]);
    std::copy_n (right, numSamples, x.sound[1]);
    x.hasKey = context.keyL != nullptr;
    if (x.hasKey)
    {
        std::copy_n (context.keyL, numSamples, x.key[0]);
        std::copy_n (context.keyR, numSamples, x.key[1]);
    }
    x.numSamples = numSamples;
    x.reset = resetWanted.exchange (false);
    x.rate = context.rate;
    x.bpm = context.bpm;
    x.beat = context.beat;
    x.playing = context.playing;
    x.beatsPerBar = context.beatsPerBar;
    x.beatUnit = context.beatUnit;
    x.numMoves = numPending;
    for (int i = 0; i < numPending; ++i)
        x.moves[i] = { pending[(size_t) i].first, pending[(size_t) i].second };
    numPending = 0;
    x.notes.count = 0;
    if (std::exchange (lostNotes, false))
        x.notes.add ({ 0, -1, 0.0f });   // it missed something, perhaps the end of a note
    for (int i = 0; i < notes.count; ++i)
        x.notes.add (notes.events[(size_t) i]);

    const auto number = x.asked.load() + 1;
    x.asked = number;
    toPlugin->set();

    if (isOffline)
        while (x.answered != number)
        {
            if (! toRoot->wait (200.0) && x.answered != number && ! isRunning())
                return;
        }
    else
    {
        // At most half the time there is for the block. After that the plugin is late, and nobody waits for it again until it's done.
        const double allowed = numSamples * 500.0 / context.rate + patience;
        const auto end = juce::Time::getMillisecondCounterHiRes() + allowed;
        while (x.answered != number)
        {
            const double left_ = end - juce::Time::getMillisecondCounterHiRes();
            if (left_ <= 0.0)
                return;
            toRoot->wait (left_);
        }
    }
    std::copy_n (x.sound[0], numSamples, left);
    std::copy_n (x.sound[1], numSamples, right);
}

//==============================================================================
struct PluginHostProcess::Host : private juce::InterprocessConnection,
                                 private juce::Timer,
                                 private juce::Thread
{
    class Window : public juce::DocumentWindow
    {
    public:
        Window (Host& h, juce::AudioPluginInstance& instance, const juce::String& title, std::optional<juce::Point<int>> place)
            : DocumentWindow (title, juce::Colours::black, closeButton | minimiseButton), owner (h)
        {
            setUsingNativeTitleBar (true);
            std::unique_ptr<juce::AudioProcessorEditor> editor (instance.createEditorAndMakeActive());
            if (editor == nullptr)
                editor = std::make_unique<juce::GenericAudioProcessorEditor> (instance);
            setResizable (editor->isResizable(), false);
            setContentOwned (editor.release(), true);
            if (place.has_value())
                setTopLeftPosition (*place);
            else
                centreWithSize (getWidth(), getHeight());
            setVisible (true);
            setAlwaysOnTop (true);
            if (onWindow)
                onWindow (*this);
            toFront (true);
        }
        ~Window() override                    { clearContentComponent(); }
        void closeButtonPressed() override    { juce::MessageManager::callAsync ([this] { owner.closeWindow(); }); }

    private:
        Host& owner;
    };

    explicit Host (const juce::StringArray& arguments)
        : InterprocessConnection (false, 0x52504c47), Thread ("Root plugin watch")
    {
        const int at = arguments.indexOf (kArgument);
        const auto id = arguments[at + 1];
        root = std::make_unique<ProcessWatch> (arguments[at + 2].getIntValue());
        memory  = SharedMemory::open (memoryName (id), sizeof (PluginExchange));
        fromRoot = SharedSignal::open (askName (id));
        toRoot   = SharedSignal::open (answerName (id));
        if (id.isEmpty() || memory == nullptr || fromRoot == nullptr || toRoot == nullptr)
        {
            FILE* f = fopen (("/tmp/host-" + juce::String (juce::Time::getHighResolutionTicks()) + ".log").toRawUTF8(), "w");
            fprintf (f, "null id=%s mem=%d a=%d b=%d errno=%d size=%d\n", id.toRawUTF8(), memory != nullptr, fromRoot != nullptr, toRoot != nullptr, errno, (int) sizeof (PluginExchange));
            fclose (f);
        }
        if (id.isEmpty() || memory == nullptr || fromRoot == nullptr || toRoot == nullptr || ! connectToPipe (pipeName (id), -1))
            juce::Process::terminate();
        if (true) { FILE* f = fopen (("/tmp/host-" + juce::String (juce::Time::getHighResolutionTicks()) + ".log").toRawUTF8(), "w"); setvbuf (f, nullptr, _IONBF, 0); tmpLog = f; }
        atexit ([] { fprintf (tmpLog, "exit\n"); void* all[64]; backtrace_symbols_fd (all, backtrace (all, 64), fileno (tmpLog)); });
        for (const int crash : { SIGSEGV, SIGBUS, SIGILL, SIGABRT, SIGFPE, SIGTRAP, SIGPIPE, SIGTERM })
            std::signal (crash, [] (int which) { fprintf (tmpLog, "signal %d\n", which); void* all[64]; backtrace_symbols_fd (all, backtrace (all, 64), fileno (tmpLog)); _exit (1); });
        fprintf (tmpLog, "opened id=%s mem=%d a=%d b=%d\n", id.toRawUTF8(), memory != nullptr, fromRoot != nullptr, toRoot != nullptr);
        exchange = static_cast<PluginExchange*> (memory->data());
        juce::addDefaultFormatsToManager (formats);
        startThread();
        fprintf (tmpLog, "said hello %d\n", (int) sendMessage (compose (Say::hello)));
    }

    ~Host() override
    {
        stopTimer();
        sound.signalThreadShouldExit();
        fromRoot->set();
        sound.stopThread (1000);
        window.reset();
        plugin.reset();
        stopThread (1000);
        disconnect();
    }

    void connectionMade() override {}
    void connectionLost() override { fprintf (tmpLog, "connection lost\n"); }
    void messageReceived (const juce::MemoryBlock& message) override
    {
        fprintf (tmpLog, "received %d\n", (int) message.getSize());
        juce::MessageManager::callAsync ([this, message] { handle (message); });
    }

    void handle (const juce::MemoryBlock& message)
    {
        juce::MemoryInputStream stream (message, false);
        const auto what = (Say) stream.readByte();
        fprintf (tmpLog, "message %d\n", (int) what);
        if (what == Say::setup)
        {
            juce::PluginDescription description;
            const auto xml = juce::parseXML (stream.readString());
            const double rate = stream.readDouble();
            const bool offline = stream.readBool();
            juce::String error;
            if (xml != nullptr && description.loadFromXml (*xml))
                plugin = PluginProcessor::open (formats, description, rate, offline, error);
            if (plugin == nullptr)
            {
                sendMessage (compose (Say::broken, [&] (auto& s) { s.writeString (error.isNotEmpty() ? error : juce::String ("The plugin didn't say why.")); }));
                return;
            }
            exchange->latency = plugin->latency();
            sound.context.rate = rate;
            if (! sound.startRealtimeThread (juce::Thread::RealtimeOptions{}.withPriority (9).withApproximateAudioProcessingTime (128, rate)))
                sound.startThread (juce::Thread::Priority::highest);
            fprintf (tmpLog, "ready\n");
            exchange->ready = true;
            startTimerHz (30);
        }
        else if (what == Say::state)
        {
            const auto state = stream.readString();
            if (plugin != nullptr)
            {
                plugin->setState (state);
                exchange->latency = plugin->latency();
            }
            ++exchange->statesSet;
        }
        else if (what == Say::ask)
        {
            const int number = stream.readInt();
            const auto state = plugin != nullptr ? plugin->getState() : juce::String();
            sendMessage (compose (Say::reply, [&] (auto& s) { s.writeInt (number); s.writeString (state); }));
        }
        else if (what == Say::show && plugin != nullptr)
        {
            if (window == nullptr)
                window = std::make_unique<Window> (*this, *plugin->getInstance(), stream.readString(), place);
            else
                window->toFront (true);
        }
        else if (what == Say::hide)
            closeWindow();
    }

    void closeWindow()
    {
        if (window != nullptr)
            place = window->getPosition();
        window.reset();
    }

    void timerCallback() override
    {
        exchange->latency = plugin->latency();
        if (const auto moves = plugin->takeMoves(); ! moves.empty())
            sendMessage (compose (Say::moves, [&] (auto& s)
            {
                s.writeInt ((int) moves.size());
                for (const auto& move : moves)
                {
                    s.writeByte ((char) move.kind);
                    s.writeInt (move.index);
                    s.writeFloat (move.value);
                }
            }));
        if (plugin->takeEdited())
            sendMessage (compose (Say::edited, [&] (auto& s) { s.writeString (plugin->getState()); }));
        // Above Root's own window, but not above other programs.
        if (const bool inFront = exchange->rootInFront || juce::Process::isForegroundProcess(); window != nullptr && window->isAlwaysOnTop() != inFront)
            window->setAlwaysOnTop (inFront);
    }

    /** Ends this process once Root has let go of it or is gone, even if the plugin hangs. */
    void run() override
    {
        while (! exchange->closing && root->isRunning())
        {
            wait (200);
            if (threadShouldExit())
                return;
        }
        fprintf (tmpLog, "ends: closing %d root %d\n", (int) exchange->closing, (int) root->isRunning());
        juce::MessageManager::callAsync ([this]
        {
            stopTimer();
            window.reset();
            sound.signalThreadShouldExit();
            fromRoot->set();
            if (sound.stopThread (1000))
                plugin.reset();
            juce::Process::terminate();
        });
        juce::Thread::sleep (3000);
        juce::Process::terminate();
    }

    struct Sound : public juce::Thread
    {
        explicit Sound (Host& h) : Thread ("Root plugin sound"), host (h) {}

        void run() override
        {
            auto& x = *host.exchange;
            juce::ScopedNoDenormals noDenormals;
            while (! threadShouldExit())
            {
                host.fromRoot->wait (200.0);
                const auto asked = x.asked.load();
                if (asked == x.answered || threadShouldExit())
                    continue;
                if (x.reset)
                    host.plugin->reset();
                for (int i = 0; i < x.numMoves; ++i)
                    host.plugin->automate (x.moves[i].knob, x.moves[i].value);
                context.rate = x.rate;
                context.bpm = x.bpm;
                context.beat = x.beat;
                context.playing = x.playing;
                context.beatsPerBar = x.beatsPerBar;
                context.beatUnit = x.beatUnit;
                context.keyL = x.hasKey ? x.key[0] : nullptr;
                context.keyR = x.hasKey ? x.key[1] : nullptr;
                host.plugin->processWhole (x.sound[0], x.sound[1], x.numSamples, x.notes, context);
                x.answered = asked;
                host.toRoot->set();
            }
        }

        Host& host;
        PlayContext context;
    };

    juce::AudioPluginFormatManager formats;
    std::unique_ptr<ProcessWatch> root;
    std::unique_ptr<SharedMemory> memory;
    std::unique_ptr<SharedSignal> fromRoot, toRoot;
    PluginExchange* exchange = nullptr;
    std::unique_ptr<PluginProcessor> plugin;
    std::unique_ptr<Window> window;
    std::optional<juce::Point<int>> place;
    Sound sound { *this };
};

PluginHostProcess::PluginHostProcess (const juce::StringArray& arguments) : host (std::make_unique<Host> (arguments)) {}
PluginHostProcess::~PluginHostProcess() = default;

} // namespace root
