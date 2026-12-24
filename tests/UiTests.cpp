#include "Testing.h"
#include "Hand.h"
#include "devices/Plugins.h"
#include "engine/Presets.h"
#include "ui/Controls.h"
#include "ui/Dialogs.h"
#include "ui/RootWindow.h"
#include <typeinfo>
#if ! JUCE_WINDOWS
 #include <cxxabi.h>
#endif

/*  Root itself, with every window it has, used by a real mouse and keyboard. "RootTests ui" runs all of it. Each part can
    run by itself: "RootTests ui kiln". ROOT_UI_REPORT names a file for everything that was pressed and what came of it. */

namespace root
{

/** What the tests may know about the main view that nothing else needs to. */
struct UiProbe
{
    static Session& session (MainView& v)            { return v.session; }
    static Engine& engine (MainView& v)              { return v.engine; }
    static ViewState& state (MainView& v)            { return v.view; }
    static Context& context (MainView& v)            { return v.context; }
    static Fleet& fleet (MainView& v)                { return v.fleet; }
    static SongPage& song (MainView& v)              { return v.song; }
    static Launcher& launcher (MainView& v)          { return v.launcher; }
    static Page& page (MainView& v, App app)         { return *v.pages[(size_t) app]; }
    static ProgramWindow* apart (MainView& v, App a) { return v.apart[(size_t) a].get(); }
    static void show (MainView& v, App a)            { v.showApp (a); }
    static void takeOut (MainView& v, App a)         { v.takeOut (a); }
    static void takeAllOut (MainView& v)             { v.takeAllOut(); }
    static void putAllBack (MainView& v)             { v.putAllBack(); }
    static void settings (MainView& v, int page)     { v.showSettings (page); }
    static void exportDialog (MainView& v)           { v.chooseExport(); }
    static void projectMenu (MainView& v)            { v.showProjectMenu(); }
    static bool exporting (MainView& v)              { return v.exportPanel != nullptr; }
    static void showSide (MainView& v)               { if (! v.sideShown) { v.sideShown = true; v.resized(); } }
    static juce::String message (MainView& v)        { return v.message.isVisible() ? v.message.getText() : juce::String(); }
    static void hideMessage (MainView& v)            { v.message.setVisible (false); }
    static void typed (MainView& v)                  { v.typist.releaseAll(); v.octaves.clear(); v.shownInstrument = 0; v.endNudge(); for (auto* view : views (v)) view->controls.clear(); }
    static std::vector<GlassView*> views (MainView& v)
    {
        std::vector<GlassView*> all { &v };
        for (auto& its : v.apart)
            if (its != nullptr)
                all.push_back (its->program);
        return all;
    }
    static void clicked (MainView& v, juce::Component* c)    { v.clicked = c; }
};

namespace
{

//==============================================================================
/** An interface with eight inputs and outputs that isn't there. The inputs carry a voice that goes up and down a scale. */
class PretendDevice : public juce::AudioIODevice, private juce::Thread
{
public:
    explicit PretendDevice (const juce::String& deviceName) : AudioIODevice (deviceName, "Pretend"), Thread ("Pretend audio") {}
    ~PretendDevice() override    { close(); }

    static juce::StringArray names (const juce::String& what)
    {
        juce::StringArray all;
        for (int i = 1; i <= 8; ++i)
            all.add (what + " " + juce::String (i));
        return all;
    }
    juce::StringArray getOutputChannelNames() override       { return names ("Output"); }
    juce::StringArray getInputChannelNames() override        { return names ("Input"); }
    juce::Array<double> getAvailableSampleRates() override   { return { 44100.0, 48000.0, 96000.0 }; }
    juce::Array<int> getAvailableBufferSizes() override      { return { 128, 256, 480, 512, 1024 }; }
    int getDefaultBufferSize() override                      { return 480; }
    juce::String open (const juce::BigInteger& ins, const juce::BigInteger& outs, double wantedRate, int wantedSize) override
    {
        close();
        inputs = ins;
        outputs = outs;
        inputs.setRange (8, 1024, false);
        outputs.setRange (8, 1024, false);
        rate = wantedRate > 0.0 ? wantedRate : 48000.0;
        size = wantedSize > 0 ? wantedSize : getDefaultBufferSize();
        opened = true;
        startThread (Priority::high);
        return {};
    }
    void close() override                                    { stopThread (2000); stop(); opened = false; }
    bool isOpen() override                                   { return opened; }
    void start (juce::AudioIODeviceCallback* next) override
    {
        if (next != nullptr)
            next->audioDeviceAboutToStart (this);
        const juce::ScopedLock guard (lock);
        callback = next;
    }
    void stop() override
    {
        juce::AudioIODeviceCallback* last = nullptr;
        {
            const juce::ScopedLock guard (lock);
            last = std::exchange (callback, nullptr);
        }
        if (last != nullptr)
            last->audioDeviceStopped();
    }
    bool isPlaying() override                                { return callback != nullptr; }
    juce::String getLastError() override                     { return {}; }
    int getCurrentBufferSizeSamples() override               { return size; }
    double getCurrentSampleRate() override                   { return rate; }
    int getCurrentBitDepth() override                        { return 24; }
    juce::BigInteger getActiveOutputChannels() const override { return outputs; }
    juce::BigInteger getActiveInputChannels() const override { return inputs; }
    int getOutputLatencyInSamples() override                 { return 64; }
    int getInputLatencyInSamples() override                  { return 64; }

