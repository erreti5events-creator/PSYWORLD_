#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "PsyWorldProcessor.h"

namespace pwui
{
namespace col
{
    const juce::Colour bg     { 0xff0f0b16 };
    const juce::Colour panel  { 0xff1b1428 };
    const juce::Colour cell   { 0xff261d36 };
    const juce::Colour edge   { 0xff3d2f55 };
    const juce::Colour gold   { 0xffe8b84a };
    const juce::Colour wheat  { 0xffe6d3a0 };
    const juce::Colour text   { 0xfff4ecdc };
    const juce::Colour dim    { 0xff9d8fb3 };
    const juce::Colour red    { 0xffd2405c };
    const juce::Colour violet { 0xff9660ea };
    const juce::Colour teal   { 0xff3fd6c6 };
    const juce::Colour pink   { 0xfff5a0be };
}
juce::Font uiFont (float h, bool bold = true);
juce::Colour laneColour (int l);

class Look : public juce::LookAndFeel_V4
{
public:
    Look();
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawToggleButton (juce::Graphics&, juce::ToggleButton&, bool, bool) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool, bool) override;
    void drawComboBox (juce::Graphics&, int, int, bool, int, int, int, int, juce::ComboBox&) override;
    juce::Font getComboBoxFont (juce::ComboBox&) override;
    juce::Font getPopupMenuFont() override;
    juce::Font getLabelFont (juce::Label&) override;
};

using APVTS = juce::AudioProcessorValueTreeState;

class Knob : public juce::Component
{
public:
    Knob (APVTS& s, const juce::String& id, const juce::String& name, juce::Colour accent = col::gold);
    void resized() override;
private:
    juce::Slider slider; juce::Label label;
    std::unique_ptr<APVTS::SliderAttachment> att;
};
class ChoiceCell : public juce::Component
{
public:
    ChoiceCell (APVTS& s, const juce::String& id, const juce::String& name);
    void resized() override;
private:
    juce::ComboBox box; juce::Label label;
    std::unique_ptr<APVTS::ComboBoxAttachment> att;
};
class ToggleCell : public juce::Component
{
public:
    ToggleCell (APVTS& s, const juce::String& id, const juce::String& name);
    void resized() override;
private:
    juce::ToggleButton button; juce::Label label;
    std::unique_ptr<APVTS::ButtonAttachment> att;
};

class Panel : public juce::Component
{
public:
    Panel (const juce::String& t, juce::Colour a) : title (t), accent (a) {}
    template <class T, class... Args> T* add (Args&&... args)
    {
        auto c = std::make_unique<T> (std::forward<Args> (args)...);
        auto* raw = c.get(); addAndMakeVisible (raw); items.push_back (std::move (c)); return raw;
    }
    void addGap() { gaps.push_back ((int) items.size()); }
    void paint (juce::Graphics&) override;
    void resized() override;
    int maxCellWidth = 86;
    juce::String subtitle;
private:
    juce::String title; juce::Colour accent;
    std::vector<std::unique_ptr<juce::Component>> items;
    std::vector<int> gaps;
    std::vector<juce::Rectangle<int>> separators;
};

class WorldMap : public juce::Component, private juce::Timer
{
public:
    explicit WorldMap (PsyWorldProcessor& p);
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override { hover = -1; }
    void mouseDown (const juce::MouseEvent&) override;
private:
    void timerCallback() override { ++frame; repaint(); }
    juce::Point<float> project (float lat, float lon) const;
    int pinAt (juce::Point<float> p) const;
    PsyWorldProcessor& proc;
    juce::Image dots;
    juce::Rectangle<float> mapArea;
    int hover = -1, frame = 0;
};

class RhythmView : public juce::Component, private juce::Timer
{
public:
    explicit RhythmView (PsyWorldProcessor& p);
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override;
    PsyWorldProcessor& proc;
    juce::TextButton rhythmBtn[4];
    juce::TextButton prevBtn { "<" }, nextBtn { ">" };
    int shownCountry = -1, shownRhythm = -1, lastHits = 0;
    float flash = 0;
};

class PatternStrip : public juce::Component, private juce::Timer
{
public:
    explicit PatternStrip (PsyWorldProcessor& p) : proc (p) { startTimerHz (30); }
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override { repaint(); }
    PsyWorldProcessor& proc;
};

class LaneRow : public juce::Component, private juce::Timer
{
public:
    LaneRow (PsyWorldProcessor& p, int lane);
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseDoubleClick (const juce::MouseEvent&) override;
private:
    void timerCallback() override;
    void setFromMouse (juce::Point<int> pos);
    juce::Rectangle<int> barArea() const;
    PsyWorldProcessor& proc;
    int lane;
    juce::ComboBox modeBox;
    juce::Slider lenSlider, rndSlider;
    juce::TextButton rndBtn { "RND" }, resetBtn { "RESET" };
};

class Scope : public juce::Component, private juce::Timer
{
public:
    explicit Scope (PsyWorldProcessor& p) : proc (p) { startTimerHz (30); }
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override { repaint(); }
    PsyWorldProcessor& proc;
};

class SampleView : public juce::Component, private juce::Timer
{
public:
    explicit SampleView (PsyWorldProcessor& p);
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    void timerCallback() override { repaint(); }
    PsyWorldProcessor& proc;
    juce::ToggleButton holdBtn;
    std::unique_ptr<APVTS::ButtonAttachment> att;
};
} // namespace pwui

class PsyWorldEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit PsyWorldEditor (PsyWorldProcessor&);
    ~PsyWorldEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;
    void showPage (int page);
private:
    void timerCallback() override;
    PsyWorldProcessor& proc;
    pwui::Look look;
    juce::TextButton tabs[3] { juce::TextButton ("WORLD"), juce::TextButton ("SEQ"), juce::TextButton ("FX") };
    pwui::SampleView sampleView;
    // WORLD
    juce::Component worldPage;
    pwui::WorldMap map;
    pwui::RhythmView rhythmView;
    pwui::Panel rhythmPanel { "RHYTHM", pwui::col::gold }, euclidPanel { "EUCLID", pwui::col::teal }, soundPanel { "SOUND", pwui::col::pink };
    pwui::PatternStrip strip;
    // SEQ
    juce::Component seqPage;
    pwui::Panel randPanel { "RANDOM & DETERMINISMO", pwui::col::violet };
    juce::TextButton rndAllBtn { "RANDOMIZE ALL" }, resetAllBtn { "RESET ALL" };
    std::vector<std::unique_ptr<pwui::LaneRow>> lanes;
    // FX
    juce::Component fxPage;
    pwui::Panel capPanel { "CAPTURE", pwui::col::wheat }, glitchPanel { "GLITCH", pwui::col::red }, cutPanel { "CUT & LOOP", pwui::col::violet };
    pwui::Panel revPanel { "REVERB", pwui::col::teal }, dlyPanel { "DELAY", pwui::col::pink }, masterPanel { "MASTER", pwui::col::gold };
    pwui::Scope scope;
    int page = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PsyWorldEditor)
};
