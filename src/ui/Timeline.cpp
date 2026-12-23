#include "Timeline.h"
#include <cmath>

namespace root
{

//==============================================================================
/** Name, switches and input of one track. */
class TrackHeader : public juce::Component
{
public:
    TrackHeader (Context context, int track) : trackId (track), c (context), meter (true)
    {
        name.setEditable (false, true, false);
        name.setFont (font (16.0f, Weight::medium));
        name.setTooltip ("Double-click to rename");
        name.setMinimumHorizontalScale (0.85f);
        name.onTextChange = [this]
        {
            const auto text = name.getText().trim();
            if (text.isNotEmpty())
                c.session.edit ([&] (Project& p) { if (auto* t = p.findTrack (trackId)) t->name = text; });
            else
                refresh ({});
        };
        name.addMouseListener (this, false);
        addAndMakeVisible (name);

        const auto hook = [this] (juce::Button& button, bool Track::* field)
        {
            addAndMakeVisible (button);
            button.onClick = [this, &button, field]
            {
                const bool on = button.getToggleState();
                c.session.setSwitch (trackId, [=] (Track& t) { t.*field = on; });
            };
        };
        hook (arm, &Track::armed);
        hook (mute, &Track::mute);
        hook (solo, &Track::solo);
        hook (listen, &Track::monitor);

        input.setTooltip ("What this track records from");
        input.setTextWhenNothingSelected ("No input");
        input.onChange = [this]
        {
            const int id = input.getSelectedId();
            if (id > 0)
                c.session.setSwitch (trackId, [id] (Track& t) { t.stereoInput = id > 1000; t.input = (id - 1) % 1000; });
        };
        addAndMakeVisible (input);
        addAndMakeVisible (meter);
        keepKeyboardFree (*this);
    }

    void refresh (const juce::StringArray& inputs)
    {
        const auto* track = c.session.getProject().findTrack (trackId);
        if (track == nullptr)
            return;
        name.setText (track->name, juce::dontSendNotification);
        arm.setToggleState (track->armed, juce::dontSendNotification);
        mute.setToggleState (track->mute, juce::dontSendNotification);
        solo.setToggleState (track->solo, juce::dontSendNotification);
        listen.setToggleState (track->monitor, juce::dontSendNotification);
        arm.setEnabled (! c.session.isRecording());
        input.setEnabled (! c.session.isRecording());

        if (inputs != shownInputs)
        {
            shownInputs = inputs;
            input.clear (juce::dontSendNotification);
            for (int i = 0; i < inputs.size(); ++i)
                input.addItem (inputs[i], i + 1);
            for (int i = 0; i + 1 < inputs.size(); i += 2)
                input.addItem (juce::String (i + 1) + " + " + juce::String (i + 2) + " (stereo)", 1001 + i);
        }
        const bool plays = track->hasInstrument();
        input.setVisible (! plays);
        listen.setVisible (! plays);
        input.setSelectedId (track->input + (track->stereoInput ? 1001 : 1), juce::dontSendNotification);
        repaint();
    }

    void updateMeter()
    {
        const auto levels = c.session.getLevels (trackId);
        const auto* track = c.session.getProject().findTrack (trackId);
        // An armed track shows what is coming in, so you can set the level before you record.
        if (track != nullptr && track->armed)
            meter.update (juce::jmax (levels.input, levels.left), juce::jmax (levels.input, levels.right));
        else
            meter.update (levels.left, levels.right);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        c.view.select (trackId, 0);
        if (! e.mods.isPopupMenu())
            return;

        juce::PopupMenu menu;
        menu.addItem ("Rename", [this] { name.showEditor(); });
        menu.addItem ("Delete track", ! c.session.isRecording(), false, [this, id = trackId, &session = c.session]
        {
            juce::ignoreUnused (this);
            session.edit ([id] (Project& p) { std::erase_if (p.tracks, [id] (const Track& t) { return t.id == id; }); });
        });
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (nullptr).withMousePosition()
                                .withDeletionCheck (*this));
    }

    void paint (juce::Graphics& g) override
    {
        const auto& p = c.session.getProject();
        const auto* track = p.findTrack (trackId);
        if (track == nullptr)
            return;
        g.fillAll (c.view.selectedTrack == trackId ? Colours::raised : Colours::panel);
        const juce::Colour colour (track->colour);
        g.setColour (colour);
        g.fillRect (0, 0, 4, getHeight() - 1);

        int number = 1;
        for (const auto& t : p.tracks)
        {
            if (t.id == trackId)
                break;
            ++number;
        }
        g.setFont (font (15.0f, Weight::semibold));
        g.drawText (juce::String (number), 8, 8, 24, 22, juce::Justification::centred, false);
        if (track->hasInstrument())
        {
            g.setColour (Colours::muted);
            g.setFont (font (14.0f));
            g.drawText ("Plays from your keyboard", input.getBounds(), juce::Justification::centredLeft, true);
        }
        g.setColour (Colours::line);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void resized() override
    {
        auto area = getLocalBounds().withTrimmedBottom (1).withTrimmedLeft (10);
        meter.setBounds (area.removeFromRight (20).reduced (5, 7));
        name.setBounds (area.removeFromTop (34).withTrimmedLeft (20).withTrimmedTop (6));
        auto buttons = area.removeFromTop (22);
        arm.setBounds (buttons.removeFromLeft (34));
        for (auto* button : { &mute, &solo })
        {
            buttons.removeFromLeft (4);
            button->setBounds (buttons.removeFromLeft (28));
        }
        buttons.removeFromLeft (4);
        listen.setBounds (buttons.removeFromLeft (60));
        area.removeFromTop (5);
        input.setBounds (area.removeFromTop (21).withTrimmedRight (6));
    }

    const int trackId;

private:
    Context c;
    juce::Label name;
    LetterButton arm { "R", "Arm for recording", Colours::record }, mute { "M", "Mute", Colours::mute }, solo { "S", "Solo", Colours::solo };
    LetterButton listen { "Listen", "Hear the input live. Use headphones, or a microphone will feed back", Colours::listen };
    juce::ComboBox input;
    juce::StringArray shownInputs { "?" };
    Meter meter;
};

//==============================================================================
/** Bars and beats. Top half: drag to set the loop. Bottom half: click to move the playhead. */
class Timeline::Ruler : public juce::Component, public juce::SettableTooltipClient
{
public:
    explicit Ruler (Timeline& t) : owner (t)
    {
        setTooltip ("Drag here to set the loop. Click below to move the playhead");
    }

