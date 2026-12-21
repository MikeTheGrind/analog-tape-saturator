
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class AnalogTapeAudioProcessorEditor
    : public juce::AudioProcessorEditor,
      private juce::Timer
{
public:
    explicit AnalogTapeAudioProcessorEditor(
        AnalogTapeAudioProcessor& processor);

    ~AnalogTapeAudioProcessorEditor() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void timerCallback() override;

private:
    AnalogTapeAudioProcessor& audioProcessor;

    juce::Slider driveSlider;
    juce::Slider toneSlider;
    juce::Slider mixSlider;
    juce::Slider outputSlider;
    juce::Slider tapeCharacterSlider;
    juce::Slider wowSlider;
    juce::Slider flutterSlider;
    juce::Slider biasSlider;
    juce::Slider noiseLevelSlider;
    juce::Slider inputTrimSlider;
    juce::Slider transientSlider;
    juce::ComboBox tapeSpeedBox;
    juce::ComboBox motionModeBox;
    juce::ComboBox noiseModeBox;
    juce::ComboBox autoGainBox;
    juce::ComboBox qualityBox;

    juce::ComboBox instrumentBox;
    juce::ComboBox presetBox;
    juce::Label instrumentLabel;
    juce::Label presetLabel;

    juce::Label driveLabel;
    juce::Label toneLabel;
    juce::Label mixLabel;
    juce::Label outputLabel;
    juce::Label tapeCharacterLabel;
    juce::Label tapeSpeedLabel;
    juce::Label wowLabel;
    juce::Label flutterLabel;
    juce::Label motionModeLabel;
    juce::Label biasLabel;
    juce::Label noiseLevelLabel;
    juce::Label inputTrimLabel;
    juce::Label transientLabel;
    juce::Label noiseModeLabel;
    juce::Label autoGainLabel;
    juce::Label qualityLabel;
    float meterInput = 0.0f, meterOutput = 0.0f, meterNoise = 0.0f, meterAutoGain = 0.0f;

    using Attachment =
        juce::AudioProcessorValueTreeState::SliderAttachment;

    std::unique_ptr<Attachment> driveAttachment;
    std::unique_ptr<Attachment> toneAttachment;
    std::unique_ptr<Attachment> mixAttachment;
    std::unique_ptr<Attachment> outputAttachment;
    std::unique_ptr<Attachment> tapeCharacterAttachment;
    std::unique_ptr<Attachment> wowAttachment;
    std::unique_ptr<Attachment> flutterAttachment;
    std::unique_ptr<Attachment> biasAttachment;
    std::unique_ptr<Attachment> noiseLevelAttachment;
    std::unique_ptr<Attachment> inputTrimAttachment;
    std::unique_ptr<Attachment> transientAttachment;

    void setupSlider(
        juce::Slider& slider,
        juce::Label& label,
        const juce::String& name);
    void refreshPresetList();
    void setupTapeSpeedSelector();
    void setupMotionControls();
    void setupOutputControls();
    void applySelectedPreset();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        AnalogTapeAudioProcessorEditor)
};
