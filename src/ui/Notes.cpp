#include "Notes.h"
#include <cmath>

namespace root
{

static constexpr int kKeys = 64, kRow = 13, kVelocity = 52, kBar = 34;
static constexpr std::array<double, 8> kGrids { 4.0, 2.0, 1.0, 0.5, 0.25, 0.125, 1.0 / 3.0, 1.0 / 6.0 };   // quarter notes

static bool isBlackKey (int pitch)
{
    const int n = pitch % 12;
    return n == 1 || n == 3 || n == 6 || n == 8 || n == 10;
}

int addNoteClipAt (Context& c, int trackId, double time)
{
    const auto& p = c.session.getProject();
    const auto* track = p.findTrack (trackId);
    if (track == nullptr || track->isGroup || c.session.isRecording())
        return 0;
    const double bar = p.secondsPerBar();
    double start = std::floor (time / bar + 1.0e-6) * bar, end = start + bar;
    for (const auto& clip : track->clips)
    {
        if (clip.start <= time && clip.end() > time)
            return 0;
        if (clip.end() <= time)
            start = juce::jmax (start, clip.end());
        else
            end = juce::jmin (end, clip.start);
    }
    if (end - start < Project::kMinClip)
        return 0;
    int id = 0;
    c.session.edit ([&] (Project& project) { id = project.addNoteClip (trackId, start, end - start); });
    c.view.select (trackId, id);
    return id;
}

//==============================================================================
/** Keys on the left, notes in the middle, velocities along the bottom. */
class NoteEditor::Roll : public juce::Component, public juce::SettableTooltipClient
{
public:
    explicit Roll (NoteEditor& e) : owner (e), c (e.c)    {
        setTitle ("The notes");
        setHelpText ("Double-click to write a note, drag it to move it and its end to make it longer. High notes are at the top");}

    double pixelsPerBeat = 90.0, scroll = 0.0;    // scroll: quarter notes from the start of the song to the left edge
    double gridBeats = 0.25;
    int topPitch = 84;
    std::set<int> selected;
    int shownClip = 0, revision = 0;

    int rows() const                       { return juce::jmax (1, (getHeight() - kVelocity) / kRow); }
    void setTop (int pitch)                { topPitch = juce::jlimit (juce::jmin (127, rows() - 1), 127, pitch); repaint(); }
    double visibleBeats() const            { return juce::jmax (1, getWidth() - kKeys) / pixelsPerBeat; }
    double songBeats (double seconds) const    { return seconds * c.session.getProject().bpm / 60.0; }

    /** Brings a clip into view: the whole of it if it's short, and the notes in the middle. */
    void show (const Clip* clip)
    {
        if (clip == nullptr)
            return repaint();
        const double length = songBeats (clip->length);
        pixelsPerBeat = juce::jlimit (40.0, 400.0, (getWidth() - kKeys) / juce::jlimit (4.0, 16.0, length * 1.04));
        scroll = songBeats (clip->start);
        int middle = 60;
        if (! clip->notes.empty())
        {
            const auto [low, high] = std::minmax_element (clip->notes.begin(), clip->notes.end(), [] (const Note& a, const Note& b) { return a.pitch < b.pitch; });
            middle = (low->pitch + high->pitch) / 2;
        }
        else if (const auto* track = c.session.getProject().findTrack (c.view.selectedTrack))
            for (const auto& device : track->devices)
                if (const auto* info = findDevice (device.type); info != nullptr && info->kind == DeviceKind::instrument)
                    middle = 12 * (info->octave + 1) + 5;
        setTop (middle + rows() / 2);
    }

    //==== Editing =============================================================
    /** One undoable change to the clip's notes. */
    void edit (const std::function<void (std::vector<Note>&)>& change)
    {
        if (c.session.isRecording() || owner.getClip() == nullptr)
            return;
        c.session.edit ([&] (Project& p) { change (p.findClip (shownClip)->notes); });
        revision = c.session.getRevision();
    }

    void removeSelected()
    {
        edit ([this] (auto& notes)
        {
            for (auto i = selected.rbegin(); i != selected.rend(); ++i)
                if (*i < (int) notes.size())
                    notes.erase (notes.begin() + *i);
        });
        selected.clear();
    }

    std::vector<Note> copySelected() const
    {
        std::vector<Note> copies;
        if (const auto* clip = owner.getClip())
            for (const int i : selected)
                if (i < (int) clip->notes.size())
                    copies.push_back (clip->notes[(size_t) i]);
        return copies;
    }

