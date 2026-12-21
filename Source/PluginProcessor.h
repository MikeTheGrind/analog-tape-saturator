#pragma once

#include <JuceHeader.h>

class AnalogTapeAudioProcessor : public juce::AudioProcessor
{
public:
    AnalogTapeAudioProcessor();
    ~AnalogTapeAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    void processBlock(
        juce::AudioBuffer<float>& buffer,
        juce::MidiBuffer& midiMessages) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Analog Tape"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;

    static juce::AudioProcessorValueTreeState::ParameterLayout
    createParameterLayout();

private:
    std::unique_ptr<juce::dsp::Oversampling<float>> oversampling;
    juce::AudioBuffer<float> dryBuffer;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> driveSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> toneSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> tapeCharacterSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> wowSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> flutterSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> mixSmoothed;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> outputSmoothed;

    double currentSampleRate = 44100.0;
    float toneMemory[2] = { 0.0f, 0.0f };

    // Per-channel magnetic state gives the saturation stage signal history.
    float magnetization[2] = { 0.0f, 0.0f };
    float previousTapeInput[2] = { 0.0f, 0.0f };
    float headBumpLowMemory[2] = { 0.0f, 0.0f };
    float headBumpHighMemory[2] = { 0.0f, 0.0f };
    float headHighMemory[2] = { 0.0f, 0.0f };

    juce::AudioBuffer<float> modulationDelayBuffer;
    int modulationWritePosition = 0;
    double wowPhase = 0.0;
    double flutterPhase = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AnalogTapeAudioProcessor)
};
