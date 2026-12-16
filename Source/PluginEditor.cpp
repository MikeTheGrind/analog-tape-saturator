#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xff141719 };
    const juce::Colour panel      { 0xff202427 };
    const juce::Colour panelEdge  { 0xff343b3e };
    const juce::Colour accent     { 0xffd5a45e };
    const juce::Colour primary    { 0xfff0eee8 };
    const juce::Colour secondary  { 0xff969da1 };
}

AnalogTapeAudioProcessorEditor::AnalogTapeAudioProcessorEditor(
    AnalogTapeAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor)
{
    setSize(660, 400);

    setupSlider(driveSlider, driveLabel, "DRIVE");
    setupSlider(toneSlider, toneLabel, "TONE");
    setupSlider(mixSlider, mixLabel, "MIX");
    setupSlider(outputSlider, outputLabel, "OUTPUT");

    driveAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "DRIVE", driveSlider);
    toneAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "TONE", toneSlider);
    mixAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "MIX", mixSlider);
    outputAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "OUTPUT", outputSlider);
}

void AnalogTapeAudioProcessorEditor::setupSlider(
    juce::Slider& slider, juce::Label& label, const juce::String& name)
{
    addAndMakeVisible(slider);
    addAndMakeVisible(label);

    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 82, 24);
    slider.setColour(juce::Slider::rotarySliderFillColourId, accent);
    slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff454d50));
    slider.setColour(juce::Slider::thumbColourId, accent);
    slider.setColour(juce::Slider::textBoxTextColourId, primary);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, panel);
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, secondary);
    label.setFont(juce::Font(12.0f, juce::Font::bold));
}

void AnalogTapeAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(background);
    auto bounds = getLocalBounds().toFloat();

    g.setColour(panelEdge);
    g.fillRoundedRectangle(bounds.reduced(10.0f), 15.0f);
    g.setColour(panel);
    g.fillRoundedRectangle(bounds.reduced(11.5f), 14.0f);

    // Header identity
    g.setColour(primary);
    g.setFont(juce::Font(26.0f, juce::Font::bold));
    g.drawText("ANALOG TAPE", 34, 24, 330, 34, juce::Justification::centredLeft);

    g.setColour(accent);
    g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawText("MIKETHEGRIND AUDIO  /  ANALOG SERIES", 36, 61, 360, 18,
               juce::Justification::centredLeft);

    g.setColour(secondary);
    g.setFont(juce::Font(10.0f));
    g.drawText("STEREO  /  V1.0", getWidth() - 160, 34, 118, 20,
               juce::Justification::centredRight);

    g.setColour(panelEdge);
    g.drawLine(34.0f, 94.0f, getWidth() - 34.0f, 94.0f, 1.0f);

    // Subtle control bay behind the four main controls
    auto controlBay = juce::Rectangle<float>(26.0f, 112.0f,
                                              getWidth() - 52.0f, 222.0f);
    g.setColour(juce::Colour(0xff1b1f21));
    g.fillRoundedRectangle(controlBay, 10.0f);
    g.setColour(juce::Colour(0xff2e3538));
    g.drawRoundedRectangle(controlBay, 10.0f, 1.0f);

    // Footer
    g.setColour(secondary);
    g.setFont(juce::Font(9.5f));
    g.drawText("ANALOG CHARACTER  /  DIGITAL PRECISION",
               30, getHeight() - 34, getWidth() - 60, 18,
               juce::Justification::centred);
}

void AnalogTapeAudioProcessorEditor::resized()
{
    const int margin = 30;
    const int gap = 12;
    const int controlWidth = (getWidth() - margin * 2 - gap * 3) / 4;
    const int labelY = 132;
    const int sliderY = 158;
    const int sliderHeight = 160;

    juce::Slider* sliders[] = { &driveSlider, &toneSlider, &mixSlider, &outputSlider };
    juce::Label* labels[] = { &driveLabel, &toneLabel, &mixLabel, &outputLabel };

    for (int i = 0; i < 4; ++i)
    {
        const int x = margin + i * (controlWidth + gap);
        labels[i]->setBounds(x, labelY, controlWidth, 22);
        sliders[i]->setBounds(x, sliderY, controlWidth, sliderHeight);
    }
}
