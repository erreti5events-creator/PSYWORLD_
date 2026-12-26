#include "PsyWorldEditor.h"
#include "PsyWorldMap.h"
#include <cstring>

using namespace juce;

namespace pwui
{
Font uiFont (float h, bool bold) { return Font (FontOptions (h, bold ? Font::bold : Font::plain)); }

//==============================================================================
Look::Look()
{
    setColour (ComboBox::textColourId, col::text);
    setColour (PopupMenu::backgroundColourId, col::panel);
    setColour (PopupMenu::textColourId, col::text);
    setColour (PopupMenu::highlightedBackgroundColourId, col::violet);
    setColour (PopupMenu::highlightedTextColourId, Colours::white);
    setColour (Label::textColourId, col::text);
    setColour (TextEditor::backgroundColourId, col::cell);
    setColour (TextEditor::textColourId, col::text);
    setColour (TextEditor::highlightColourId, col::violet.withAlpha (0.5f));
    setColour (CaretComponent::caretColourId, col::gold);
}

void Look::drawRotarySlider (Graphics& g, int x, int y, int w, int h, float pos,
                             float startAngle, float endAngle, Slider& s)
{
    const auto accent = s.findColour (Slider::rotarySliderFillColourId);
    auto bounds = Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (3.0f);
    const float size = jmin (bounds.getWidth(), bounds.getHeight());
    auto r = Rectangle<float> (size, size).withCentre (bounds.getCentre());
    const auto c = r.getCentre();
    const float radius = size * 0.5f;
    const float lw = jmax (3.0f, radius * 0.17f);
    const float arcR = radius - lw * 0.5f;

    Path track;
    track.addCentredArc (c.x, c.y, arcR, arcR, 0.0f, startAngle, endAngle, true);
    g.setColour (col::cell.brighter (0.15f));
    g.strokePath (track, PathStrokeType (lw, PathStrokeType::curved, PathStrokeType::rounded));

    const float ang = startAngle + pos * (endAngle - startAngle);
    float from = startAngle;
    if (s.getMinimum() < 0.0 && s.getMaximum() > 0.0)
        from = startAngle + (float) s.valueToProportionOfLength (0.0) * (endAngle - startAngle);
    if (std::abs (ang - from) > 0.01f)
    {
        Path val;
        val.addCentredArc (c.x, c.y, arcR, arcR, 0.0f, jmin (from, ang), jmax (from, ang), true);
        g.setColour (accent.withAlpha (0.25f));
        g.strokePath (val, PathStrokeType (lw * 2.0f, PathStrokeType::curved, PathStrokeType::rounded));
        g.setGradientFill (ColourGradient (accent, r.getX(), r.getBottom(), accent.interpolatedWith (col::pink, 0.45f), r.getRight(), r.getY(), false));
        g.strokePath (val, PathStrokeType (lw, PathStrokeType::curved, PathStrokeType::rounded));
    }

    const float br = arcR - lw * 1.2f;
    g.setGradientFill (ColourGradient (col::cell.brighter (0.45f), c.x - br * 0.4f, c.y - br * 0.6f, col::cell.darker (0.3f), c.x + br * 0.4f, c.y + br, true));
    g.fillEllipse (c.x - br, c.y - br, br * 2.0f, br * 2.0f);
    g.setColour (col::edge.brighter (0.3f));
    g.drawEllipse (c.x - br, c.y - br, br * 2.0f, br * 2.0f, 1.0f);

    Path ptr;
    ptr.addRoundedRectangle (-1.6f, -br + 3.0f, 3.2f, br * 0.55f, 1.6f);
    ptr.applyTransform (AffineTransform::rotation (ang).translated (c.x, c.y));
    g.setColour (col::text);
    g.fillPath (ptr);
}

void Look::drawToggleButton (Graphics& g, ToggleButton& b, bool highlighted, bool)
{
    auto r = b.getLocalBounds().toFloat().reduced (2.0f);
    const bool on = b.getToggleState();
    g.setColour (on ? col::gold : col::cell);
    g.fillRoundedRectangle (r, r.getHeight() * 0.5f);
    g.setColour (highlighted ? col::violet : col::edge);
    if (! on) g.drawRoundedRectangle (r, r.getHeight() * 0.5f, 1.2f);
    g.setColour (on ? col::bg : col::dim);
    g.setFont (uiFont (12.0f));
    const String txt = b.getButtonText().isNotEmpty() ? b.getButtonText() : String (on ? "ON" : "OFF");
    g.drawText (txt, r, Justification::centred);
}

void Look::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool highlighted, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.5f);
    const bool on = b.getToggleState();
    if (on) g.setGradientFill (ColourGradient (col::gold, r.getX(), r.getY(), col::gold.interpolatedWith (col::red, 0.35f), r.getRight(), r.getBottom(), false));
    else g.setColour (down ? col::violet.withAlpha (0.5f) : (highlighted ? col::cell.brighter (0.25f) : col::cell));
    g.fillRoundedRectangle (r, 7.0f);
    g.setColour (on ? col::gold.brighter (0.4f) : col::edge);
    g.drawRoundedRectangle (r, 7.0f, 1.0f);
}

void Look::drawButtonText (Graphics& g, TextButton& b, bool, bool)
{
    g.setColour (b.getToggleState() ? col::bg : col::text);
    g.setFont (uiFont (13.0f));
    g.drawText (b.getButtonText(), b.getLocalBounds(), Justification::centred);
}