    static inline std::atomic<float> loudest { 0.0f };       // of everything that came out
    static inline std::atomic<bool> bad { false };           // something that isn't a number came out

private:
    void run() override
    {
        double phase = 0.0, due = juce::Time::getMillisecondCounterHiRes();
        juce::int64 at = 0;
        while (! threadShouldExit())
        {
            juce::AudioBuffer<float> in (juce::jmax (1, inputs.countNumberOfSetBits()), size), out (juce::jmax (1, outputs.countNumberOfSetBits()), size);
            for (int n = 0; n < size; ++n)
            {
                static constexpr int kSteps[] = { 0, 2, 4, 5, 7, 5, 4, 2 };
                const double seconds = (double) at++ / rate;
                const double pitch = 57.0 + kSteps[(juce::int64) (seconds * 2.0) % 8] + 0.25 * std::sin (seconds * 34.0);
                phase = std::fmod (phase + 440.0 * std::exp2 ((pitch - 69.0) / 12.0) / rate, 1.0);
                float voice = 0.0f;
                for (int h = 1; h <= 6; ++h)
                    voice += 0.16f / (float) h * (float) std::sin (juce::MathConstants<double>::twoPi * phase * h);
                for (int ch = 0; ch < in.getNumChannels(); ++ch)
                    in.setSample (ch, n, voice);
            }
            out.clear();
            {
                const juce::ScopedLock guard (lock);
                if (callback != nullptr)
                    callback->audioDeviceIOCallbackWithContext (in.getArrayOfReadPointers(), inputs.countNumberOfSetBits(), out.getArrayOfWritePointers(), outputs.countNumberOfSetBits(), size, {});
            }
            const float peak = out.getMagnitude (0, size);
            if (! std::isfinite (peak) || peak > 1000.0f)
                bad = true;
            else if (peak > loudest)
                loudest = peak;
            due = juce::jmax (due + size * 1000.0 / rate, juce::Time::getMillisecondCounterHiRes() - 200.0);
            if (const double left = due - juce::Time::getMillisecondCounterHiRes(); left > 1.0)
                wait ((int) left);
        }
    }

    juce::CriticalSection lock;
    juce::AudioIODeviceCallback* callback = nullptr;
    juce::BigInteger inputs, outputs;
    double rate = 48000.0;
    int size = 480;
    bool opened = false;
};

class PretendType : public juce::AudioIODeviceType
{
public:
    PretendType() : AudioIODeviceType ("Pretend") {}
    void scanForDevices() override {}
    juce::StringArray getDeviceNames (bool) const override                   { return { "Pretend interface", "Another interface" }; }
    int getDefaultDeviceIndex (bool) const override                          { return 0; }
    int getIndexOfDevice (juce::AudioIODevice* device, bool) const override  { return device != nullptr ? getDeviceNames (false).indexOf (device->getName()) : -1; }
    bool hasSeparateInputsAndOutputs() const override                        { return false; }
    juce::AudioIODevice* createDevice (const juce::String& out, const juce::String& in) override    { return new PretendDevice (out.isNotEmpty() ? out : in); }
};

//==============================================================================
juce::String typeOf (const juce::Component& c)
{
    juce::String name (typeid (c).name());
   #if ! JUCE_WINDOWS
    int status = 0;
    if (char* readable = abi::__cxa_demangle (typeid (c).name(), nullptr, nullptr, &status); readable != nullptr)
    {
        name = readable;
        std::free (readable);
    }
   #endif
    return name.replace ("class ", "").replace ("struct ", "").replace ("(anonymous namespace)::", "").replace ("`anonymous namespace'::", "").replace ("root::", "").replace ("juce::", "");
}

juce::String textOf (const juce::Component& c)
{
    if (const auto* button = dynamic_cast<const juce::Button*> (&c))      return button->getButtonText();
    if (const auto* box = dynamic_cast<const juce::ComboBox*> (&c))       return box->getText();
    if (const auto* label = dynamic_cast<const juce::Label*> (&c))        return label->getText();
    if (const auto* editor = dynamic_cast<const juce::TextEditor*> (&c))  return editor->getText();
    if (const auto* slider = dynamic_cast<const juce::Slider*> (&c))      return juce::String (slider->getValue(), 4);
    if (const auto* bar = dynamic_cast<const juce::ScrollBar*> (&c))      return juce::String (bar->getCurrentRangeStart(), 2);
    return {};
}

/** Something to call it by in a report. */
juce::String nameOf (juce::Component& c)
{
    juce::String name = typeOf (c);
    auto say = c.getTitle();
    if (say.isEmpty())
        if (auto* tip = dynamic_cast<juce::TooltipClient*> (&c))
            say = tip->getTooltip();
    if (const auto text = textOf (c); text.isNotEmpty() && dynamic_cast<juce::Slider*> (&c) == nullptr)
        say = text + (say.isNotEmpty() ? " / " + say : juce::String());
    if (say.isNotEmpty())
        name << " \"" << say.substring (0, 60) << "\"";
    int depth = 0;
    for (auto* p = c.getParentComponent(); p != nullptr && depth < 2; p = p->getParentComponent())
        if (const auto type = typeOf (*p); type != "Component" && type != "Viewport")
        {
            name << " in " << type;
            ++depth;
        }
    return name;
}

void forEach (juce::Component& on, const std::function<void (juce::Component&)>& then)
{
    if (! on.isVisible())
        return;
    then (on);
    for (int i = 0; i < on.getNumChildComponents(); ++i)
        forEach (*on.getChildComponent (i), then);
}

template <typename Type>
Type* findIn (juce::Component& on, const std::function<bool (Type&)>& which = {})
{
    Type* found = nullptr;
    forEach (on, [&] (juce::Component& c)
    {
        if (auto* match = dynamic_cast<Type*> (&c); found == nullptr && match != nullptr && (! which || which (*match)))
            found = match;
    });
    return found;
}

std::vector<juce::Component*> desktopWindows()
{
    std::vector<juce::Component*> all;
    auto& desktop = juce::Desktop::getInstance();
    for (int i = 0; i < desktop.getNumComponents(); ++i)
        if (auto* c = desktop.getComponent (i); c->isVisible() && dynamic_cast<juce::TooltipWindow*> (c) == nullptr)
            all.push_back (c);
    return all;
}

//==============================================================================
/** Root, with a song open, in a folder of its own. */
struct Rig
{
    explicit Rig (const juce::File& where) : folder (where)
    {
        folder.createDirectory();
        Presets::setFolder (folder.getChildFile ("Presets"));
        settings.setValue ("projectsFolder", folder.getChildFile ("Projects").getFullPathName());
        PluginStore::get().open (folder.getChildFile ("Plugins.xml"));
        juce::LookAndFeel::setDefaultLookAndFeel (&theme);
        juce::MouseEvent::setDoubleClickTimeout (220);
        devices.addAudioDeviceType (std::make_unique<PretendType>());
        devices.initialise (Outside::kInterface, Outside::kInterface, nullptr, true);
        openWindow();
        if (const auto name = juce::SystemStats::getEnvironmentVariable ("ROOT_UI_REPORT", {}); name.isNotEmpty())
        {
            juce::File file (name);
            report = std::make_unique<juce::FileOutputStream> (file);
        }
    }
    ~Rig()
    {
        window.reset();
        PluginStore::get().close();
        devices.closeAudioDevice();
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
        Presets::setFolder ({});
    }

