#pragma once

// The Umberfield engraved look, first made for The Steward and shared by the panels redrawn in the 1930s and '40s style:
// a painted cabinet on a wooden shelf in front of striped wallpaper. Everything is drawn in code with ink lines and
// hatching, and yellow only where something is lit. The same file is used in every plugin; the colours that differ
// (wallpaper, cabinet, knobs) come in through Theme, and each plugin draws its own picture.
#include <juce_gui_basics/juce_gui_basics.h>
#include "EngravedFonts.h"

namespace engraved
{
namespace colour
{
const juce::Colour ink (0xff1e2126), paper (0xffe9e6dc), ivory (0xfff0e3bd), steel (0xffbfc4c2), light (0xffeebe52),
                   wood (0xffb2968a), hot (0xffb8432f), salmon (0xffcb8f7c), dusk (0xffa9b5c0), chalk (0xffcfcabb),
                   mint (0xffa9c1b3), brass (0xffd0a24c);
}

struct Theme
{
    juce::Colour wall, cabinet;
    juce::Colour knob = colour::paper, cap = colour::paper;
    int lobes = 12;             // bumps round the edge of a knob; 0 is a plain round one
    float lobeDepth = 0.04f;
};

struct Fonts
{
    juce::Typeface::Ptr title, caps, label;
    Fonts()
    {
        using namespace fontdata;
        title = juce::Typeface::createSystemTypefaceFor (abril, sizeof abril);
        caps  = juce::Typeface::createSystemTypefaceFor (spectral, sizeof spectral);
        label = juce::Typeface::createSystemTypefaceFor (barlow, sizeof barlow);
    }
    juce::Font titleFont (float h) const { return juce::Font (juce::FontOptions (title).withHeight (h)); }
    juce::Font capsFont  (float h) const { return juce::Font (juce::FontOptions (caps).withHeight (h)); }
    juce::Font labelFont (float h) const { return juce::Font (juce::FontOptions (label).withHeight (h)); }
};
using SharedFonts = juce::SharedResourcePointer<Fonts>;

// ---------------------------------------------------------------- engraving
using P = juce::Point<float>;
using R = juce::Rectangle<float>;
inline P turned (P c, float angle, float r) { return { c.x + std::sin (angle) * r, c.y - std::cos (angle) * r }; }
inline R disc (P c, float r) { return R (r * 2.0f, r * 2.0f).withCentre (c); }

// a hand-cut line: thick in the middle and pointed at the ends
inline void cutLine (juce::Graphics& g, P a, P b, float w)
{
    const auto d = b - a;
    const float len = std::max (0.01f, d.getDistanceFromOrigin());
    const P n (-d.y / len * w * 0.5f, d.x / len * w * 0.5f), mid = a + d * 0.5f;
    juce::Path p;
    p.startNewSubPath (a);
    p.quadraticTo (mid + n * 2.0f, b);
    p.quadraticTo (mid - n * 2.0f, a);
    p.closeSubPath();
    g.fillPath (p);
}

// a shape in ink outline, filled with a colour and shaded with horizontal hatching from the right (or from the left)
inline void inked (juce::Graphics& g, const juce::Path& p, juce::Colour fill, float outline, float shade = 0.45f, float gap = 4.0f, bool fromLeft = false)
{
    g.setColour (fill);
    g.fillPath (p);
    if (shade > 0.0f)
    {
        juce::Graphics::ScopedSaveState save (g);
        g.reduceClipRegion (p);
        g.setColour (colour::ink);
        const auto b = p.getBounds();
        juce::Random rnd ((int) (b.getX() * 7.0f + b.getY() * 13.0f));
        for (float y = b.getY() + gap * 0.5f; y < b.getBottom(); y += gap)
        {
            const float len = b.getWidth() * shade * (0.8f + 0.4f * rnd.nextFloat());
            const float edge = fromLeft ? b.getX() - 4.0f : b.getRight() + 4.0f;
            cutLine (g, { fromLeft ? edge + len : edge - len, y }, { edge, y }, gap * 0.62f);
        }
    }
    g.setColour (colour::ink);
    g.strokePath (p, juce::PathStrokeType (outline, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

inline juce::Path box (R r, float corner = 0.0f)
{
    juce::Path p;
    if (corner > 0.0f) p.addRoundedRectangle (r, corner); else p.addRectangle (r);
    return p;
}

// a ball lit from the upper left, shaded with curved cuts
inline void drawBall (juce::Graphics& g, P c, float r, juce::Colour fill, float outline = 2.6f)
{
    g.setColour (fill);
    g.fillEllipse (disc (c, r));
    {
        juce::Graphics::ScopedSaveState save (g);
        juce::Path clip; clip.addEllipse (disc (c, r));
        g.reduceClipRegion (clip);
        g.setColour (colour::ink);
        for (float k = 0.30f; k < 1.0f; k += 0.115f)      // rings round the highlight, thicker away from the light
        {
            const P o = c + P (-r, -r) * (0.34f * (1.0f - k));
            juce::Path ring;
            const float spread = 0.55f + 0.95f * k;
            ring.addCentredArc (o.x, o.y, r * k * 1.02f, r * k * 1.02f, 0.0f, 2.36f - spread, 2.36f + spread, true);
            g.strokePath (ring, juce::PathStrokeType (0.8f + 2.4f * k * k * r / 40.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
    }
    g.setColour (colour::ink);
    g.drawEllipse (disc (c, r), outline);
}

// a jewel lamp in an ink bezel
inline void drawLamp (juce::Graphics& g, P c, float r, bool on, juce::Colour lit)
{
    if (on)
    {
        g.setGradientFill (juce::ColourGradient (lit.withAlpha (0.6f), c, lit.withAlpha (0.0f), c.translated (r * 1.7f, 0), true));
        g.fillEllipse (disc (c, r * 1.7f));
    }
    g.setColour (on ? lit : colour::ink.interpolatedWith (colour::paper, 0.22f));
    g.fillEllipse (disc (c, r));
    g.setColour (colour::ink);
    g.drawEllipse (disc (c, r), 2.2f);
    if (on)
    {
        juce::Path shine;
        shine.addCentredArc (c.x, c.y, r * 0.55f, r * 0.55f, 0, -1.3f, -0.2f, true);
        g.setColour (colour::paper);
        g.strokePath (shine, juce::PathStrokeType (1.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
}

inline void drawScrew (juce::Graphics& g, P c, float r, float angle)
{
    g.setColour (colour::paper); g.fillEllipse (disc (c, r));
    g.setColour (colour::ink);   g.drawEllipse (disc (c, r), 1.4f);
    g.drawLine ({ turned (c, angle, r * 0.8f), turned (c, angle, -r * 0.8f) }, 1.6f);
}

// a picture that is drawn once for each window size, so what moves can move without redrawing what never changes
class Still
{
public:
    template <typename Draw>
    void paint (juce::Graphics& g, int w, int h, Draw&& draw)
    {
        const float s = juce::jlimit (0.25f, 8.0f, g.getInternalContext().getPhysicalPixelScaleFactor());
        const int pw = juce::jmax (1, juce::roundToInt ((float) w * s)), ph = juce::jmax (1, juce::roundToInt ((float) h * s));
        if (image.getWidth() != pw || image.getHeight() != ph)
        {
            image = juce::Image (juce::Image::RGB, pw, ph, true);
            juce::Graphics ig (image);
            ig.addTransform (juce::AffineTransform::scale ((float) pw / (float) w, (float) ph / (float) h));
            draw (ig);
        }
        g.drawImageTransformed (image, juce::AffineTransform::scale ((float) w / (float) pw, (float) h / (float) ph));
    }
private:
    juce::Image image;
};

// ---------------------------------------------------------------- the look of the standard controls
class Look final : public juce::LookAndFeel_V4
{
public:
    explicit Look (Theme t) : theme (t)
    {
        using namespace colour;
        const auto clear = juce::Colours::transparentBlack;
        setDefaultSansSerifTypeface (fonts->label);
        setColour (juce::ComboBox::backgroundColourId, paper);
        setColour (juce::ComboBox::textColourId, ink);
        setColour (juce::ComboBox::outlineColourId, ink);
        setColour (juce::ComboBox::arrowColourId, ink);
        setColour (juce::TextButton::buttonColourId, paper);
        setColour (juce::TextButton::textColourOffId, ink);
        setColour (juce::TextButton::textColourOnId, ink);
        setColour (juce::ToggleButton::textColourId, ink);
        setColour (juce::Label::textColourId, ink);
        setColour (juce::Slider::textBoxTextColourId, ink);
        setColour (juce::Slider::textBoxOutlineColourId, clear);
        setColour (juce::Slider::textBoxBackgroundColourId, clear);
        setColour (juce::Slider::textBoxHighlightColourId, light);
        setColour (juce::PopupMenu::backgroundColourId, paper);
        setColour (juce::PopupMenu::textColourId, ink);
        setColour (juce::PopupMenu::headerTextColourId, ink.withAlpha (0.6f));
        setColour (juce::PopupMenu::highlightedBackgroundColourId, ink);
        setColour (juce::PopupMenu::highlightedTextColourId, paper);
        setColour (juce::TooltipWindow::backgroundColourId, ink);
        setColour (juce::TooltipWindow::textColourId, paper);
        setColour (juce::AlertWindow::backgroundColourId, paper);
        setColour (juce::AlertWindow::textColourId, ink);
        setColour (juce::AlertWindow::outlineColourId, ink);
        setColour (juce::TextEditor::backgroundColourId, juce::Colours::white);
        setColour (juce::TextEditor::textColourId, ink);
        setColour (juce::TextEditor::outlineColourId, ink);
        setColour (juce::TextEditor::focusedOutlineColourId, ink);
        setColour (juce::TextEditor::highlightColourId, light);
        setColour (juce::TextEditor::highlightedTextColourId, ink);
        setColour (juce::CaretComponent::caretColourId, ink);
    }

    juce::Font getComboBoxFont (juce::ComboBox&) override { return fonts->labelFont (17.0f); }
    juce::Font getPopupMenuFont() override                { return fonts->labelFont (17.0f); }
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return fonts->labelFont (17.0f); }
    juce::Font getLabelFont (juce::Label& l) override
    {
        return dynamic_cast<juce::Slider*> (l.getParentComponent()) != nullptr ? fonts->labelFont (17.0f)
                                                                               : LookAndFeel_V4::getLabelFont (l);
    }

    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour& c, bool over, bool down) override
    {
        const auto r = b.getLocalBounds().toFloat().reduced (1.0f);
        g.setColour (down ? colour::light : over ? c.brighter (0.5f) : c);
        g.fillRoundedRectangle (r, 4.0f);
        g.setColour (colour::ink.withAlpha (b.isEnabled() ? 1.0f : 0.5f));
        g.drawRoundedRectangle (r, 4.0f, b.hasKeyboardFocus (false) ? 2.4f : 1.5f);
    }

    void drawComboBox (juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox& b) override
    {
        const auto r = R (0, 0, (float) w, (float) h).reduced (1.0f);
        g.setColour (b.findColour (juce::ComboBox::backgroundColourId));
        g.fillRoundedRectangle (r, 4.0f);
        g.setColour (colour::ink);
        g.drawRoundedRectangle (r, 4.0f, b.hasKeyboardFocus (false) ? 2.4f : 1.5f);
        const float x = (float) w - 16.0f, y = (float) h * 0.5f;
        juce::Path arrow;
        arrow.startNewSubPath (x - 5.5f, y - 2.5f); arrow.lineTo (x, y + 2.5f); arrow.lineTo (x + 5.5f, y - 2.5f);
        g.strokePath (arrow, juce::PathStrokeType (2.2f));
    }

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool over, bool) override
    {
        const float h = (float) b.getHeight(), r = 8.5f;
        drawLamp (g, { r + 5.0f, h * 0.5f }, r, b.getToggleState(), colour::light);
        g.setColour (colour::ink);
        g.setFont (fonts->titleFont (15.5f));
        const auto text = R (r * 2 + 13.0f, 0, (float) b.getWidth() - r * 2 - 13.0f, h);
        g.drawText (b.getButtonText(), text, juce::Justification::centredLeft, false);
        if (over || b.hasKeyboardFocus (false))
            g.fillRect (text.getX(), h * 0.5f + 9.0f,
                        juce::GlyphArrangement::getStringWidth (fonts->titleFont (15.5f), b.getButtonText()), 1.3f);
    }

    // a turned knob with a cap; the light stays at the upper left as it turns
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float startAngle, float endAngle,
                           juce::Slider& s) override
    {
        const P c ((float) x + (float) w * 0.5f, (float) y + (float) h * 0.5f);
        const float r = juce::jmin ((float) w, (float) h) * 0.5f - 11.0f, angle = startAngle + pos * (endAngle - startAngle);

        g.setColour (colour::ink);
        for (int i = 0; i <= 10; ++i)
        {
            const float a = startAngle + (endAngle - startAngle) * (float) i / 10.0f;
            const bool major = i % 5 == 0;
            g.drawLine ({ turned (c, a, r + 4.0f), turned (c, a, r + (major ? 10.0f : 7.5f)) }, major ? 2.2f : 1.2f);
        }

        juce::Path body;
        if (theme.lobes == 0) body.addEllipse (disc (c, r * 0.97f));
        else
        {
            const int steps = theme.lobes * 8;
            for (int i = 0; i < steps; ++i)
            {
                const float t = juce::MathConstants<float>::twoPi * (float) i / (float) steps;
                const auto pt = turned (c, t + angle, r * (1.0f - theme.lobeDepth + theme.lobeDepth * std::cos (t * (float) theme.lobes)));
                if (i == 0) body.startNewSubPath (pt); else body.lineTo (pt);
            }
            body.closeSubPath();
        }
        g.fillPath (body, juce::AffineTransform::translation (r * 0.05f, r * 0.09f));
        g.setColour (theme.knob);
        g.fillPath (body);
        {
            juce::Graphics::ScopedSaveState save (g);
            g.reduceClipRegion (body);
            g.setColour (colour::ink);
            const float gap = juce::jmax (1.9f, r * 0.085f);
            for (float d = -r; d < r; d += gap)      // hatching: heavier towards the lower right
            {
                const float half = std::sqrt (juce::jmax (0.0f, r * r - d * d)), low = (d / r + 1) * 0.5f;
                cutLine (g, { c.x + half * (0.75f - 1.6f * low), c.y + d }, { c.x + half * 1.05f, c.y + d + r * 0.05f },
                         gap * (0.3f + low * 0.7f));
            }
        }
        g.setColour (colour::ink);
        g.strokePath (body, juce::PathStrokeType (2.0f));

        const float cap = r * 0.62f;
        g.setColour (theme.cap);   g.fillEllipse (disc (c, cap));
        g.setColour (colour::ink); g.drawEllipse (disc (c, cap), 1.8f);
        for (float k : { 0.78f, 0.56f, 0.34f }) g.drawEllipse (disc (c, cap * k), 0.8f);

        juce::Path pointer;
        const float pw = juce::jmax (4.0f, r * 0.13f);
        pointer.addRoundedRectangle (-pw * 0.5f, -r * 0.95f, pw, r * 0.75f, pw * 0.5f);
        pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (c.x, c.y));
        g.strokePath (pointer, juce::PathStrokeType (3.4f));
        g.setColour (theme.cap == colour::paper ? colour::light : colour::paper);
        g.fillPath (pointer);
        if (s.hasKeyboardFocus (false)) { g.setColour (colour::ink); g.drawEllipse (disc (c, r + 2.5f), 1.2f); }
    }

    // a slide control: a slot cut in the panel, with a ridged cap that runs in it
    void drawLinearSlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float minPos, float maxPos,
                           juce::Slider::SliderStyle style, juce::Slider& s) override
    {
        const bool upright = style == juce::Slider::LinearVertical;
        if (! upright && style != juce::Slider::LinearHorizontal)
        {
            LookAndFeel_V4::drawLinearSlider (g, x, y, w, h, pos, minPos, maxPos, style, s);
            return;
        }
        const R area ((float) x, (float) y, (float) w, (float) h);
        const auto c = area.getCentre();
        g.setColour (colour::ink);
        if (upright)
            for (int i = 0; i <= 12; ++i)       // marks on both sides of the slot
            {
                const float ty = area.getY() + area.getHeight() * (float) i / 12.0f, len = i % 6 == 0 ? 13.0f : i % 2 == 0 ? 9.0f : 5.0f, thick = i % 6 == 0 ? 2.2f : 1.2f;
                g.fillRect (c.x - 21.0f - len, ty - thick * 0.5f, len, thick);
                g.fillRect (c.x + 21.0f, ty - thick * 0.5f, len, thick);
            }
        const auto slot = upright ? R (c.x - 4.0f, area.getY() - 5.0f, 8.0f, area.getHeight() + 10.0f)
                                  : R (area.getX() - 5.0f, c.y - 3.5f, area.getWidth() + 10.0f, 7.0f);
        g.fillRoundedRectangle (slot, 3.5f);
        g.setColour (colour::paper.withAlpha (0.55f));      // the lit lower lip of the slot
        if (upright) g.fillRect (slot.getRight(), slot.getY() + 2.0f, 1.2f, slot.getHeight() - 4.0f);
        else         g.fillRect (slot.getX() + 2.0f, slot.getBottom(), slot.getWidth() - 4.0f, 1.2f);

        const auto cap = upright ? R (34.0f, 22.0f).withCentre ({ c.x, pos }) : R (16.0f, 22.0f).withCentre ({ pos, c.y });
        g.setColour (colour::ink);
        g.fillRoundedRectangle (cap.translated (1.5f, 3.0f), 3.0f);
        juce::Path body; body.addRoundedRectangle (cap, 3.0f);
        inked (g, body, theme.knob, s.hasKeyboardFocus (false) ? 3.2f : 2.0f, 0.42f, 3.0f);
        g.setColour (colour::ink);
        if (upright) g.fillRect (cap.getX() + 1.0f, pos - 1.3f, cap.getWidth() - 2.0f, 2.6f);
        else         g.fillRect (pos - 1.1f, cap.getY() + 1.0f, 2.2f, cap.getHeight() - 2.0f);
    }

    const Theme theme;
    SharedFonts fonts;
};

// ---------------------------------------------------------------- the room behind the controls
struct Room
{
    float w, h;
    float rail;       // the picture rail, with a plain band above it for the name
    float shelf;      // the top of the wooden shelf
    static constexpr float shelfH = 17.0f;
};

inline void drawWall (juce::Graphics& g, const Theme& t, const Room& room)
{
    juce::Random rnd (1938);
    auto jitter = [&] (float amount) { return (rnd.nextFloat() - 0.5f) * 2.0f * amount; };
    g.setColour (t.wall); g.fillAll();
    g.setColour (colour::ink);
    {
        juce::Graphics::ScopedSaveState save (g);
        g.reduceClipRegion (0, (int) room.rail, (int) room.w, (int) (room.h - room.rail));
        for (float x = 3.0f; x < room.w; x += 6.0f)
            cutLine (g, { x + jitter (0.6f), room.rail - 120.0f }, { x + jitter (0.6f), room.shelf + 120.0f }, 2.1f + jitter (0.5f));
    }
    g.fillRect (0.0f, room.rail - 1.0f, room.w, 2.4f);
    g.fillRect (0.0f, room.rail - 4.5f, room.w, 1.0f);
}

// a painted cabinet, lit from the upper left
inline void drawCabinet (juce::Graphics& g, juce::Colour paint, R cabinet)
{
    juce::Random rnd (1941);
    auto jitter = [&] (float amount) { return (rnd.nextFloat() - 0.5f) * 2.0f * amount; };
    g.setColour (colour::ink);
    g.fillRoundedRectangle (cabinet.expanded (3.0f).translated (3.0f, 0.0f), 9.0f);
    g.fillRoundedRectangle (cabinet.expanded (3.0f), 9.0f);
    g.setColour (paint);
    g.fillRoundedRectangle (cabinet, 6.0f);
    {
        juce::Graphics::ScopedSaveState save (g);
        g.reduceClipRegion (cabinet.toNearestInt());
        g.setColour (colour::ink.withAlpha (0.10f));
        for (int i = 0; i < juce::roundToInt (cabinet.getWidth() * cabinet.getHeight() / 1000.0f); ++i)     // brushed paint
        {
            const float x = cabinet.getX() + rnd.nextFloat() * cabinet.getWidth(), y = cabinet.getY() + rnd.nextFloat() * cabinet.getHeight();
            cutLine (g, { x, y }, { x + 14.0f + rnd.nextFloat() * 60.0f, y + jitter (0.8f) }, 0.9f);
        }
        g.setColour (colour::ink);
        for (float y = cabinet.getY() + 22.0f; y < cabinet.getBottom() - 20.0f; y += 5.0f)      // the shaded side
            cutLine (g, { cabinet.getRight() - 9.0f + jitter (2.5f), y }, { cabinet.getRight() + 5.0f, y + jitter (0.4f) }, 2.0f);
    }
    for (auto c : { cabinet.getTopLeft().translated (9, 9), cabinet.getTopRight().translated (-9, 9),
                    cabinet.getBottomLeft().translated (9, -9), cabinet.getBottomRight().translated (-9, -9) })
        drawScrew (g, c, 4.2f, rnd.nextFloat() * 3.0f);
}

// the shelf and the dark below it, with what the plugin does and the maker's name
inline void drawShelf (juce::Graphics& g, const Fonts& f, const Room& room, const juce::String& whatItDoes)
{
    juce::Random rnd (1936);
    auto jitter = [&] (float amount) { return (rnd.nextFloat() - 0.5f) * 2.0f * amount; };
    const float w = room.w, h = room.h, shelf = room.shelf;
    g.setColour (colour::ink);  g.fillRect (0.0f, shelf, w, h - shelf);
    g.setColour (colour::wood); g.fillRect (0.0f, shelf + 2.5f, w, Room::shelfH - 4.0f);
    g.setColour (colour::ink);
    for (int row = 0; row < 3; ++row)
        for (float x = -40.0f * rnd.nextFloat(); x < w;)
        {
            const float len = 60.0f + rnd.nextFloat() * 170.0f, y = shelf + 5.5f + 4.0f * (float) row;
            cutLine (g, { x, y + jitter (0.6f) }, { x + len, y + jitter (0.6f) }, 1.0f + rnd.nextFloat() * 1.2f);
            x += len + 8.0f + rnd.nextFloat() * 40.0f;
        }

    const float mid = (shelf + Room::shelfH + h) * 0.5f;
    g.setColour (colour::paper);
    g.setFont (f.capsFont (14.0f));
    g.drawText (whatItDoes, R (22, mid - 10, w - 200.0f, 20), juce::Justification::centredLeft, false);

    const R mark (w - 137.0f, mid - 11.0f, 22.0f, 22.0f);
    g.fillRoundedRectangle (mark, 4.0f);
    juce::Path u;
    u.startNewSubPath (mark.getX() + 6.5f, mark.getY() + 4.5f);
    u.lineTo (mark.getX() + 6.5f, mark.getY() + 12.0f);
    u.addCentredArc (mark.getCentreX(), mark.getY() + 12.0f, 4.5f, 4.5f, 0, -juce::MathConstants<float>::halfPi, -juce::MathConstants<float>::halfPi * 3.0f, false);
    u.lineTo (mark.getX() + 15.5f, mark.getY() + 4.5f);
    g.setColour (colour::ink);
    g.strokePath (u, juce::PathStrokeType (3.6f));
    g.setColour (colour::paper);
    g.setFont (f.titleFont (16.0f));
    g.drawText ("Umberfield", R (mark.getRight() + 7, mid - 11, 100, 22), juce::Justification::centredLeft, false);
}
}