    void paint (juce::Graphics& g) override
    {
        const auto& p = owner.c.session.getProject();
        const auto& view = owner.c.view;
        g.fillAll (Colours::panel);

        const auto loop = juce::Rectangle<float>::leftTopRightBottom (owner.xFor (p.loopStart), 3.0f, owner.xFor (p.loopEnd), 13.0f);
        g.setColour (p.loopOn ? Colours::listen : Colours::line);
        g.fillRoundedRectangle (loop, 3.0f);

        const double bar = p.secondsPerBar(), beat = p.secondsPerBeat();
        int barStep = 1;
        while (barStep * bar * view.pixelsPerSecond < 44.0)
            barStep *= 2;
        const bool showBeats = beat * view.pixelsPerSecond > 14.0;

        g.setFont (font (14.0f, Weight::medium));
        const auto end = owner.timeAt (getWidth());
        for (auto number = (juce::int64) (view.scrollSeconds / bar) / barStep * barStep; (double) number * bar <= end; number += barStep)
        {
            const float x = owner.xFor ((double) number * bar);
            g.setColour (Colours::muted);
            g.fillRect (x, 17.0f, 1.0f, (float) getHeight() - 17.0f);
            g.drawText (juce::String (number + 1), juce::Rectangle<float> (x + 5.0f, 16.0f, 60.0f, 18.0f), juce::Justification::centredLeft, false);
            if (showBeats)
            {
                g.setColour (Colours::faint);
                for (int i = 1; i < p.beatsPerBar * barStep; ++i)
                    g.fillRect (owner.xFor ((double) number * bar + i * beat), (float) getHeight() - 6.0f, 1.0f, 6.0f);
            }
        }
        g.setColour (Colours::line);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        settingLoop = e.y < 15;
        if (settingLoop)
        {
            loopAnchor = snapped (e);
            loopMoved = false;
        }
        else
            seek (e);
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (! settingLoop)
        {
            seek (e);
            return;
        }
        const double other = snapped (e);
        if (std::abs (other - loopAnchor) < 0.02)
            return;
        loopMoved = true;
        owner.c.session.adjust ([&] (Project& p)
        {
            p.loopStart = juce::jmin (loopAnchor, other);
            p.loopEnd = juce::jmax (loopAnchor, other);
            p.loopOn = true;
        });
    }

private:
    double snapped (const juce::MouseEvent& e) const
    {
        const double time = owner.timeAt (e.x);
        return e.mods.isAltDown() ? juce::jmax (0.0, time) : owner.c.view.snap (time, owner.c.session.getProject());
    }

    void seek (const juce::MouseEvent& e)
    {
        if (! owner.c.session.isRecording())
            owner.c.engine.seek ((juce::int64) std::llround (snapped (e) * owner.c.engine.getSampleRate()));
    }

    Timeline& owner;
    bool settingLoop = false, loopMoved = false;
    double loopAnchor = 0.0;
};

//==============================================================================
/** The clips, and every way of editing them. */
class Timeline::Lanes : public juce::Component
{
public:
    explicit Lanes (Timeline& t) : owner (t)
    {
        setOpaque (true);
    }

    void paint (juce::Graphics& g) override
    {
        const auto& p = owner.c.session.getProject();
        const auto dirty = g.getClipBounds();
        g.fillAll (Colours::ground);

        for (int i = juce::jmax (0, owner.trackIndexAt (dirty.getY())); i < (int) p.tracks.size(); ++i)
        {
            const int y = i * kTrackHeight - owner.c.view.scrollY;
            if (y > dirty.getBottom())
                break;
            const auto& track = p.tracks[(size_t) i];
            g.setColour (track.armed ? Colours::panel.interpolatedWith (Colours::record, 0.06f)
                                     : track.id == owner.c.view.selectedTrack ? Colours::panel.brighter (0.03f) : juce::Colour (0xff101317));
            g.fillRect (dirty.getX(), y, dirty.getWidth(), kTrackHeight - 1);
        }

        paintGrid (g, p, dirty);

        for (size_t i = 0; i < p.tracks.size(); ++i)
        {
            const int y = (int) i * kTrackHeight - owner.c.view.scrollY;
            if (y > dirty.getBottom() || y + kTrackHeight < dirty.getY())
                continue;
            for (const auto& clip : p.tracks[i].clips)
                paintClip (g, p.tracks[i], clip, y, dirty);
            paintRecording (g, p.tracks[i], y);
        }

        if (p.tracks.empty() || p.getLength() <= 0.0)
            paintHint (g);

        if (owner.dropTrack >= 0)
        {
            const int y = owner.dropTrack * kTrackHeight - owner.c.view.scrollY;
            const float x = owner.xFor (owner.dropTime);
            g.setColour (Colours::text.withAlpha (0.08f));
            g.fillRect (x, (float) y, (float) getWidth(), (float) kTrackHeight - 1.0f);
            g.setColour (Colours::text);
            g.fillRect (x, (float) y, 2.0f, (float) kTrackHeight - 1.0f);
            if (owner.dropTrack >= (int) p.tracks.size())
            {
                g.setFont (font (15.0f));
                g.drawText ("Add on a new track", (int) x + 12, y, 200, kTrackHeight, juce::Justification::centredLeft);
            }
        }
    }