    void openWindow()
    {
        window = std::make_unique<RootWindow> (devices, settings, [this] { ++quits; });
        juce::Process::makeForegroundProcess();
        window->toFront (true);
        Hand::wait (300);
    }

    MainView& view()             { return *window->view; }
    Session& session()           { return UiProbe::session (view()); }
    Engine& engine()             { return UiProbe::engine (view()); }
    ViewState& state()           { return UiProbe::state (view()); }
    const Project& project()     { return session().getProject(); }
    juce::String json()          { return session().isOpen() ? project().toJson (session().getProjectFile().getParentDirectory()) : juce::String(); }
    int trackId (const char* name)
    {
        for (const auto& t : project().tracks)
            if (t.name == name)
                return t.id;
        return 0;
    }

    void say (const juce::String& line)
    {
        if (report != nullptr)
        {
            report->writeText (line + "\n", false, false, nullptr);
            report->flush();
        }
    }
    void fail (const juce::String& what)
    {
        ++checks;
        if (! told.contains (what))
        {
            told.add (what);
            ++failures;
            std::cout << "  FAILED: " << what << std::endl;
            say ("FAILED: " + what);
        }
    }
    bool expect (bool good, const juce::String& what)
    {
        if (! good)
            fail (what);
        else
            ++checks;
        return good;
    }

    const juce::File folder;
    Theme theme;
    juce::PropertiesFile settings { folder.getChildFile ("Root.settings"), juce::PropertiesFile::Options() };
    juce::AudioDeviceManager devices;
    std::unique_ptr<RootWindow> window;
    std::unique_ptr<juce::FileOutputStream> report;
    juce::StringArray told;
    Hand hand;
    int quits = 0;
};

const DeviceInfo* firstDevice (const juce::String& module, DeviceKind kind, const juce::String& look, int skip = 0)
{
    for (const auto& info : deviceCatalogue())
        if (info.module == module && info.kind == kind && info.look == look && skip-- == 0)
            return &info;
    return nullptr;
}

/** A short song with one of everything on it. */
juce::File makeSong (Rig& rig)
{
    auto& session = rig.session();
    const auto place = rig.folder.getChildFile ("Projects");
    place.createDirectory();
    if (! rig.expect (session.createProject (place, "Check").wasOk(), "A project can be made"))
        return {};
    const auto audio = session.getAudioFolder();
    audio.createDirectory();
    const double rate = 48000.0;
    juce::AudioBuffer<float> voice (1, (int) (rate * 8.0));
    double phase = 0.0;
    for (int n = 0; n < voice.getNumSamples(); ++n)
    {
        static constexpr double kNotes[] = { 57.0, 59.3, 61.0, 62.2, 64.0, 62.0, 60.7, 57.0 };
        const double t = n / rate, inNote = std::fmod (t, 1.0), pitch = kNotes[(int) t] + 0.3 * std::sin (t * 33.0);
        phase = std::fmod (phase + 440.0 * std::exp2 ((pitch - 69.0) / 12.0) / rate, 1.0);
        float value = 0.0f;
        for (int h = 1; h <= 8; ++h)
            value += 0.2f / (float) h * (float) std::sin (juce::MathConstants<double>::twoPi * phase * h);
        voice.setSample (0, n, value * (float) juce::jlimit (0.0, 1.0, juce::jmin (inNote * 20.0, (0.92 - inNote) * 20.0)));
    }
    const auto sung = audio.getChildFile ("Voice.wav"), again = audio.getChildFile ("Voice 2.wav"), guitar = audio.getChildFile ("Guitar.wav");
    writeWav (sung, voice, rate);
    voice.applyGain (0.7f);
    writeWav (again, voice, rate);
    writeWav (guitar, sine (196.0, rate, 8.0, 0.3f, 2), rate);

    session.edit ([&] (Project& p)
    {
        const auto clipOf = [&] (const juce::File& file, double start, double length)
        {
            Clip clip;
            clip.id = p.nextId++;
            clip.name = file.getFileNameWithoutExtension();
            clip.file = file;
            clip.start = start;
            clip.length = length;
            return clip;
        };
        const int a = p.addTrack ("Voice").id, b = p.addTrack ("Keys").id, c = p.addTrack ("Guitar").id, d = p.addTrack ("Drums").id, room = p.addGroup ("Room").id, band = p.addGroup ("Band").id;
        p.findTrack (a)->clips = { clipOf (sung, 0.0, 6.0) };
        p.findTrack (a)->clips[0].fadeIn = 0.2;
        p.findTrack (a)->takes = { clipOf (sung, 0.0, 8.0), clipOf (again, 0.0, 8.0) };
        p.findTrack (a)->sends = { { room } };
        p.findTrack (c)->clips = { clipOf (guitar, 1.0, 5.0) };
        p.findTrack (c)->output = band;
        for (const auto& [track, module, kind, look, skip] : { std::tuple (a, "echo", DeviceKind::effect, "", 0), std::tuple (a, "echo", DeviceKind::effect, "", 1), std::tuple (b, "kiln", DeviceKind::instrument, "", 0),
                                                               std::tuple (b, "kiln", DeviceKind::effect, "", 0), std::tuple (c, "stomp", DeviceKind::effect, "pedal", 0), std::tuple (c, "stomp", DeviceKind::effect, "pedal", 3),
                                                               std::tuple (c, "stomp", DeviceKind::effect, "amp", 0), std::tuple (room, "kiln", DeviceKind::effect, "", 20), std::tuple ((int) Project::kMaster, "kiln", DeviceKind::effect, "", 4) })
            if (const auto* info = firstDevice (module, kind, look, skip))
                p.addDevice (track, info->id);
        p.addDevice (d, "stomp.drums");
        const int notes = p.addNoteClip (b, 0.0, 8.0), beats = p.addNoteClip (d, 0.0, 8.0);
        for (int i = 0; i < 16; ++i)
        {
            p.findClip (notes)->notes.push_back ({ i * 1.0, 0.5, 60 + (i * 4) % 12, 0.5f + 0.03f * (float) i });
            p.findClip (beats)->notes.push_back ({ i * 1.0, 0.25, i % 2 == 0 ? 36 : 38, 0.9f });
        }
        if (auto* lane = p.addLane (a, Control::volume()))
            lane->points = { { 0.0, 0.0f }, { 2.0, -6.0f }, { 4.0, 0.0f } };
        const int vca = p.addVca ("Everything").id;
        p.findTrack (a)->vca = p.findTrack (b)->vca = vca;
        p.addMarker (0.0, "Verse");
        p.addMarker (4.0, "Chorus");
        p.loopStart = 2.0;
        p.loopEnd = 4.0;
    });
    rig.expect (session.save().wasOk(), "The project can be saved");
    const auto file = session.getProjectFile();
    rig.view().openProject (file);
    for (int i = 0; i < 200 && session.isLoading(); ++i)
        Hand::wait (20);
    Hand::wait (300);
    return file;
}

} // namespace

//==============================================================================
/** Goes round everything that can be pressed or turned on one screen after another. */
class Walker
{
public:
    Walker (Rig& r, const juce::File& file) : rig (r), song (file), base (r.project()), baseJson (r.json()) {}