void Look::drawComboBox (Graphics& g, int w, int h, bool, int, int, int, int, ComboBox&)
{
    auto r = Rectangle<float> (0.0f, 0.0f, (float) w, (float) h).reduced (0.5f);
    g.setColour (col::cell);
    g.fillRoundedRectangle (r, 6.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (r, 6.0f, 1.0f);
    Path arrow;
    const float ax = (float) w - 13.0f, ay = (float) h * 0.5f;
    arrow.addTriangle (ax - 4.0f, ay - 2.0f, ax + 4.0f, ay - 2.0f, ax, ay + 3.0f);
    g.setColour (col::gold);
    g.fillPath (arrow);
}

Font Look::getComboBoxFont (ComboBox&) { return uiFont (12.0f); }
Font Look::getPopupMenuFont()          { return uiFont (14.0f, false); }
Font Look::getLabelFont (Label&)       { return uiFont (12.0f); }

//==============================================================================
static void styleLabel (Label& l, const String& t)
{
    l.setText (t, dontSendNotification);
    l.setJustificationType (Justification::centred);
    l.setFont (uiFont (11.5f));
    l.setColour (Label::textColourId, col::wheat);
    l.setMinimumHorizontalScale (0.7f);
    l.setInterceptsMouseClicks (false, false);
}

Knob::Knob (APVTS& s, const String& id, const String& name, Colour accent)
{
    slider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (Slider::TextBoxBelow, false, 90, 15);
    slider.setRotaryParameters (MathConstants<float>::pi * 1.25f, MathConstants<float>::pi * 2.75f, true);
    slider.setColour (Slider::rotarySliderFillColourId, accent);
    slider.setColour (Slider::textBoxTextColourId, col::dim);
    slider.setColour (Slider::textBoxOutlineColourId, Colours::transparentBlack);
    slider.setColour (Slider::textBoxBackgroundColourId, Colours::transparentBlack);
    slider.setColour (Slider::textBoxHighlightColourId, col::violet.withAlpha (0.4f));
    addAndMakeVisible (slider);
    styleLabel (label, name);
    addAndMakeVisible (label);
    att = std::make_unique<APVTS::SliderAttachment> (s, id, slider);
    if (auto* p = s.getParameter (id))
        slider.setDoubleClickReturnValue (true, p->convertFrom0to1 (p->getDefaultValue()));
}

void Knob::resized()
{
    auto b = getLocalBounds();
    label.setBounds (b.removeFromTop (15));
    slider.setBounds (b);
}

ChoiceCell::ChoiceCell (APVTS& s, const String& id, const String& name)
{
    if (auto* c = dynamic_cast<AudioParameterChoice*> (s.getParameter (id)))
        box.addItemList (c->choices, 1);
    box.setJustificationType (Justification::centred);
    addAndMakeVisible (box);
    styleLabel (label, name);
    addAndMakeVisible (label);
    att = std::make_unique<APVTS::ComboBoxAttachment> (s, id, box);
}

void ChoiceCell::resized()
{
    auto b = getLocalBounds();
    label.setBounds (b.removeFromTop (15));
    box.setBounds (b.withSizeKeepingCentre (jmin (b.getWidth() - 2, 104), 24));
}

ToggleCell::ToggleCell (APVTS& s, const String& id, const String& name)
{
    addAndMakeVisible (button);
    styleLabel (label, name);
    addAndMakeVisible (label);
    att = std::make_unique<APVTS::ButtonAttachment> (s, id, button);
}

void ToggleCell::resized()
{
    auto b = getLocalBounds();
    label.setBounds (b.removeFromTop (15));
    button.setBounds (b.withSizeKeepingCentre (jmin (b.getWidth() - 4, 56), 24));
}

//==============================================================================
static void drawPanelBg (Graphics& g, Rectangle<float> r)
{
    g.setGradientFill (ColourGradient (col::panel.brighter (0.06f), r.getX(), r.getY(), col::panel.darker (0.15f), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, 10.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (r.reduced (0.5f), 10.0f, 1.0f);
}

void Panel::paint (Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    drawPanelBg (g, r);
    g.setColour (accent);
    g.fillRoundedRectangle (r.getX() + 12.0f, r.getY() + 9.0f, 4.0f, 14.0f, 2.0f);
    g.setFont (uiFont (13.0f));
    g.drawText (title, (int) r.getX() + 22, (int) r.getY() + 7, 220, 18, Justification::centredLeft);
    if (subtitle.isNotEmpty())
    {
        g.setColour (col::dim);
        g.setFont (uiFont (11.0f, false));
        g.drawText (subtitle, getLocalBounds().reduced (14, 7).removeFromTop (18), Justification::centredRight);
    }
    // separatori tra i gruppi (es. effetto | filtro | mixer)
    g.setColour (col::edge);
    for (auto& sep : separators) g.fillRect (sep);
}

void Panel::resized()
{
    separators.clear();
    auto inner = getLocalBounds().reduced (10, 6);
    inner.removeFromTop (22);
    if (items.empty()) return;
    const float gapW = 14.0f;
    const float units = (float) items.size();
    const float cellW = jmin ((float) maxCellWidth, ((float) inner.getWidth() - gapW * (float) gaps.size()) / units);
    float x = (float) inner.getX();
    for (int i = 0; i < (int) items.size(); ++i)
    {
        if (std::find (gaps.begin(), gaps.end(), i) != gaps.end())
        {
            separators.push_back (Rectangle<int> ((int) (x + gapW * 0.5f), inner.getY() + 6, 1, inner.getHeight() - 12));
            x += gapW;
        }
        items[(size_t) i]->setBounds (Rectangle<int> ((int) x, inner.getY(), (int) cellW, inner.getHeight()).reduced (2, 0));
        x += cellW;
    }
}


//============================================================================== mappa
WorldMap::WorldMap (PsyWorldProcessor& p) : proc (p) { startTimerHz (30); }

Point<float> WorldMap::project (float lat, float lon) const
{
    if (lon < pw::kMapLon0) lon += 360.0f;
    const float x = mapArea.getX() + (lon - pw::kMapLon0) / (pw::kMapLon1 - pw::kMapLon0) * mapArea.getWidth();
    const float y = mapArea.getY() + (pw::kMapLat0 - lat) / (pw::kMapLat0 - pw::kMapLat1) * mapArea.getHeight();
    return { x, y };
}

void WorldMap::resized()
{
    auto r = getLocalBounds().toFloat().reduced (14.0f, 30.0f);
    const float aspect = (float) pw::kMapCols / (float) pw::kMapRows;
    float w = r.getWidth(), h = w / aspect;
    if (h > r.getHeight()) { h = r.getHeight(); w = h * aspect; }
    mapArea = Rectangle<float> (w, h).withCentre (r.getCentre()).withY (r.getY() + (r.getHeight() - h) * 0.5f + 8.0f);

    // mappa a puntini pre-renderizzata (una sola volta)
    dots = Image (Image::ARGB, jmax (1, getWidth()), jmax (1, getHeight()), true);
    Graphics g (dots);
    const float cw = mapArea.getWidth() / (float) pw::kMapCols, ch = mapArea.getHeight() / (float) pw::kMapRows;
    const float d = jmin (cw, ch) * 0.62f;
    for (int r2 = 0; r2 < pw::kMapRows; ++r2)
        for (int c = 0; c < pw::kMapCols; ++c)
            if (pw::kMapRowsData[r2][c] == '1')
            {
                const float x = mapArea.getX() + ((float) c + 0.5f) * cw, y = mapArea.getY() + ((float) r2 + 0.5f) * ch;
                const float t = (float) c / (float) pw::kMapCols;
                g.setColour (col::violet.interpolatedWith (col::teal, t).withAlpha (0.55f));
                g.fillEllipse (x - d * 0.5f, y - d * 0.5f, d, d);
            }
}

int WorldMap::pinAt (Point<float> pt) const
{
    const auto& cs = pw::getCountries();
    int best = -1; float bd = 14.0f;
    for (int i = 0; i < (int) cs.size(); ++i)
    {
        const float d = project (cs[(size_t) i].lat, cs[(size_t) i].lon).getDistanceFrom (pt);
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

void WorldMap::mouseMove (const MouseEvent& e) { hover = pinAt (e.position); setMouseCursor (hover >= 0 ? MouseCursor::PointingHandCursor : MouseCursor::NormalCursor); }

void WorldMap::mouseDown (const MouseEvent& e)
{
    const int c = pinAt (e.position);
    if (c < 0) return;
    proc.setParam ("country", (float) c);
    proc.setParam ("rhythm", 0.0f);
}

void WorldMap::paint (Graphics& g)
{
    auto rf = getLocalBounds().toFloat();
    g.setGradientFill (ColourGradient (Colour (0xff120d1e), rf.getX(), rf.getY(), Colour (0xff0a0812), rf.getX(), rf.getBottom(), false));
    g.fillRoundedRectangle (rf, 12.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (rf.reduced (0.5f), 12.0f, 1.0f);
    g.drawImageAt (dots, 0, 0);

    g.setColour (col::wheat);
    g.setFont (uiFont (13.0f));
    g.drawText ("RITMI DAL MONDO  -  clicca un pin", getLocalBounds().reduced (16, 8).removeFromTop (18), Justification::centredLeft);

    const auto& cs = pw::getCountries();
    const int sel = proc.currentCountry();
    const float pulse = 0.5f + 0.5f * std::sin ((float) frame * 0.18f);
    for (int i = 0; i < (int) cs.size(); ++i)
    {
        if (i == sel) continue;
        const auto pt = project (cs[(size_t) i].lat, cs[(size_t) i].lon);
        const bool hv = i == hover;
        g.setColour (col::gold.withAlpha (hv ? 0.35f : 0.18f));
        g.fillEllipse (pt.x - 7.0f, pt.y - 7.0f, 14.0f, 14.0f);
        g.setColour (hv ? col::text : col::gold);
        g.fillEllipse (pt.x - 3.5f, pt.y - 3.5f, 7.0f, 7.0f);
    }
    // pin selezionato: alone pulsante + etichetta
    {
        const auto pt = project (cs[(size_t) sel].lat, cs[(size_t) sel].lon);
        const float rr = 10.0f + 10.0f * pulse;
        g.setColour (col::red.withAlpha (0.35f * (1.0f - pulse) + 0.1f));
        g.fillEllipse (pt.x - rr, pt.y - rr, rr * 2.0f, rr * 2.0f);
        g.setColour (col::red);
        g.drawEllipse (pt.x - 9.0f, pt.y - 9.0f, 18.0f, 18.0f, 1.5f);
        Path pin;
        pin.addEllipse (pt.x - 6.0f, pt.y - 22.0f, 12.0f, 12.0f);
        pin.addTriangle (pt.x - 5.0f, pt.y - 14.0f, pt.x + 5.0f, pt.y - 14.0f, pt.x, pt.y - 2.0f);
        g.setGradientFill (ColourGradient (col::gold, pt.x, pt.y - 22.0f, col::red, pt.x, pt.y, false));
        g.fillPath (pin);
        g.setColour (col::bg);
        g.fillEllipse (pt.x - 2.5f, pt.y - 18.5f, 5.0f, 5.0f);
    }
    // etichette (selezionato e hover)
    auto label = [&] (int i, Colour c)
    {
        const auto pt = project (cs[(size_t) i].lat, cs[(size_t) i].lon);
        const String name (cs[(size_t) i].name);
        g.setFont (uiFont (12.5f));
        const float w = GlyphArrangement::getStringWidth (g.getCurrentFont(), name) + 16.0f;
        auto box = Rectangle<float> (pt.x + 10.0f, pt.y - 34.0f, w, 20.0f);
        if (box.getRight() > rf.getRight() - 6.0f) box.setX (pt.x - 10.0f - w);
        g.setColour (Colour (0xe0120d1e));
        g.fillRoundedRectangle (box, 6.0f);
        g.setColour (c);
        g.drawRoundedRectangle (box, 6.0f, 1.0f);
        g.drawText (name, box.toNearestInt(), Justification::centred);
    };
    if (hover >= 0 && hover != sel) label (hover, col::wheat);
    label (sel, col::gold);
}

//============================================================================== cerchio del ritmo + lista
RhythmView::RhythmView (PsyWorldProcessor& p) : proc (p)
{
    for (int i = 0; i < 4; ++i)
    {
        rhythmBtn[i].onClick = [this, i] { proc.setParam ("rhythm", (float) i); };
        addAndMakeVisible (rhythmBtn[i]);
    }
    const int nC = (int) pw::getCountries().size();
    prevBtn.onClick = [this, nC] { proc.setParam ("country", (float) ((proc.currentCountry() + nC - 1) % nC)); proc.setParam ("rhythm", 0.0f); };
    nextBtn.onClick = [this, nC] { proc.setParam ("country", (float) ((proc.currentCountry() + 1) % nC)); proc.setParam ("rhythm", 0.0f); };
    addAndMakeVisible (prevBtn);
    addAndMakeVisible (nextBtn);
    startTimerHz (30);
}

void RhythmView::timerCallback()
{
    const int c = proc.currentCountry(), r = proc.currentRhythm();
    if (c != shownCountry || r != shownRhythm)
    {
        shownCountry = c; shownRhythm = r;
        const auto& rs = pw::getCountries()[(size_t) c].rhythms;
        for (int i = 0; i < 4; ++i)
        {
            rhythmBtn[i].setVisible (i < (int) rs.size());
            if (i < (int) rs.size()) rhythmBtn[i].setButtonText (rs[(size_t) i].name);
            rhythmBtn[i].setToggleState (i == r, dontSendNotification);
        }
    }
    const int hits = proc.engine.vizHitCount.load();
    if (hits != lastHits) { lastHits = hits; flash = 1.0f; }
    flash *= 0.85f;
    repaint();
}

void RhythmView::resized()
{
    auto b = getLocalBounds().reduced (14, 10);
    auto top = b.removeFromTop (30);
    nextBtn.setBounds (top.removeFromRight (30));
    top.removeFromRight (4);
    prevBtn.setBounds (top.removeFromRight (30));
    b.removeFromTop (6);
    auto list = b.removeFromTop (60);
    const int bw = list.getWidth() / 2;
    for (int i = 0; i < 4; ++i)
        rhythmBtn[i].setBounds (Rectangle<int> (list.getX() + (i % 2) * bw, list.getY() + (i / 2) * 30, bw, 28).reduced (2, 1));
}

void RhythmView::paint (Graphics& g)
{
    auto rf = getLocalBounds().toFloat();
    g.setGradientFill (ColourGradient (col::panel.brighter (0.06f), 0, 0, col::panel.darker (0.15f), 0, rf.getBottom(), false));
    g.fillRoundedRectangle (rf, 12.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (rf.reduced (0.5f), 12.0f, 1.0f);

    const auto& ctry = pw::getCountries()[(size_t) proc.currentCountry()];
    const auto& rh = ctry.rhythms[(size_t) proc.currentRhythm()];
    auto b = getLocalBounds().reduced (14, 10);
    g.setGradientFill (ColourGradient (col::gold, (float) b.getX(), 0, col::red, (float) b.getX() + 220.0f, 0, false));
    g.setFont (uiFont (22.0f));
    g.drawText (String (ctry.name).toUpperCase(), b.removeFromTop (30).withTrimmedRight (70), Justification::centredLeft);
    b.removeFromTop (70);

    g.setColour (col::wheat);
    g.setFont (uiFont (12.5f, false));
    auto descArea = b.removeFromTop (36);
    g.drawFittedText (String::fromUTF8 (rh.desc), descArea, Justification::topLeft, 2, 0.9f);

    // cerchio del ritmo ("necklace")
    const int N = (int) std::strlen (rh.steps);
    const auto area = b.reduced (6).toFloat();
    const float rad = jmin (area.getWidth(), area.getHeight()) * 0.5f - 18.0f;
    const auto c = area.getCentre();
    g.setColour (col::edge);
    g.drawEllipse (c.x - rad, c.y - rad, rad * 2.0f, rad * 2.0f, 1.0f);
    Path poly;
    bool first = true;
    auto posOf = [&] (int i) { const float a = MathConstants<float>::twoPi * (float) i / (float) N - MathConstants<float>::halfPi;
                               return Point<float> (c.x + rad * std::cos (a), c.y + rad * std::sin (a)); };
    for (int i = 0; i < N; ++i)
        if (rh.steps[i] != '.')
        {
            const auto pt = posOf (i);
            if (first) { poly.startNewSubPath (pt); first = false; } else poly.lineTo (pt);
        }
    if (! first) { poly.closeSubPath(); g.setColour (col::violet.withAlpha (0.18f)); g.fillPath (poly); g.setColour (col::violet.withAlpha (0.6f)); g.strokePath (poly, PathStrokeType (1.2f)); }

    const int cur = proc.engine.vizStep.load();
    for (int i = 0; i < N; ++i)
    {
        const auto pt = posOf (i);
        const char ch = rh.steps[i];
        float s = 4.0f; Colour cl = col::edge.brighter (0.3f);
        switch (ch)
        {
            case 'X': s = 11.0f; cl = col::gold; break;
            case 'x': s = 8.5f;  cl = col::gold.withAlpha (0.85f); break;
            case 'g': s = 6.0f;  cl = col::dim; break;
            case 'l': s = 9.0f;  cl = col::teal; break;
            case 'h': s = 8.0f;  cl = col::pink; break;
            default: break;
        }
        if (i == cur)
        {
            g.setColour (col::text.withAlpha (0.25f + 0.5f * flash));
            g.fillEllipse (pt.x - s - 5.0f, pt.y - s - 5.0f, (s + 5.0f) * 2.0f, (s + 5.0f) * 2.0f);
        }
        g.setColour (cl);
        g.fillEllipse (pt.x - s * 0.5f * 1.4f, pt.y - s * 0.5f * 1.4f, s * 1.4f, s * 1.4f);
    }
    // centro: info ciclo
    g.setColour (col::text);
    g.setFont (uiFont (15.0f));
    g.drawText (String (N) + " step", Rectangle<float> (c.x - 60, c.y - 20, 120, 20), Justification::centred);
    g.setColour (col::dim);
    g.setFont (uiFont (11.5f, false));
    const String beats = rh.beats == std::floor (rh.beats) ? String ((int) rh.beats) : String (rh.beats, 1);
    g.drawText (beats + " beat" + (rh.swing > 0 ? "  -  swing " + String (roundToInt (rh.swing * 100)) + "%" : String()),
                Rectangle<float> (c.x - 90, c.y + 2, 180, 18), Justification::centred);
    // legenda
    auto leg = getLocalBounds().reduced (14, 8).removeFromBottom (16);
    g.setFont (uiFont (10.5f));
    const char* names[] = { "accento", "colpo", "ghost", "basso", "alto" };
    const Colour cols[] = { col::gold, col::gold.withAlpha (0.85f), col::dim, col::teal, col::pink };
    const int w = leg.getWidth() / 5;
    for (int i = 0; i < 5; ++i)
    {
        auto cellR = leg.removeFromLeft (w);
        g.setColour (cols[i]);
        g.fillEllipse ((float) cellR.getX() + 4.0f, (float) cellR.getCentreY() - 4.0f, 8.0f, 8.0f);
        g.setColour (col::dim);
        g.drawText (names[i], cellR.withTrimmedLeft (16), Justification::centredLeft);
    }
}

//============================================================================== striscia lineare del pattern
void PatternStrip::paint (Graphics& g)
{
    auto rf = getLocalBounds().toFloat();
    g.setColour (col::panel);
    g.fillRoundedRectangle (rf, 10.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (rf.reduced (0.5f), 10.0f, 1.0f);
    const auto& rh = pw::getCountries()[(size_t) proc.currentCountry()].rhythms[(size_t) proc.currentRhythm()];
    const int N = (int) std::strlen (rh.steps);
    const int rot = (int) std::lround (proc.apvts.getRawParameterValue ("rotate")->load());
    auto area = getLocalBounds().reduced (14, 12).toFloat();
    g.setColour (col::wheat);
    g.setFont (uiFont (12.0f));
    g.drawText ("PATTERN", area.removeFromLeft (80.0f).toNearestInt(), Justification::centredLeft);
    const float cw = area.getWidth() / (float) N;
    const int cur = proc.engine.vizStep.load();
    for (int i = 0; i < N; ++i)
    {
        const char ch = rh.steps[(((i - rot) % N) + N) % N];
        auto c = Rectangle<float> (area.getX() + (float) i * cw, area.getY(), cw, area.getHeight()).reduced (2.0f, 0.0f);
        g.setColour (col::cell);
        g.fillRoundedRectangle (c, 5.0f);
        float h = 0; Colour cl = col::gold;
        switch (ch) { case 'X': h = 1.0f; break; case 'x': h = 0.75f; break; case 'g': h = 0.35f; cl = col::dim; break;
                      case 'l': h = 0.85f; cl = col::teal; break; case 'h': h = 0.8f; cl = col::pink; break; default: break; }
        if (h > 0)
        {
            auto bar = c.withTrimmedTop (c.getHeight() * (1.0f - h)).reduced (3.0f, 3.0f);
            g.setGradientFill (ColourGradient (cl.brighter (0.2f), 0, bar.getY(), cl.darker (0.3f), 0, bar.getBottom(), false));
            g.fillRoundedRectangle (bar, 4.0f);
        }
        if (((i - rot) % N + N) % N == cur)
        {
            g.setColour (col::text.withAlpha (0.8f));
            g.drawRoundedRectangle (c, 5.0f, 1.5f);
        }
    }
}

//============================================================================== lane del sequencer
Colour laneColour (int l)
{
    static const uint32 cols[pw::kNumLanes] = { 0xffe8b84a, 0xfff4ecdc, 0xffe9803f, 0xff4f8ff0, 0xff3fd6c6, 0xff9660ea,
                                               0xffd2405c, 0xff7fd65e, 0xfff06aa8, 0xff4fe3e3 };
    return Colour (cols[l % pw::kNumLanes]);
}

LaneRow::LaneRow (PsyWorldProcessor& p, int l) : proc (p), lane (l)
{
    for (int i = 0; i < 4; ++i) modeBox.addItem (pw::kLaneModes[i], i + 1);
    modeBox.setSelectedId (proc.engine.laneMode[l].load() + 1, dontSendNotification);
    modeBox.onChange = [this] { proc.engine.laneMode[lane].store (modeBox.getSelectedId() - 1); };
    addAndMakeVisible (modeBox);

    lenSlider.setSliderStyle (Slider::LinearBar);
    lenSlider.setRange (1, 16, 1);
    lenSlider.setValue (proc.engine.laneLen[l].load(), dontSendNotification);
    lenSlider.setTextValueSuffix (" step");
    lenSlider.setColour (Slider::trackColourId, laneColour (l).withAlpha (0.35f));
    lenSlider.setColour (Slider::textBoxTextColourId, col::text);
    lenSlider.setColour (Slider::backgroundColourId, col::cell);
    lenSlider.setColour (Slider::textBoxOutlineColourId, Colours::transparentBlack);
    lenSlider.onValueChange = [this] { proc.engine.laneLen[lane].store ((int) lenSlider.getValue()); };
    lenSlider.setTooltip ("Lunghezza della lane: lunghezze diverse = poliritmi che evolvono");
    addAndMakeVisible (lenSlider);

    rndSlider.setSliderStyle (Slider::RotaryHorizontalVerticalDrag);
    rndSlider.setRotaryParameters (MathConstants<float>::pi * 1.25f, MathConstants<float>::pi * 2.75f, true);
    rndSlider.setTextBoxStyle (Slider::NoTextBox, false, 0, 0);
    rndSlider.setRange (0.0, 1.0);
    rndSlider.setValue (proc.engine.laneRnd[l].load(), dontSendNotification);
    rndSlider.setColour (Slider::rotarySliderFillColourId, col::violet);
    rndSlider.onValueChange = [this] { proc.engine.laneRnd[lane].store ((float) rndSlider.getValue()); };
    rndSlider.setTooltip ("Quantita' di random (modi Random e Drunk)");
    addAndMakeVisible (rndSlider);

    rndBtn.onClick = [this] { proc.randomizeLane (lane); modeBox.setSelectedId (2, dontSendNotification); };
    resetBtn.onClick = [this] { proc.resetLane (lane); modeBox.setSelectedId (2, dontSendNotification); lenSlider.setValue (16, dontSendNotification); rndSlider.setValue (0, dontSendNotification); };
    addAndMakeVisible (rndBtn);
    addAndMakeVisible (resetBtn);
    startTimerHz (20);
}

void LaneRow::timerCallback()
{
    // sincronizza se lo stato e' stato ricaricato
    if (modeBox.getSelectedId() != proc.engine.laneMode[lane].load() + 1) modeBox.setSelectedId (proc.engine.laneMode[lane].load() + 1, dontSendNotification);
    if ((int) lenSlider.getValue() != proc.engine.laneLen[lane].load()) lenSlider.setValue (proc.engine.laneLen[lane].load(), dontSendNotification);
    repaint (barArea().expanded (2));
}

Rectangle<int> LaneRow::barArea() const
{
    return getLocalBounds().reduced (8, 5).withTrimmedLeft (110 + 84 + 74 + 40 + 16).withTrimmedRight (122);
}

void LaneRow::resized()
{
    auto b = getLocalBounds().reduced (8, 5);
    b.removeFromLeft (110);
    modeBox.setBounds (b.removeFromLeft (80).withSizeKeepingCentre (80, 24));
    b.removeFromLeft (4);
    lenSlider.setBounds (b.removeFromLeft (70).withSizeKeepingCentre (70, 22));
    b.removeFromLeft (4);
    rndSlider.setBounds (b.removeFromLeft (40));
    auto right = b.removeFromRight (118);
    rndBtn.setBounds (right.removeFromLeft (52).withSizeKeepingCentre (52, 26));
    right.removeFromLeft (6);
    resetBtn.setBounds (right.withSizeKeepingCentre (60, 26));
}

void LaneRow::paint (Graphics& g)
{
    auto rf = getLocalBounds().toFloat();
    g.setColour (col::panel);
    g.fillRoundedRectangle (rf.reduced (0, 1), 8.0f);
    const auto lc = laneColour (lane);
    g.setColour (lc);
    g.fillRoundedRectangle (rf.getX() + 10.0f, rf.getCentreY() - 9.0f, 4.0f, 18.0f, 2.0f);
    g.setColour (col::text);
    g.setFont (uiFont (13.0f));
    g.drawText (pw::kLaneNames[lane], 20, 0, 92, getHeight(), Justification::centredLeft);

    const auto ba = barArea();
    const int len = proc.engine.laneLen[lane].load();
    const int cur = (int) (((int64) proc.engine.vizGrid.load() % len + len) % len);
    const bool off = proc.engine.laneMode[lane].load() == 0;
    const float cw = (float) ba.getWidth() / (float) pw::kLaneSteps;
    for (int s = 0; s < pw::kLaneSteps; ++s)
    {
        auto c = Rectangle<float> ((float) ba.getX() + (float) s * cw, (float) ba.getY(), cw, (float) ba.getHeight()).reduced (1.5f, 0.0f);
        const bool in = s < len;
        g.setColour (in ? ((s / 4) % 2 == 0 ? col::cell.brighter (0.06f) : col::cell) : col::bg);
        g.fillRoundedRectangle (c, 4.0f);
        if (! in) continue;
        const float v = proc.engine.laneV[lane][s].load();
        const Colour bc = off ? col::dim.withAlpha (0.4f) : lc;
        if (lane == pw::lnPitch || lane == pw::lnPan)
        {
            const float mid = c.getCentreY();
            const float y = c.getY() + (1.0f - v) * c.getHeight();
            auto bar = Rectangle<float> (c.getX() + 3.0f, jmin (mid, y), c.getWidth() - 6.0f, std::abs (y - mid) + 1.5f);
            g.setColour (bc);
            g.fillRoundedRectangle (bar, 2.0f);
            g.setColour (col::edge.brighter (0.4f));
            g.fillRect (c.getX() + 2.0f, mid - 0.5f, c.getWidth() - 4.0f, 1.0f);
        }
        else
        {
            auto bar = c.withTrimmedTop (c.getHeight() * (1.0f - v)).reduced (3.0f, 2.0f);
            g.setGradientFill (ColourGradient (bc.brighter (0.2f), 0, bar.getY(), bc.darker (0.35f), 0, bar.getBottom(), false));
            g.fillRoundedRectangle (bar, 3.0f);
            if (lane == pw::lnRatchet && v > 0.09f)
            {
                g.setColour (col::bg);
                g.setFont (uiFont (10.0f));
                g.drawText ("x" + String (pw::kRatchets[jlimit (0, 5, (int) std::lround (v * 5.0f))]), c.toNearestInt().removeFromBottom (14), Justification::centred);
            }
        }
        if (s == cur && ! off)
        {
            g.setColour (col::text.withAlpha (0.7f));
            g.drawRoundedRectangle (c, 4.0f, 1.3f);
        }
    }
}

void LaneRow::setFromMouse (Point<int> pos)
{
    const auto ba = barArea();
    if (pos.x < ba.getX() || pos.x >= ba.getRight()) return;
    const int s = jlimit (0, pw::kLaneSteps - 1, (pos.x - ba.getX()) * pw::kLaneSteps / ba.getWidth());
    float v = jlimit (0.0f, 1.0f, 1.0f - (float) (pos.y - ba.getY()) / (float) ba.getHeight());
    if (lane == pw::lnRatchet) v = std::round (v * 5.0f) / 5.0f;
    proc.engine.laneV[lane][s].store (v);
}
void LaneRow::mouseDown (const MouseEvent& e) { setFromMouse (e.getPosition()); }
void LaneRow::mouseDrag (const MouseEvent& e) { setFromMouse (e.getPosition()); }
void LaneRow::mouseDoubleClick (const MouseEvent& e)
{
    const auto ba = barArea();
    if (! ba.contains (e.getPosition())) return;
    const int s = jlimit (0, pw::kLaneSteps - 1, (e.x - ba.getX()) * pw::kLaneSteps / ba.getWidth());
    proc.engine.laneV[lane][s].store (pw::kLaneDefault[lane]);
}

//============================================================================== oscilloscopio / campione
void Scope::paint (Graphics& g)
{
    auto rf = getLocalBounds().toFloat();
    g.setColour (Colour (0xff09070e));
    g.fillRoundedRectangle (rf, 10.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (rf.reduced (0.5f), 10.0f, 1.0f);
    auto plot = getLocalBounds().reduced (12, 8).withTrimmedTop (16).toFloat();
    g.setColour (col::wheat);
    g.setFont (uiFont (12.0f));
    g.drawText ("OUTPUT  -  ultimi 2 secondi", getLocalBounds().reduced (14, 4).removeFromTop (20), Justification::centredLeft);
    auto& e = proc.engine;
    const int W = (int) plot.getWidth();
    const int total = (int) (proc.currentSampleRate.load() * 2.0);
    const int end = e.scopeWrite.load();
    constexpr int mask = pw::Engine::kScopeSize - 1;
    float peak = 1e-4f;
    std::vector<float> lo ((size_t) W), hi ((size_t) W);
    for (int x = 0; x < W; ++x)
    {
        const int a = end - total + x * total / W, b = end - total + (x + 1) * total / W;
        float l = 0, h = 0;
        for (int i = a; i < b; ++i) { const float v = e.scope[(size_t) (i & mask)]; l = jmin (l, v); h = jmax (h, v); }
        lo[(size_t) x] = l; hi[(size_t) x] = h; peak = jmax (peak, -l, h);
    }
    const float gain = jlimit (1.0f, 10.0f, 0.9f / peak), mid = plot.getCentreY(), half = plot.getHeight() * 0.5f;
    Path env;
    env.startNewSubPath (plot.getX(), mid - hi[0] * gain * half);
    for (int x = 1; x < W; ++x) env.lineTo (plot.getX() + (float) x, mid - hi[(size_t) x] * gain * half);
    for (int x = W - 1; x >= 0; --x) env.lineTo (plot.getX() + (float) x, mid - lo[(size_t) x] * gain * half);
    env.closeSubPath();
    g.setGradientFill (ColourGradient (col::gold, plot.getX(), 0, col::pink, plot.getRight(), 0, false));
    g.fillPath (env);
}

SampleView::SampleView (PsyWorldProcessor& p) : proc (p)
{
    holdBtn.setButtonText ("HOLD");
    holdBtn.setTooltip ("HOLD: congela il campione catturato");
    addAndMakeVisible (holdBtn);
    att = std::make_unique<APVTS::ButtonAttachment> (proc.apvts, "hold", holdBtn);
    startTimerHz (20);
}
void SampleView::resized() { holdBtn.setBounds (getLocalBounds().removeFromRight (58).withSizeKeepingCentre (54, 24)); }
void SampleView::paint (Graphics& g)
{
    auto r = getLocalBounds().withTrimmedRight (64).toFloat();
    g.setColour (col::cell);
    g.fillRoundedRectangle (r, 7.0f);
    g.setColour (col::edge);
    g.drawRoundedRectangle (r.reduced (0.5f), 7.0f, 1.0f);
    auto& e = proc.engine;
    auto plot = r.reduced (8.0f, 5.0f);
    if (e.hasSampleFlag.load())
    {
        float pk = 1e-4f;
        for (float v : e.thumb) pk = jmax (pk, v);
        g.setColour (proc.apvts.getRawParameterValue ("hold")->load() > 0.5f ? col::teal : col::gold);
        for (int i = 0; i < 256; ++i)
        {
            const float x = plot.getX() + plot.getWidth() * (float) i / 256.0f;
            const float h = e.thumb[i] / pk * plot.getHeight() * 0.5f;
            g.fillRect (x, plot.getCentreY() - h, jmax (1.0f, plot.getWidth() / 256.0f), h * 2.0f + 1.0f);
        }
    }
    else
    {
        g.setColour (col::dim);
        g.setFont (uiFont (11.5f, false));
        g.drawText ("in attesa di un colpo...", plot.toNearestInt(), Justification::centred);
    }
    const float lvl = jmin (1.0f, e.inputLevel.load());
    g.setColour (col::red.withAlpha (0.8f));
    g.fillRect (r.getX() + 3.0f, r.getBottom() - 3.0f - (r.getHeight() - 6.0f) * lvl, 3.0f, (r.getHeight() - 6.0f) * lvl);
}
} // namespace pwui

//============================================================================== titolo pixel
namespace
{
const char* glyph (char c)
{
    switch (c)
    {
        case 'P': return "11110100011000111110100001000010000";
        case 'S': return "01111100001000001110000010000111110";
        case 'Y': return "10001100010101000100001000010000100";
        case 'W': return "10001100011000110101101011010101010";
        case 'O': return "01110100011000110001100011000101110";
        case 'R': return "11110100011000111110101001001010001";
        case 'L': return "10000100001000010000100001000011111";
        case 'D': return "11110100011000110001100011000111110";
        default:  return "00000000000000000000000000000000000";
    }
}
void drawPixelText (Graphics& g, const String& text, int x, int y, int px, Colour top, Colour bottom)
{
    for (int ci = 0; ci < text.length(); ++ci)
    {
        const char* gl = glyph ((char) text[ci]);
        for (int row = 0; row < 7; ++row)
        {
            g.setColour (top.interpolatedWith (bottom, (float) row / 6.0f));
            for (int c = 0; c < 5; ++c)
                if (gl[row * 5 + c] == '1') g.fillRect (x + (ci * 6 + c) * px, y + row * px, px, px);
        }
    }
}
} // namespace

PsyWorldEditor::PsyWorldEditor (PsyWorldProcessor& p)
    : AudioProcessorEditor (&p), proc (p), sampleView (p), map (p), rhythmView (p), strip (p), scope (p)
{
    using namespace pwui;
    setLookAndFeel (&look);
    auto& st = proc.apvts;

    for (int i = 0; i < 3; ++i) { tabs[i].onClick = [this, i] { showPage (i); }; addAndMakeVisible (tabs[i]); }
    addAndMakeVisible (sampleView);

    // ---- WORLD
    addChildComponent (worldPage);
    worldPage.addAndMakeVisible (map);
    worldPage.addAndMakeVisible (rhythmView);
    rhythmPanel.add<ChoiceCell> (st, "fit", "Fit");
    rhythmPanel.add<Knob> (st, "rotate", "Rotate");
    rhythmPanel.add<Knob> (st, "density", "Density");
    rhythmPanel.add<Knob> (st, "accent", "Accent");
    rhythmPanel.add<Knob> (st, "feel", "Feel");
    rhythmPanel.add<Knob> (st, "swing", "Swing");
    rhythmPanel.add<Knob> (st, "humanize", "Humanize");
    euclidPanel.add<ChoiceCell> (st, "euMode", "Mode");
    euclidPanel.add<Knob> (st, "euK", "Hits", col::teal);
    euclidPanel.add<Knob> (st, "euN", "Steps", col::teal);
    euclidPanel.add<Knob> (st, "euRot", "Rotate", col::teal);
    soundPanel.add<Knob> (st, "tune", "Tune", col::pink);
    soundPanel.add<Knob> (st, "decay", "Decay", col::pink);
    soundPanel.add<ToggleCell> (st, "choke", "Choke");
    for (auto* c : { (Component*) &rhythmPanel, (Component*) &euclidPanel, (Component*) &soundPanel, (Component*) &strip })
        worldPage.addAndMakeVisible (c);

    // ---- SEQ
    addChildComponent (seqPage);
    randPanel.maxCellWidth = 96;
    randPanel.add<Knob> (st, "seed", "Seed", col::violet);
    randPanel.add<ChoiceCell> (st, "lock", "Lock (ripete)");
    randPanel.add<Knob> (st, "evolve", "Evolve", col::violet);
    randPanel.add<Knob> (st, "randAmt", "Random Amt", col::violet);
    randPanel.add<Knob> (st, "pitchRange", "Pitch Range", col::gold);
    randPanel.add<Knob> (st, "glitch", "Glitch Base", col::red);
    seqPage.addAndMakeVisible (randPanel);
    rndAllBtn.onClick = [this] { for (int l = 0; l < pw::kNumLanes; ++l) proc.randomizeLane (l); };
    resetAllBtn.onClick = [this] { for (int l = 0; l < pw::kNumLanes; ++l) proc.resetLane (l); };
    seqPage.addAndMakeVisible (rndAllBtn);
    seqPage.addAndMakeVisible (resetAllBtn);
    for (int l = 0; l < pw::kNumLanes; ++l)
    {
        lanes.push_back (std::make_unique<LaneRow> (proc, l));
        seqPage.addAndMakeVisible (*lanes.back());
    }

    // ---- FX
    addChildComponent (fxPage);
    capPanel.add<Knob> (st, "threshold", "Threshold", col::wheat);
    capPanel.add<ChoiceCell> (st, "capLen", "Length");
    capPanel.add<ToggleCell> (st, "hold", "Hold");
    capPanel.add<ToggleCell> (st, "gate", "Follow In");
    capPanel.add<Knob> (st, "monitor", "Monitor", col::wheat);
    glitchPanel.add<Knob> (st, "glitch", "Glitch", col::red);
    glitchPanel.add<ChoiceCell> (st, "stutDiv", "Stutter");
    glitchPanel.add<Knob> (st, "crushBits", "Bits", col::red);
    glitchPanel.add<Knob> (st, "crushDs", "Downsamp", col::red);
    glitchPanel.add<Knob> (st, "crushMix", "Crush Mix", col::red);
    cutPanel.add<Knob> (st, "cutProb", "Cut", col::violet);
    cutPanel.add<ChoiceCell> (st, "cutDiv", "Slice");
    cutPanel.add<Knob> (st, "cutRev", "Reverse", col::violet);
    cutPanel.add<ToggleCell> (st, "loopHold", "Loop Hold");
    cutPanel.add<ChoiceCell> (st, "loopLen", "Loop Len");
    revPanel.add<Knob> (st, "revSend", "Send", col::teal);
    revPanel.add<Knob> (st, "revSize", "Size", col::teal);
    revPanel.add<Knob> (st, "revDecay", "Decay", col::teal);
    revPanel.add<Knob> (st, "revDamp", "Damp", col::teal);
    revPanel.add<Knob> (st, "revPre", "Predelay", col::teal);
    dlyPanel.add<Knob> (st, "dlySend", "Send", col::pink);
    dlyPanel.add<ChoiceCell> (st, "dlyDiv", "Time");
    dlyPanel.add<Knob> (st, "dlyFb", "Feedback", col::pink);
    dlyPanel.add<Knob> (st, "dlyTone", "Tone", col::pink);
    masterPanel.add<Knob> (st, "filter", "DJ Filter");
    masterPanel.add<Knob> (st, "filterReso", "Reso");
    masterPanel.add<Knob> (st, "drive", "Drive");
    masterPanel.add<Knob> (st, "outDb", "Output");
    masterPanel.add<ToggleCell> (st, "limiter", "Limiter");
    for (auto* c : { &capPanel, &glitchPanel, &cutPanel, &revPanel, &dlyPanel, &masterPanel })
        fxPage.addAndMakeVisible (c);
    fxPage.addAndMakeVisible (scope);

    showPage (0);
    startTimerHz (24);
    setSize (1240, 780);
}

PsyWorldEditor::~PsyWorldEditor() { setLookAndFeel (nullptr); }

void PsyWorldEditor::showPage (int pg)
{
    page = pg;
    worldPage.setVisible (pg == 0);
    seqPage.setVisible (pg == 1);
    fxPage.setVisible (pg == 2);
    for (int i = 0; i < 3; ++i) tabs[i].setToggleState (i == pg, dontSendNotification);
}

void PsyWorldEditor::timerCallback() { repaint (0, 0, 560, 64); }

void PsyWorldEditor::paint (Graphics& g)
{
    using namespace pwui;
    g.setGradientFill (ColourGradient (Colour (0xff15101f), 0.0f, 0.0f, col::bg, 0.0f, (float) getHeight(), false));
    g.fillAll();
    drawPixelText (g, "PSYWORLD", 20, 16, 4, col::gold, col::red);
    g.setColour (col::dim);
    g.setFont (uiFont (11.0f, false));
    g.drawText ("world rhythm machine v0.1  -  grafica Kykeon", 20 + 8 * 6 * 4 + 14, 30, 260, 14, Justification::centredLeft);
}

void PsyWorldEditor::resized()
{
    auto b = getLocalBounds().reduced (12, 0);
    auto header = b.removeFromTop (64).reduced (0, 16);
    header.removeFromLeft (520);
    for (int i = 2; i >= 0; --i) { tabs[i].setBounds (header.removeFromRight (86)); header.removeFromRight (4); }
    header.removeFromRight (16);
    sampleView.setBounds (header.removeFromRight (300));

    const auto pageArea = b.withTrimmedBottom (10);
    worldPage.setBounds (pageArea);
    seqPage.setBounds (pageArea);
    fxPage.setBounds (pageArea);

    // WORLD
    {
        auto a = worldPage.getLocalBounds();
        auto top = a.removeFromTop (430);
        rhythmView.setBounds (top.removeFromRight (400));
        top.removeFromRight (8);
        map.setBounds (top);
        a.removeFromTop (8);
        auto row = a.removeFromTop (124);
        soundPanel.setBounds (row.removeFromRight (270));
        row.removeFromRight (8);
        euclidPanel.setBounds (row.removeFromRight (360));
        row.removeFromRight (8);
        rhythmPanel.setBounds (row);
        a.removeFromTop (8);
        strip.setBounds (a);
    }
    // SEQ
    {
        auto a = seqPage.getLocalBounds();
        auto top = a.removeFromTop (112);
        auto btns = top.removeFromRight (170);
        rndAllBtn.setBounds (btns.removeFromTop (54).reduced (6, 8));
        resetAllBtn.setBounds (btns.removeFromTop (54).reduced (6, 8));
        randPanel.setBounds (top);
        a.removeFromTop (6);
        const int rh = a.getHeight() / pw::kNumLanes;
        for (auto& l : lanes) l->setBounds (a.removeFromTop (rh));
    }
    // FX
    {
        auto a = fxPage.getLocalBounds();
        const int rowH = 128;
        for (auto pair : { std::make_pair (&capPanel, &glitchPanel), std::make_pair (&cutPanel, &revPanel), std::make_pair (&dlyPanel, &masterPanel) })
        {
            auto row = a.removeFromTop (rowH);
            pair.first->setBounds (row.removeFromLeft (row.getWidth() / 2 - 4));
            row.removeFromLeft (8);
            pair.second->setBounds (row);
            a.removeFromTop (8);
        }
        scope.setBounds (a);
    }
}
