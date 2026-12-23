#include "Plugins.h"

namespace root
{

static constexpr int kLongestBlock = 512;

PluginProcessor::PluginProcessor (std::unique_ptr<juce::AudioPluginInstance> plugin, bool instrument, double rate, bool offline)
    : instance (std::move (plugin)), isInstrument (instrument)
{
    if (instance == nullptr)
        return;
    // Plain stereo where the plugin agrees. Otherwise it keeps its own layout, and only the first two channels are used.
    auto layout = instance->getBusesLayout();
    if (! layout.inputBuses.isEmpty() && layout.getMainInputChannelSet() != juce::AudioChannelSet::disabled())
        layout.inputBuses.getReference (0) = juce::AudioChannelSet::stereo();
    if (! layout.outputBuses.isEmpty())
        layout.outputBuses.getReference (0) = juce::AudioChannelSet::stereo();
    instance->setBusesLayout (layout);
    instance->setPlayHead (&playHead);
    instance->setNonRealtime (offline);
    instance->setRateAndBufferSizeDetails (rate, kLongestBlock);
    instance->prepareToPlay (rate, kLongestBlock);
    buffer.setSize (juce::jmax (2, instance->getTotalNumInputChannels(), instance->getTotalNumOutputChannels()), kLongestBlock);
    midi.ensureSize (8192);
    lastAutomated.assign ((size_t) instance->getParameters().size(), -1.0f);
    late = juce::jlimit (0, 1 << 18, instance->getLatencySamples());
    firstState = lastState = getState();
    instance->addListener (this);
}

PluginProcessor::~PluginProcessor()
{
    if (instance == nullptr)
        return;
    instance->removeListener (this);
    instance->setPlayHead (nullptr);
    if (! juce::MessageManager::existsAndIsCurrentThread())   // plugins expect to be taken down where they were made
        juce::MessageManager::callAsync ([dying = std::shared_ptr<juce::AudioPluginInstance> (instance.release())] {});
}

juce::String PluginProcessor::getState() const
{
    if (instance == nullptr)
        return {};
    juce::MemoryBlock block;
    instance->getStateInformation (block);
    return block.toBase64Encoding();
}

void PluginProcessor::setState (const juce::String& state)
{
    const auto& wanted = state.isEmpty() ? firstState : state;
    if (instance == nullptr || wanted == lastState)
        return;
    lastState = wanted;
    juce::MemoryBlock block;
    if (block.fromBase64Encoding (wanted) && ! block.isEmpty())
    {
        const juce::ScopedLock waiting (instance->getCallbackLock());
        instance->setStateInformation (block.getData(), (int) block.getSize());
    }
    moves.clear();
    edited = false;
}

void PluginProcessor::noteEdit (Move move)
{
    // Only what a person does. Plugins also report their meters and what automation did to them, but not from this thread.
    if (! juce::MessageManager::existsAndIsCurrentThread())
        return;
    if (moves.size() < 4096)
        moves.push_back (move);
    edited = true;
    lastEdit = juce::Time::getMillisecondCounter();
}

void PluginProcessor::audioProcessorParameterChanged (juce::AudioProcessor*, int index, float value)      { noteEdit ({ Move::change, index, value }); }
void PluginProcessor::audioProcessorParameterChangeGestureBegin (juce::AudioProcessor*, int index)       { noteEdit ({ Move::begin, index, 0.0f }); }
void PluginProcessor::audioProcessorParameterChangeGestureEnd (juce::AudioProcessor*, int index)         { noteEdit ({ Move::end, index, 0.0f }); }

void PluginProcessor::audioProcessorChanged (juce::AudioProcessor*, const ChangeDetails& details)
{
    if (details.latencyChanged)
        late = juce::jlimit (0, 1 << 18, instance->getLatencySamples());
    if ((details.programChanged || details.nonParameterStateChanged) && juce::MessageManager::existsAndIsCurrentThread())
    {
        edited = true;
        lastEdit = juce::Time::getMillisecondCounter();
    }
}

bool PluginProcessor::takeEdited()
{
    return edited && juce::Time::getMillisecondCounter() - lastEdit > 400 && std::exchange (edited, false);
}

void PluginProcessor::reset()
{
    resetWanted = true;
}

void PluginProcessor::automate (int index, float value) noexcept
{
    if (instance == nullptr || ! juce::isPositiveAndBelow (index, (int) lastAutomated.size()))
        return;
    auto& last = lastAutomated[(size_t) index];
    if (std::abs (last - value) > 1.0e-5f)
        instance->getParameters().getUnchecked (index)->setValue (last = value);
}

void PluginProcessor::processWhole (float* left, float* right, int numSamples, const NoteBuffer& notes, const PlayContext& context) noexcept
{
    if (instance == nullptr)
        return;
    const juce::ScopedTryLock ready (instance->getCallbackLock());
    if (! ready.isLocked())
        return;   // its settings are being changed: a few milliseconds without it
    if (resetWanted.exchange (false))
        instance->reset();

    midi.clear();
    for (int i = 0; i < notes.count; ++i)
    {
        const auto& event = notes.events[(size_t) i];
        const int at = juce::jlimit (0, numSamples - 1, event.offset);
        if (event.pitch < 0)
        {
            for (int pitch = 0; pitch < 128; ++pitch)
                if (sounding[(size_t) pitch])
                    midi.addEvent (juce::MidiMessage::noteOff (1, pitch), at);
            sounding.reset();
        }
        else
        {
            sounding[(size_t) event.pitch] = event.velocity > 0.0f;
            midi.addEvent (event.velocity > 0.0f ? juce::MidiMessage::noteOn (1, event.pitch, event.velocity) : juce::MidiMessage::noteOff (1, event.pitch), at);
        }
    }

    auto& p = playHead.position;
    p.setBpm (context.bpm);
    p.setPpqPosition (context.beat);
    p.setIsPlaying (context.playing);
    const double seconds = context.beat * 60.0 / context.bpm;
    p.setTimeInSeconds (seconds);
    p.setTimeInSamples ((juce::int64) std::llround (seconds * context.rate));
    p.setTimeSignature (juce::AudioPlayHead::TimeSignature { context.beatsPerBar, context.beatUnit });
    const double bar = context.beatsPerBar * 4.0 / context.beatUnit;
    p.setPpqPositionOfLastBarStart (std::floor (context.beat / bar) * bar);

    const int ins = instance->getTotalNumInputChannels(), outs = instance->getTotalNumOutputChannels();
    juce::AudioBuffer<float> block (buffer.getArrayOfWritePointers(), buffer.getNumChannels(), numSamples);
    block.clear();
    if (ins == 1)
        for (int n = 0; n < numSamples; ++n)
            block.setSample (0, n, 0.5f * (left[n] + right[n]));
    else if (ins > 1)
    {
        block.copyFrom (0, 0, left, numSamples);
        block.copyFrom (1, 0, right, numSamples);
    }
    instance->processBlock (block, midi);
    if (outs > 0)
    {
        std::copy_n (block.getReadPointer (0), numSamples, left);
        std::copy_n (block.getReadPointer (outs > 1 ? 1 : 0), numSamples, right);
    }
}

//==============================================================================
PluginStore& PluginStore::get()
{
    static PluginStore store;
    return store;
}

PluginStore::PluginStore() : Thread ("Root plugin scan")
{
    juce::addDefaultFormatsToManager (formats);
}

PluginStore::~PluginStore()    { stopThread (5000); }

void PluginStore::open (const juce::File& file, const juce::File& scanner)
{
    listFile = file;
    program = scanner;
    found.clear();
    extraFolders.clear();
    if (const auto xml = juce::parseXML (listFile); xml != nullptr && xml->hasTagName ("PLUGINS"))
        for (const auto* item : xml->getChildIterator())
        {
            if (item->hasTagName ("FOLDER"))
                extraFolders.add (item->getStringAttribute ("path"));
            else if (item->hasTagName ("FILE"))
                found[item->getStringAttribute ("path")] = { item->getStringAttribute ("changed").getLargeIntValue(), item->getBoolAttribute ("good"),
                                                             std::make_shared<juce::XmlElement> (*item) };
        }
    rebuild();
}

void PluginStore::close()
{
    stopThread (5000);
}

void PluginStore::save() const
{
    juce::XmlElement xml ("PLUGINS");
    for (const auto& folder : extraFolders)
        xml.createNewChildElement ("FOLDER")->setAttribute ("path", folder);
    for (const auto& [path, item] : found)
    {
        auto* e = item.details != nullptr ? new juce::XmlElement (*item.details) : new juce::XmlElement ("FILE");
        e->setAttribute ("path", path);
        e->setAttribute ("changed", juce::String (item.changed));
        e->setAttribute ("good", item.good);
        xml.addChildElement (e);
    }
    listFile.getParentDirectory().createDirectory();
    xml.writeTo (listFile);
}

/** Makes the catalogue entries from what was found. Entries that are in use stay where they are in memory. */
void PluginStore::rebuild()
{
    for (auto& [type, entry] : entries)
        entry->info.missing = true;
    for (const auto& [path, item] : found)
    {
        if (! item.good || item.details == nullptr)
            continue;
        for (const auto* one : item.details->getChildWithTagNameIterator ("ONE"))
        {
            juce::PluginDescription description;
            if (const auto* d = one->getChildByName ("PLUGIN"); d == nullptr || ! description.loadFromXml (*d))
                continue;
            const auto type = kPrefix + description.createIdentifierString();
            auto& entry = entries[type];
            if (entry == nullptr)
                entry = std::make_unique<Entry>();
            entry->description = description;
            auto& info = entry->info;
            info.id = type;
            info.name = description.name;
            info.module = "kiln";
            info.section = "Your plugins";
            info.category = description.manufacturerName;
            info.blurb = description.category.isNotEmpty() ? description.category.replace ("|", ", ") : description.descriptiveName;
            info.kind = description.isInstrument ? DeviceKind::instrument : DeviceKind::effect;
            info.plugin = true;
            info.missing = false;
            info.params.clear();
            for (const auto* p : one->getChildWithTagNameIterator ("PARAM"))
                info.params.push_back ({ p->getStringAttribute ("id"), p->getStringAttribute ("name"), 0.0f, {}, p->getIntAttribute ("steps") });
        }
    }
    sendChangeMessage();
}

std::vector<const DeviceInfo*> PluginStore::getAll() const
{
    std::vector<const DeviceInfo*> all;
    for (const auto& [type, entry] : entries)
        if (! entry->info.missing)
            all.push_back (&entry->info);
    std::sort (all.begin(), all.end(), [] (const auto* a, const auto* b) { return a->name.compareIgnoreCase (b->name) < 0; });
    return all;
}

const DeviceInfo* PluginStore::find (const juce::String& type) const
{
    const auto entry = entries.find (type);
    return entry != entries.end() ? &entry->second->info : nullptr;
}

const DeviceInfo* PluginStore::expect (const juce::String& type, const juce::String& name, bool instrument)
{
    if (! type.startsWith (kPrefix))
        return nullptr;
    auto& entry = entries[type];
    if (entry == nullptr)
    {
        entry = std::make_unique<Entry>();
        auto& info = entry->info;
        info.id = type;
        info.name = name.isNotEmpty() ? name : juce::String ("Unknown plugin");
        info.module = "kiln";
        info.section = "Your plugins";
        info.kind = instrument ? DeviceKind::instrument : DeviceKind::effect;
        info.plugin = info.missing = true;
    }
    return &entry->info;
}

std::unique_ptr<DeviceProcessor> PluginStore::create (const DeviceInfo& info, double rate, bool offline, juce::String* error)
{
    std::unique_ptr<juce::AudioPluginInstance> instance;
    juce::String problem;
    if (const auto entry = entries.find (info.id); entry != entries.end() && ! info.missing)
        instance = formats.createPluginInstance (entry->second->description, rate, kLongestBlock, problem);
    if (error != nullptr)
        *error = problem;
    return std::make_unique<PluginProcessor> (std::move (instance), info.kind == DeviceKind::instrument, rate, offline);
}

//==============================================================================
juce::StringArray PluginStore::getFolders() const
{
    juce::StringArray folders;
    for (auto* format : formats.getFormats())
        if (format->getName() == "VST3")
        {
            const auto path = format->getDefaultLocationsToSearch();
            for (int i = 0; i < path.getNumPaths(); ++i)
                folders.add (path[i].getFullPathName());
        }
    return folders;
}

void PluginStore::setExtraFolders (const juce::StringArray& folders)
{
    if (isScanning())
        return;
    extraFolders = folders;
    save();
    sendChangeMessage();
}

juce::StringArray PluginStore::getFailed() const
{
    juce::StringArray failed;
    if (! isScanning())
        for (const auto& [path, item] : found)
            if (! item.good)
                failed.add (juce::File (path).getFileNameWithoutExtension());
    return failed;
}

void PluginStore::scan (bool tryFailedAgain)
{
    if (isScanning())
        return;
    retry = tryFailedAgain;
    startThread (Priority::background);
    sendChangeMessage();
}

void PluginStore::stopScan()    { signalThreadShouldExit(); }

void PluginStore::run()
{
    const auto say = [this] (const juce::String& text)
    {
        {
            const juce::ScopedLock l (lock);
            progress = text;
        }
        sendChangeMessage();
    };
    say ("Looking for plugins");

    juce::FileSearchPath path;
    auto folders = getFolders();
    folders.addArray (extraFolders);
    folders.removeDuplicates (true);
    for (const auto& folder : folders)
        path.add (juce::File (folder));
    juce::StringArray files;
    for (auto* format : formats.getFormats())
        if (format->getName() == "VST3")
            files = format->searchPathsForPlugins (path, true, false);

    auto next = found;   // only this thread touches the list while it runs, and it's swapped in at the end
    for (auto item = next.begin(); item != next.end();)
        item = files.contains (item->first) ? std::next (item) : next.erase (item);

    for (int i = 0; i < files.size() && ! threadShouldExit(); ++i)
    {
        const juce::File file (files[i]);
        auto& item = next[files[i]];
        const auto changed = file.getLastModificationTime().toMilliseconds();
        if (item.changed == changed && (item.good || ! retry))
            continue;
        say ("Checking " + file.getFileNameWithoutExtension() + " (" + juce::String (i + 1) + " of " + juce::String (files.size()) + ")");

        const juce::TemporaryFile answer (".xml");
        juce::ChildProcess child;
        bool started = child.start ({ program.getFullPathName(), kScanArgument, file.getFullPathName(), answer.getFile().getFullPathName() }, 0);
        for (int waited = 0; started && child.isRunning() && waited < 60000 && ! threadShouldExit(); waited += 50)
            wait (50);
        if (child.isRunning())
        {
            child.kill();
            if (threadShouldExit())
            {
                next.erase (files[i]);   // it's not the plugin's fault
                break;
            }
        }
        auto details = juce::parseXML (answer.getFile());
        item = { changed, details != nullptr && details->getNumChildElements() > 0, std::shared_ptr<juce::XmlElement> (std::move (details)) };
    }

    juce::MessageManager::callAsync ([this, next = std::move (next)] () mutable
    {
        waitForThreadToExit (2000);
        found = std::move (next);
        save();
        rebuild();
    });
}

bool PluginStore::scanOne (const juce::StringArray& arguments)
{
    const int at = arguments.indexOf (kScanArgument);
    if (at < 0 || at + 2 >= arguments.size())
        return false;
    const juce::File output (arguments[at + 2].unquoted());
    juce::AudioPluginFormatManager formats;
    juce::addDefaultFormatsToManager (formats);
    juce::OwnedArray<juce::PluginDescription> types;
    for (auto* format : formats.getFormats())
        if (format->getName() == "VST3")
            format->findAllTypesForFile (types, arguments[at + 1].unquoted());

    juce::XmlElement xml ("FILE");
    for (const auto* type : types)
    {
        // Open it for real, so one that can't be used never makes the list.
        juce::String error;
        const auto instance = formats.createPluginInstance (*type, 48000.0, kLongestBlock, error);
        if (instance == nullptr)
            continue;
        instance->prepareToPlay (48000.0, kLongestBlock);
        auto* one = xml.createNewChildElement ("ONE");
        one->addChildElement (type->createXml().release());
        // Plugins made with some toolkits end with a row of stand-ins for MIDI controllers. Those aren't knobs.
        const auto& parameters = instance->getParameters();
        int real = juce::jmin (2000, parameters.size());
        while (real > 0 && parameters[real - 1]->getName (60).startsWith ("MIDI CC "))
            --real;
        int count = 0;
        for (const auto* parameter : parameters)
        {
            if (++count > real)
                break;
            const auto* hosted = dynamic_cast<const juce::HostedAudioProcessorParameter*> (parameter);
            auto* p = one->createNewChildElement ("PARAM");
            p->setAttribute ("id", hosted != nullptr ? hosted->getParameterID() : juce::String (count - 1));
            p->setAttribute ("name", parameter->getName (60));
            p->setAttribute ("steps", parameter->isDiscrete() && parameter->getNumSteps() < 1000 ? parameter->getNumSteps() : 0);
        }
        instance->releaseResources();
    }
    return xml.writeTo (output);
}

} // namespace root