    /** What nobody should press while testing: they open other programs, or the system's own file dialogs. */
    static bool isOutside (const juce::String& name)
    {
        for (const auto* text : { "Show the project's folder", "Show the presets folder", "Read the licence", "Change folder", "Open a project", "Add a folder", "Choose a folder" })
            if (name.containsIgnoreCase (text))
                return true;
        return false;
    }

    void visit (const juce::String& name, std::function<void()> openIt)
    {
        const auto started = juce::Time::getMillisecondCounter();
        screen = name;
        open = std::move (openIt);
        reset();
        checkLayout (name);
        const auto parts = collect();
        int pressed = 0;
        static const auto justOne = juce::SystemStats::getEnvironmentVariable ("ROOT_UI_PART", {});
        for (const auto& part : parts)
        {
            if (justOne.isNotEmpty() && ! part.what.contains (justOne))
                continue;
            const auto key = part.what + "@" + name;
            if (! done.insert (part.place + key).second)
                continue;
            if (auto* c = find (part))
            {
                use (*c, part);
                ++pressed;
            }
            else
                rig.say ("  " + name + ": gone: " + part.what);
        }
        reset();
        std::cout << "  " << name << ": " << pressed << " of " << parts.size() << " used in " << (juce::Time::getMillisecondCounter() - started) / 1000 << " s" << std::endl;
    }

    //==========================================================================
    /** Nothing sticks out, nothing lies over something else, and every word fits. */
    void checkLayout (const juce::String& where)
    {
        for (auto* top : roots())
            forEach (*top, [&] (juce::Component& c)
            {
                auto* parent = c.getParentComponent();
                if (parent == nullptr || ! c.isShowing() || c.getBounds().isEmpty())
                    return;
                const bool scrolls = isScrolled (c) || dynamic_cast<juce::Viewport*> (parent->getParentComponent()) != nullptr || dynamic_cast<juce::Viewport*> (parent) != nullptr;
                const auto type = typeOf (c);
                const bool control = isControl (c);
                if (control && ! scrolls && ! isClipped (c) && ! parent->getLocalBounds().expanded (1).contains (c.getBounds()))
                    rig.fail (where + ": sticks out of its panel: " + nameOf (c) + " " + c.getBounds().toString() + " in " + parent->getLocalBounds().toString());
                if (control)
                    for (int i = parent->getIndexOfChildComponent (&c) + 1; i < parent->getNumChildComponents(); ++i)
                        if (auto* other = parent->getChildComponent (i); other->isVisible() && isControl (*other))
                            if (const auto over = c.getBounds().getIntersection (other->getBounds()); over.getWidth() > 2 && over.getHeight() > 2)
                                rig.fail (where + ": " + nameOf (*other) + " lies over " + nameOf (c));
                if (const auto [text, wide, room] = measure (c); wide > room + 1.0f)
                    rig.fail (where + ": doesn't fit: \"" + text + "\" needs " + juce::String (wide, 0) + ", has " + juce::String (room, 0) + ": " + nameOf (c));
            });
    }

    void reset()
    {
        auto& view = rig.view();
        for (int i = 0; i < 4 && ! menus().empty(); ++i)
        {
            juce::PopupMenu::dismissAllActiveMenus();
            Hand::wait (40);
        }
        for (int i = 0; i < 400 && UiProbe::exporting (view); ++i)
            Hand::wait (20);
        for (int i = 0; i < 12 && juce::Component::getNumCurrentlyModalComponents() > 0; ++i)
        {
            juce::Component::SafePointer<juce::Component> modal (juce::Component::getCurrentlyModalComponent());
            const auto what = modal->getName();
            if (auto* label = dynamic_cast<juce::Label*> (modal.getComponent()))
            {
                label->hideEditor (true);
                Hand::wait (20);
                continue;
            }
            rig.hand.key (juce::KeyPress::escapeKey);
            Hand::wait (60);
            if (modal != nullptr && modal->isCurrentlyModal())
            {
                rig.hand.key (juce::KeyPress::escapeKey);     // the first may have ended typing in a box
                Hand::wait (80);
            }
            if (modal != nullptr && modal->isCurrentlyModal())
            {
                rig.fail ("Escape doesn't close \"" + what + "\" (" + typeOf (*modal) + ")");
                modal->exitModalState (0);
                Hand::wait (60);
            }
        }
        auto& state = rig.state();
        auto& session = rig.session();
        if (! view.isProjectOpen() || session.getProjectFile() != song)
        {
            session.save();
            view.openProject (song);
            Hand::wait (100);
        }
        if (session.isRecording() || rig.engine().isPlaying())
            session.stopTransport();
        for (int i = 0; i < 100 && (session.isRecording() || rig.engine().isPlaying() || session.isLoading()); ++i)
            Hand::wait (15);
        rig.engine().metronome = false;
        rig.engine().seek (0);
        if (session.isWritingAutomation())
            session.setWritingAutomation (false);
        if (session.isLowLatencyMode())
            session.setLowLatencyMode (false);
        if (rig.json() != baseJson)
            session.edit ([this] (Project& p) { p = base; });
        UiProbe::typed (view);
        UiProbe::hideMessage (view);
        state.typeToPlay = false;
        state.playOn = state.chordStyle = 0;
        state.playOctave = 4;
        state.touch = 0.5f;
        state.ring = false;
        state.pixelsPerSecond = 60.0;
        state.scrollSeconds = 0.0;
        state.scrollY = 0;
        state.snapBeats = 1.0;
        state.featured = 0;
        state.automationShown = { rig.trackId ("Voice") };
        state.metersBefore = false;
        state.metersAverage = true;
        UiProbe::showSide (view);
        rig.window->setMinimised (false);
        open();
        state.sendChangeMessage();
        Hand::wait (50);
    }

