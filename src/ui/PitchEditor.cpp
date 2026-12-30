#include "PitchEditor.h"
#include "Display.h"
#include "devices/Scales.h"
#include "devices/Ranges.h"

namespace root
{

static constexpr int kBar = 34, kNames = 46;

/** The sheet the notes lie on: pitch goes up, time goes right. */
class PitchEditor::Sheet : public juce::Component, public juce::SettableTooltipClient
{
public:
    explicit Sheet (PitchEditor& e) : owner (e), c (e.c)    {
        setTitle ("What was sung");
        setHelpText ("Every note of the recording as a shape. Drag one up or down to the pitch you meant, and double-click it to put it back");}

    double pixelsPerSecond = 120.0, scroll = 0.0;     // scroll: seconds from the start of the song to the left edge
    double top = 72.0;                                // the note number at the top edge
    double row = 20.0;                                // the height of one semitone
    std::set<int> selected;
    int shownClip = 0, revision = -1;
    VoiceTracePtr voice;

    double visibleSeconds() const    { return juce::jmax (1, getWidth() - kNames) / pixelsPerSecond; }
    double rows() const              { return getHeight() / row; }
    void setTop (double note)        { top = juce::jlimit (juce::jmin (127.0, 12.0 + rows()), 115.0, note); }

    /** The notes as they stand: the clip's own if any have been changed, otherwise as they were sung. */
    const std::vector<TunedNote>& notesOf (const Clip& clip) const
    {
        static const std::vector<TunedNote> none;
        return ! clip.tuning.empty() ? clip.tuning : voice != nullptr ? voice->notes : none;
    }
    bool isInClip (const Clip& clip, const TunedNote& note) const
    {
        return note.end() > clip.offset + 0.02 && note.start < clip.offset + clip.length - 0.02;
    }

    void show (const Clip* clip)
    {
        if (clip == nullptr)
            return;
        pixelsPerSecond = juce::jlimit (40.0, 400.0, (getWidth() - kNames) / juce::jlimit (2.0, 12.0, clip->length * 1.04));
        scroll = clip->start;
        std::vector<float> pitches;
        for (const auto& note : notesOf (*clip))
            if (isInClip (*clip, note))
                pitches.push_back (note.target);
        if (! pitches.empty())
        {
            // All of them if they fit, otherwise the thick of it.
            std::sort (pitches.begin(), pitches.end());
            const double range = pitches.back() - pitches.front() + 3.0;
            row = juce::jlimit (13.0, 26.0, getHeight() / range);
            setTop ((range <= rows() ? 0.5 * (pitches.front() + pitches.back()) : pitches[pitches.size() / 2]) + rows() * 0.5);
        }
        repaint();
    }

    //==== Editing =============================================================
    /** Changes the notes. With newStep it's something to undo of its own, without it's part of a drag. */
    void change (bool newStep, const std::function<void (std::vector<TunedNote>&)>& apply)
    {
        const auto* clip = owner.getClip();
        if (clip == nullptr || voice == nullptr || c.session.isRecording())
            return;
        const auto action = [&] (Project& p)
        {
            auto& tuning = p.findClip (shownClip)->tuning;
            if (tuning.empty())
                tuning = voice->notes;
            apply (tuning);
        };
        if (newStep)
            c.session.edit (action);
        else
            c.session.adjust (action);
        revision = c.session.getRevision();
    }

    /** Calls this for the selected notes, or for every note in the clip if none are. */
    void forChosen (std::vector<TunedNote>& notes, const std::function<void (TunedNote&)>& apply) const
    {
        const auto* clip = owner.getClip();
        for (int i = 0; i < (int) notes.size(); ++i)
            if (selected.empty() ? clip != nullptr && isInClip (*clip, notes[(size_t) i]) : selected.count (i) > 0)
                apply (notes[(size_t) i]);
    }

    void correct()
    {
        const auto& p = c.session.getProject();
        const int songKey = p.key, songScale = p.scale;
        change (true, [&] (auto& notes) { forChosen (notes, [&] (TunedNote& note) { note.target = (float) nearestInScale (note.target, songKey, songScale); }); });
    }

