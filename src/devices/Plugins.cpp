#include "Plugins.h"
#include "RemotePlugin.h"

namespace root
{

static constexpr int kLongestBlock = 512;

/** Plain stereo where the plugin agrees, with its sidechain on. Otherwise it keeps its own layout. */
static void arrange (juce::AudioPluginInstance& plugin)
{
    const auto stereo = juce::AudioChannelSet::stereo(), mono = juce::AudioChannelSet::mono();
    auto layout = plugin.getBusesLayout();
    if (! layout.inputBuses.isEmpty() && layout.getMainInputChannelSet() != juce::AudioChannelSet::disabled())
        layout.inputBuses.getReference (0) = stereo;
    if (! layout.outputBuses.isEmpty())
        layout.outputBuses.getReference (0) = stereo;
    plugin.setBusesLayout (layout);
    for (const auto& key : { stereo, mono })
    {
        layout = plugin.getBusesLayout();
        if (layout.inputBuses.size() < 2)
            break;
        layout.inputBuses.getReference (1) = key;
        if (plugin.setBusesLayout (layout))
            break;
    }
}

std::unique_ptr<PluginProcessor> PluginProcessor::open (juce::AudioPluginFormatManager& formats, const juce::PluginDescription& description, double rate, bool offline, juce::String& error)
{
    auto instance = formats.createPluginInstance (description, rate, kLongestBlock, error);
    if (instance == nullptr)
        return nullptr;
    arrange (*instance);
    std::unique_ptr<juce::AudioPluginInstance> twin;
    if (! description.isInstrument && instance->getMainBusNumInputChannels() == 1 && instance->getMainBusNumOutputChannels() == 1)
    {
        juce::String ignored;
        twin = formats.createPluginInstance (description, rate, kLongestBlock, ignored);
        if (twin != nullptr)
            arrange (*twin);
    }
    return std::make_unique<PluginProcessor> (std::move (instance), std::move (twin), rate, offline);
}

PluginProcessor::PluginProcessor (std::unique_ptr<juce::AudioPluginInstance> plugin, std::unique_ptr<juce::AudioPluginInstance> other, double rate, bool offline)
    : instance (std::move (plugin)), twin (std::move (other))
{
    if (instance == nullptr)
        return;
    for (auto* one : { instance.get(), twin.get() })
    {
        if (one == nullptr)
            continue;
        one->setPlayHead (&playHead);
        one->setNonRealtime (offline);
        one->setRateAndBufferSizeDetails (rate, kLongestBlock);
        one->prepareToPlay (rate, kLongestBlock);
    }
    const int channels = juce::jmax (2, instance->getTotalNumInputChannels(), instance->getTotalNumOutputChannels());
    buffer.setSize (channels, kLongestBlock);
    twinBuffer.setSize (twin != nullptr ? channels : 0, kLongestBlock);
    if (instance->getBusCount (true) > 1 && instance->getChannelCountOfBus (true, 1) > 0)
    {
        keyChannel = instance->getChannelIndexInProcessBlockBuffer (true, 1, 0);
        keyChannels = instance->getChannelCountOfBus (true, 1);
    }
    midi.ensureSize (8192);
    twinMidi.ensureSize (8192);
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
    if (twin != nullptr)
        twin->setPlayHead (nullptr);
    if (! juce::MessageManager::existsAndIsCurrentThread())   // plugins expect to be taken down where they were made
        juce::MessageManager::callAsync ([dying = std::shared_ptr<juce::AudioPluginInstance> (instance.release()),
                                          other = std::shared_ptr<juce::AudioPluginInstance> (twin.release())] {});
}

juce::String PluginProcessor::getState()
{
    if (instance == nullptr)
        return {};
    juce::MemoryBlock block;
    instance->getStateInformation (block);
    return lastState = block.toBase64Encoding();   // giving this back changes nothing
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
        if (twin != nullptr)
            twin->setStateInformation (block.getData(), (int) block.getSize());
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

void PluginProcessor::audioProcessorParameterChanged (juce::AudioProcessor*, int index, float value)
{
    if (twin != nullptr && juce::isPositiveAndBelow (index, twin->getParameters().size()))
        twin->getParameters().getUnchecked (index)->setValue (value);
    noteEdit ({ Move::change, index, value });
}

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
    if (! edited || juce::Time::getMillisecondCounter() - lastEdit <= 400)
        return false;
    edited = false;
    juce::MemoryBlock block;
    if (twin != nullptr)   // it may be something that isn't a knob
        if (instance->getStateInformation (block); ! block.isEmpty())
        {
            const juce::ScopedLock waiting (instance->getCallbackLock());
            twin->setStateInformation (block.getData(), (int) block.getSize());
        }
    return true;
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
    {
        instance->getParameters().getUnchecked (index)->setValue (last = value);
        if (twin != nullptr && index < twin->getParameters().size())
            twin->getParameters().getUnchecked (index)->setValue (value);
    }
}

void PluginProcessor::processWhole (float* left, float* right, int numSamples, const NoteBuffer& notes, const PlayContext& context) noexcept
{
    if (instance == nullptr)
        return;
    const juce::ScopedTryLock ready (instance->getCallbackLock());
    if (! ready.isLocked())
        return;   // its settings are being changed: a few milliseconds without it
    if (resetWanted.exchange (false))
    {
        instance->reset();
        if (twin != nullptr)
            twin->reset();
    }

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

    const int ins = instance->getMainBusNumInputChannels(), outs = instance->getMainBusNumOutputChannels();
    juce::AudioBuffer<float> block (buffer.getArrayOfWritePointers(), buffer.getNumChannels(), numSamples);
    block.clear();
    if (keyChannel >= 0 && context.keyL != nullptr)
    {
        block.copyFrom (keyChannel, 0, context.keyL, numSamples);
        if (keyChannels > 1)
            block.copyFrom (keyChannel + 1, 0, context.keyR, numSamples);
        else
        {
            block.addFrom (keyChannel, 0, context.keyR, numSamples);
            block.applyGain (keyChannel, 0, numSamples, 0.5f);
        }
    }
    if (twin != nullptr)   // one for each side
    {
        juce::AudioBuffer<float> other (twinBuffer.getArrayOfWritePointers(), twinBuffer.getNumChannels(), numSamples);
        for (int ch = 0; ch < other.getNumChannels(); ++ch)
            other.copyFrom (ch, 0, block, ch, 0, numSamples);
        if (keyChannel >= 0 && keyChannels == 1 && context.keyL != nullptr)
        {
            block.copyFrom (keyChannel, 0, context.keyL, numSamples);
            other.copyFrom (keyChannel, 0, context.keyR, numSamples);
        }
        block.copyFrom (0, 0, left, numSamples);
        other.copyFrom (0, 0, right, numSamples);
        twinMidi.clear();
        twinMidi.addEvents (midi, 0, numSamples, 0);
        instance->processBlock (block, midi);
        twin->processBlock (other, twinMidi);
        std::copy_n (block.getReadPointer (0), numSamples, left);
        std::copy_n (other.getReadPointer (0), numSamples, right);
        return;
    }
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
            info.takesKey = one->getBoolAttribute ("key");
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
    const auto alsoVst3 = [this] (const Entry& unit)
    {
        return std::any_of (entries.begin(), entries.end(), [&] (const auto& other)
        {
            return ! other.second->info.missing && other.second->description.pluginFormatName == "VST3" && other.second->info.name == unit.info.name
                && other.second->description.manufacturerName == unit.description.manufacturerName;
        });
    };
    for (const auto& [type, entry] : entries)
        if (! entry->info.missing && ! (entry->description.pluginFormatName == "AudioUnit" && alsoVst3 (*entry)))   // one of each is enough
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

std::unique_ptr<DeviceProcessor> PluginStore::create (const DeviceInfo& info, double rate, bool offline, bool separate)
{
    if (const auto entry = entries.find (info.id); entry != entries.end() && ! info.missing)
    {
        const auto& description = entry->second->description;
        if (separate)
            return std::make_unique<RemotePlugin> (program, description, rate, offline);
        juce::String problem;
        if (auto plugin = PluginProcessor::open (formats, description, rate, offline, problem))
            return plugin;
    }
    return std::make_unique<PluginProcessor> (nullptr, nullptr, rate, offline);
}

//==============================================================================
ScanReport::ScanReport (const juce::StringArray& arguments)
{
    const int at = arguments.indexOf (PluginStore::kScanArgument);
    if (at < 0 || at + 2 >= arguments.size())
        return;
    file = arguments[at + 1].unquoted();
    if (at + 3 < arguments.size())
        juce::File (arguments[at + 3].unquoted()).readLines (toSkip);
    auto stream = std::make_unique<juce::FileOutputStream> (juce::File (arguments[at + 2].unquoted()));
    if (stream->openedOk())
        output = std::move (stream);
}

void ScanReport::found (const juce::XmlElement& plugin)
{
    write ("ONE " + plugin.toString (juce::XmlElement::TextFormat().singleLine().withoutHeader()));
}

void ScanReport::write (const juce::String& line)
{
    output->writeText (line + "\n", false, false, nullptr);
    output->flush();   // whatever happens next, this much is known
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
        {
            if (! item.good && (item.details == nullptr || item.details->getChildByName ("BAD") == nullptr))
                failed.add (item.details != nullptr && item.details->hasAttribute ("name") ? item.details->getStringAttribute ("name")
                                                                                             : juce::File (path).getFileNameWithoutExtension());
            if (item.details != nullptr)
                for (const auto* bad : item.details->getChildWithTagNameIterator ("BAD"))   // some of the plugins in the file
                    failed.add (bad->getStringAttribute ("name"));
        }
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
    juce::AudioPluginFormat* units = nullptr;
    for (auto* format : formats.getFormats())
        if (format->getName() == "VST3")
            files.addArray (format->searchPathsForPlugins (path, true, false));
        else if (format->getName() == "AudioUnit" && findAudioUnits)
        {
            files.addArray ((units = format)->searchPathsForPlugins ({}, true, false));
            for (const auto* network : { "aufx,nsnd,appl", "aunt,nrcv,appl", "augn,nrcv,appl" })    // Apple's own two that send sound over a network:
                files.strings.removeIf ([network] (const auto& id) { return id.contains (network); });    // opening them makes macOS ask about the network
        }

    auto next = found;   // only this thread touches the list while it runs, and it's swapped in at the end
    for (auto item = next.begin(); item != next.end();)
        item = files.contains (item->first) ? std::next (item) : next.erase (item);

    for (int i = 0; i < files.size() && ! threadShouldExit(); ++i)
    {
        const bool isUnit = units != nullptr && units->fileMightContainThisPluginType (files[i]);
        const auto name = isUnit ? units->getNameOfPluginFromIdentifier (files[i]) : juce::File (files[i]).getFileNameWithoutExtension();
        auto& item = next[files[i]];
        auto changed = isUnit ? item.changed : juce::File (files[i]).getLastModificationTime().toMilliseconds();
        if (isUnit && item.good)   // no file to look at, but its version is known
        {
            juce::PluginDescription description;
            const auto* one = item.details->getChildByName ("ONE");
            const auto* plugin = one != nullptr ? one->getChildByName ("PLUGIN") : nullptr;
            if (plugin == nullptr || ! description.loadFromXml (*plugin) || units->pluginNeedsRescanning (description))
                ++changed;
        }
        else if (isUnit && item.details == nullptr)
            changed = item.changed + 1;
        const bool allGood = item.good && item.details->getChildByName ("BAD") == nullptr;
        if (item.changed == changed && (allGood || ! retry))
            continue;
        say ("Checking " + name + " (" + juce::String (i + 1) + " of " + juce::String (files.size()) + ")");
        item = look (files[i], name, " (" + juce::String (i + 1) + " of " + juce::String (files.size()) + ")");
        item.changed = changed;
        if (threadShouldExit())
            next.erase (files[i]);   // it wasn't finished, and that's not the plugin's fault
    }

    juce::MessageManager::callAsync ([this, next = std::move (next)] () mutable
    {
        waitForThreadToExit (2000);
        found = std::move (next);
        save();
        rebuild();
    });
}

/** Looks at one file, with a new copy of Root for each plugin in it that turns out to crash or hang. */
PluginStore::Found PluginStore::look (const juce::String& path, const juce::String& name, const juce::String& where)
{
    Found result;
    result.details = std::make_shared<juce::XmlElement> ("FILE");
    result.details->setAttribute ("name", name);
    juce::StringArray skipped;
    const juce::TemporaryFile skipFile (".txt");
    for (bool finished = false; ! finished && ! threadShouldExit();)
    {
        skipFile.getFile().replaceWithText (skipped.joinIntoString ("\n"));
        const juce::TemporaryFile answer (".txt");
        juce::ChildProcess child;
        const bool started = child.start ({ program.getFullPathName(), kScanArgument, path, answer.getFile().getFullPathName(),
                                            skipFile.getFile().getFullPathName() }, 0);
        // Any one plugin may take a minute. How long they all take together doesn't matter.
        juce::int64 written = 0;
        int count = 0;
        for (int waited = 0; started && child.isRunning() && waited < 60000 && ! threadShouldExit(); waited += 50)
        {
            wait (50);
            if (const auto now = answer.getFile().getSize(); now != written)
            {
                written = now;
                waited = 0;
                juce::StringArray lines;
                answer.getFile().readLines (lines);
                const int tried = (int) std::count_if (lines.begin(), lines.end(), [] (const auto& line) { return line.startsWith ("TRY "); });
                if (tried > 1 && std::exchange (count, tried) != tried)   // a shell, with many inside
                {
                    {
                        const juce::ScopedLock l (lock);
                        progress = "Checking " + name + where + ", plugin " + juce::String (tried + skipped.size());
                    }
                    sendChangeMessage();
                }
            }
        }
        if (child.isRunning())
            child.kill();

        juce::StringArray lines;
        answer.getFile().readLines (lines);
        juce::String trying, tryingName;
        for (const auto& line : lines)
        {
            if (line.startsWith ("TRY "))
            {
                trying = line.substring (4).upToFirstOccurrenceOf ("\t", false, false);
                tryingName = line.fromFirstOccurrenceOf ("\t", false, false);
            }
            else if (line.startsWith ("ONE "))
            {
                if (auto one = juce::parseXML (line.substring (4)); one != nullptr && ! skipped.contains (trying))
                {
                    result.details->addChildElement (one.release());
                    skipped.add (trying);     // no need to look at it again if a later one crashes
                    result.good = true;
                }
                trying.clear();
            }
            else if (line == "DONE")
                finished = true;
        }
        if (finished)
            break;
        if (trying.isEmpty() || skipped.contains (trying))
            break;   // it went wrong before, or after, looking at any one plugin
        skipped.add (trying);
        auto* bad = result.details->createNewChildElement ("BAD");
        bad->setAttribute ("id", trying);
        bad->setAttribute ("name", tryingName);
    }
    return result;
}

bool PluginStore::scanOne (const juce::StringArray& arguments)
{
    ScanReport report (arguments);
    if (! report.isValid())
        return false;
    juce::AudioPluginFormatManager formats;
    juce::addDefaultFormatsToManager (formats);
    juce::OwnedArray<juce::PluginDescription> types;
    for (auto* format : formats.getFormats())
        if (format->fileMightContainThisPluginType (report.getFile()))
            format->findAllTypesForFile (types, report.getFile());

    for (const auto* type : types)
    {
        const auto id = type->createIdentifierString();
        if (report.skips (id))
            continue;
        report.trying (id, type->name);
        // Open it for real, so one that can't be used never makes the list.
        juce::String error;
        const auto plugin = PluginProcessor::open (formats, *type, 48000.0, false, error);
        if (plugin == nullptr)
            continue;
        auto& instance = *plugin->getInstance();
        juce::XmlElement one ("ONE");
        one.addChildElement (type->createXml().release());
        one.setAttribute ("latency", plugin->latency());
        one.setAttribute ("key", instance.getBusCount (true) > 1);
        one.setAttribute ("pair", plugin->isPair());
        // Plugins made with some toolkits end with a row of stand-ins for MIDI controllers. Those aren't knobs.
        const auto& parameters = instance.getParameters();
        int real = juce::jmin (2000, parameters.size());
        while (real > 0 && parameters[real - 1]->getName (60).startsWith ("MIDI CC "))
            --real;
        for (int i = 0; i < real; ++i)
        {
            const auto* parameter = parameters[i];
            const auto* hosted = dynamic_cast<const juce::HostedAudioProcessorParameter*> (parameter);
            auto* p = one.createNewChildElement ("PARAM");
            p->setAttribute ("id", hosted != nullptr ? hosted->getParameterID() : juce::String (i));
            p->setAttribute ("name", parameter->getName (60));
            p->setAttribute ("steps", parameter->isDiscrete() && parameter->getNumSteps() < 1000 ? parameter->getNumSteps() : 0);
        }
        instance.releaseResources();
        report.found (one);
    }
    report.done();
    return true;
}

} // namespace root