    std::vector<juce::Component*> menus()
    {
        std::vector<juce::Component*> all;
        for (auto* c : desktopWindows())
            if (c->getName() == "menu")
                all.push_back (c);
        return all;
    }

private:
    struct Part { juce::Component* top; std::vector<int> path; juce::String what, type, place; };

    static bool isControl (juce::Component& c)
    {
        return dynamic_cast<juce::Button*> (&c) != nullptr || dynamic_cast<juce::Slider*> (&c) != nullptr || dynamic_cast<juce::ComboBox*> (&c) != nullptr || dynamic_cast<juce::TextEditor*> (&c) != nullptr
                || dynamic_cast<juce::Label*> (&c) != nullptr || dynamic_cast<juce::ListBox*> (&c) != nullptr;
    }
    /** On purpose: scrolled out of sight, as the rows of the song are. */
    static bool isClipped (juce::Component& c)
    {
        for (auto* p = c.getParentComponent(); p != nullptr; p = p->getParentComponent())
            if (p->getParentComponent() != nullptr && ! p->getParentComponent()->getLocalBounds().contains (p->getBounds()))
                return true;
        return false;
    }

    /** Rows of the song and strips of the mixer move past an edge that they're cut off at. */
    static bool isScrolled (juce::Component& c)
    {
        for (auto* p = &c; p != nullptr; p = p->getParentComponent())
            if (const auto type = typeOf (*p); type.contains ("Header") || type.contains ("Strip") || (dynamic_cast<juce::TextButton*> (p) != nullptr && textOf (*p).startsWith ("Add ") && p->findParentComponentOfClass<Timeline>() != nullptr))
                return true;
        return false;
    }

    static std::tuple<juce::String, float, float> measure (juce::Component& c)
    {
        const auto width = [] (const juce::Font& f, const juce::String& text) { return juce::GlyphArrangement::getStringWidth (f, text); };
        auto& look = c.getLookAndFeel();
        if (auto* button = dynamic_cast<juce::TextButton*> (&c))
            return { button->getButtonText(), width (look.getTextButtonFont (*button, button->getHeight()), button->getButtonText()), (float) button->getWidth() - 6.0f };
        if (auto* label = dynamic_cast<juce::Label*> (&c); label != nullptr && dynamic_cast<juce::ComboBox*> (label->getParentComponent()) == nullptr)
        {
            const auto font = look.getLabelFont (*label);
            const int lines = juce::jmax (1, (int) ((float) label->getHeight() / font.getHeight()));
            float widest = 0.0f;
            for (const auto& line : juce::StringArray::fromLines (label->getText()))
                widest = juce::jmax (widest, width (font, line));
            return { label->getText(), widest * juce::jmin (1.0f, juce::jmax (0.01f, label->getMinimumHorizontalScale())), (float) (label->getWidth() - label->getBorderSize().getLeftAndRight()) * (float) lines };
        }
        if (auto* box = dynamic_cast<juce::ComboBox*> (&c))
            if (auto* label = findIn<juce::Label> (*box))
                return { box->getText(), width (look.getComboBoxFont (*box), box->getText()) * 0.9f, (float) (label->getWidth() - label->getBorderSize().getLeftAndRight()) };
        return { {}, 0.0f, 0.0f };
    }

    /** What can be reached now: the dialog in front if there is one, or every window. */
    std::vector<juce::Component*> roots()
    {
        if (auto* modal = juce::Component::getCurrentlyModalComponent())
            return { modal->getTopLevelComponent() };
        return desktopWindows();
    }

    std::vector<Part> collect()
    {
        std::vector<Part> all;
        const std::function<void (juce::Component*, juce::Component&, std::vector<int>)> add = [&] (juce::Component* top, juce::Component& c, std::vector<int> path)
        {
            if (! c.isVisible())
                return;
            if (c.isShowing() && ! c.getBounds().isEmpty())
            {
                juce::String place;
                for (const int i : path)
                    place << i << ".";
                all.push_back ({ top, path, nameOf (c), typeOf (c), place });
            }
            // What these are made of is used by using them.
            if (dynamic_cast<juce::ComboBox*> (&c) != nullptr || dynamic_cast<juce::Slider*> (&c) != nullptr || dynamic_cast<juce::Button*> (&c) != nullptr || dynamic_cast<juce::Label*> (&c) != nullptr
                 || dynamic_cast<juce::TextEditor*> (&c) != nullptr)
                return;
            for (int i = 0; i < c.getNumChildComponents(); ++i)
            {
                auto next = path;
                next.push_back (i);
                add (top, *c.getChildComponent (i), next);
            }
        };
        for (auto* top : roots())
            add (top, *top, {});
        return all;
    }