    void insert (const std::vector<Note>& extra, double shift)
    {
        const auto* clip = owner.getClip();
        if (clip == nullptr || extra.empty())
            return;
        const int first = (int) clip->notes.size();
        double last = 0.0;
        edit ([&] (auto& notes)
        {
            for (auto note : extra)
            {
                note.start = juce::jmax (0.0, note.start + shift);
                last = juce::jmax (last, note.start + 0.01);
                notes.push_back (note);
            }
        });
        makeRoom (last);
        selected.clear();
        for (int i = 0; i < (int) extra.size(); ++i)
            selected.insert (first + i);
    }

    bool handleKey (const juce::KeyPress& key)
    {
        const auto is = [&key] (int code, int modifiers = 0) { return key == juce::KeyPress (code, modifiers, 0); };
        constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;
        const auto* clip = owner.getClip();
        if (clip == nullptr)
            return false;

        if (is ('a', ctrl))
        {
            for (int i = 0; i < (int) clip->notes.size(); ++i)
                selected.insert (i);
            repaint();
            return true;
        }
        if (is ('v', ctrl))
        {
            // Lands on the grid line at the playhead, or at the start of the clip if the playhead is elsewhere.
            double first = 1.0e9;
            for (const auto& note : clipboard)
                first = juce::jmin (first, note.start);
            const double seconds = c.playheadSeconds(), origin = songBeats (clip->start - clip->offset);
            const double at = seconds >= clip->start && seconds < clip->end() ? songBeats (seconds) : songBeats (clip->start);
            insert (clipboard, std::round (at / gridBeats) * gridBeats - origin - first);
            return true;
        }
        if (is ('q'))
        {
            quantise();
            return true;
        }
        if (selected.empty())
            return false;
        if (is (juce::KeyPress::deleteKey) || is (juce::KeyPress::backspaceKey))   { removeSelected(); return true; }
        if (is (juce::KeyPress::escapeKey))                                         { selected.clear(); repaint(); return true; }
        if (is ('c', ctrl))                                                         { clipboard = copySelected(); return true; }
        if (is ('x', ctrl))                                                         { clipboard = copySelected(); removeSelected(); return true; }
        if (is ('d', ctrl))
        {
            const auto copies = copySelected();
            double first = 1.0e9, last = 0.0;
            for (const auto& note : copies)
            {
                first = juce::jmin (first, note.start);
                last = juce::jmax (last, note.start + note.length);
            }
            insert (copies, juce::jmax (gridBeats, std::ceil ((last - first) / gridBeats - 1.0e-6) * gridBeats));
            return true;
        }
        const int step = is (juce::KeyPress::upKey) ? 1 : is (juce::KeyPress::downKey) ? -1
                       : is (juce::KeyPress::upKey, shift) ? 12 : is (juce::KeyPress::downKey, shift) ? -12 : 0;
        const double slide = is (juce::KeyPress::rightKey) ? gridBeats : is (juce::KeyPress::leftKey) ? -gridBeats : 0.0;
        if (step == 0 && std::abs (slide) <= 0.0)
            return false;
        move (clip->notes, slide, step, true);
        return true;
    }

    void quantise()
    {
        const auto* clip = owner.getClip();
        if (clip == nullptr)
            return;
        const double origin = songBeats (clip->start - clip->offset);
        edit ([&] (auto& notes)
        {
            for (int i = 0; i < (int) notes.size(); ++i)
                if (selected.empty() || selected.count (i) > 0)
                    notes[(size_t) i].start = juce::jmax (0.0, std::round ((notes[(size_t) i].start + origin) / gridBeats) * gridBeats - origin);
        });
    }