    void putBack()
    {
        change (true, [&] (auto& notes)
        {
            forChosen (notes, [] (TunedNote& note) { note.target = note.sung; note.wobble = 1.0f; note.formant = 0.0f; });
        });
    }

    void cut (int index, double time)
    {
        change (true, [&] (auto& notes)
        {
            auto& left = notes[(size_t) index];
            if (time - left.start < 0.04 || left.end() - time < 0.04)
                return;
            auto right = left;
            right.start = time;
            right.length = left.end() - time;
            left.length = time - left.start;
            for (auto* part : { &left, &right })   // each half is its own note now, so work out where each one was sung
            {
                std::vector<float> sung;
                for (double t = part->start; t < part->end(); t += voice->hop)
                    if (const float at = voice->at (t); at > 0.0f)
                        sung.push_back (at);
                if (sung.empty())
                    continue;
                std::nth_element (sung.begin(), sung.begin() + (std::ptrdiff_t) sung.size() / 2, sung.end());
                const float moved = part->target - part->sung;
                part->sung = sung[sung.size() / 2];
                part->target = part->sung + moved;
            }
            notes.insert (notes.begin() + index + 1, right);
        });
        selected.clear();
    }

    void join (int index)
    {
        change (true, [&] (auto& notes)
        {
            if (index + 1 >= (int) notes.size())
                return;
            auto& left = notes[(size_t) index];
            const auto& right = notes[(size_t) index + 1];
            const float share = (float) (left.length / (left.length + right.length)), moved = left.target - left.sung;
            left.sung = left.sung * share + right.sung * (1.0f - share);
            left.target = left.sung + moved;
            left.length = right.end() - left.start;
            notes.erase (notes.begin() + index + 1);
        });
        selected.clear();
    }

    bool handleKey (const juce::KeyPress& key)
    {
        const auto is = [&key] (int code, int modifiers = 0) { return key == juce::KeyPress (code, modifiers, 0); };
        constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;
        const auto* clip = owner.getClip();
        if (clip == nullptr || voice == nullptr)
            return false;
        if (is ('a', ctrl))
        {
            const auto& notes = notesOf (*clip);
            for (int i = 0; i < (int) notes.size(); ++i)
                if (isInClip (*clip, notes[(size_t) i]))
                    selected.insert (i);
            owner.showSelection();
            repaint();
            return true;
        }
        if (is ('q'))
        {
            correct();
            return true;
        }
        if (selected.empty())
            return false;
        if (is (juce::KeyPress::escapeKey))
        {
            selected.clear();
            owner.showSelection();
            repaint();
            return true;
        }
        if (is (juce::KeyPress::deleteKey) || is (juce::KeyPress::backspaceKey))
        {
            putBack();
            return true;
        }
        const float step = is (juce::KeyPress::upKey) ? 1.0f : is (juce::KeyPress::downKey) ? -1.0f
                         : is (juce::KeyPress::upKey, shift) ? 0.1f : is (juce::KeyPress::downKey, shift) ? -0.1f : 0.0f;
        if (std::abs (step) <= 0.0f)
            return false;
        change (true, [&] (auto& notes) { forChosen (notes, [&] (TunedNote& note) { note.target = juce::jlimit (12.0f, 115.0f, note.target + step); }); });
        return true;
    }

    //==== Mouse ===============================================================
    void mouseMove (const juce::MouseEvent& e) override
    {
        const int hit = findNote (e.getPosition());
        if (std::exchange (hovered, hit) != hit)
        {
            setMouseCursor (hit >= 0 ? juce::MouseCursor::UpDownResizeCursor : juce::MouseCursor::NormalCursor);
            repaint();
        }
    }
    void mouseExit (const juce::MouseEvent&) override    { hovered = -1; repaint(); }