    juce::Component* find (const Part& part)
    {
        for (int attempt = 0; attempt < 2; ++attempt)
        {
            for (auto* top : roots())
            {
                auto* c = top;
                for (const int i : part.path)
                    c = c != nullptr ? c->getChildComponent (i) : nullptr;
                if (c != nullptr && c->isShowing() && typeOf (*c) == part.type && ! c->getBounds().isEmpty() && nameOf (*c).upToFirstOccurrenceOf ("\"", false, false) == part.what.upToFirstOccurrenceOf ("\"", false, false))
                    return c;
            }
            reset();
        }
        return nullptr;
    }

    //==========================================================================
    /** A place where the mouse really lands on it, on the screen. */
    std::optional<juce::Point<int>> placeOn (juce::Component& c)
    {
        for (auto* p = c.getParentComponent(); p != nullptr; p = p->getParentComponent())
            if (auto* port = dynamic_cast<juce::Viewport*> (p))
                if (auto* content = port->getViewedComponent())
                    if (const auto at = content->getLocalArea (&c, c.getLocalBounds()); ! port->getViewArea().contains (at))
                        port->setViewPosition (juce::jmax (0, at.getX() - 10), juce::jmax (0, at.getY() - 10));
        const auto lands = [&] (juce::Point<int> local)
        {
            const auto on = c.localPointToGlobal (local);
            auto* hit = juce::Desktop::getInstance().findComponentAt (on);
            return hit == &c || (hit != nullptr && c.isParentOf (hit) && isControl (c));
        };
        const auto area = c.getLocalBounds();
        for (const auto& [x, y] : { std::pair (0.5f, 0.5f), std::pair (0.5f, 0.3f), std::pair (0.3f, 0.5f), std::pair (0.7f, 0.5f), std::pair (0.5f, 0.7f), std::pair (0.12f, 0.15f), std::pair (0.88f, 0.15f), std::pair (0.12f, 0.88f), std::pair (0.88f, 0.88f), std::pair (0.5f, 0.06f),
                                    std::pair (0.5f, 0.95f), std::pair (0.03f, 0.5f), std::pair (0.97f, 0.5f), std::pair (0.02f, 0.02f), std::pair (0.98f, 0.98f) })
            if (const auto local = area.getRelativePoint (x, y); lands (local))
                return c.localPointToGlobal (local);
        return {};
    }

    /** Everything that could change when something's pressed, as text. */
    juce::String look()
    {
        juce::String all;
        for (auto* top : desktopWindows())
            forEach (*top, [&] (juce::Component& c)
            {
                all << typeOf (c) << "|" << textOf (c) << "|" << c.getX() << "," << c.getY() << "," << c.getWidth() << "," << c.getHeight();
                if (const auto* button = dynamic_cast<juce::Button*> (&c))
                    all << (button->getToggleState() ? "|on" : "|off");
                if (const auto* list = dynamic_cast<juce::ListBox*> (&c))
                    all << "|" << list->getSelectedRow();
                all << "\n";
            });
        const auto& s = rig.state();
        all << s.pixelsPerSecond << "/" << s.scrollSeconds << "/" << s.scrollY << "/" << s.snapBeats << "/" << s.selectedTrack << "/" << s.selectedClip << "/" << s.featured << "/" << (int) s.selectedClips.size() << "/" << (int) s.automationShown.size()
            << "/" << (int) s.metersBefore << (int) s.metersAverage << (int) s.typeToPlay << "/" << (int) rig.engine().metronome << (int) rig.engine().isPlaying() << (int) rig.session().isRecording() << (int) rig.session().isWritingAutomation() << (int) rig.session().isLowLatencyMode()
            << "/" << rig.session().getRevision() << "/" << UiProbe::message (rig.view()) << "/" << juce::Component::getNumCurrentlyModalComponents();
        return all;
    }

    /** Undo puts the song back, and redo brings the change again. Switches such as mute aren't part of undo. */
    void checkUndo (const juce::String& what, const juce::String& before)
    {
        const auto after = rig.json();
        if (after == before || rig.session().isRecording() || ! rig.view().isProjectOpen() || rig.session().getProjectFile() != song)
            return;
        const auto plain = [] (juce::String json)
        {
            juce::StringArray lines;
            for (const auto& line : juce::StringArray::fromLines (json))
                if (! (line.contains ("\"mute\"") || line.contains ("\"solo\"") || line.contains ("\"armed\"") || line.contains ("\"monitor\"") || line.contains ("\"input\"") || line.contains ("\"stereoInput\"") || line.contains ("\"nextId\"")
                        || line.contains ("\"loop") || line.contains ("\"soloSafe\"")))
                    lines.add (line);
            return lines.joinIntoString ("\n");
        };
        if (plain (after) == plain (before))
            return;
        rig.session().undo();
        rig.expect (plain (rig.json()) == plain (before), screen + ": undo doesn't bring back what was there before: " + what);
        rig.session().redo();
        rig.expect (plain (rig.json()) == plain (after), screen + ": redo doesn't bring the change again: " + what);
    }

    juce::String outcome (const juce::String& before, const juce::String& jsonBefore)
    {
        juce::String what;
        if (auto* modal = juce::Component::getCurrentlyModalComponent(); modal != nullptr && modal->getName() != "menu")
            what << " opened \"" << modal->getName() << "\" (" << typeOf (*modal) << ")";
        if (rig.json() != jsonBefore)
            what << " changed the song";
        if (const auto message = UiProbe::message (rig.view()); message.isNotEmpty())
            what << " said \"" << message.replaceCharacter ('\n', ' ') << "\"";
        if (what.isEmpty())
            what = look() == before ? " NOTHING" : " changed the screen";
        return what;
    }