    //==== Mouse ===============================================================
    void mouseMove (const juce::MouseEvent& e) override
    {
        const auto hit = findHit (e.getPosition());
        setMouseCursor (hit.edge ? juce::MouseCursor::LeftRightResizeCursor
                      : e.y >= getHeight() - kVelocity && e.x > kKeys ? juce::MouseCursor::UpDownResizeCursor : juce::MouseCursor::NormalCursor);
        const int key = e.y < getHeight() - kVelocity ? pitchAt (e.y) : -1;
        if (std::exchange (hoveredPitch, key) != key)
            repaint (0, 0, kKeys, getHeight());
    }
    void mouseExit (const juce::MouseEvent&) override
    {
        hoveredPitch = -1;
        repaint (0, 0, kKeys, getHeight());
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        mode = Mode::none;
        const bool inLane = e.y >= getHeight() - kVelocity;
        if (e.x < kKeys)
        {
            if (! inLane)
            {
                mode = Mode::keys;
                audition (pitchAt (e.y), juce::jlimit (0.3f, 1.0f, 0.3f + 0.8f * (float) e.x / kKeys));   // harder towards the tip
            }
            return;
        }
        const auto* clip = owner.getClip();
        if (clip == nullptr || c.session.isRecording())
            return;
        before = clip->notes;
        started = false;

        if (inLane)
        {
            mode = Mode::velocity;
            c.session.beginGesture();
            return dragVelocity (e);
        }

        auto hit = findHit (e.getPosition());
        if (e.mods.isPopupMenu())
        {
            mode = Mode::erase;
            return erase (e);
        }
        const bool more = e.mods.isCommandDown() || e.mods.isShiftDown();
        if (hit.note < 0 && more)
        {
            mode = Mode::marquee;
            alreadySelected = selected;
            return;
        }
        if (hit.note < 0)
        {
            // Draw a note, then keep dragging to make it longer.
            const double origin = songBeats (clip->start - clip->offset), at = beatAt (e.x);
            const double start = e.mods.isAltDown() ? at : std::floor (at / gridBeats + 1.0e-6) * gridBeats;
            if (start < songBeats (clip->start) - 1.0e-6 || start - origin < -1.0e-6)
                return;
            const Note note { juce::jmax (0.0, start - origin), lastLength, pitchAt (e.y), lastVelocity };
            if (! makeRoom (note.start + 0.01, true))
                return;
            edit ([&] (auto& notes) { notes.push_back (note); });
            clip = owner.getClip();
            before = clip->notes;
            hit = { (int) before.size() - 1, true };
            selected = { hit.note };
            started = drawn = drawing = true;   // drawing and stretching it are one step to undo
        }
        else
        {
            drawn = drawing = false;
            if (more)
            {
                if (! selected.erase (hit.note))
                    selected.insert (hit.note);
                return repaint();
            }
            if (selected.count (hit.note) == 0)
                selected = { hit.note };
        }
        grabbed = hit.note;
        mode = hit.edge ? Mode::resize : Mode::move;
        const auto& note = before[(size_t) grabbed];
        audition (note.pitch, note.velocity);
        revision = c.session.getRevision();
        repaint();
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (mode == Mode::keys)
        {
            if (const int pitch = pitchAt (e.y); pitch != sounding)
                audition (pitch, 0.8f);
            return;
        }
        if (mode == Mode::erase)      return erase (e);
        if (mode == Mode::marquee)    return dragMarquee (e);
        const auto* clip = owner.getClip();
        if (mode == Mode::none || clip == nullptr || c.session.isRecording())
            return;
        if (mode == Mode::velocity)   return dragVelocity (e);

        if (revision != c.session.getRevision())
        {
            mode = Mode::none;   // something else changed the project mid-drag
            return;
        }
        if (! started || drawn)
        {
            if (e.getDistanceFromDragStart() < (drawn ? 6 : 3))
                return;
            drawn = false;
            if (! std::exchange (started, true))
                c.session.beginGesture();
        }

        const double origin = songBeats (clip->start - clip->offset), delta = e.getDistanceFromDragStartX() / pixelsPerBeat;
        const auto snap = [&] (double beat) { return e.mods.isAltDown() ? beat : std::round ((beat + origin) / gridBeats) * gridBeats - origin; };
        const auto& note = before[(size_t) grabbed];
        if (mode == Mode::resize)
        {
            // A note being drawn ends where the mouse is. An edge being dragged moves as far as the mouse has.
            const double end = snap (drawing ? beatAt (e.x) - origin + (e.mods.isAltDown() ? 0.0 : gridBeats * 0.5) : note.start + note.length + delta);
            const double stretch = juce::jmax (end, note.start + (e.mods.isAltDown() ? 0.02 : gridBeats)) - note.start - note.length;
            change ([&] (auto& notes)
            {
                notes = before;
                for (const int i : selected)
                    notes[(size_t) i].length = juce::jmax (0.02, notes[(size_t) i].length + stretch);
            });
            lastLength = juce::jmax (0.02, note.length + stretch);
        }
        else
        {
            const int step = pitchAt (e.y) - pitchAt (e.getMouseDownY());
            const double slide = std::abs (e.getDistanceFromDragStartX()) < 4 ? 0.0 : snap (note.start + delta) - note.start;
            move (before, slide, step, false);
            if (const auto* now = owner.getClip(); now != nullptr && now->notes[(size_t) grabbed].pitch != sounding)
                audition (now->notes[(size_t) grabbed].pitch, note.velocity);
        }
    }

