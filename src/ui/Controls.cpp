#include "Controls.h"
#include "Routing.h"

namespace root
{

static const juce::NormalisableRange<double>& faderRange()
{
    static const auto range = []
    {
        juce::NormalisableRange<double> r (-60.0, 6.0);
        r.setSkewForCentre (-12.0);
        return r;
    }();
    return range;
}

double toProportion (const Control& control, float value)
{
    const auto range = control.getRange();
    value = range.clipValue (value);
    return control.isVolume() ? faderRange().convertTo0to1 ((double) value) : (double) ((value - range.getStart()) / range.getLength());
}

float fromProportion (const Control& control, double proportion)
{
    proportion = juce::jlimit (0.0, 1.0, proportion);
    const auto range = control.getRange();
    return control.isVolume() ? (float) faderRange().convertFrom0to1 (proportion) : range.getStart() + range.getLength() * (float) proportion;
}

void automate (Context& c, int trackId, const Control& control)
{
    if (c.session.getProject().findLane (trackId, control) == nullptr)
        c.session.edit ([&] (Project& p) { p.addLane (trackId, control); });
    c.view.showAutomation (trackId, true);
}

void toggleAutomation (Context& c, int trackId)
{
    const auto* lanes = c.session.getProject().findAutomation (trackId);
    if (lanes == nullptr)
        return;
    if (lanes->empty())
        automate (c, trackId, Control::volume());
    else
        c.view.showAutomation (trackId, ! c.view.isShowingAutomation (trackId));
}

juce::PopupMenu makeAutomationMenu (Context& c, int trackId)
{
    const auto& p = c.session.getProject();
    const bool canEdit = ! c.session.isRecording();
    juce::PopupMenu menu;
    const auto add = [&] (juce::PopupMenu& to, const juce::String& name, const Control& control)
    {
        to.addItem (name, canEdit, p.findLane (trackId, control) != nullptr, [&c, trackId, control] { automate (c, trackId, control); });
    };
    add (menu, "Volume", Control::volume());
    if (const auto* track = p.findTrack (trackId))
    {
        add (menu, "Pan", Control::pan());
        for (const auto& send : track->sends)
            add (menu, p.getControlName (trackId, Control::send (send.target)), Control::send (send.target));
    }
    if (const auto* chain = p.findChain (trackId); chain != nullptr && ! chain->empty())
    {
        menu.addSeparator();
        for (const auto& device : *chain)
        {
            const auto* info = findDevice (device.type);
            if (info == nullptr || info->params.empty())
                continue;
            juce::PopupMenu knobs, more;
            for (size_t i = 0; i < info->params.size() && i < 1000; ++i)
            {
                // Some plugins have hundreds of knobs: those get menus of forty at a time.
                add (more, info->params[i].label, Control::device (device.id, (int) i));
                if (info->params.size() > 40 && (i % 40 == 39 || i + 1 == info->params.size()))
                    knobs.addSubMenu (juce::String (i / 40 * 40 + 1) + " to " + juce::String (i + 1), std::exchange (more, {}));
            }
            menu.addSubMenu (info->name, info->params.size() <= 40 ? more : knobs);
        }
    }
    return menu;
}

//==============================================================================
int addGroup (Context& c, const std::function<void (Project&, int)>& then)
{
    int id = 0;
    c.session.edit ([&] (Project& p)
    {
        id = p.addGroup().id;
        if (then)
            then (p, id);
    });
    return id;
}

juce::String getOutputName (const Project& project, const Track& track)
{
    const auto* group = project.findTrack (track.output);
    return group != nullptr ? group->name : DirectOut::is (track.output) ? getPairName (DirectOut::channelOf (track.output), false) : juce::String ("Mix Bus");
}

juce::PopupMenu makeOutputMenu (Context& c, int trackId)
{
    const auto& p = c.session.getProject();
    const auto* track = p.findTrack (trackId);
    juce::PopupMenu menu;
    if (track == nullptr)
        return menu;
    const auto choose = [&c, trackId] (int output)
    {
        return [&c, trackId, output] { c.session.edit ([=] (Project& project) { if (auto* t = project.findTrack (trackId)) t->output = output; }); };
    };
    menu.addItem ("Mix Bus", true, track->output == 0, choose (0));
    for (const auto& group : p.tracks)
        if (group.isGroup && group.id != trackId)
            menu.addItem (group.name, p.canRoute (trackId, group.id), track->output == group.id, choose (group.id));
    menu.addSeparator();
    menu.addSubMenu ("Straight out, past the Mix Bus", makePairMenu (c, false, DirectOut::is (track->output) ? DirectOut::channelOf (track->output) : -1, [choose] (int channel) { choose (DirectOut::to (channel))(); }));
    menu.addItem ("New group", ! c.session.isRecording(), false, [&c, trackId]
    {
        addGroup (c, [trackId] (Project& project, int group) { if (auto* t = project.findTrack (trackId)) t->output = group; });
    });
    return menu;
}

//==============================================================================
void askForText (juce::Component* parent, const juce::String& title, const juce::String& text, const juce::String& button,
                 std::function<void (const juce::String&)> then)
{
    auto* window = new juce::AlertWindow (title, {}, juce::MessageBoxIconType::NoIcon, parent);
    window->addTextEditor ("text", text);
    window->addButton (button, 1, juce::KeyPress (juce::KeyPress::returnKey));
    window->addButton ("Cancel", 0, juce::KeyPress (juce::KeyPress::escapeKey));
    window->enterModalState (true, juce::ModalCallbackFunction::create ([window, then = std::move (then)] (int result)
    {
        const auto typed = window->getTextEditorContents ("text").trim();
        if (result == 1 && typed.isNotEmpty())
            then (typed);
    }), true);
    // The name can be typed over straight away: nothing else in it asks for the keyboard. Enter and Escape work all the same.
    for (int i = 0; i < window->getNumButtons(); ++i)
        if (auto* its = window->getButton (i))
            its->setWantsKeyboardFocus (false);
    if (auto* editor = window->getTextEditor ("text"))
    {
        editor->selectAll();
        editor->grabKeyboardFocus();
    }
}

void connectSlider (Context& c, juce::Slider& slider, std::function<int()> trackId, const Control& control)
{
    slider.onDragStart = [&c, trackId, control] { c.session.beginControl (trackId(), control); };
    slider.onDragEnd = [&c] { c.session.endControl(); };
    slider.onValueChange = [&c, &slider, trackId, control] { c.session.moveControl (trackId(), control, (float) slider.getValue()); };
    if (auto* own = dynamic_cast<MenuSlider*> (&slider))
        own->onMenu = [&c, own, trackId, control]
        {
            juce::PopupMenu menu;
            const int track = trackId();
            const auto& p = c.session.getProject();
            menu.addSectionHeader (p.getControlName (track, control));
            menu.addItem (p.findLane (track, control) != nullptr ? "Show its automation" : "Automate", ! c.session.isRecording(), false,
                          [&c, track, control] { automate (c, track, control); });
            menu.addItem ("Reset    double-click", [own] { own->setValue (own->getDoubleClickReturnValue(), juce::sendNotificationSync); });
            menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*own));
        };
}