    void use (juce::Component& c, const Part& part)
    {
        const auto what = part.what;
        if (isOutside (what))
            return rig.say ("  " + screen + ": left alone: " + what);
        const auto at = placeOn (c);
        if (! at)
        {
            if (auto* label = dynamic_cast<juce::Label*> (&c); isControl (c) && c.isEnabled() && ! isClipped (c) && ! isScrolled (c) && (label == nullptr || label->isEditable()))
                rig.fail (screen + ": can't be reached with the mouse: " + what + " at " + c.getScreenBounds().toString());
            return;
        }
        rig.say ("  " + screen + ": " + what);
        juce::Component::SafePointer<juce::Component> safe (&c);
        auto json = rig.json();
        auto before = look();
        const auto fresh = [&]
        {
            reset();
            safe = find (part);
            json = rig.json();
            before = look();
            return safe != nullptr;
        };

        if (auto* slider = dynamic_cast<juce::Slider*> (&c); slider != nullptr && c.isEnabled())
        {
            const double was = slider->getValue();
            const bool sideways = slider->isHorizontal();
            for (const int by : { 24, -24, 60, -60 })
            {
                rig.expect (rig.hand.drag (*at, at->translated (sideways ? by : 0, sideways ? 0 : by)), screen + ": the mouse doesn't get to " + what);
                if (safe == nullptr || std::abs (slider->getValue() - was) > 1.0e-9)
                    break;
            }
            if (safe != nullptr)
                rig.expect (std::abs (slider->getValue() - was) > 1.0e-9, screen + ": doesn't move: " + what);
            Hand::wait (30);
            rig.say ("    dragged:" + outcome (before, json));
            checkUndo (what, json);
            if (safe != nullptr && slider->isDoubleClickReturnEnabled() && fresh())
            {
                slider = dynamic_cast<juce::Slider*> (safe.getComponent());
                rig.hand.doubleClick (*placeOn (*slider));
                Hand::wait (30);
                if (safe != nullptr)
                {
                    slider = dynamic_cast<juce::Slider*> (safe.getComponent());
                    rig.expect (std::abs (slider->getValue() - slider->getDoubleClickReturnValue()) < 0.02 * (slider->getMaximum() - slider->getMinimum()), screen + ": a double click doesn't reset " + what);
                }
            }
        }
        else if (auto* editor = dynamic_cast<juce::TextEditor*> (&c))
        {
            rig.hand.click (*at);
            rig.hand.key ('a', juce::ModifierKeys::ctrlModifier);
            rig.hand.type ("a1");
            if (safe != nullptr && ! editor->isReadOnly())
                rig.expect (editor->getText().containsIgnoreCase ("1"), screen + ": can't be typed in: " + what);
            rig.say ("    typed in:" + outcome (before, json));
        }
        else if (auto* label = dynamic_cast<juce::Label*> (&c); label != nullptr && label->isEditable())
        {
            const auto was = label->getText();
            if (label->isEditableOnDoubleClick())
                rig.hand.doubleClick (*at);
            else
                rig.hand.click (*at);
            if (rig.expect (safe != nullptr && label->isBeingEdited(), screen + ": doesn't open for typing: " + what))
            {
                rig.hand.key ('a', juce::ModifierKeys::ctrlModifier);
                rig.hand.type (dynamic_cast<NumberBox*> (label) != nullptr ? "93" : "3");
                rig.hand.key (juce::KeyPress::returnKey);
                Hand::wait (40);
                rig.expect (safe == nullptr || (! label->isBeingEdited() && label->getText() != was) || was.contains ("3"), screen + ": typing changes nothing: " + what);
            }
            rig.say ("    typed in:" + outcome (before, json));
            checkUndo (what, json);
            if (dynamic_cast<NumberBox*> (label) != nullptr && fresh())
            {
                label = dynamic_cast<juce::Label*> (safe.getComponent());
                const auto old = label->getText();
                const auto on = *placeOn (*label);
                rig.hand.drag (on, on.translated (0, -40));
                if (safe != nullptr && label->getText() == old)
                    rig.hand.drag (on, on.translated (0, 80));
                rig.expect (safe == nullptr || label->getText() != old, screen + ": can't be dragged: " + what);
                checkUndo (what + ", dragged", json);
            }
        }
        else
        {
            rig.expect (rig.hand.click (*at), screen + ": the mouse doesn't get to " + what);
            Hand::wait (45);
            if (! menus().empty())
                walkMenu (part, false);
            else
            {
                const auto came = outcome (before, json);
                rig.say ("    clicked:" + came + (c.isEnabled() ? "" : " (it's greyed out)"));
                checkUndo (what, json);
            }
        }
        if (! fresh())
            return;
        // A right click may have a menu for it.
        if (const auto on = placeOn (*safe))
        {
            rig.hand.click (*on, Hand::right);
            Hand::wait (45);
            if (! menus().empty())
                walkMenu (part, true);
            else if (const auto came = outcome (before, json); came != " NOTHING")
                rig.say ("    right-clicked:" + came);
        }
        if (! isControl (*part.top) && safe != nullptr && ! dynamic_cast<juce::Slider*> (safe.getComponent()))
        {
            rig.hand.wheel (-1);
            rig.hand.wheel (1);
        }
        reset();
    }

    //==========================================================================
    struct Item { juce::Component* c; juce::String title; bool sub, enabled; };
    std::vector<Item> itemsOf (juce::Component& menu)
    {
        std::vector<Item> all;
        forEach (menu, [&] (juce::Component& c)
        {
            if (auto* handler = c.getAccessibilityHandler(); handler != nullptr && handler->getRole() == juce::AccessibilityRole::menuItem)
                all.push_back ({ &c, handler->getTitle(), handler->getCurrentState().isExpandable(), handler->getActions().contains (juce::AccessibilityActionType::press) });
        });
        return all;
    }

    bool openMenu (const Part& part, bool rightClick)
    {
        reset();
        auto* c = find (part);
        const auto at = c != nullptr ? placeOn (*c) : std::nullopt;
        if (! at)
            return false;
        rig.hand.click (*at, rightClick ? Hand::right : Hand::left);
        for (int i = 0; i < 20 && menus().empty(); ++i)
            Hand::wait (20);
        return ! menus().empty();
    }

    /** Points at an item. If there's no room on the screen to see it, it's chosen the way a screen reader would. */
    bool pointAt (const Item& item)
    {
        const auto place = item.c->getScreenBounds();
        const auto window = item.c->getTopLevelComponent()->getScreenBounds();
        if (! window.contains (place.getCentre()) || ! juce::Desktop::getInstance().getDisplays().getTotalBounds (false).contains (place.getCentre()))
            return false;
        rig.hand.moveTo (place.getCentre().translated (-3, 0));
        rig.hand.moveTo (place.getCentre());
        return true;
    }

