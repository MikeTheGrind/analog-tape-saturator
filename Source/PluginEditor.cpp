
#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xff17191b };
    const juce::Colour panel      { 0xff222528 };
    const juce::Colour accent     { 0xffd5a45e };
    const juce::Colour primary    { 0xffeeeeea };
    const juce::Colour secondary  { 0xff969da1 };
}

AnalogTapeAudioProcessorEditor::
AnalogTapeAudioProcessorEditor(
    AnalogTapeAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(620, 370);

    setupSlider(driveSlider, driveLabel, "DRIVE");
    setupSlider(toneSlider, toneLabel, "TONE");
    setupSlider(mixSlider, mixLabel, "MIX");
    setupSlider(outputSlider, outputLabel, "OUTPUT");

    driveAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "DRIVE", driveSlider);

    toneAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "TONE", toneSlider);

    mixAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "MIX", mixSlider);

    outputAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "OUTPUT", outputSlider);
}

void AnalogTapeAudioProcessorEditor::setupSlider(
    juce::Slider& slider,
    juce::Label& label,
    const juce::String& name)
{
    addAndMakeVisible(slider);
    addAndMakeVisible(label);

    slider.setSliderStyle(
        juce::Slider::RotaryHorizontalVerticalDrag);

    slider.setTextBoxStyle(
        juce::Slider::TextBoxBelow, false, 76, 22);

    slider.setColour(
        juce::Slider::rotarySliderFillColourId, accent);

    slider.setColour(
        juce::Slider::rotarySliderOutlineColourId,
        juce::Colour(0xff41464a));

    slider.setColour(
        juce::Slider::thumbColourId, accent);

    slider.setColour(
        juce::Slider::textBoxTextColourId, primary);

    slider.setColour(
        juce::Slider::textBoxBackgroundColourId, panel);

    slider.setColour(
        juce::Slider::textBoxOutlineColourId,
        juce::Colours::transparentBlack);

    label.setText(name, juce::dontSendNotification);

    label.setJustificationType(
        juce::Justification::centred);

    label.setColour(
        juce::Label::textColourId, secondary);

    label.setFont(juce::Font(12.0f, juce::Font::bold));
}

void AnalogTapeAudioProcessorEditor::paint(
    juce::Graphics& g)
{
    g.fillAll(background);

    auto bounds = getLocalBounds().toFloat();

    g.setColour(panel);
    g.fillRoundedRectangle(bounds.reduced(12.0f), 12.0f);

    // Product name
    g.setColour(primary);
    g.setFont(juce::Font(25.0f, juce::Font::bold));

    g.drawText(
        "ANALOG TAPE",
        32, 25, 300, 34,
        juce::Justification::centredLeft);

    // Subtitle
    g.setColour(accent);
    g.setFont(juce::Font(10.0f, juce::Font::bold));

    g.drawText(
        "MAGNETIC TAPE SATURATION",
        34, 60, 300, 18,
        juce::Justification::centredLeft);

    // Version
    g.setColour(secondary);
    g.setFont(juce::Font(10.0f));

    g.drawText(
        "STEREO / V1.0",
        getWidth() - 150, 34, 112, 22,
        juce::Justification::centredRight);

    // Separator
    g.setColour(juce::Colour(0xff393d40));

    g.drawLine(
        32.0f, 92.0f,
        getWidth() - 32.0f, 92.0f,
        1.0f);

    // Footer
    g.setColour(secondary);
    g.setFont(juce::Font(9.0f));

    g.drawText(
        "ANALOG CHARACTER / DIGITAL PRECISION",
        32, getHeight() - 35,
        getWidth() - 64, 18,
        juce::Justification::centred);
}

void AnalogTapeAudioProcessorEditor::resized()
{
    const int knobWidth = 120;
    const int knobHeight = 155;
    const int startX = 25;
    const int gap = 20;
    const int topY = 125;

    juce::Slider* sliders[] = {
        &driveSlider,
        &toneSlider,
        &mixSlider,
        &outputSlider
    };

    juce::Label* labels[] = {
        &driveLabel,
        &toneLabel,
        &mixLabel,
        &outputLabel
    };

    for (int i = 0; i < 4; ++i)
    {
        const int x = startX + i * (knobWidth + gap);

        labels[i]->setBounds(
            x, topY, knobWidth, 24);

        sliders[i]->setBounds(
            x, topY + 27, knobWidth, knobHeight);
    }
}