    void mouseUp (const juce::MouseEvent&) override
    {
        silence();
        if ((mode == Mode::move || mode == Mode::resize) && owner.getClip() != nullptr)
        {
            const auto& notes = owner.getClip()->notes;
            if (grabbed < (int) notes.size())
            {
                lastLength = notes[(size_t) grabbed].length;
                lastVelocity = notes[(size_t) grabbed].velocity;
            }
        }
        mode = Mode::none;
        marquee = {};
        repaint();
    }

    void silence()
    {
        if (sounding >= 0)
            c.engine.playKey (sounding, 0.0f);
        sounding = -1;
    }

    //==== Drawing =============================================================
    void paint (juce::Graphics& g) override
    {
        const auto& p = c.session.getProject();
        const auto* clip = owner.getClip();
        const auto* track = p.findTrack (c.view.selectedTrack);
        const auto colour = track != nullptr ? juce::Colour (track->colour) : Colours::muted;
        const int laneTop = getHeight() - kVelocity;

        for (int row = 0; row <= rows(); ++row)
        {
            const int pitch = topPitch - row;
            if (pitch < 0)
                break;
            g.setColour (juce::Colours::black.withAlpha (isBlackKey (pitch) ? 0.38f : 0.2f));
            g.fillRect (kKeys, row * kRow, getWidth() - kKeys, kRow - 1);
            if (pitch % 12 == 0)
            {
                g.setColour (Colours::line);
                g.fillRect (kKeys, row * kRow + kRow - 1, getWidth() - kKeys, 1);
            }
        }

        // Grid lines, in the song's bars
        const double beat = 4.0 / p.beatUnit, bar = beat * p.beatsPerBar;
        const auto lines = [&] (double spacing, juce::Colour lineColour)
        {
            if (spacing * pixelsPerBeat < 6.0)
                return;
            g.setColour (lineColour);
            for (auto i = (juce::int64) std::ceil (scroll / spacing); (double) i * spacing < scroll + visibleBeats(); ++i)
                g.fillRect (std::floor (xFor ((double) i * spacing)), 0.0f, 1.0f, (float) getHeight());
        };
        lines (gridBeats, juce::Colours::white.withAlpha (0.045f));
        lines (beat, juce::Colours::white.withAlpha (0.10f));
        lines (bar, juce::Colours::white.withAlpha (0.24f));

        g.setColour (Colours::line);
        g.fillRect (kKeys, laneTop, getWidth() - kKeys, 1);

        if (clip != nullptr)
        {
            const double origin = songBeats (clip->start - clip->offset), start = songBeats (clip->start), end = songBeats (clip->end());
            for (size_t i = 0; i < clip->notes.size(); ++i)
            {
                const auto& note = clip->notes[i];
                const float x = xFor (origin + note.start), width = juce::jmax (3.0f, (float) (note.length * pixelsPerBeat) - 1.0f);
                if (x + width < (float) kKeys || x > (float) getWidth())
                    continue;
                const bool on = selected.count ((int) i) > 0;
                const auto fill = colour.withMultipliedBrightness (0.55f + 0.5f * note.velocity).withMultipliedSaturation (0.6f + 0.4f * note.velocity);
                const int row = topPitch - note.pitch;
                const juce::Rectangle<float> box (x, (float) (row * kRow), width, (float) kRow - 1.0f);
                if (row >= 0 && row * kRow < laneTop)
                {
                    juce::Graphics::ScopedSaveState state (g);
                    g.reduceClipRegion (kKeys, 0, getWidth() - kKeys, laneTop);
                    g.setColour (fill.withAlpha (0.9f));
                    g.fillRoundedRectangle (box, 4.0f);
                    glass::draw (g, box, 4.0f, glass::Piece::clip, juce::Colours::white, 0.04f);
                    if (width > 30.0f)
                    {
                        g.setColour (juce::Colours::black.withAlpha (0.75f));
                        g.setFont (font (11.5f, Weight::medium));
                        g.drawText (juce::MidiMessage::getMidiNoteName (note.pitch, true, true, 4), box.reduced (4.0f, 0.0f), juce::Justification::centredLeft, false);
                    }
                    if (on)
                    {
                        g.setColour (Colours::text);
                        g.drawRoundedRectangle (box.reduced (0.5f), 4.0f, 1.4f);
                    }
                }
                const float height = note.velocity * (kVelocity - 10.0f);
                if (x >= (float) kKeys)
                {
                    g.setColour (on ? Colours::text : fill);
                    g.fillRect (x, (float) getHeight() - height - 2.0f, 2.0f, height);
                    g.fillEllipse (juce::Rectangle<float> (7.0f, 7.0f).withCentre ({ x + 1.0f, (float) getHeight() - height - 2.0f }));
                }
            }
            // Outside the clip nothing plays.
            g.setColour (juce::Colours::black.withAlpha (0.42f));
            if (const float left = xFor (start); left > (float) kKeys)
                g.fillRect ((float) kKeys, 0.0f, left - (float) kKeys, (float) getHeight());
            if (const float right = xFor (end); right < (float) getWidth())
                g.fillRect (juce::jmax ((float) kKeys, right), 0.0f, (float) getWidth(), (float) getHeight());
        }

        if (! marquee.isEmpty())
        {
            g.setColour (Colours::text.withAlpha (0.08f));
            g.fillRect (marquee);
            g.setColour (Colours::text.withAlpha (0.6f));
            g.drawRect (marquee, 1);
        }

        paintKeys (g, laneTop);
        if (playheadX >= kKeys)
        {
            g.setColour (Colours::text);
            g.fillRect (playheadX, 0, 1, getHeight());
        }
    }