    void mouseDown (const juce::MouseEvent& e) override
    {
        mode = Mode::none;
        const auto* clip = owner.getClip();
        if (clip == nullptr || voice == nullptr || c.session.isRecording())
            return;
        const int hit = findNote (e.getPosition());
        const bool more = e.mods.isCommandDown() || e.mods.isShiftDown();
        if (hit >= 0 && more && ! e.mods.isPopupMenu())
        {
            if (! selected.erase (hit))
                selected.insert (hit);
        }
        else if (hit >= 0 && selected.count (hit) == 0)
            selected = { hit };
        else if (hit < 0 && ! more)
            selected.clear();
        owner.showSelection();
        repaint();
        if (e.mods.isPopupMenu())
            return hit >= 0 ? showMenu (hit, timeAt (e.x) - clip->start + clip->offset) : void();
        if (hit < 0)
        {
            mode = Mode::marquee;
            alreadySelected = selected;
        }
        else if (! more)
        {
            mode = Mode::move;
            grabbed = hit;
            before = notesOf (*clip);
            started = false;
        }
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        const auto* clip = owner.getClip();
        if (clip == nullptr || mode == Mode::none || c.session.isRecording())
            return;
        if (mode == Mode::marquee)
        {
            marquee = juce::Rectangle<int> (e.getMouseDownPosition(), e.getPosition()).getIntersection ({ kNames, 0, getWidth() - kNames, getHeight() });
            selected = alreadySelected;
            const auto& notes = notesOf (*clip);
            for (int i = 0; i < (int) notes.size(); ++i)
                if (isInClip (*clip, notes[(size_t) i]) && boxOf (*clip, notes[(size_t) i]).intersects (marquee.toFloat()))
                    selected.insert (i);
            owner.showSelection();
            return repaint();
        }
        if (! started)
        {
            if (std::abs (e.getDistanceFromDragStartY()) < 3)
                return;
            started = true;
            c.session.beginGesture();
        }
        else if (revision != c.session.getRevision())
        {
            mode = Mode::none;   // something else changed the project mid-drag
            return;
        }
        // Lands on whole notes unless Alt is held. The others in the selection move by the same amount.
        const float from = before[(size_t) grabbed].target, to = from - (float) (e.getDistanceFromDragStartY() / row);
        const float shift = (e.mods.isAltDown() ? to : std::round (to)) - from;
        change (false, [&] (auto& notes)
        {
            notes = before;
            for (const int i : selected)
                notes[(size_t) i].target = juce::jlimit (12.0f, 115.0f, notes[(size_t) i].target + shift);
        });
    }

    void mouseUp (const juce::MouseEvent&) override
    {
        mode = Mode::none;
        marquee = {};
        repaint();
    }

    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        if (findNote (e.getPosition()) >= 0)
            correct();
    }