    //==== Mouse ===============================================================
    void mouseMove (const juce::MouseEvent& e) override
    {
        const auto hit = findHit (e.getPosition());
        setMouseCursor (hit.zone == Zone::left || hit.zone == Zone::right ? juce::MouseCursor::LeftRightResizeCursor
                      : hit.zone == Zone::fadeIn || hit.zone == Zone::fadeOut ? juce::MouseCursor::PointingHandCursor
                      : juce::MouseCursor::NormalCursor);
        if (hit.clip != hovered)
        {
            hovered = hit.clip;
            repaint();
        }
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        hovered = 0;
        repaint();
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        drag = findHit (e.getPosition());
        dragStarted = false;
        const auto& tracks = owner.c.session.getProject().tracks;
        const int index = owner.trackIndexAt (e.y);
        owner.c.view.select (juce::isPositiveAndBelow (index, (int) tracks.size()) ? tracks[(size_t) index].id : 0, drag.clip);

        if (e.mods.isPopupMenu())
        {
            showMenu();
            drag = {};
        }
        else if (drag.clip == 0 && ! owner.c.session.isRecording())
        {
            const double time = e.mods.isAltDown() ? juce::jmax (0.0, owner.timeAt (e.x)) : owner.c.view.snap (owner.timeAt (e.x), owner.c.session.getProject());
            owner.c.engine.seek ((juce::int64) std::llround (time * owner.c.engine.getSampleRate()));
        }
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        auto& session = owner.c.session;
        if (drag.clip == 0 || session.isRecording())
            return;
        if (! dragStarted)
        {
            if (e.getDistanceFromDragStart() < 4)
                return;
            dragStarted = true;
            session.beginGesture();
            before = session.getProject();
            revision = session.getRevision();
        }
        if (revision != session.getRevision())
        {
            drag = {};   // an import landed in the middle of the drag: let go rather than overwrite it
            return;
        }

        const auto* original = before.findClip (drag.clip);
        if (original == nullptr)
            return;
        const double delta = e.getDistanceFromDragStartX() / owner.c.view.pixelsPerSecond;
        const auto snap = [&] (double time) { return e.mods.isAltDown() ? juce::jmax (0.0, time) : owner.c.view.snap (time, before); };

        auto clip = *original;
        int targetIndex = -1;
        const auto audio = session.getAudio (clip.file);
        const double fileLength = clip.isNotes ? 1.0e6 : audio != nullptr ? audio->getLengthSeconds() : clip.offset + clip.length;

        switch (drag.zone)
        {
            case Zone::body:
                clip.start = snap (original->start + delta);
                targetIndex = juce::jlimit (0, (int) before.tracks.size() - 1, owner.trackIndexAt (e.y));
                break;
            case Zone::left:
            {
                const double start = juce::jlimit (juce::jmax (0.0, original->start - original->offset),
                                                   original->end() - Project::kMinClip, snap (original->start + delta));
                clip.offset += start - original->start;
                clip.length = original->end() - start;
                clip.start = start;
                break;
            }
            case Zone::right:
                clip.length = juce::jlimit (Project::kMinClip, juce::jmax (Project::kMinClip, fileLength - clip.offset),
                                            snap (original->end() + delta) - clip.start);
                break;
            case Zone::fadeIn:   clip.fadeIn  = juce::jlimit (0.0, clip.length - clip.fadeOut, original->fadeIn + delta); break;
            case Zone::fadeOut:  clip.fadeOut = juce::jlimit (0.0, clip.length - clip.fadeIn, original->fadeOut - delta); break;
            case Zone::none:     return;
        }
        clip.fadeIn  = juce::jmin (clip.fadeIn, clip.length);
        clip.fadeOut = juce::jmin (clip.fadeOut, clip.length - clip.fadeIn);

        session.adjust ([&] (Project& p)
        {
            Track* source = nullptr;
            auto next = before;
            next.findClip (clip.id, &source);
            auto* target = targetIndex >= 0 ? &next.tracks[(size_t) targetIndex] : source;
            next.removeClip (clip.id);
            next.placeClip (*target, clip);
            owner.c.view.selectedTrack = target->id;
            p = std::move (next);
        });
        revision = session.getRevision();
    }

    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        const auto hit = findHit (e.getPosition());
        if (hit.clip != 0)
        {
            if (const auto* clip = owner.c.session.getProject().findClip (hit.clip); clip != nullptr)
                owner.c.view.openDock (clip->isNotes ? ViewState::kNotes : ViewState::kPitch);
        }
        else if (addNoteClipAt (owner.c, owner.c.view.selectedTrack, owner.timeAt (e.x)) != 0)
            owner.c.view.openDock (ViewState::kNotes);
    }

