#include "PluginEditor.h"

#include "NameFont.h"

using namespace engraved;
using namespace engraved::colour;

namespace
{
    constexpr float w = 640.0f, h = 500.0f, railY = 54.0f, cabTop = 316.0f, shelfTop = 446.0f;
    const P hub (320.0f, 286.0f);           // of the dial, behind the bell
    constexpr float dialR = 202.0f, sweep = 1.22f;
    float centsAngle (float c) { return sweep * juce::jlimit (-50.0f, 50.0f, c) / 50.0f; }

    juce::Path halfRound (P c, float radius, float foot)
    {
        juce::Path p;
        p.addCentredArc (c.x, c.y, radius, radius, 0, -juce::MathConstants<float>::halfPi, juce::MathConstants<float>::halfPi, true);
        p.lineTo (c.x + radius, c.y + foot); p.lineTo (c.x - radius, c.y + foot); p.closeSubPath();
        return p;
    }
}

//==============================================================================
void BellDial::drawPlate (juce::Graphics& g, juce::Rectangle<float> r, const juce::String& figure, const juce::String& what)
{
    g.setColour (ink);   g.fillRoundedRectangle (r, 4.0f);
    g.setColour (brass); g.drawRoundedRectangle (r.reduced (2.6f), 2.5f, 1.2f);
    g.setColour (ivory);
    g.setFont (fonts->titleFont (18.0f));
    g.drawText (figure, r, juce::Justification::centred, false);
    g.setColour (ink);
    g.setFont (fonts->labelFont (15.0f));
    g.drawText (what, r.translated (0.0f, -r.getHeight() + 3.0f), juce::Justification::centred, false);
}