//==============================================================================
TrackPicker::TrackPicker (Context context, bool withMaster) : Button ("Track"), c (context), master (withMaster)
{
    setTooltip ("Pick a track. The up and down arrow keys do it too");
    onClick = [this] { showTracks(); };
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
}

TrackPicker::~TrackPicker()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void TrackPicker::showTracks()
{
    juce::PopupMenu menu;
    const auto add = [&] (const juce::String& name, juce::Colour colour, int id)
    {
        juce::PopupMenu::Item item (name);
        item.colour = colour;
        item.isTicked = c.view.selectedTrack == id;
        item.action = [&view = c.view, id] { view.select (id, 0); };
        menu.addItem (std::move (item));
    };
    for (const auto& track : c.session.getProject().tracks)
        add (track.name, juce::Colour (track.colour).brighter (0.2f), track.id);
    if (master)
        add ("Mix Bus", Colours::text, Project::kMaster);
    menu.addSeparator();
    menu.addItem ("New track", ! c.session.isRecording(), false, [this]
    {
        int id = 0;
        c.session.edit ([&] (Project& p) { id = p.addTrack ({}).id; });
        c.view.select (id, 0);
    });
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (*this).withDeletionCheck (*this));
}

void TrackPicker::paintButton (juce::Graphics& g, bool over, bool down)
{
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    const bool isMaster = c.view.selectedTrack == Project::kMaster;
    const auto label = track != nullptr ? track->name : isMaster ? juce::String ("Mix Bus") : juce::String ("Pick a track");
    const auto type = font (16.0f, Weight::semibold);
    const float height = (float) getHeight(), room = (float) getWidth() - 50.0f, width = juce::jmin (room, juce::GlyphArrangement::getStringWidth (type, label) + 2.0f);
    if (over || down)
        glass::draw (g, { 0.0f, 1.0f, width + 48.0f, height - 2.0f }, (height - 2.0f) * 0.5f, glass::Piece::card, juce::Colours::white, down ? 0.05f : 0.12f);
    glass::drawLight (g, { 13.0f, height * 0.5f }, 10.0f, track != nullptr ? juce::Colour (track->colour) : isMaster ? Colours::text : Colours::muted, 1.0f);
    g.setColour (Colours::text);
    g.setFont (type);
    g.drawText (label, juce::Rectangle<float> (26.0f, 0.0f, width, height), juce::Justification::centredLeft, true);
    juce::Path arrow;
    const float x = 26.0f + width + 10.0f;
    arrow.startNewSubPath (x - 4.0f, height * 0.5f - 2.0f);
    arrow.lineTo (x, height * 0.5f + 2.0f);
    arrow.lineTo (x + 4.0f, height * 0.5f - 2.0f);
    g.setColour (Colours::muted);
    g.strokePath (arrow, juce::PathStrokeType (1.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

} // namespace root