    //==== Drawing =============================================================
    void paint (juce::Graphics& g) override
    {
        const auto& p = c.session.getProject();
        const auto accent = Colours::echo;
        g.setColour (juce::Colours::black.withAlpha (0.30f));
        g.fillRect (kNames, 0, getWidth() - kNames, getHeight());

        for (int note = (int) std::floor (top - rows()); note <= (int) std::ceil (top) + 1; ++note)
        {
            const float y = yFor ((float) note);
            if (inScale (note, p.key, p.scale))
            {
                g.setColour (juce::Colours::white.withAlpha (0.045f));
                g.fillRect ((float) kNames, y - (float) row * 0.5f, (float) getWidth(), (float) row - 1.0f);
            }
            if (((note - p.key) % 12 + 12) % 12 == 0)
            {
                g.setColour (accent.withAlpha (0.05f));
                g.fillRect ((float) kNames, y - (float) row * 0.5f, (float) getWidth(), (float) row - 1.0f);
            }
        }
        const double beat = p.secondsPerBeat(), bar = p.secondsPerBar();
        for (const auto& [spacing, colour] : { std::pair (beat, juce::Colours::white.withAlpha (0.05f)), std::pair (bar, juce::Colours::white.withAlpha (0.17f)) })
            if (spacing * pixelsPerSecond >= 6.0)
            {
                g.setColour (colour);
                for (auto i = (juce::int64) std::ceil (scroll / spacing); (double) i * spacing < scroll + visibleSeconds(); ++i)
                    g.fillRect (std::floor (xFor ((double) i * spacing)), 0.0f, 1.0f, (float) getHeight());
            }

        const auto* clip = owner.getClip();
        juce::String hint;
        if (clip == nullptr)
            hint = "Click a recorded clip on the timeline to see what was sung.";
        else if (c.session.isMissing (clip->file))
            hint = "The recording for this clip is missing.";
        else if (voice == nullptr)
            hint = "Listening to the recording" + juce::String::repeatedString (".", 1 + ticks / 12 % 3);
        else
        {
            juce::Graphics::ScopedSaveState state (g);
            g.reduceClipRegion (kNames, 0, getWidth() - kNames, getHeight());
            const auto& notes = notesOf (*clip);
            bool any = false;
            for (int i = 0; i < (int) notes.size(); ++i)
                if (isInClip (*clip, notes[(size_t) i]))
                {
                    paintNote (g, *clip, notes[(size_t) i], i);
                    any = true;
                }
            if (! any)
                hint = "Root can't hear a clear single voice in this clip.";
            // Outside the clip nothing plays.
            g.setColour (juce::Colours::black.withAlpha (0.42f));
            if (const float left = xFor (clip->start); left > (float) kNames)
                g.fillRect ((float) kNames, 0.0f, left - (float) kNames, (float) getHeight());
            if (const float right = xFor (clip->end()); right < (float) getWidth())
                g.fillRect (juce::jmax ((float) kNames, right), 0.0f, (float) getWidth(), (float) getHeight());
        }

        if (! marquee.isEmpty())
        {
            g.setColour (accent.withAlpha (0.1f));
            g.fillRect (marquee);
            g.setColour (accent.withAlpha (0.7f));
            g.drawRect (marquee, 1);
        }

        g.setFont (font (12.0f, Weight::medium));
        for (int note = (int) std::floor (top - rows()); note <= (int) std::ceil (top) + 1; ++note)
        {
            const bool in = inScale (note, p.key, p.scale), root = ((note - p.key) % 12 + 12) % 12 == 0;
            g.setColour (root ? accent : in ? Colours::text.withAlpha (0.85f) : Colours::faint);
            g.drawText (noteName (note), juce::Rectangle<float> (0.0f, yFor ((float) note) - 8.0f, kNames - 8.0f, 16.0f), juce::Justification::centredRight, false);
        }
        if (hint.isNotEmpty())
        {
            g.setColour (Colours::muted);
            g.setFont (font (15.0f));
            g.drawText (hint, getLocalBounds().withTrimmedLeft (kNames), juce::Justification::centred, true);
        }
        if (playheadX >= kNames)
        {
            g.setColour (Colours::text);
            g.fillRect (playheadX, 0, 1, getHeight());
        }
    }

    void tick()
    {
        ++ticks;
        const auto* clip = owner.getClip();
        if (clip != nullptr && voice == nullptr && ticks % 12 == 0)
            repaint();
        const double at = c.playheadSeconds();
        if (c.engine.isPlaying() && clip != nullptr && at >= clip->start && at <= clip->end() && mode == Mode::none && (at > scroll + visibleSeconds() || at < scroll))
        {
            scroll = at;
            owner.updateScrollBars();
            repaint();
        }
        const int x = clip != nullptr ? (int) xFor (at) : -1;
        if (const int old = std::exchange (playheadX, x); old != x)
        {
            repaint (old - 1, 0, 3, getHeight());
            repaint (x - 1, 0, 3, getHeight());
        }
    }

private:
    enum class Mode { none, move, marquee };

    double timeAt (int x) const        { return scroll + (x - kNames) / pixelsPerSecond; }
    float  xFor (double time) const    { return (float) kNames + (float) ((time - scroll) * pixelsPerSecond); }
    float  yFor (float note) const     { return (float) ((top - note) * row); }