    void mouseUp (const juce::MouseEvent&) override
    {
        drag = {};
        dragStarted = false;
        before = {};
    }

private:
    enum class Zone { none, body, left, right, fadeIn, fadeOut };
    struct Hit { int clip = 0; Zone zone = Zone::none; };

    Hit findHit (juce::Point<int> position) const
    {
        const auto& tracks = owner.c.session.getProject().tracks;
        const int index = owner.trackIndexAt (position.y);
        if (! juce::isPositiveAndBelow (index, (int) tracks.size()))
            return {};
        const auto x = (float) position.x;
        const int inTrack = position.y + owner.c.view.scrollY - index * kTrackHeight;

        for (const auto& clip : tracks[(size_t) index].clips)
        {
            const float left = owner.xFor (clip.start), right = owner.xFor (clip.end());
            if (x < left || x > right)
                continue;
            const float width = right - left;
            if (inTrack < 18 && width > 50.0f && ! clip.isNotes)
            {
                if (std::abs (x - owner.xFor (clip.start + clip.fadeIn) - 5.0f) < 7.0f)   return { clip.id, Zone::fadeIn };
                if (std::abs (x - owner.xFor (clip.end() - clip.fadeOut) + 5.0f) < 7.0f)  return { clip.id, Zone::fadeOut };
            }
            const float grip = juce::jmin (7.0f, width * 0.25f);
            if (x - left < grip)    return { clip.id, Zone::left };
            if (right - x < grip)   return { clip.id, Zone::right };
            return { clip.id, Zone::body };
        }
        return {};
    }

