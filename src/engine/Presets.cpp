#include "Presets.h"

namespace root
{

static constexpr const char* kSuffix = ".rootpreset";

static juce::File& chosenFolder()
{
    static juce::File folder;
    return folder;
}

juce::File Presets::getFolder()
{
    return chosenFolder() != juce::File() ? chosenFolder() : juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Root Presets");
}

void Presets::setFolder (const juce::File& folder)    { chosenFolder() = folder; }

static juce::File folderOf (const DeviceInfo& device)
{
    const auto maker = device.plugin ? juce::String ("Plugins") : device.module.substring (0, 1).toUpperCase() + device.module.substring (1);
    return Presets::getFolder().getChildFile (maker).getChildFile (juce::File::createLegalFileName (device.name));
}

static juce::File chainFolder()    { return Presets::getFolder().getChildFile ("Chains"); }

static juce::StringArray namesIn (const juce::File& folder)
{
    juce::StringArray names;
    for (const auto& file : folder.findChildFiles (juce::File::findFiles, false, juce::String ("*") + kSuffix))
        names.add (file.getFileNameWithoutExtension());
    names.sortNatural();
    return names;
}

static juce::Result write (const juce::File& folder, const juce::String& name, const std::vector<DeviceState>& devices)
{
    const auto safeName = juce::File::createLegalFileName (name.trim());
    if (safeName.isEmpty())
        return juce::Result::fail ("Give it a name first.");
    auto* top = new juce::DynamicObject();
    const juce::var document (top);
    top->setProperty ("format", "root-preset");
    top->setProperty ("version", 1);
    top->setProperty ("devices", devicesToVar (devices));
    if (! folder.createDirectory() || ! folder.getChildFile (safeName + kSuffix).replaceWithText (juce::JSON::toString (document)))
        return juce::Result::fail ("Root can't write to " + folder.getFullPathName() + ".");
    return juce::Result::ok();
}

static std::vector<DeviceState> read (const juce::File& file)
{
    std::vector<DeviceState> devices;
    const auto document = juce::JSON::parse (file.loadFileAsString());
    if (document["format"].toString() == "root-preset")
        for (int i = 0; i < juce::jmin (Project::kMaxDevices, document["devices"].size()); ++i)
            if (auto device = deviceFromVar (document["devices"][i]))
                devices.push_back (std::move (*device));
    return devices;
}

juce::StringArray Presets::list (const DeviceInfo& device)                               { return namesIn (folderOf (device)); }
juce::Result Presets::save (const DeviceState& device, const juce::String& name)        { return write (folderOf (*findDevice (device.type)), name, { device }); }
void Presets::remove (const DeviceInfo& device, const juce::String& name)               { folderOf (device).getChildFile (name + kSuffix).moveToTrash(); }
juce::Result Presets::saveChain (const std::vector<DeviceState>& chain, const juce::String& name)    { return write (chainFolder(), name, chain); }
void Presets::removeChain (const juce::String& name)                                    { chainFolder().getChildFile (name + kSuffix).moveToTrash(); }

std::optional<DeviceState> Presets::load (const DeviceInfo& device, const juce::String& name)
{
    auto devices = read (folderOf (device).getChildFile (name + kSuffix));
    if (devices.size() != 1 || devices.front().type != device.id)
        return {};
    return std::move (devices.front());
}

//==============================================================================
/** Starting points for common jobs. A setting is a knob and where it's turned to. */
struct BuiltInChain
{
    struct Machine { const char* type; std::vector<std::pair<const char*, float>> settings; };
    const char* name;
    std::vector<Machine> machines;
};

static const std::vector<BuiltInChain>& builtInChains()
{
    static const std::vector<BuiltInChain> chains {
        { "Clear lead vocal", { { "echo.channel", {} }, { "echo.space", { { "echoes", 0.12f }, { "room", 0.22f } } } } },
        { "Tuned pop vocal", { { "echo.tune", {} }, { "echo.channel", { { "comp", 0.6f }, { "air", 0.4f } } }, { "echo.double", { { "mix", 0.25f } } }, { "echo.space", {} } } },
        { "Close rap vocal", { { "echo.channel", { { "comp", 0.7f }, { "warmth", 0.4f } } }, { "kiln.softceil", {} }, { "echo.space", { { "echoes", 0.1f }, { "room", 0.08f } } } } },
        { "Wide backing vocals", { { "echo.channel", { { "body", 0.35f } } }, { "echo.double", { { "mix", 0.6f } } }, { "echo.space", { { "room", 0.45f } } } } },
        { "Clean electric guitar", { { "stomp.squeeze", {} }, { "stomp.amber", { { "gain", 0.3f } } }, { "stomp.spring", {} } } },
        { "Crunch guitar", { { "stomp.overdrive", {} }, { "stomp.thicket", {} } } },
        { "Lead guitar", { { "stomp.gate", {} }, { "stomp.boost", {} }, { "stomp.timberwolf", {} }, { "stomp.delay", { { "mix", 0.25f } } } } },
        { "Bass, ready to mix", { { "stomp.squeeze", {} }, { "stomp.eq", {} }, { "stomp.loam", {} } } },
        { "Drum group", { { "kiln.gritbus", { { "mix", 0.35f }, { "drive", 0.25f } } } } },
        { "Gentle master", { { "kiln.polishstereobus", {} } } },
        { "Loud master", { { "kiln.radiomasterpop", {} }, { "kiln.clubmastermax", { { "drive", 0.2f } } } } },
        { "Acoustic songwriter", { { "stomp.acoustic", {} }, { "stomp.squeeze", {} }, { "stomp.spring", { { "mix", 0.15f } } } } },
        { "Late night keys", { { "stomp.keys", {} }, { "stomp.tremolo", {} }, { "stomp.chorus", {} } } }
    };
    return chains;
}

std::vector<Presets::Chain> Presets::listChains()
{
    std::vector<Chain> all;
    for (const auto& chain : builtInChains())
        all.push_back ({ chain.name, true, std::any_of (chain.machines.begin(), chain.machines.end(), [] (const auto& m) { return findDevice (m.type)->kind != DeviceKind::effect; }) });
    for (const auto& name : namesIn (chainFolder()))
    {
        const auto devices = read (chainFolder().getChildFile (name + kSuffix));
        all.push_back ({ name, false, std::any_of (devices.begin(), devices.end(), [] (const DeviceState& d) { return findDevice (d.type)->kind != DeviceKind::effect; }) });
    }
    return all;
}

std::vector<DeviceState> Presets::loadChain (const juce::String& name, bool builtIn)
{
    if (! builtIn)
        return read (chainFolder().getChildFile (name + kSuffix));
    std::vector<DeviceState> devices;
    for (const auto& chain : builtInChains())
        if (name == chain.name)
            for (const auto& machine : chain.machines)
            {
                const auto& info = *findDevice (machine.type);
                auto device = makeDeviceState (info);
                for (const auto& [knob, value] : machine.settings)
                    if (const int index = info.findParam (knob); index >= 0)
                        device.values[(size_t) index] = value;
                    else
                        jassertfalse;
                devices.push_back (std::move (device));
            }
    return devices;
}

} // namespace root