    juce::Rectangle<float> boxOf (const Clip& clip, const TunedNote& note) const
    {
        const float left = xFor (clip.start - clip.offset + note.start), right = xFor (clip.start - clip.offset + note.end());
        return { left, yFor (note.target) - (float) row * 0.5f, juce::jmax (4.0f, right - left), (float) row };
    }

    int findNote (juce::Point<int> at) const
    {
        const auto* clip = owner.getClip();
        if (clip == nullptr || voice == nullptr || at.x < kNames)
            return -1;
        const auto& notes = notesOf (*clip);
        for (int i = 0; i < (int) notes.size(); ++i)
            if (isInClip (*clip, notes[(size_t) i]) && boxOf (*clip, notes[(size_t) i]).expanded (0.0f, 3.0f).contains (at.toFloat()))
                return i;
        return -1;
    }

    /** A note is as thick as it is loud, with the line the voice took drawn through it. */
    void paintNote (juce::Graphics& g, const Clip& clip, const TunedNote& note, int index) const
    {
        const auto box = boxOf (clip, note);
        if (box.getRight() < (float) kNames || box.getX() > (float) getWidth())
            return;
        const auto accent = Colours::echo;
        const bool on = selected.count (index) > 0, changed = note.isChanged();
        const double origin = clip.start - clip.offset;
        const int first = juce::jmax (kNames - 4, (int) box.getX()), last = juce::jmin (getWidth() + 4, (int) std::ceil (box.getRight()));

        if (const auto audio = c.session.getAudio (clip.file))
        {
            juce::Path blob;
            std::vector<float> thickness;
            for (int x = first; x <= last; x += 2)
            {
                const double from = timeAt (x - 2) - origin, to = timeAt (x + 2) - origin;
                const auto range = audio->peaks.getRange (audio->buffer, juce::jmax ((juce::int64) 0, (juce::int64) (from * audio->sampleRate)), juce::jmax ((juce::int64) 1, (juce::int64) (to * audio->sampleRate)));
                const float edge = juce::jmin (1.0f, (float) (x - box.getX() + 2.0f) / 6.0f, (float) (box.getRight() - (float) x + 2.0f) / 6.0f);
                thickness.push_back ((2.0f + (float) row * 0.62f * std::sqrt (juce::jmin (1.0f, juce::jmax (range.getEnd(), -range.getStart()))) ) * juce::jmax (0.15f, edge));
            }
            const float y = yFor (note.target);
            for (size_t i = 0; i < thickness.size(); ++i)
                if (const juce::Point<float> point ((float) first + 2.0f * (float) i, y - thickness[i]); i == 0)
                    blob.startNewSubPath (point);
                else
                    blob.lineTo (point);
            for (size_t i = thickness.size(); i-- > 0;)
                blob.lineTo ((float) first + 2.0f * (float) i, y + thickness[i]);
            blob.closeSubPath();
            const auto colour = changed ? accent : accent.withMultipliedSaturation (0.45f).withMultipliedBrightness (0.75f);
            g.setColour (colour.withAlpha (on ? 0.22f : 0.1f));
            g.strokePath (blob, juce::PathStrokeType (on ? 9.0f : 6.0f, juce::PathStrokeType::curved));
            g.setColour (colour.withAlpha (on ? 0.75f : index == hovered ? 0.62f : 0.48f));
            g.fillPath (blob);
            if (on)
            {
                g.setColour (Colours::text);
                g.strokePath (blob, juce::PathStrokeType (1.2f));
            }
        }

        // The line of the voice: as it was, faint, and as it plays now.
        const auto line = [&] (bool tuned)
        {
            juce::Path path;
            bool joined = false;
            for (float x = (float) juce::jmax (kNames, first); x <= (float) last; x += 2.0f)
            {
                const double t = scroll + (x - (float) kNames) / pixelsPerSecond - origin;
                const float sung = t >= note.start && t <= note.end() ? voice->at (t) : 0.0f;
                if (sung <= 0.0f)
                {
                    joined = false;
                    continue;
                }
                const juce::Point<float> point (x, yFor (sung + (tuned ? shiftOf (note, sung) : 0.0f)));
                if (std::exchange (joined, true))
                    path.lineTo (point);
                else
                    path.startNewSubPath (point);
            }
            return path;
        };
        if (changed)
        {
            g.setColour (Colours::text.withAlpha (0.32f));
            g.strokePath (line (false), juce::PathStrokeType (1.0f));
        }
        drawGlow (g, line (true), changed ? accent.brighter (0.7f) : Colours::text.withAlpha (0.85f), 1.5f);

        if (box.getWidth() > 34.0f && (on || index == hovered))
        {
            const int nearest = juce::roundToInt (note.target), cents = juce::roundToInt ((note.target - (float) nearest) * 100.0f);
            g.setFont (font (12.0f, Weight::medium));
            g.setColour (Colours::text);
            g.drawText (noteName (nearest) + (cents != 0 ? (cents > 0 ? " +" : " ") + juce::String (cents) : juce::String()),
                        box.translated (2.0f, -(float) row).withWidth (80.0f), juce::Justification::centredLeft, false);
        }
    }