    void resized() override    { setTop (topPitch); }

    void tick()
    {
        const double at = songBeats (c.playheadSeconds());
        const auto* clip = owner.getClip();
        const bool inClip = clip != nullptr && c.playheadSeconds() >= clip->start && c.playheadSeconds() <= clip->end();
        if (c.engine.isPlaying() && inClip && mode == Mode::none && (at > scroll + visibleBeats() || at < scroll))
        {
            scroll = at;
            owner.resized();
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
    enum class Mode { none, keys, move, resize, velocity, marquee, erase };
    struct Hit { int note = -1; bool edge = false; };

    double beatAt (int x) const      { return scroll + (x - kKeys) / pixelsPerBeat; }
    float  xFor (double beat) const  { return (float) kKeys + (float) ((beat - scroll) * pixelsPerBeat); }
    int    pitchAt (int y) const     { return juce::jlimit (0, 127, topPitch - (int) std::floor ((double) y / kRow)); }

    Hit findHit (juce::Point<int> at) const
    {
        const auto* clip = owner.getClip();
        if (clip == nullptr || at.x < kKeys || at.y >= getHeight() - kVelocity)
            return {};
        const double origin = songBeats (clip->start - clip->offset);
        for (int i = (int) clip->notes.size(); --i >= 0;)
        {
            const auto& note = clip->notes[(size_t) i];
            const float left = xFor (origin + note.start), right = juce::jmax (left + 4.0f, xFor (origin + note.start + note.length));
            if (note.pitch == pitchAt (at.y) && (float) at.x >= left && (float) at.x < right)
                return { i, right - (float) at.x < juce::jmin (7.0f, (right - left) * 0.3f) };
        }
        return {};
    }

    /** Part of a drag: the undo step was made when it began. */
    void change (const std::function<void (std::vector<Note>&)>& apply)
    {
        c.session.adjust ([&] (Project& p) { if (auto* clip = p.findClip (shownClip)) apply (clip->notes); });
        revision = c.session.getRevision();
    }

    void move (const std::vector<Note>& from, double slide, int step, bool newUndoStep)
    {
        for (const int i : selected)   // the whole group stops at the edges, keeping its shape
        {
            const auto& note = from[(size_t) i];
            slide = juce::jmax (slide, -note.start);
            step = juce::jlimit (-note.pitch, 127 - note.pitch, step);
        }
        const auto apply = [&, notesBefore = from] (std::vector<Note>& notes)
        {
            notes = notesBefore;
            for (const int i : selected)
            {
                notes[(size_t) i].start += slide;
                notes[(size_t) i].pitch += step;
            }
        };
        if (newUndoStep)
            edit (apply);
        else
            change (apply);
    }

    /** Stretches the clip by whole bars to take in this beat, if there's space on the track. */
    bool makeRoom (double beat, bool newUndoStep = false)
    {
        const auto& p = c.session.getProject();
        const auto* clip = owner.getClip();
        if (clip == nullptr)
            return false;
        const double wanted = clip->start - clip->offset + beat * 60.0 / p.bpm;
        if (wanted <= clip->end())
            return true;
        const double bar = p.secondsPerBar();
        double end = std::ceil (wanted / bar - 1.0e-6) * bar;
        if (const auto* track = p.findTrack (c.view.selectedTrack))
            for (const auto& other : track->clips)
                if (other.start >= clip->end() - 1.0e-6 && other.id != clip->id)
                    end = juce::jmin (end, other.start);
        if (end < wanted)
            return false;
        const auto apply = [&] (Project& project)
        {
            if (auto* stretched = project.findClip (shownClip))
                stretched->length = end - stretched->start;
        };
        if (newUndoStep)
            c.session.edit (apply);
        else
            c.session.adjust (apply);
        revision = c.session.getRevision();
        return true;
    }

    void erase (const juce::MouseEvent& e)
    {
        const auto hit = findHit (e.getPosition());
        if (hit.note < 0)
            return;
        if (! std::exchange (started, true))
            c.session.beginGesture();
        change ([&] (auto& notes) { notes.erase (notes.begin() + hit.note); });
        selected.clear();
    }

    void dragMarquee (const juce::MouseEvent& e)
    {
        marquee = juce::Rectangle<int> (e.getMouseDownPosition(), e.getPosition()).getIntersection ({ kKeys, 0, getWidth() - kKeys, getHeight() - kVelocity });
        selected = alreadySelected;
        if (const auto* clip = owner.getClip())
        {
            const double origin = songBeats (clip->start - clip->offset);
            for (int i = 0; i < (int) clip->notes.size(); ++i)
            {
                const auto& note = clip->notes[(size_t) i];
                const juce::Rectangle<float> box (xFor (origin + note.start), (float) ((topPitch - note.pitch) * kRow), (float) (note.length * pixelsPerBeat), (float) kRow);
                if (box.intersects (marquee.toFloat()))
                    selected.insert (i);
            }
        }
        repaint();
    }

    void dragVelocity (const juce::MouseEvent& e)
    {
        const float velocity = juce::jlimit (0.01f, 1.0f, (float) (getHeight() - 2 - e.y) / (kVelocity - 10.0f));
        const auto* clip = owner.getClip();
        const double origin = songBeats (clip->start - clip->offset);
        change ([&] (auto& notes)
        {
            for (int i = 0; i < (int) notes.size(); ++i)
                if (std::abs (xFor (origin + notes[(size_t) i].start) + 1.0f - (float) e.x) < 6.0f && (selected.empty() || selected.count (i) > 0 || ! anySelectedNear (e.x, notes, origin)))
                    notes[(size_t) i].velocity = velocity;
        });
    }

    bool anySelectedNear (int x, const std::vector<Note>& notes, double origin) const
    {
        return std::any_of (selected.begin(), selected.end(), [&] (int i)
                            { return i < (int) notes.size() && std::abs (xFor (origin + notes[(size_t) i].start) + 1.0f - (float) x) < 6.0f; });
    }

    void audition (int pitch, float velocity)
    {
        silence();
        c.engine.playKey (sounding = pitch, velocity);
        repaint (0, 0, kKeys, getHeight());
    }

    void paintKeys (juce::Graphics& g, int bottom) const
    {
        g.setColour (juce::Colours::black.withAlpha (0.35f));
        g.fillRect (0, 0, kKeys, getHeight());
        for (int row = 0; row * kRow < bottom && topPitch - row >= 0; ++row)
        {
            const int pitch = topPitch - row, y = row * kRow;
            const bool black = isBlackKey (pitch), lit = pitch == sounding;
            g.setColour (lit ? accent() : black ? juce::Colour (0xff1a1d21) : juce::Colour (0xffd6dedb).withMultipliedBrightness (pitch == hoveredPitch ? 1.1f : 1.0f));
            g.fillRect (0, y, black ? kKeys * 5 / 8 : kKeys - 1, juce::jmin (kRow - (black ? 0 : 1), bottom - y));
            if (black && ! lit)
            {
                g.setColour (juce::Colour (0xffd6dedb));   // the white keys carry on behind it
                g.fillRect (kKeys * 5 / 8, y, kKeys - 1 - kKeys * 5 / 8, juce::jmin (kRow, bottom - y));
                g.setColour (juce::Colour (0xff8a8f96));
                g.fillRect (kKeys * 5 / 8, y + kRow / 2, kKeys - 1 - kKeys * 5 / 8, 1);
            }
            if (pitch % 12 == 0 || pitch == hoveredPitch)
            {
                g.setColour (black ? Colours::text : juce::Colours::black.withAlpha (0.75f));
                g.setFont (font (11.5f, Weight::medium));
                const juce::Rectangle<int> label (0, y, black ? kKeys * 5 / 8 - 3 : kKeys - 5, kRow - 1);
                g.drawText (juce::MidiMessage::getMidiNoteName (pitch, true, true, 4), label, juce::Justification::centredRight, false);
            }
        }
        g.setColour (Colours::muted);
        g.setFont (font (12.5f));
        g.drawText ("Velocity", 0, getHeight() - kVelocity, kKeys - 6, kVelocity, juce::Justification::centredRight, false);
    }

    NoteEditor& owner;
    Context& c;
    Mode mode = Mode::none;
    std::vector<Note> before, clipboard;
    std::set<int> alreadySelected;
    juce::Rectangle<int> marquee;
    int grabbed = -1, sounding = -1, hoveredPitch = -1, playheadX = -1;
    bool started = false, drawn = false, drawing = false;   // drawn: made by this click, and not stretched yet
    double lastLength = 0.5;
    float lastVelocity = 0.8f;
};

//==============================================================================
NoteEditor::NoteEditor (Context context) : c (context), roll (std::make_unique<Roll> (*this))
{
    grid.addItemList ({ "4 beats", "1/2", "1/4", "1/8", "1/16", "1/32", "1/8 triplet", "1/16 triplet" }, 1);
    grid.setSelectedId (5, juce::dontSendNotification);
    grid.setTooltip ("Grid for notes. Hold Alt while dragging to ignore it");
    grid.onChange = [this] { roll->gridBeats = kGrids[(size_t) juce::jlimit (0, 7, grid.getSelectedItemIndex())]; roll->repaint(); };

    quantise.setTooltip ("Pull the selected notes, or all of them, onto the grid (Q)");
    quantise.onClick = [this] { roll->quantise(); };
    typing.setTooltip ("Play from your computer keyboard (F2). F1 shows which key does what");
    typing.onClick = [this] { c.view.typeToPlay = typing.getToggleState(); c.view.sendChangeMessage(); };
    addButton.onClick = [this] { addClip(); };
    findInstrument.onClick = [this] { c.view.openDock (ViewState::kInstruments); };

    for (auto* child : std::initializer_list<juce::Component*> { roll.get(), &grid, &quantise, &typing, &horizontal, &vertical })
        addAndMakeVisible (child);
    addChildComponent (addButton);
    addChildComponent (findInstrument);
    keepKeyboardFree (*this);

    struct Scroll : juce::ScrollBar::Listener
    {
        Scroll (NoteEditor& e) : editor (e) {}
        void scrollBarMoved (juce::ScrollBar* bar, double start) override
        {
            if (bar == &editor.horizontal)
                editor.roll->scroll = start;
            else
                editor.roll->topPitch = 127 - juce::roundToInt (start);
            editor.roll->repaint();
        }
        NoteEditor& editor;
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

NoteEditor::~NoteEditor()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

const Clip* NoteEditor::getClip() const
{
    const auto* clip = c.session.getProject().findClip (c.view.selectedClip);
    return clip != nullptr && clip->isNotes ? clip : nullptr;
}

void NoteEditor::addClip()
{
    if (addNoteClipAt (c, c.view.selectedTrack, c.playheadSeconds()) == 0)
        c.session.onMessage ("There's already a clip at the playhead. Move the playhead to an empty spot on this track.");
}

bool NoteEditor::handleKey (const juce::KeyPress& key)    { return roll->handleKey (key); }

void NoteEditor::visibilityChanged()
{
    if (isVisible())
        changeListenerCallback (nullptr);
    else
        roll->silence();
}

void NoteEditor::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    const auto* clip = getClip();
    const int id = clip != nullptr ? clip->id : 0;
    if (id != roll->shownClip)
    {
        roll->shownClip = id;
        roll->selected.clear();
        roll->show (clip);
    }
    else if (roll->revision != c.session.getRevision() && clip != nullptr)
        std::erase_if (roll->selected, [&] (int i) { return i >= (int) clip->notes.size(); });   // an undo, or another panel
    roll->revision = c.session.getRevision();

    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    addButton.setVisible (clip == nullptr && track != nullptr);
    findInstrument.setVisible (track != nullptr && ! track->hasInstrument());
    quantise.setEnabled (clip != nullptr);
    typing.setToggleState (c.view.typeToPlay, juce::dontSendNotification);
    resized();
    repaint();
    roll->repaint();
}

void NoteEditor::timerCallback()
{
    if (isShowing())
        roll->tick();
}

void NoteEditor::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    if (e.mods.isCommandDown())
    {
        const int x = juce::jmax (0, e.getEventRelativeTo (roll.get()).x - kKeys);
        const double anchor = roll->scroll + x / roll->pixelsPerBeat;
        roll->pixelsPerBeat = juce::jlimit (8.0, 1600.0, roll->pixelsPerBeat * std::pow (2.0, wheel.deltaY * 1.5));
        roll->scroll = juce::jmax (0.0, anchor - x / roll->pixelsPerBeat);
    }
    else if (e.mods.isShiftDown() || std::abs (wheel.deltaX) > std::abs (wheel.deltaY))
        roll->scroll = juce::jmax (0.0, roll->scroll - (std::abs (wheel.deltaX) > std::abs (wheel.deltaY) ? wheel.deltaX : wheel.deltaY) * 400.0 / roll->pixelsPerBeat);
    else
        roll->setTop (roll->topPitch + (wheel.deltaY > 0.0f ? 3 : -3));
    resized();
    roll->repaint();
}

void NoteEditor::paint (juce::Graphics& g)
{
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    const auto* clip = getClip();
    auto heading = getLocalBounds().removeFromTop (kBar).withTrimmedLeft (12);
    if (track == nullptr)
    {
        g.setColour (Colours::muted);
        g.setFont (font (15.0f));
        g.drawText ("Pick a track to write notes for.", heading, juce::Justification::centredLeft, true);
        return;
    }
    g.setColour (juce::Colour (track->colour));
    g.fillRect (heading.removeFromLeft (8).withSizeKeepingCentre (8, 8));
    heading.removeFromLeft (8);
    g.setColour (Colours::text);
    g.setFont (font (15.0f, Weight::semibold));
    g.drawText (clip != nullptr ? clip->name : track->name, heading.removeFromLeft (150), juce::Justification::centredLeft, true);
    if (! track->hasInstrument())
    {
        g.setColour (accent());
        g.setFont (font (14.5f));
        g.drawText ("Nothing on this track plays notes yet.", messageArea, juce::Justification::centredRight, true);
    }
}

void NoteEditor::resized()
{
    auto area = getLocalBounds();
    auto bar = area.removeFromTop (kBar).reduced (8, 4).withTrimmedLeft (180);
    grid.setBounds (bar.removeFromLeft (110));
    bar.removeFromLeft (8);
    quantise.setBounds (bar.removeFromLeft (90));
    bar.removeFromLeft (12);
    typing.setBounds (bar.removeFromLeft (130));
    if (addButton.isVisible())
        addButton.setBounds (bar.removeFromRight (140));
    if (findInstrument.isVisible())
    {
        bar.removeFromRight (8);
        findInstrument.setBounds (bar.removeFromRight (160));
    }
    messageArea = bar.withTrimmedRight (10);

    vertical.setBounds (area.removeFromRight (11).withTrimmedBottom (11));
    horizontal.setBounds (area.removeFromBottom (11).withTrimmedLeft (kKeys));
    roll->setBounds (area);

    const auto* clip = getClip();
    const double end = clip != nullptr ? roll->songBeats (clip->end()) : 16.0;
    horizontal.setRangeLimits (0.0, juce::jmax (end + roll->visibleBeats() * 0.5, roll->scroll + roll->visibleBeats()), juce::dontSendNotification);
    horizontal.setCurrentRange (roll->scroll, roll->visibleBeats(), juce::dontSendNotification);
    vertical.setRangeLimits (0.0, 128.0, juce::dontSendNotification);
    vertical.setCurrentRange (127 - roll->topPitch, roll->rows(), juce::dontSendNotification);
}

} // namespace root