void BellDial::drawBell (juce::Graphics& g, bool inTune)
{
    const float x = hub.x, foot = cabTop - 2.0f;
    drawBall (g, { x, 131.0f }, 15.0f, inTune ? light : salmon, 3.0f);

    juce::Path body;
    body.startNewSubPath (x - 20.0f, 148.0f);
    body.quadraticTo (x, 142.0f, x + 20.0f, 148.0f);
    body.cubicTo (x + 62.0f, 158.0f, x + 62.0f, 200.0f, x + 68.0f, 240.0f);
    body.quadraticTo (x + 72.0f, 262.0f, x + 90.0f, 276.0f);
    body.lineTo (x - 90.0f, 276.0f);
    body.quadraticTo (x - 72.0f, 262.0f, x - 68.0f, 240.0f);
    body.cubicTo (x - 62.0f, 200.0f, x - 62.0f, 158.0f, x - 20.0f, 148.0f);
    body.closeSubPath();
    inked (g, body, paper, 3.4f, 0.20f, 5.0f);
    inked (g, box ({ x - 80.0f, 288.0f, 160.0f, foot - 288.0f }, 2.0f), wood, 3.0f, 0.5f, 4.0f);      // the foot
    inked (g, box ({ x - 96.0f, 275.0f, 192.0f, 14.0f }, 4.0f), brass, 3.0f, 0.25f, 3.4f);

    if (inTune)         // it rings
        for (float side : { -1.0f, 1.0f })
            for (float r : { 82.0f, 93.0f })
            {
                juce::Path ring;
                ring.addCentredArc (x, 205.0f, r, r, 0, side * (r > 90.0f ? 1.02f : 0.86f), side * (r > 90.0f ? 1.36f : 1.28f), true);
                g.setColour (ink);
                g.strokePath (ring, juce::PathStrokeType (3.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            }
}

void BellDial::paint (juce::Graphics& g)
{
    g.addTransform (juce::AffineTransform::translation ((float) -getX(), (float) -getY()));      // drawn in the panel's coordinates
    const bool inTune = now.has && std::abs (now.cents) <= 3.0f;
    if (inTune)
    {
        juce::Path zone;
        zone.addPieSegment (disc (hub, dialR - 7.0f), centsAngle (-3.0f), centsAngle (3.0f), 0.5f);
        g.setColour (light); g.fillPath (zone);
        g.setColour (ink);   g.strokePath (zone, juce::PathStrokeType (1.4f));
    }
    if (now.has)
    {
        juce::Path hand;        // a lift dial's arrow
        hand.startNewSubPath (0.0f, -(dialR - 9.0f)); hand.lineTo (9.0f, -(dialR - 34.0f)); hand.lineTo (2.6f, -(dialR - 30.0f));
        hand.lineTo (4.4f, 0.0f); hand.lineTo (-4.4f, 0.0f);
        hand.lineTo (-2.6f, -(dialR - 30.0f)); hand.lineTo (-9.0f, -(dialR - 34.0f)); hand.closeSubPath();
        hand.applyTransform (juce::AffineTransform::rotation (centsAngle (now.cents)).translated (hub));
        g.setColour (ivory); g.strokePath (hand, juce::PathStrokeType (3.4f));
        g.setColour (ink);   g.fillPath (hand);
    }

    drawBell (g, inTune);
    g.setColour (now.has ? ink : ink.withAlpha (0.45f));
    if (now.has)
    {
        const auto letter = now.note.substring (0, 1), sharp = now.note.substring (1);
        const auto big = fonts->titleFont (92.0f), small = fonts->titleFont (30.0f);
        const float lw = juce::GlyphArrangement::getStringWidth (big, letter);
        const float left = hub.x - (lw + 20.0f) * 0.5f;
        g.setFont (big);   g.drawText (letter, R (left, 164.0f, lw + 4.0f, 96.0f), juce::Justification::centredLeft, false);
        g.setFont (fonts->labelFont (38.0f)); g.drawText (sharp, R (left + lw + 1.0f, 166.0f, 30.0f, 38.0f), juce::Justification::centredLeft, false);
        g.setFont (small);
        g.drawText (juce::String (now.octave), R (left + lw + 2.0f, 220.0f, 40.0f, 32.0f), juce::Justification::centredLeft, false);
    }
    else
    {
        g.setFont (fonts->titleFont (19.0f));
        g.drawFittedText ("Play a\nsingle\nnote", juce::Rectangle<int> ((int) hub.x - 60, 170, 120, 84), juce::Justification::centred, 3, 1.0f);
    }

    const auto left = R (92.0f, 26.0f).withCentre ({ 176.0f, 283.0f }), right = left.withCentre ({ w - 176.0f, 283.0f });
    drawPlate (g, left, now.has ? juce::String (now.freq, 1) : juce::String(), "Hz");
    drawPlate (g, right, now.has ? (now.cents >= 0 ? "+" : "") + juce::String (now.cents, 1) : juce::String(), "Cents");
}

//==============================================================================

TunerFxEditor::TunerFxEditor (TunerFxProcessor& p)
    : AudioProcessorEditor (&p), processor (p), samples (8192, 0.0f)
{
    nameFace = juce::Typeface::createSystemTypefaceFor (nameplate::font, sizeof nameplate::font);
    setLookAndFeel (&look);
    content.setLookAndFeel (&look);     // so the controls have it as they are made
    content.setInterceptsMouseClicks (false, true);
    content.addAndMakeVisible (dial);

    content.addAndMakeVisible (refSlider);      // first, so its value box is made with our colours
    refSlider.setSliderStyle (juce::Slider::LinearHorizontal);
    refSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 90, 22);
    refSlider.setTextValueSuffix (" Hz");
    refSlider.setDoubleClickReturnValue (true, 440.0);
    refAtt = std::make_unique<SA> (processor.apvts, "ref", refSlider);

    refLabel.setText ("Reference Pitch   (micro tune, A = 430 - 444 Hz)", juce::dontSendNotification);
    refLabel.setFont (look.fonts->titleFont (16.0f));
    content.addAndMakeVisible (refLabel);

    minus.onClick = [this] { nudgeReference (-1.0f); };
    plus.onClick  = [this] { nudgeReference (1.0f); };
    reset.onClick = [this] { refSlider.setValue (440.0, juce::sendNotificationSync); };
    minus.setTooltip ("Lower the reference by 1 Hz");
    plus.setTooltip ("Raise the reference by 1 Hz");
    reset.setTooltip ("Back to A = 440 Hz");
    for (auto* b : { &minus, &plus, &reset }) content.addAndMakeVisible (*b);

    {
        static constexpr float refs[] = { 440.0f, 442.0f, 444.0f, 432.0f, 430.0f };
        presets = std::make_unique<ufx::PresetBar> (processor, "The U-Tuner",
            juce::StringArray { "Concert A 440", "Orchestra A 442", "Bright A 444", "Low A 432", "Low A 430" },
            [this] (int i) { if (i >= 0 && i < 5) refSlider.setValue (refs[i], juce::sendNotificationSync); });
        content.addAndMakeVisible (*presets);
    }

    outLabel.setText ("Output", juce::dontSendNotification);
    outLabel.setFont (look.fonts->titleFont (16.0f));
    content.addAndMakeVisible (outLabel);
    thruBtn.setTooltip ("Keep hearing yourself while the tuner is on: the audio passes through untouched");
    muteBtn.setTooltip ("Mute the output while the tuner is on (silent tuning, like a tuner pedal)");
    for (auto* b : { &thruBtn, &muteBtn })
    {
        b->setClickingTogglesState (false);
        b->setColour (juce::TextButton::buttonOnColourId, light);
        content.addAndMakeVisible (*b);
    }
    thruBtn.onClick = [this] { setMute (false); };
    muteBtn.onClick = [this] { setMute (true); };
    syncMute();

    addAndMakeVisible (content);
    setOpaque (true);
    setResizable (true, true);
    setResizeLimits (baseW / 2, baseH / 2, baseW * 3, baseH * 3);
    getConstrainer()->setFixedAspectRatio ((double) baseW / (double) baseH);
    setSize (baseW, baseH);
    startTimerHz (25);
}

TunerFxEditor::~TunerFxEditor()
{
    stopTimer();
    content.setLookAndFeel (nullptr);
    setLookAndFeel (nullptr);
}

void TunerFxEditor::setMute (bool m)
{
    if (auto* p = processor.apvts.getParameter ("mute"))
    {
        p->beginChangeGesture();
        p->setValueNotifyingHost (m ? 1.0f : 0.0f);
        p->endChangeGesture();
    }
    syncMute();
}

void TunerFxEditor::syncMute()
{
    const bool m = processor.apvts.getRawParameterValue ("mute")->load() > 0.5f;
    thruBtn.setToggleState (! m, juce::dontSendNotification);
    muteBtn.setToggleState (m, juce::dontSendNotification);
}

void TunerFxEditor::nudgeReference (float delta)
{
    refSlider.setValue (juce::jlimit (tunefx::kRefMin, tunefx::kRefMax, (float) refSlider.getValue() + delta),
                        juce::sendNotificationSync);
}

void TunerFxEditor::timerCallback()
{
    syncMute();             // the host or a rig can change it too
    processor.copyLatest (samples.data(), (int) samples.size());
    const auto p = tunefx::detectPitch (samples.data(), (int) samples.size(), processor.getSampleRate());

    if (p.valid && p.clarity > 0.7f)
    {
        const auto n = tunefx::noteFromFrequency (p.freq, (float) refSlider.getValue());
        const bool sameNote = hasPitch && n.midi == noteIndex + 12 * (octave + 1);
        noteIndex = n.index; octave = n.octave; freq = p.freq; cents = n.cents;
        shownCents = sameNote ? shownCents + 0.45f * (cents - shownCents) : cents;
        hasPitch = true;
        missCount = 0;
    }
    else if (hasPitch && ++missCount > 8)
        hasPitch = false;

    dial.show ({ hasPitch, tunefx::noteName (noteIndex), octave, freq, shownCents });
}

void TunerFxEditor::drawStill (juce::Graphics& g)
{
    const Room room { w, h, railY, shelfTop };
    drawWall (g, look.theme, room);
    drawShelf (g, *look.fonts, room, "Tuner with Micro Tuning");
    g.setColour (ink);
    g.setFont (juce::Font (juce::FontOptions (nameFace).withHeight (36.0f)));
    g.drawText ("The U-Tuner", R (22, 5, 240, 44), juce::Justification::centredLeft, false);

    // the dial of the lift
    g.setColour (ink); g.fillPath (halfRound (hub.translated (3.0f, 3.0f), dialR + 12.0f, cabTop - hub.y));
    inked (g, halfRound (hub, dialR + 11.0f, cabTop - hub.y), brass, 3.0f, 0.06f, 4.4f);
    inked (g, halfRound (hub, dialR, cabTop - hub.y - 8.0f), ivory, 2.4f, 0.0f);
    {
        juce::Path arc; arc.addCentredArc (hub.x, hub.y, dialR - 7.0f, dialR - 7.0f, 0, -sweep, sweep, true);
        g.strokePath (arc, juce::PathStrokeType (1.8f));
    }
    for (int c = -50; c <= 50; c += 5)
    {
        const float a = centsAngle ((float) c);
        const bool major = c % 10 == 0;
        g.drawLine ({ turned (hub, a, dialR - 7.0f), turned (hub, a, dialR - (major ? 21.0f : 14.0f)) }, major ? 2.6f : 1.4f);
    }
    for (float c : { -3.0f, 3.0f })         // in tune between these two
        g.drawLine ({ turned (hub, centsAngle (c), dialR - 7.0f), turned (hub, centsAngle (c), dialR - 30.0f) }, 1.6f);
    g.setFont (look.fonts->titleFont (18.0f));
    for (int c = -50; c <= 50; c += 10)
        if (c != 0) g.drawText (juce::String (std::abs (c)), R (34.0f, 18.0f).withCentre (turned (hub, centsAngle ((float) c), dialR - 37.0f)), juce::Justification::centred, false);
    g.setFont (look.fonts->titleFont (21.0f));
    g.drawText ("Flat", R (70.0f, 24.0f).withCentre ({ hub.x - 101.0f, 238.0f }), juce::Justification::centred, false);
    g.drawText ("Sharp", R (70.0f, 24.0f).withCentre ({ hub.x + 103.0f, 238.0f }), juce::Justification::centred, false);

    drawCabinet (g, look.theme.cabinet, { 24.0f, cabTop, w - 48.0f, shelfTop - cabTop });
}

void TunerFxEditor::paint (juce::Graphics& g)
{
    g.addTransform (content.getTransform());
    scene.paint (g, baseW, baseH, [this] (juce::Graphics& ig) { drawStill (ig); });
}

void TunerFxEditor::resized()
{
    const float s = (float) getWidth() / (float) baseW;
    content.setTransform (juce::AffineTransform::scale (s));
    content.setBounds (0, 0, baseW, baseH);

    presets->setBounds (baseW - 20 - 350, 12, 350, 28);
    dial.setBounds (0, (int) railY + 4, baseW, (int) (cabTop - railY) - 4);

    auto area = juce::Rectangle<int> (42, (int) cabTop + 10, baseW - 84, (int) (shelfTop - cabTop) - 20);
    refLabel.setBounds (area.removeFromTop (22));
    area.removeFromTop (6);
    auto row = area.removeFromTop (30);
    reset.setBounds (row.removeFromRight (54)); row.removeFromRight (6);
    plus.setBounds (row.removeFromRight (38));  row.removeFromRight (6);
    minus.setBounds (row.removeFromRight (38)); row.removeFromRight (8);
    refSlider.setBounds (row);
    area.removeFromTop (14);
    auto outRow = area.removeFromTop (30);
    outLabel.setBounds (outRow.removeFromLeft (68));
    const int half = outRow.getWidth() / 2 - 3;
    thruBtn.setBounds (outRow.removeFromLeft (half)); outRow.removeFromLeft (6);
    muteBtn.setBounds (outRow);
}
