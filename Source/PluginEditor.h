#pragma once

#include "PluginProcessor.h"
#include "Engraved.h"
#include "UserPresets.h"

// The panel, after the plugin's icon: a reception bell in front of the floor dial of a hotel lift. The hand of the dial shows
// how far the note is off, and the ball on the bell lights when it is in tune.

// The dial and the bell. The hand moves behind the bell, which carries the note.
class BellDial : public juce::Component
{
public:
    BellDial() { setInterceptsMouseClicks (false, false); }
    struct Reading
    {
        bool has = false;
        juce::String note;
        int octave = 4;
        float freq = 0.0f, cents = 0.0f;
        bool operator== (const Reading& o) const { return has == o.has && note == o.note && octave == o.octave && freq == o.freq && cents == o.cents; }
    };
    void show (const Reading& r) { if (! (r == now)) { now = r; repaint(); } }
    void paint (juce::Graphics&) override;
private:
    void drawBell (juce::Graphics&, bool inTune);
    void drawPlate (juce::Graphics&, juce::Rectangle<float>, const juce::String& figure, const juce::String& what);
    engraved::SharedFonts fonts;
    Reading now;
};

class TunerFxEditor : public juce::AudioProcessorEditor,
                      private juce::Timer
{
public:
    explicit TunerFxEditor (TunerFxProcessor&);
    ~TunerFxEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BA = juce::AudioProcessorValueTreeState::ButtonAttachment;

    void timerCallback() override;
    void nudgeReference (float delta);

    void drawStill (juce::Graphics&);

    engraved::Look look { { engraved::colour::chalk, engraved::colour::salmon,
                            engraved::colour::ivory, engraved::colour::ivory } };   // must stay the first member

    TunerFxProcessor& processor;
    juce::Component content;
    static constexpr int baseW = 640, baseH = 500;
    engraved::Still scene;
    juce::Typeface::Ptr nameFace;
    BellDial dial;

    juce::Slider refSlider;
    juce::Label refLabel;
    juce::TextButton minus { "-" }, plus { "+" }, reset { "440" };
    // while tuning: THRU (listen: the audio keeps playing) or MUTE (silent stage tuning); the "mute" parameter
    juce::TextButton thruBtn { "Thru  (listen while tuning)" }, muteBtn { "Mute  (silent while tuning)" };
    juce::Label outLabel;
    void setMute (bool);
    void syncMute();
    std::unique_ptr<SA> refAtt;
    std::unique_ptr<ufx::PresetBar> presets;   // reference presets + your own (Save / Delete)

    std::vector<float> samples;
    bool hasPitch = false;
    int noteIndex = 9, octave = 4, missCount = 0;
    float freq = 0.0f, cents = 0.0f, shownCents = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TunerFxEditor)
};