    void showMenu()
    {
        juce::PopupMenu menu;
        const bool canEdit = ! owner.c.session.isRecording();
        if (drag.clip != 0)
        {
            if (const auto* clip = owner.c.session.getProject().findClip (drag.clip); clip != nullptr && clip->isNotes)
                menu.addItem ("Edit notes", [this] { owner.c.view.openDock (ViewState::kNotes); });
            else
                menu.addItem ("Edit pitch", [this] { owner.c.view.openDock (ViewState::kPitch); });
            menu.addItem ("Split at the playhead    S", canEdit, false, [this] { owner.splitAtPlayhead(); });
            menu.addItem ("Duplicate    Ctrl+D", canEdit, false, [this] { owner.duplicateSelection(); });
            menu.addItem ("Delete    Del", canEdit, false, [this] { owner.deleteSelection(); });
        }
        else
        {
            const double time = owner.timeAt (getMouseXYRelative().x);
            menu.addItem ("Add a note clip", canEdit && owner.c.view.selectedTrack > 0, false, [this, time]
            {
                if (addNoteClipAt (owner.c, owner.c.view.selectedTrack, time) != 0)
                    owner.c.view.openDock (ViewState::kNotes);
            });
            menu.addItem ("Add track    Ctrl+T", canEdit, false, [this] { owner.addTrack(); });
        }
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    void paintGrid (juce::Graphics& g, const Project& p, juce::Rectangle<int> dirty) const
    {
        const auto& view = owner.c.view;
        const double beat = p.secondsPerBeat();
        const double finest = view.snapBeats > 0.0 ? juce::jmin (beat, view.snapBeats * 60.0 / p.bpm) : beat;
        const int height = juce::jmin (dirty.getBottom(), (int) p.tracks.size() * kTrackHeight - view.scrollY);

        const auto drawLines = [&] (double spacing, juce::Colour colour)
        {
            if (spacing * view.pixelsPerSecond < 9.0)
                return;
            g.setColour (colour);
            const double end = owner.timeAt (dirty.getRight());
            for (auto i = (juce::int64) (owner.timeAt (dirty.getX()) / spacing); (double) i * spacing <= end; ++i)
                g.fillRect (std::floor (owner.xFor ((double) i * spacing)), (float) dirty.getY(), 1.0f, (float) (height - dirty.getY()));
        };
        drawLines (finest, juce::Colour (0xff171b20));
        drawLines (beat, juce::Colour (0xff1c2127));
        double bars = p.secondsPerBar();
        while (bars * view.pixelsPerSecond < 9.0)
            bars *= 4.0;
        drawLines (bars, juce::Colour (0xff2a3038));
    }

    void paintClip (juce::Graphics& g, const Track& track, const Clip& clip, int y, juce::Rectangle<int> dirty) const
    {
        const float left = owner.xFor (clip.start), right = owner.xFor (clip.end());
        if (right < (float) dirty.getX() || left > (float) dirty.getRight())
            return;

        const auto body = juce::Rectangle<float>::leftTopRightBottom (left, (float) y + 2.0f, juce::jmax (left + 2.0f, right - 1.0f), (float) y + kTrackHeight - 3.0f);
        const bool selected = clip.id == owner.c.view.selectedClip;
        const bool missing = ! clip.isNotes && owner.c.session.isMissing (clip.file);
        const auto colour = missing ? Colours::record : juce::Colour (track.colour).withMultipliedSaturation (track.mute ? 0.2f : 1.0f).withMultipliedBrightness (track.mute ? 0.5f : 1.0f);

        g.setColour (colour.withMultipliedBrightness (selected ? 0.48f : 0.34f));
        g.fillRoundedRectangle (body, 3.0f);

        const auto wave = body.withTrimmedTop (17.0f).reduced (0.0f, 2.0f);
        if (clip.isNotes)
            paintNotes (g, clip, wave, colour.brighter (0.25f), dirty);
        else if (const auto audio = owner.c.session.getSound (clip))
        {
            juce::RectangleList<float> columns;
            const int first = juce::jmax (dirty.getX(), (int) std::floor (body.getX()) + 1);
            const int last  = juce::jmin (dirty.getRight(), (int) body.getRight());
            const float middle = wave.getCentreY(), half = wave.getHeight() * 0.5f;
            for (int x = first; x < last; ++x)
            {
                const double from = owner.timeAt (x) - clip.start, to = owner.timeAt (x + 1) - clip.start;
                const auto range = audio->peaks.getRange (audio->buffer, (juce::int64) ((clip.offset + from) * audio->sampleRate),
                                                          (juce::int64) ((clip.offset + to) * audio->sampleRate) + 1);
                float gain = 1.0f;
                if (from < clip.fadeIn)
                    gain = (float) std::sin (juce::MathConstants<double>::halfPi * juce::jmax (0.0, from / clip.fadeIn));
                if (clip.length - from < clip.fadeOut)
                    gain *= (float) std::sin (juce::MathConstants<double>::halfPi * juce::jmax (0.0, (clip.length - from) / clip.fadeOut));
                const float top = middle - juce::jmin (1.0f, range.getEnd() * gain) * half;
                const float bottom = middle - juce::jmax (-1.0f, range.getStart() * gain) * half;
                columns.addWithoutMerging ({ (float) x, top, 1.0f, juce::jmax (1.0f, bottom - top) });
            }
            g.setColour (colour.brighter (0.25f));
            g.fillRectList (columns);

            g.setColour (Colours::text.withAlpha (0.7f));
            const auto fade = [&] (double length, bool in)
            {
                if (length <= 0.0)
                    return;
                juce::Path path;
                const float w = (float) (length * owner.c.view.pixelsPerSecond);
                for (int i = 0; i <= 16; ++i)
                {
                    const float t = (float) i / 16.0f;
                    const juce::Point<float> point (in ? body.getX() + t * w : body.getRight() - t * w,
                                                    wave.getBottom() - std::sin (juce::MathConstants<float>::halfPi * t) * wave.getHeight());
                    if (i == 0) path.startNewSubPath (point); else path.lineTo (point);
                }
                g.strokePath (path, juce::PathStrokeType (1.3f));
            };
            fade (clip.fadeIn, true);
            fade (clip.fadeOut, false);
        }

        // Name, kept in view when the clip starts off-screen.
        auto strip = body.withHeight (17.0f);
        g.setColour (colour.withMultipliedBrightness (selected ? 0.95f : 0.72f));
        g.fillRoundedRectangle (strip, 3.0f);
        g.fillRect (strip.withTrimmedTop (4.0f));
        const float textLeft = juce::jmax (0.0f, strip.getX());
        const auto label = strip.withLeft (textLeft).reduced (hovered == clip.id || selected ? 14.0f : 6.0f, 0.0f);
        if (label.getWidth() > 16.0f)
        {
            g.setColour (juce::Colours::black.withAlpha (0.85f));
            g.setFont (font (13.0f, Weight::medium));
            const juce::String note = missing ? "  (file missing)" : ! clip.isNotes && owner.c.session.getAudio (clip.file) == nullptr ? "  (loading)" : "";
            g.drawText (clip.name + note, label, juce::Justification::centredLeft, true);
        }

        if ((hovered == clip.id || selected) && body.getWidth() > 50.0f && ! clip.isNotes)
        {
            g.setColour (Colours::text);
            g.fillEllipse (juce::Rectangle<float> (8.0f, 8.0f).withCentre ({ owner.xFor (clip.start + clip.fadeIn) + 5.0f, strip.getCentreY() }));
            g.fillEllipse (juce::Rectangle<float> (8.0f, 8.0f).withCentre ({ owner.xFor (clip.end() - clip.fadeOut) - 6.0f, strip.getCentreY() }));
        }
        if (selected)
        {
            g.setColour (Colours::text);
            g.drawRoundedRectangle (body.reduced (0.5f), 3.0f, 1.4f);
        }
    }

    /** The notes in miniature, spread over at least an octave and a half. */
    void paintNotes (juce::Graphics& g, const Clip& clip, juce::Rectangle<float> area, juce::Colour colour, juce::Rectangle<int> dirty) const
    {
        if (clip.notes.empty())
            return;
        const auto [lowest, highest] = std::minmax_element (clip.notes.begin(), clip.notes.end(), [] (const Note& a, const Note& b) { return a.pitch < b.pitch; });
        const int spare = juce::jmax (0, 18 - (highest->pitch - lowest->pitch)) / 2, low = lowest->pitch - spare, range = highest->pitch + spare - low + 1;
        const float row = area.getHeight() / (float) range;
        const double beat = 60.0 / owner.c.session.getProject().bpm;
        juce::RectangleList<float> shapes;
        for (const auto& note : clip.notes)
        {
            const double start = clip.start - clip.offset + note.start * beat, end = juce::jmin (clip.end(), start + note.length * beat);
            const float left = owner.xFor (start), right = owner.xFor (end);
            if (start >= clip.start - 1.0e-6 && start < clip.end() && right >= (float) dirty.getX() && left <= (float) dirty.getRight())
                shapes.addWithoutMerging ({ left, area.getBottom() - (float) (note.pitch - low + 1) * row, juce::jmax (1.5f, right - left - 1.0f), juce::jmax (1.5f, row - 0.5f) });
        }
        g.setColour (colour);
        g.fillRectList (shapes);
    }

    void paintRecording (juce::Graphics& g, const Track& track, int y) const
    {
        double start = 0.0;
        if (! track.armed || ! owner.c.session.getRecordingStart (start))
            return;
        const float left = owner.xFor (start), right = owner.xFor (owner.c.playheadSeconds());
        const auto body = juce::Rectangle<float>::leftTopRightBottom (left, (float) y + 2.0f, juce::jmax (left + 1.0f, right), (float) y + kTrackHeight - 3.0f);
        g.setColour (Colours::record.withMultipliedBrightness (0.42f));
        g.fillRect (body);

        const auto& wave = owner.c.session.getLiveWaveform (track.id);
        const float step = (float) (Session::kLiveInterval * owner.c.view.pixelsPerSecond);
        g.setColour (Colours::record.brighter (0.3f));
        for (size_t i = 0; i < wave.size(); ++i)
        {
            const float x = left + (float) i * step;
            if (x + step < 0.0f || x > (float) getWidth())
                continue;
            const float height = juce::jmax (1.0f, juce::jmin (1.0f, wave[i]) * (kTrackHeight - 12.0f));
            g.fillRect (x, body.getCentreY() - height * 0.5f, juce::jmax (1.0f, step), height);
        }
    }

    void paintHint (juce::Graphics& g) const
    {
        if (owner.c.session.isRecording() || owner.dropTrack >= 0)
            return;
        const auto& tracks = owner.c.session.getProject().tracks;
        auto area = getLocalBounds().withTrimmedTop ((int) tracks.size() * kTrackHeight);
        area = area.withSizeKeepingCentre (juce::jmin (460, area.getWidth() - 20), 70);
        g.setColour (Colours::muted);
        g.setFont (font (18.0f, Weight::medium));
        g.drawText ("Drop audio here, or arm a track and press R to record", area.removeFromTop (28), juce::Justification::centred);
        g.setColour (Colours::faint);
        g.setFont (font (15.0f));
        g.drawText ("Double-click a track to write notes. Drag in a Kiln instrument to play.", area.removeFromTop (22), juce::Justification::centred);
    }

    Timeline& owner;
    int hovered = 0, revision = 0;
    Hit drag;
    bool dragStarted = false;
    Project before;
};

//==============================================================================
/** Its own small component, so moving it doesn't redraw the whole timeline. */
class Timeline::Playhead : public juce::Component
{
public:
    static constexpr int kWidth = 13;