    void walkMenu (const Part& part, bool rightClick)
    {
        Hand::wait (60);
        std::vector<std::vector<int>> toDo;
        const auto list = [&] (std::vector<int> above)
        {
            const auto all = menus();
            const auto items = itemsOf (*all.back());
            for (int i = (int) items.size(); --i >= 0;)
            {
                auto next = above;
                next.push_back (i);
                toDo.push_back (next);
            }
            for (const auto& item : items)
                if (const auto place = item.c->getScreenBounds(); item.title.isNotEmpty() && ! juce::Desktop::getInstance().getDisplays().getTotalBounds (false).expanded (2).contains (item.c->getTopLevelComponent()->getScreenBounds()))
                    rig.fail (screen + ": a menu goes off the screen: " + item.title);
        };
        list ({});
        bool isOpen = true;
        while (! toDo.empty())
        {
            const auto path = toDo.back();
            toDo.pop_back();
            if (! isOpen && ! openMenu (part, rightClick))
                return rig.fail (screen + ": the menu didn't open again: " + part.what);
            isOpen = true;
            juce::String title;
            bool lost = false;
            const auto json = rig.json();
            for (size_t depth = 0; depth < path.size(); ++depth)
            {
                const auto open_ = menus();
                if (open_.size() <= depth)
                {
                    lost = true;
                    break;
                }
                const auto items = itemsOf (*open_[depth]);
                if (path[depth] >= (int) items.size())
                {
                    lost = true;
                    break;
                }
                const auto item = items[(size_t) path[depth]];
                title << (depth > 0 ? " > " : "") << item.title;
                const bool last = depth + 1 == path.size();
                if (last && ! item.sub && ! usedItems.insert ((depth == 0 ? part.type : juce::String()) + (title.startsWith ("Automate") ? "Automate > " + juce::String ((int) depth) + (path[depth] < 2 ? item.title : juce::String()) : title)).second)
                {
                    lost = true;    // the same one as on another track
                    break;
                }
                if (last && (isOutside (title) || ! item.enabled))
                {
                    rig.say ("    menu: left alone: " + title);
                    lost = true;
                    break;
                }
                if (item.sub)
                {
                    pointAt (item);
                    for (int i = 0; i < 40 && menus().size() <= depth + 1; ++i)
                        Hand::wait (15);
                    if (menus().size() <= depth + 1)
                    {
                        rig.fail (screen + ": the menu inside doesn't open: " + title);
                        lost = true;
                        break;
                    }
                    if (last)
                    {
                        list (path);
                        lost = true;
                        break;
                    }
                    continue;
                }
                const auto before = look();
                juce::Component::SafePointer<juce::Component> safe (item.c);
                // A menu takes no clicks in the first quarter of a second, so a double click can't choose something by mistake.
                const bool byHand = path[depth] < 3 || depth == 0;
                if (byHand)
                    Hand::wait (270);
                if (byHand && pointAt (item))
                {
                    Hand::wait (60);
                    rig.hand.press();
                    Hand::wait (60);
                    rig.hand.letGo();
                }
                else
                    item.c->getAccessibilityHandler()->getActions().invoke (juce::AccessibilityActionType::press);
                for (int i = 0; i < 40 && ! menus().empty(); ++i)
                    Hand::wait (15);
                Hand::wait (70);
                if (! menus().empty())
                    rig.fail (screen + ": choosing doesn't close the menu: " + title + (byHand ? " (by hand)" : "") + " " + juce::String ((int) menus().size()));
                rig.say ("    menu: " + title + ":" + outcome (before, json));
                checkUndo (part.what + ", " + title, json);
                isOpen = false;
            }
            if (lost && ! path.empty() && path.size() > 1)
                isOpen = false;     // close what's inside before the next one
        }
        reset();
    }

    Rig& rig;
    const juce::File song;
    const Project base;
    const juce::String baseJson;
    juce::String screen;
    std::function<void()> open;
    std::set<juce::String> done, usedItems;
};

} // namespace root

//==============================================================================
using namespace root;

int testUi (const juce::File& folder, const juce::StringArray& only)
{
    Rig rig (folder.getChildFile ("ui"));
    if (! rig.hand.works())
    {
        std::cout << "  There's no screen here, so the windows weren't tried" << std::endl;
        return 0;
    }
    const auto wanted = [&] (const char* part) { return only.isEmpty() || only.contains (part); };
    auto& view = rig.view();
    const auto song = makeSong (rig);
    if (song == juce::File())
        return 1;
    Walker walker (rig, song);
    const auto select = [&] (const char* track, bool withClip = false)
    {
        const int id = juce::String (track) == "master" ? (int) Project::kMaster : rig.trackId (track);
        const auto* t = rig.project().findTrack (id);
        rig.state().select (id, withClip && t != nullptr && ! t->clips.empty() ? t->clips[0].id : 0);
    };
    if (wanted ("root"))
    {
        walker.visit ("Root, mixer", [&] { UiProbe::putAllBack (view); UiProbe::show (view, App::root); UiProbe::song (view).showDock (0); select ("Voice", true); });
        walker.visit ("Root, notes", [&] { UiProbe::show (view, App::root); UiProbe::song (view).showDock (1); select ("Keys", true); });
        walker.visit ("Root, a group", [&] { UiProbe::show (view, App::root); UiProbe::song (view).showDock (0); select ("Room"); });
        walker.visit ("Root, the Mix Bus", [&] { UiProbe::show (view, App::root); UiProbe::song (view).showDock (0); select ("master"); });
    }
    if (wanted ("kiln"))
        walker.visit ("Kiln", [&] { UiProbe::show (view, App::kiln); select ("Keys"); });
    if (wanted ("echo"))
        walker.visit ("Echo", [&] { UiProbe::show (view, App::echo); select ("Voice", true); });
    if (wanted ("stomp"))
        walker.visit ("Stomp", [&] { UiProbe::show (view, App::stomp); select ("Guitar"); });
    rig.expect (! PretendDevice::bad, "Something that isn't a number came out of the speakers");
    std::cout << "  Loudest thing heard: " << juce::Decibels::gainToDecibels (PretendDevice::loudest.load()) << " dB" << std::endl;
    return 0;
}
