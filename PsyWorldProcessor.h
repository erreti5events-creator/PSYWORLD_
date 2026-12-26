#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PsyWorldDSP.h"

class PsyWorldProcessor : public juce::AudioProcessor
{
public:
    PsyWorldProcessor();
    ~PsyWorldProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "PsyWorld"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 6.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();

    void setParam (const juce::String& id, float realValue);
    int currentCountry() const;
    int currentRhythm() const;
    void randomizeLane (int lane);
    void resetLane (int lane);

    juce::AudioProcessorValueTreeState apvts;
    pw::Engine engine;
    std::atomic<double> currentSampleRate { 44100.0 };

private:
    void readParams();
    pw::Params params;
    juce::Random random;
    std::vector<float> tmpR;
    double lastBpm = 120.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PsyWorldProcessor)
};