    Playhead()    { setInterceptsMouseClicks (false, false); }

    void setRecording (bool now)
    {
        if (std::exchange (recording, now) != now)
            repaint();
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (recording ? Colours::record : Colours::text);
        juce::Path head;
        head.addTriangle (0.5f, 24.0f, kWidth - 0.5f, 24.0f, kWidth * 0.5f, 33.0f);
        head.addRectangle (0.5f, 18.0f, kWidth - 1.0f, 6.0f);
        g.fillPath (head);
        g.fillRect (kWidth / 2, 30, 1, getHeight() - 30);
    }

private:
    bool recording = false;
};

//==============================================================================
Timeline::Timeline (Context context)
    : c (context), ruler (std::make_unique<Ruler> (*this)), lanes (std::make_unique<Lanes> (*this)), playhead (std::make_unique<Playhead>())
{
    addAndMakeVisible (*ruler);
    addAndMakeVisible (*lanes);
    addAndMakeVisible (headerArea);
    addAndMakeVisible (addButton);
    addAndMakeVisible (horizontal);
    addAndMakeVisible (vertical);
    addChildComponent (*playhead);

    c.view.wheelTimeline = [this] (int x, const juce::ModifierKeys& mods, const juce::MouseWheelDetails& wheel) { moveBy (x, mods, wheel); };
    addButton.onClick = [this] { addTrack(); };
    addButton.setTooltip ("Add an empty track (Ctrl+T)");
    horizontal.setAutoHide (false);
    horizontal.addListener (this);
    vertical.addListener (this);

    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    c.devices.addChangeListener (this);
    changeListenerCallback (nullptr);
    startTimerHz (60);
}

Timeline::~Timeline()
{
    c.devices.removeChangeListener (this);
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void Timeline::changeListenerCallback (juce::ChangeBroadcaster*)
{
    const auto& tracks = c.session.getProject().tracks;
    bool same = tracks.size() == headers.size();
    for (size_t i = 0; same && i < tracks.size(); ++i)
        same = headers[i]->trackId == tracks[i].id;
    if (! same)
    {
        headers.clear();
        for (const auto& track : tracks)
        {
            headers.push_back (std::make_unique<TrackHeader> (c, track.id));
            headerArea.addAndMakeVisible (*headers.back());
        }
    }

    juce::StringArray inputs;
    if (auto* device = c.devices.getCurrentAudioDevice())
    {
        const auto active = device->getActiveInputChannels();
        const auto names = device->getInputChannelNames();
        for (int i = 0; i < names.size(); ++i)
            if (active[i])
                inputs.add (juce::String (inputs.size() + 1) + ": " + names[i]);
    }
    for (auto& header : headers)
        header->refresh (inputs);

    if (c.view.selectedClip != 0 && c.session.getProject().findClip (c.view.selectedClip) == nullptr)
        c.view.selectedClip = 0;
    if (c.view.selectedTrack != 0 && c.session.getProject().findChain (c.view.selectedTrack) == nullptr)
        c.view.selectedTrack = 0;

    updateScrollBars();
    resized();
    ruler->repaint();
    lanes->repaint();
}

void Timeline::timerCallback()
{
    if (! isShowing())
        return;

    const bool recording = c.session.isRecording();
    playhead->setRecording (recording);

    // Turn the page when the playhead runs off the right-hand side.
    if (c.engine.isPlaying() && ! isMouseButtonDownAnywhere())
    {
        const float x = xFor (c.playheadSeconds());
        if (x > (float) lanes->getWidth() - 20.0f || x < 0.0f)
            scrollTo (c.playheadSeconds() - 20.0 / c.view.pixelsPerSecond);
    }
    placePlayhead();

    if (++ticks % 2 == 0)
    {
        for (auto& header : headers)
            header->updateMeter();
        double start = 0.0;
        if (recording && c.session.getRecordingStart (start))
        {
            const double now = c.playheadSeconds(), before = std::exchange (drawnUpTo, now);
            if (now < before)
                lanes->repaint();   // round the loop again: what's drawn is the last take
            else
            {
                const int left = juce::jmax (0, (int) xFor (before) - 40);
                lanes->repaint (left, 0, (int) xFor (now) + 20 - left, lanes->getHeight());
            }
        }
    }
}

void Timeline::placePlayhead()
{
    const int x = juce::roundToInt (xFor (c.playheadSeconds()));
    playhead->setVisible (x >= 0 && x < lanes->getWidth());
    playhead->setBounds (lanes->getX() + x - Playhead::kWidth / 2, 0, Playhead::kWidth, lanes->getBottom());
}

//==============================================================================
void Timeline::scrollTo (double seconds)
{
    c.view.scrollSeconds = juce::jmax (0.0, seconds);
    updateScrollBars();
    ruler->repaint();
    lanes->repaint();
    placePlayhead();
}

void Timeline::updateScrollBars()
{
    const auto& p = c.session.getProject();
    const double visible = juce::jmax (1, lanes->getWidth()) / c.view.pixelsPerSecond;
    const double total = juce::jmax (p.getLength() + visible * 0.5, c.view.scrollSeconds + visible, 60.0);
    horizontal.setRangeLimits (0.0, total, juce::dontSendNotification);
    horizontal.setCurrentRange (c.view.scrollSeconds, visible, juce::dontSendNotification);

    const int content = (int) p.tracks.size() * kTrackHeight + 44;   // room for the Add track button
    const int height = juce::jmax (1, lanes->getHeight());
    c.view.scrollY = juce::jlimit (0, juce::jmax (0, content - height), c.view.scrollY);
    vertical.setRangeLimits (0.0, content, juce::dontSendNotification);
    vertical.setCurrentRange (c.view.scrollY, height, juce::dontSendNotification);
}

void Timeline::scrollBarMoved (juce::ScrollBar* bar, double newStart)
{
    if (bar == &horizontal)
        scrollTo (newStart);
    else
    {
        c.view.scrollY = juce::roundToInt (newStart);
        resized();
        lanes->repaint();
    }
}

void Timeline::zoom (double factor, int anchorX)
{
    const double anchor = timeAt (anchorX);
    c.view.pixelsPerSecond = juce::jlimit (0.5, 4000.0, c.view.pixelsPerSecond * factor);
    scrollTo (anchor - anchorX / c.view.pixelsPerSecond);
}

void Timeline::zoomToFit()
{
    const double length = juce::jmax (c.session.getProject().getLength(), 4.0);
    c.view.pixelsPerSecond = juce::jlimit (0.5, 4000.0, lanes->getWidth() / (length * 1.05));
    scrollTo (0.0);
}

void Timeline::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    moveBy (juce::jmax (0, e.getEventRelativeTo (lanes.get()).x), e.mods, wheel);
}

void Timeline::moveBy (int x, const juce::ModifierKeys& mods, const juce::MouseWheelDetails& wheel)
{
    if (mods.isCtrlDown())
        zoom (std::pow (2.0, wheel.deltaY * 1.5), x);
    else if (mods.isShiftDown() || std::abs (wheel.deltaX) > std::abs (wheel.deltaY))
        scrollTo (c.view.scrollSeconds - (std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY) * 400.0 / c.view.pixelsPerSecond);
    else
        vertical.setCurrentRangeStart (vertical.getCurrentRangeStart() - wheel.deltaY * 240.0);
}

//==============================================================================
void Timeline::addTrack()
{
    if (c.session.isRecording())
        return;
    int id = 0;
    c.session.edit ([&] (Project& p) { id = p.addTrack().id; });
    c.view.select (id, 0);
}

void Timeline::deleteSelection()
{
    if (c.view.selectedClip != 0 && ! c.session.isRecording())
        c.session.edit ([id = c.view.selectedClip] (Project& p) { p.removeClip (id); });
}

void Timeline::splitAtPlayhead()
{
    const double time = c.playheadSeconds();
    const auto* clip = c.session.getProject().findClip (c.view.selectedClip);
    if (clip == nullptr || c.session.isRecording() || time <= clip->start + Project::kMinClip || time >= clip->end() - Project::kMinClip)
        return;
    int right = 0;
    c.session.edit ([&, id = clip->id] (Project& p) { right = p.splitClip (id, time); });
    c.view.select (c.view.selectedTrack, right);
}

void Timeline::duplicateSelection()
{
    if (c.session.getProject().findClip (c.view.selectedClip) == nullptr || c.session.isRecording())
        return;
    int copyId = 0;
    c.session.edit ([&] (Project& p)
    {
        Track* track = nullptr;
        auto copy = *p.findClip (c.view.selectedClip, &track);
        copy.start = copy.end();
        copy.id = copyId = p.nextId++;
        p.placeClip (*track, copy);
    });
    c.view.select (c.view.selectedTrack, copyId);
}

//==============================================================================
bool Timeline::isInterestedInFileDrag (const juce::StringArray& files)
{
    for (const auto& path : files)
        if (c.session.getPool().canRead (juce::File (path)))
            return true;
    return false;
}

void Timeline::showDrop (juce::Point<int> position)
{
    const auto local = position - lanes->getPosition();
    dropTime = c.view.snap (timeAt (juce::jmax (0, local.x)), c.session.getProject());
    dropTrack = juce::jlimit (0, (int) c.session.getProject().tracks.size(), trackIndexAt (juce::jmax (0, local.y)));
    lanes->repaint();
}

void Timeline::hideDrop()
{
    dropTrack = -1;
    lanes->repaint();
}

void Timeline::drop (const juce::Array<juce::File>& files, juce::Point<int> position)
{
    showDrop (position);
    const auto& tracks = c.session.getProject().tracks;
    const int trackId = juce::isPositiveAndBelow (dropTrack, (int) tracks.size()) ? tracks[(size_t) dropTrack].id : 0;
    if (! c.session.isRecording())
        c.session.importFiles (files, trackId, dropTime);
    hideDrop();
}

void Timeline::filesDropped (const juce::StringArray& paths, int x, int y)
{
    juce::Array<juce::File> files;
    for (const auto& path : paths)
        if (juce::File file (path); c.session.getPool().canRead (file))
            files.add (file);
    drop (files, { x, y });
}

bool Timeline::isInterestedInDragSource (const SourceDetails& details)
{
    return details.description == Browser::kDragId || details.description.toString().startsWith (Rack::kAddId);
}

void Timeline::itemDragMove (const SourceDetails& details)
{
    showDrop (details.localPosition);
    if (details.description != Browser::kDragId)
        dropTime = c.view.scrollSeconds;   // a machine goes on the whole track
}

void Timeline::itemDropped (const SourceDetails& details)
{
    if (const auto text = details.description.toString(); text.startsWith (Rack::kAddId))
    {
        showDrop (details.localPosition);
        const auto type = text.fromFirstOccurrenceOf (":", false, false);
        const auto* info = findDevice (type);
        const auto& tracks = c.session.getProject().tracks;
        int trackId = juce::isPositiveAndBelow (dropTrack, (int) tracks.size()) ? tracks[(size_t) dropTrack].id : 0;
        hideDrop();
        if (info == nullptr || c.session.isRecording())
            return;
        int added = 0;
        c.session.edit ([&] (Project& p)
        {
            if (trackId == 0)
                trackId = p.addTrack (info->kind == DeviceKind::instrument ? info->name : juce::String()).id;
            added = p.addDevice (trackId, type);
        });
        if (added == 0)
            c.session.onMessage ("That's the most one track can hold: " + juce::String (Project::kMaxDevices) + " machines.");
        c.view.select (trackId, 0);
        return;
    }

    if (auto* browser = details.sourceComponent != nullptr ? details.sourceComponent->findParentComponentOfClass<Browser>() : nullptr)
        drop (browser->getSelectedFiles(), details.localPosition);
    else
        hideDrop();
}

//==============================================================================
void Timeline::paint (juce::Graphics& g)
{
    g.fillAll (Colours::panel);
    g.setColour (Colours::text);
    g.setFont (font (16.0f, Weight::semibold));
    g.drawText ("Tracks", 12, 0, 120, kRulerHeight, juce::Justification::centredLeft);
    g.setColour (Colours::line);
    g.fillRect (0, kRulerHeight - 1, kHeaderWidth, 1);
}

void Timeline::resized()
{
    auto area = getLocalBounds();
    auto top = area.removeFromTop (kRulerHeight);
    auto bottom = area.removeFromBottom (12);
    vertical.setBounds (area.removeFromRight (12));
    headerArea.setBounds (area.removeFromLeft (kHeaderWidth));
    lanes->setBounds (area);
    ruler->setBounds (top.withLeft (kHeaderWidth).withTrimmedRight (12));
    horizontal.setBounds (bottom.withLeft (kHeaderWidth).withTrimmedRight (12));

    for (size_t i = 0; i < headers.size(); ++i)
        headers[i]->setBounds (0, (int) i * kTrackHeight - c.view.scrollY, kHeaderWidth, kTrackHeight);
    if (addButton.getParentComponent() != &headerArea)
        headerArea.addAndMakeVisible (addButton);
    addButton.setBounds (12, (int) headers.size() * kTrackHeight - c.view.scrollY + 10, kHeaderWidth - 24, 26);
    updateScrollBars();
    placePlayhead();
    c.view.lanesLeft = getX() + kHeaderWidth;
}

} // namespace root