    void showMenu (int index, double time)
    {
        const auto* clip = owner.getClip();
        const auto& notes = notesOf (*clip);
        const auto& note = notes[(size_t) index];
        juce::Component::SafePointer<Sheet> safe (this);
        const auto act = [safe, id = shownClip] (auto action) { return [safe, id, action] { if (safe != nullptr && safe->shownClip == id) action (*safe); }; };
        juce::PopupMenu menu;
        menu.addItem ("Move to the nearest note in the key", act ([] (Sheet& s) { s.correct(); }));
        menu.addItem ("Straighten", act ([] (Sheet& s) { s.change (true, [&] (auto& all) { s.forChosen (all, [] (TunedNote& n) { n.wobble = 0.0f; }); }); }));
        menu.addItem ("Put back as it was sung", act ([] (Sheet& s) { s.putBack(); }));
        menu.addSeparator();
        menu.addItem ("Split here", time - note.start > 0.04 && note.end() - time > 0.04, false, act ([index, time] (Sheet& s) { s.cut (index, time); }));
        menu.addItem ("Join with the next note", index + 1 < (int) notes.size() && notes[(size_t) index + 1].start - note.end() < 0.05, false, act ([index] (Sheet& s) { s.join (index); }));
        menu.showMenuAsync (juce::PopupMenu::Options().withMousePosition().withDeletionCheck (*this));
    }

    PitchEditor& owner;
    Context& c;
    Mode mode = Mode::none;
    std::vector<TunedNote> before;
    std::set<int> alreadySelected;
    juce::Rectangle<int> marquee;
    int grabbed = -1, hovered = -1, playheadX = -1, ticks = 0;
    bool started = false;
};

