#include "Help.h"
#include "RootData.h"

namespace root
{

/** One chapter, laid out for the width there is. **Names** are bold and {Keys} look like keys. */
class HelpPage::Paper : public juce::Component
{
public:
    void show (const Chapter* c)
    {
        chapter = c;
        laidOut = 0;
        setHelpText (c != nullptr ? c->lead : juce::String());
    }

    void layOut (int width)
    {
        if (width == laidOut || chapter == nullptr)
            return;
        laidOut = width;
        bits.clear();
        const auto& book = *chapter;
        light = lookOf (book.app).accent;
        const float left = 34.0f, room = juce::jmin (760.0f, (float) width - 2.0f * left);
        float y = 26.0f;
        add (book.title, font (29.0f, Weight::semibold), Colours::text, left, y, room);
        y += 4.0f;
        if (book.lead.isNotEmpty())
            add (book.lead, font (17.0f), light.interpolatedWith (juce::Colours::white, 0.55f), left, y, room);
        y += 8.0f;
        if (const auto* blocks = book.body.getArray())
            for (const auto& block : *blocks)
                addBlock (block, left, y, room);
        setSize (width, (int) y + 40);
    }

    void paint (juce::Graphics& g) override
    {
        const auto dirty = g.getClipBounds().toFloat();
        for (const auto& bit : bits)
        {
            if (! bit.area.intersects (dirty))
                continue;
            if (bit.kind != Kind::text)
            {
                g.setColour (bit.kind == Kind::note ? light.withAlpha (0.13f) : juce::Colours::white.withAlpha (bit.kind == Kind::card ? 0.05f : 0.10f));
                if (bit.kind == Kind::line)
                    g.fillRect (bit.area);
                else
                    g.fillRoundedRectangle (bit.area, 12.0f);
            }
            else
                bit.words.draw (g, bit.area);
        }
    }

private:
    enum class Kind { text, note, card, line };
    struct Bit { Kind kind; juce::Rectangle<float> area; juce::TextLayout words; };

    juce::AttributedString dress (const juce::String& text, const juce::Font& plain, juce::Colour colour) const
    {
        juce::AttributedString s;
        s.setLineSpacing (4.0f);
        const auto strong = font (plain.getHeight(), Weight::semibold);
        for (int at = 0; at < text.length();)
        {
            const int bold = text.indexOf (at, "**"), key = text.indexOf (at, "{");
            const int next = bold < 0 ? key : key < 0 ? bold : juce::jmin (bold, key);
            const int end = next < 0 ? -1 : next == bold ? text.indexOf (next + 2, "**") : text.indexOf (next, "}");
            if (end < 0)
            {
                s.append (text.substring (at), plain, colour);
                break;
            }
            s.append (text.substring (at, next), plain, colour);
            if (next == bold)
                s.append (text.substring (next + 2, end), strong, Colours::text);
            else
                s.append (text.substring (next + 1, end), strong, light.interpolatedWith (juce::Colours::white, 0.45f));
            at = end + (next == bold ? 2 : 1);
        }
        return s;
    }

    /** Adds words and moves down past them. */
    float add (const juce::String& text, const juce::Font& f, juce::Colour colour, float x, float& y, float width)
    {
        juce::TextLayout words;
        words.createLayout (dress (text, f, colour), width);
        const float height = words.getHeight();
        bits.push_back ({ Kind::text, { x, y, width, height + 2.0f }, std::move (words) });
        y += height;
        return height;
    }