//==============================================================================
PitchEditor::PitchEditor (Context context) : c (context), sheet (std::make_unique<Sheet> (*this))
{
    key.addItemList (juce::StringArray::fromTokens (kKeyNames, "|", {}), 1);
    key.setTooltip ("The key of the song");
    key.onChange = [this] { c.session.edit ([this] (Project& p) { p.key = key.getSelectedItemIndex(); }); };
    scale.addItemList (juce::StringArray::fromTokens (kScaleNames, "|", {}), 1);
    scale.setTooltip ("The scale of the song. Notes in it have lighter rows");
    scale.onChange = [this] { c.session.edit ([this] (Project& p) { p.scale = scale.getSelectedItemIndex(); }); };
    correct.setTooltip ("Move the selected notes, or all of them, to the nearest note in the key (Q)");
    correct.onClick = [this] { sheet->correct(); };
    reset.setTooltip ("Put the selected notes, or all of them, back the way they were sung (Delete)");
    reset.onClick = [this] { sheet->putBack(); };

    wobble.setRange (0.0, 2.0);
    wobble.setValue (1.0, juce::dontSendNotification);
    wobble.setDoubleClickReturnValue (true, 1.0);
    wobble.setTooltip ("How much of the singer's own vibrato and sliding stays. All the way left is dead straight");
    formant.setRange (-6.0, 6.0);
    formant.setDoubleClickReturnValue (true, 0.0);
    formant.setTooltip ("Makes the voice sound bigger or smaller without changing the note");
    for (auto* slider : { &wobble, &formant })
    {
        slider->setColour (juce::Slider::trackColourId, Colours::echo);
        slider->onDragStart = [this] { c.session.beginGesture(); };
        slider->onValueChange = [this, slider]
        {
            if (! slider->isMouseButtonDown())
                c.session.beginGesture();   // a double-click
            const auto value = (float) slider->getValue();
            sheet->change (false, [&] (auto& notes)
            {
                sheet->forChosen (notes, [&] (TunedNote& note) { (slider == &wobble ? note.wobble : note.formant) = value; });
            });
        };
    }
    for (auto* label : { &wobbleLabel, &formantLabel })
    {
        label->setFont (font (14.0f));
        label->setColour (juce::Label::textColourId, Colours::muted);
        label->setJustificationType (juce::Justification::centredRight);
    }
    for (auto* child : std::initializer_list<juce::Component*> { sheet.get(), &key, &scale, &correct, &reset, &wobbleLabel, &wobble, &formantLabel, &formant, &horizontal, &vertical })
        addAndMakeVisible (child);
    keepKeyboardFree (*this);

    struct Scroll : juce::ScrollBar::Listener
    {
        Scroll (PitchEditor& e) : editor (e) {}
        void scrollBarMoved (juce::ScrollBar* bar, double start) override
        {
            if (bar == &editor.horizontal)
                editor.sheet->scroll = start;
            else
                editor.sheet->top = 127.0 - start;
            editor.sheet->repaint();
        }
        PitchEditor& editor;
    };
    scroller = std::make_unique<Scroll> (*this);
    for (auto* bar : { &horizontal, &vertical })
    {
        bar->setAutoHide (false);
        bar->addListener (scroller.get());
    }
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    startTimerHz (40);
}

PitchEditor::~PitchEditor()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

const Clip* PitchEditor::getClip() const
{
    const auto* clip = c.session.getProject().findClip (c.view.selectedClip);
    if (clip != nullptr && ! clip->isNotes)
        return clip;
    // Nothing chosen: the first recording on the track.
    if (const auto* track = c.session.getProject().findTrack (c.view.selectedTrack))
        for (const auto& candidate : track->clips)
            if (! candidate.isNotes)
                if (clip == nullptr || clip->isNotes || candidate.start < clip->start)
                    clip = &candidate;
    return clip != nullptr && ! clip->isNotes ? clip : nullptr;
}

bool PitchEditor::handleKey (const juce::KeyPress& press)    { return sheet->handleKey (press); }

void PitchEditor::visibilityChanged()
{
    if (isVisible())
        changeListenerCallback (nullptr);
}

void PitchEditor::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    const auto* clip = getClip();
    const int id = clip != nullptr ? clip->id : 0;
    const auto voice = clip != nullptr ? c.session.getVoice (clip->file) : nullptr;
    const bool arrived = voice != nullptr && sheet->voice == nullptr;
    sheet->voice = voice;
    if (id != sheet->shownClip || arrived)
    {
        if (std::exchange (sheet->shownClip, id) != id)
            sheet->selected.clear();
        sheet->show (clip);
    }
    else if (sheet->revision != c.session.getRevision() && clip != nullptr)
        std::erase_if (sheet->selected, [&] (int i) { return i >= (int) sheet->notesOf (*clip).size(); });
    sheet->revision = c.session.getRevision();
    key.setSelectedItemIndex (c.session.getProject().key, juce::dontSendNotification);
    scale.setSelectedItemIndex (c.session.getProject().scale, juce::dontSendNotification);
    showSelection();
    updateScrollBars();
    sheet->repaint();
}

/** The sliders show the first selected note, or the first note of all. */
void PitchEditor::showSelection()
{
    const auto* clip = getClip();
    const bool ready = clip != nullptr && sheet->voice != nullptr && ! c.session.isRecording();
    for (auto* child : std::initializer_list<juce::Component*> { &correct, &reset, &wobble, &formant })
        child->setEnabled (ready);
    if (! ready || wobble.isMouseButtonDown() || formant.isMouseButtonDown())
        return;
    const auto& notes = sheet->notesOf (*clip);
    const TunedNote* first = nullptr;
    for (int i = 0; i < (int) notes.size() && first == nullptr; ++i)
        if (sheet->selected.empty() ? sheet->isInClip (*clip, notes[(size_t) i]) : sheet->selected.count (i) > 0)
            first = &notes[(size_t) i];
    wobble.setValue (first != nullptr ? first->wobble : 1.0f, juce::dontSendNotification);
    formant.setValue (first != nullptr ? first->formant : 0.0f, juce::dontSendNotification);
}

void PitchEditor::timerCallback()
{
    if (isShowing())
        sheet->tick();
}

void PitchEditor::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    const auto at = e.getEventRelativeTo (sheet.get()).getPosition();
    if (e.mods.isCommandDown() && e.mods.isShiftDown())
    {
        const double note = sheet->top - at.y / sheet->row;
        sheet->row = juce::jlimit (9.0, 60.0, sheet->row * std::pow (2.0, (std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY) * 1.2));
        sheet->setTop (note + at.y / sheet->row);
    }
    else if (e.mods.isCommandDown())
    {
        const int x = juce::jmax (0, at.x - kNames);
        const double anchor = sheet->scroll + x / sheet->pixelsPerSecond;
        sheet->pixelsPerSecond = juce::jlimit (10.0, 2000.0, sheet->pixelsPerSecond * std::pow (2.0, wheel.deltaY * 1.5));
        sheet->scroll = juce::jmax (0.0, anchor - x / sheet->pixelsPerSecond);
    }
    else if (e.mods.isShiftDown() || std::abs (wheel.deltaX) > std::abs (wheel.deltaY))
        sheet->scroll = juce::jmax (0.0, sheet->scroll - (std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY) * 400.0 / sheet->pixelsPerSecond);
    else
        sheet->setTop (sheet->top + (wheel.deltaY > 0.0f ? 2.0 : -2.0));
    updateScrollBars();
    sheet->repaint();
}

void PitchEditor::paint (juce::Graphics&) {}

void PitchEditor::updateScrollBars()
{
    const auto* clip = getClip();
    const double end = clip != nullptr ? clip->end() : 8.0;
    horizontal.setRangeLimits (0.0, juce::jmax (end + sheet->visibleSeconds() * 0.5, sheet->scroll + sheet->visibleSeconds()), juce::dontSendNotification);
    horizontal.setCurrentRange (sheet->scroll, sheet->visibleSeconds(), juce::dontSendNotification);
    vertical.setRangeLimits (12.0, 115.0, juce::dontSendNotification);
    vertical.setCurrentRange (127.0 - sheet->top, sheet->rows(), juce::dontSendNotification);
}

void PitchEditor::resized()
{
    auto area = getLocalBounds();
    auto bar = area.removeFromTop (kBar).reduced (8, 4);
    key.setBounds (bar.removeFromLeft (66));
    bar.removeFromLeft (6);
    scale.setBounds (bar.removeFromLeft (112));
    bar.removeFromLeft (8);
    correct.setBounds (bar.removeFromLeft (84));
    bar.removeFromLeft (6);
    reset.setBounds (bar.removeFromLeft (84));
    bar.removeFromLeft (14);
    wobbleLabel.setBounds (bar.removeFromLeft (76));
    wobble.setBounds (bar.removeFromLeft (130));
    formantLabel.setBounds (bar.removeFromLeft (60));
    formant.setBounds (bar.removeFromLeft (130));

    vertical.setBounds (area.removeFromRight (11).withTrimmedBottom (11));
    horizontal.setBounds (area.removeFromBottom (11).withTrimmedLeft (kNames));
    const bool first = sheet->getHeight() == 0;
    sheet->setBounds (area);
    if (first)
        sheet->show (getClip());
    sheet->setTop (sheet->top);
    updateScrollBars();
}

} // namespace root