    void addTable (const std::vector<juce::StringArray>& rows, float x, float& y, float width, bool heading)
    {
        size_t columns = 0;
        for (const auto& row : rows)
            columns = juce::jmax (columns, (size_t) row.size());
        if (columns == 0)
            return;
        // The first column is as wide as it needs to be, within reason. The rest share what's left.
        float first = 60.0f;
        for (const auto& row : rows)
            first = juce::jmax (first, juce::GlyphArrangement::getStringWidth (font (15.0f, Weight::semibold), row[0].removeCharacters ("*{}")) + 20.0f);
        first = columns == 1 ? width : juce::jmin (first, width * 0.42f);
        const float other = columns > 1 ? (width - first) / (float) (columns - 1) : 0.0f;
        for (size_t r = 0; r < rows.size(); ++r)
        {
            y += 6.0f;
            float lowest = y;
            for (int i = 0; i < rows[r].size(); ++i)
            {
                float down = y;
                const bool strong = i == 0 || (heading && r == 0);
                add (rows[r][i], font (15.0f, strong ? Weight::semibold : Weight::regular), strong ? Colours::text : juce::Colours::white.withAlpha (0.8f),
                     x + (i == 0 ? 0.0f : first + (float) (i - 1) * other), down, (i == 0 ? first : other) - 14.0f);
                lowest = juce::jmax (lowest, down);
            }
            y = lowest + 6.0f;
            bits.push_back ({ Kind::line, { x, y, width, 1.0f }, {} });
        }
        y += 14.0f;
    }

    void addMachine (const DeviceInfo& info, float x, float& y, float width)
    {
        const float top = y;
        const size_t place = bits.size();
        bits.push_back ({ Kind::card, {}, {} });
        y += 14.0f;
        add ("**" + info.name + "**   " + info.category, font (17.0f), Colours::muted, x + 18.0f, y, width - 36.0f);
        y += 4.0f;
        add (info.blurb, font (15.0f), juce::Colours::white.withAlpha (0.85f), x + 18.0f, y, width - 36.0f);
        y += 4.0f;
        std::vector<juce::StringArray> rows;
        const auto say = [] (const DeviceParam& param, float value) { return param.text ? param.text (value) : juce::String (value, 2); };
        for (const auto& param : info.params)
            rows.push_back ({ param.label, say (param, param.initial), "from " + say (param, 0.0f) + " to " + say (param, 1.0f) });
        if (rows.size() <= 24)
            addTable (rows, x + 18.0f, y, width - 36.0f, false);
        y += 4.0f;
        bits[place].area = { x, top, width, y - top };
        y += 14.0f;
    }

    void addBlock (const juce::var& block, float x, float& y, float width)
    {
        const auto kind = block[0].toString(), text = block[1].toString();
        const auto body = font (16.0f);
        const auto colour = juce::Colours::white.withAlpha (0.86f);
        if (kind == "h" || kind == "h3")
        {
            y += kind == "h" ? 20.0f : 10.0f;
            add (text, font (kind == "h" ? 21.0f : 17.5f, Weight::semibold), Colours::text, x, y, width);
            y += 8.0f;
        }
        else if (kind == "p")
        {
            add (text, body, colour, x, y, width);
            y += 12.0f;
        }
        else if (kind == "n" || kind == "b")
        {
            const auto what = kind == "n" ? block[2].toString() : text;
            float beside = y;
            add (kind == "n" ? text : juce::String::charToString (0x2022), font (16.0f, Weight::semibold), light, x + 4.0f, beside, 26.0f);
            add (what, body, colour, x + 32.0f, y, width - 32.0f);
            y += 8.0f;
        }
        else if (kind == "tip" || kind == "note")
        {
            y += 4.0f;
            const float top = y;
            const size_t place = bits.size();
            bits.push_back ({ Kind::note, {}, {} });
            y += 13.0f;
            add ((kind == "tip" ? "**Tip**  " : "**Good to know**  ") + text, font (15.5f), colour, x + 18.0f, y, width - 36.0f);
            y += 13.0f;
            bits[place].area = { x, top, width, y - top };
            y += 14.0f;
        }
        else if (kind == "t")
        {
            std::vector<juce::StringArray> rows;
            if (const auto* all = block[1].getArray())
                for (const auto& row : *all)
                {
                    juce::StringArray cells;
                    if (const auto* its = row.getArray())
                        for (const auto& cell : *its)
                            cells.add (cell.toString());
                    rows.push_back (cells);
                }
            addTable (rows, x, y, width, false);
        }
        else if (kind == "m")
        {
            if (const auto* info = findDevice (text))
                addMachine (*info, x, y, width);
        }
        else if (kind == "more")
        {
            // The long list: a line for each, under the names of their sections.
            const bool plays = block[2].toString() == "plays";
            std::map<juce::String, std::vector<const DeviceInfo*>> sections;
            for (const auto& info : deviceCatalogue())
                if (info.module == text && info.origin.isNotEmpty() && (info.kind == DeviceKind::instrument) == plays)
                    sections[info.section].push_back (&info);
            for (auto& [name, machines] : sections)
            {
                std::sort (machines.begin(), machines.end(), [] (const auto* a, const auto* b) { return a->name.compareNatural (b->name) < 0; });
                y += 18.0f;
                add (name, font (21.0f, Weight::semibold), Colours::text, x, y, width);
                y += 8.0f;
                for (const auto* info : machines)
                {
                    add ("**" + info->name + "**  " + info->category + ". " + info->blurb, font (15.0f), juce::Colours::white.withAlpha (0.8f), x, y, width);
                    y += 7.0f;
                }
            }
        }
    }

    const Chapter* chapter = nullptr;
    juce::Colour light;
    std::vector<Bit> bits;
    int laidOut = 0;
};

//==============================================================================
const std::vector<HelpPage::Chapter>& HelpPage::getBook()
{
    static const auto book = []
    {
        std::vector<Chapter> all;
        const auto data = juce::JSON::parse (juce::String::fromUTF8 (RootData::help_json, RootData::help_jsonSize));
        for (const auto app : { App::root, App::kiln, App::echo, App::stomp })
            if (const auto* chapters = data[juce::Identifier (juce::String (lookOf (app).name).toLowerCase())].getArray())
                for (const auto& chapter : *chapters)
                    all.push_back ({ app, chapter["title"], chapter["lead"],
                                     (chapter["title"].toString() + " " + chapter["lead"].toString() + " " + juce::JSON::toString (chapter["body"], true)).toLowerCase().removeCharacters ("*{}"), chapter["body"] });
        return all;
    }();
    return book;
}

HelpPage::HelpPage()
    : programs ({ { "Root", "Recording, mixing and finishing" }, { "Kiln", "Instruments, effects and plugins" }, { "Echo", "The voice" }, { "Stomp", "Guitars, pedals and amps" } }),
      paper (std::make_unique<Paper>())
{
    search.setFont (font (15.0f));
    search.setIndents (10, 7);
    search.setTextToShowWhenEmpty ("Search all four books", Colours::faint);
    search.setTitle ("Search the help");
    search.onTextChange = [this] { filter(); };
    search.onEscapeKey = [this] { onClose(); };
    chapters.setRowHeight (34);
    chapters.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    chapters.setTitle ("Chapters");
    view.setViewedComponent (paper.get(), false);
    view.setScrollBarsShown (true, false);
    programs.onChosen = [this] (int which) { search.setText ({}, false); open ((App) which); };
    close.setTooltip ("Back to the song (Esc)");
    close.onClick = [this] { onClose(); };
    guide.setTooltip ("Walks you through the screen, then says what everything is as you point at it (F4)");
    guide.onClick = [this] { onGuide(); };
    shortcuts.setTooltip ("Every key and what it does (F1)");
    shortcuts.onClick = [this] { onShortcuts(); };
    for (juce::Component* child : std::initializer_list<juce::Component*> { &programs, &search, &chapters, &view, &close, &guide, &shortcuts })
        addAndMakeVisible (child);
}

HelpPage::~HelpPage() = default;

void HelpPage::open (App app, const juce::String& chapter)
{
    programs.show ((int) app);
    if (! search.isEmpty())
        search.setText ({}, false);
    filter();
    for (size_t i = 0; i < shown.size(); ++i)
        if (chapter.isNotEmpty() && getBook()[(size_t) shown[i]].title.equalsIgnoreCase (chapter))
            chapters.selectRow ((int) i);
}

void HelpPage::filter()
{
    const auto words = juce::StringArray::fromTokens (search.getText().toLowerCase(), true);
    const auto& book = getBook();
    shown.clear();
    for (int i = 0; i < (int) book.size(); ++i)
        if (words.isEmpty() ? (int) book[(size_t) i].app == programs.getChosen()
                            : std::all_of (words.begin(), words.end(), [&] (const juce::String& word) { return book[(size_t) i].words.contains (word); }))
            shown.push_back (i);
    // The ones with the word in their name first.
    if (! words.isEmpty())
        std::stable_sort (shown.begin(), shown.end(), [&] (int a, int b) { return book[(size_t) a].title.containsIgnoreCase (words[0]) > book[(size_t) b].title.containsIgnoreCase (words[0]); });
    chapters.deselectAllRows();
    chapters.updateContent();
    chapters.repaint();
    if (shown.empty())
        turnTo (-1);
    else
        chapters.selectRow (0);
}

void HelpPage::selectedRowsChanged (int row)    { if (juce::isPositiveAndBelow (row, (int) shown.size())) turnTo (shown[(size_t) row]); }

void HelpPage::turnTo (int chapter)
{
    current = chapter;
    view.setVisible (chapter >= 0);
    if (chapter < 0)
        return repaint();
    paper->show (&getBook()[(size_t) chapter]);
    view.setViewPosition (0, 0);
    resized();
    paper->repaint();
}

juce::String HelpPage::getNameForRow (int row)    { return juce::isPositiveAndBelow (row, (int) shown.size()) ? getBook()[(size_t) shown[(size_t) row]].title : juce::String(); }

void HelpPage::paintListBoxItem (int row, juce::Graphics& g, int width, int height, bool selected)
{
    if (! juce::isPositiveAndBelow (row, (int) shown.size()))
        return;
    const auto& chapter = getBook()[(size_t) shown[(size_t) row]];
    auto area = juce::Rectangle<int> (width - 8, height);
    if (selected)
        glass::draw (g, area.toFloat().reduced (1.0f, 2.0f), 11.0f, glass::Piece::pill, lookOf (chapter.app).accent, 0.4f);
    area = area.withTrimmedLeft (12).withTrimmedRight (8);
    if (! search.isEmpty())
        drawLogo (g, chapter.app, area.removeFromLeft (24).withSizeKeepingCentre (16, 16).translated (-4, 0).toFloat(), lookOf (chapter.app).accent);
    g.setColour (selected ? Colours::text : Colours::text.withAlpha (0.8f));
    g.setFont (font (15.0f, selected ? Weight::medium : Weight::regular));
    g.drawText (chapter.title, area, juce::Justification::centredLeft, true);
}

void HelpPage::paint (juce::Graphics& g)
{
    if (current >= 0)
        return;
    g.setColour (Colours::muted);
    g.setFont (font (15.0f));
    g.drawText ("Nothing about \"" + search.getText() + "\". Try another word.", view.getBounds(), juce::Justification::centred, false);
}

void HelpPage::resized()
{
    slabs.clear();
    auto area = getLocalBounds();
    auto left = addPanel (area.removeFromLeft (290), 14);
    area.removeFromLeft (kGap);
    auto right = addPanel (area, 6);
    programs.setBounds (left.removeFromTop (30));
    left.removeFromTop (10);
    search.setBounds (left.removeFromTop (34));
    left.removeFromTop (8);
    auto buttons = left.removeFromBottom (32);
    close.setBounds (buttons.removeFromRight (84));
    buttons.removeFromRight (8);
    shortcuts.setBounds (buttons);
    left.removeFromBottom (8);
    guide.setBounds (left.removeFromBottom (32));
    left.removeFromBottom (10);
    chapters.setBounds (left);
    view.setBounds (right);
    paper->layOut (view.getMaximumVisibleWidth());
    if (paper->getWidth() != view.getMaximumVisibleWidth())
        paper->layOut (view.getMaximumVisibleWidth());
    if (onLayout)
        onLayout (false);
}

} // namespace root
