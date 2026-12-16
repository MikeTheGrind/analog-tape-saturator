#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xff141719 };
    const juce::Colour panel      { 0xff202427 };
    const juce::Colour panelEdge  { 0xff343b3e };
    const juce::Colour accent     { 0xffd5a45e };
    const juce::Colour primary    { 0xfff0eee8 };
    const juce::Colour secondary  { 0xff969da1 };

    struct TapePreset
    {
        const char* name;
        float drive;
        float tone;
        float mix;
        float output;
    };

    const TapePreset presets[4][4] =
    {
        {
            { "Vintage Clean",       12.0f, 78.0f, 32.0f,  0.0f },
            { "Edge of Breakup",     34.0f, 72.0f, 48.0f, -1.0f },
            { "Classic Rock",        58.0f, 62.0f, 65.0f, -2.0f },
            { "Modern High Gain",    82.0f, 55.0f, 72.0f, -3.0f }
        },
        {
            { "Round Vintage",       28.0f, 48.0f, 55.0f, -1.0f },
            { "Tight Pick",           42.0f, 78.0f, 42.0f, -1.0f },
            { "Modern Sub",           18.0f, 35.0f, 30.0f,  0.0f },
            { "Driven Bass",          68.0f, 58.0f, 68.0f, -3.0f }
        },
        {
            { "Bus Glue",             24.0f, 72.0f, 35.0f, -1.0f },
            { "Punch",                38.0f, 82.0f, 48.0f, -2.0f },
            { "Tape Crush",           88.0f, 58.0f, 82.0f, -4.0f },
            { "Room Warmth",          32.0f, 42.0f, 58.0f, -2.0f }
        },
        {
            { "Warm Presence",        22.0f, 82.0f, 38.0f, -1.0f },
            { "Smooth Lead",          36.0f, 68.0f, 48.0f, -1.0f },
            { "Air & Tape",           18.0f, 96.0f, 32.0f,  0.0f },
            { "Lo-Fi Texture",        72.0f, 38.0f, 62.0f, -3.0f }
        }
    };
}

AnalogTapeAudioProcessorEditor::AnalogTapeAudioProcessorEditor(
    AnalogTapeAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor)
{
    setSize(660, 470);

    setupSlider(driveSlider, driveLabel, "DRIVE");
    setupSlider(toneSlider, toneLabel, "TONE");
    setupSlider(mixSlider, mixLabel, "MIX");
    setupSlider(outputSlider, outputLabel, "OUTPUT");

    addAndMakeVisible(instrumentBox);
    addAndMakeVisible(presetBox);
    addAndMakeVisible(instrumentLabel);
    addAndMakeVisible(presetLabel);

    instrumentLabel.setText("INSTRUMENT", juce::dontSendNotification);
    presetLabel.setText("TAPE CHARACTER", juce::dontSendNotification);
    for (auto* label : { &instrumentLabel, &presetLabel })
    {
        label->setJustificationType(juce::Justification::centredLeft);
        label->setColour(juce::Label::textColourId, secondary);
        label->setFont(juce::Font(10.0f, juce::Font::bold));
    }

    instrumentBox.addItemList({ "Guitar", "Bass", "Drums", "Vocal" }, 1);
    for (auto* box : { &instrumentBox, &presetBox })
    {
        box->setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff171b1d));
        box->setColour(juce::ComboBox::textColourId, primary);
        box->setColour(juce::ComboBox::outlineColourId, panelEdge);
        box->setColour(juce::ComboBox::arrowColourId, accent);
    }

    const int instrumentIndex = juce::jlimit(0, 3,
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("INSTRUMENT")->load()));
    const int presetIndex = juce::jlimit(0, 3,
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("PRESET")->load()));

    instrumentBox.setSelectedId(instrumentIndex + 1, juce::dontSendNotification);
    refreshPresetList();
    presetBox.setSelectedId(presetIndex + 1, juce::dontSendNotification);

    instrumentBox.onChange = [this]
    {
        if (auto* parameter = audioProcessor.parameters.getParameter("INSTRUMENT"))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(
                static_cast<float>(instrumentBox.getSelectedId() - 1)));

        if (auto* parameter = audioProcessor.parameters.getParameter("PRESET"))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(0.0f));

        refreshPresetList();
        presetBox.setSelectedId(1, juce::dontSendNotification);
        applySelectedPreset();
    };

    presetBox.onChange = [this]
    {
        if (auto* parameter = audioProcessor.parameters.getParameter("PRESET"))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(
                static_cast<float>(presetBox.getSelectedId() - 1)));
        applySelectedPreset();
    };

    driveAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "DRIVE", driveSlider);
    toneAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "TONE", toneSlider);
    mixAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "MIX", mixSlider);
    outputAttachment = std::make_unique<Attachment>(audioProcessor.parameters, "OUTPUT", outputSlider);

    applySelectedPreset();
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

void AnalogTapeAudioProcessorEditor::refreshPresetList()
{
    static const char* names[4][4] =
    {
        { "Vintage Clean", "Edge of Breakup", "Classic Rock", "Modern High Gain" },
        { "Round Vintage", "Tight Pick", "Modern Sub", "Driven Bass" },
        { "Bus Glue", "Punch", "Tape Crush", "Room Warmth" },
        { "Warm Presence", "Smooth Lead", "Air & Tape", "Lo-Fi Texture" }
    };

    const int instrument = juce::jlimit(0, 3, instrumentBox.getSelectedId() - 1);
    const int selectedPreset = juce::jlimit(1, 4, presetBox.getSelectedId() == 0 ? 1 : presetBox.getSelectedId());

    presetBox.clear(juce::dontSendNotification);
    for (int i = 0; i < 4; ++i)
        presetBox.addItem(names[instrument][i], i + 1);

    presetBox.setSelectedId(selectedPreset, juce::dontSendNotification);
}

void AnalogTapeAudioProcessorEditor::applySelectedPreset()
{
    const int instrument = juce::jlimit(0, 3, instrumentBox.getSelectedId() - 1);
    const int preset = juce::jlimit(0, 3, presetBox.getSelectedId() - 1);
    const auto& p = presets[instrument][preset];

    const auto setParameter = [this](const char* id, float value)
    {
        if (auto* parameter = audioProcessor.parameters.getParameter(id))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
    };

    setParameter("DRIVE", p.drive);
    setParameter("TONE", p.tone);
    setParameter("MIX", p.mix);
    setParameter("OUTPUT", p.output);
}

void AnalogTapeAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(background);
    auto bounds = getLocalBounds().toFloat();

    g.setColour(panelEdge);
    g.fillRoundedRectangle(bounds.reduced(10.0f), 15.0f);
    g.setColour(panel);
    g.fillRoundedRectangle(bounds.reduced(11.5f), 14.0f);

    g.setColour(primary);
    g.setFont(juce::Font(26.0f, juce::Font::bold));
    g.drawText("ANALOG TAPE", 34, 24, 330, 34, juce::Justification::centredLeft);

    g.setColour(accent);
    g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawText("MIKETHEGRIND AUDIO  /  ANALOG SERIES", 36, 61, 360, 18,
               juce::Justification::centredLeft);

    g.setColour(secondary);
    g.setFont(juce::Font(10.0f));
    g.drawText("STEREO  /  V1.1", getWidth() - 160, 34, 118, 20,
               juce::Justification::centredRight);

    g.setColour(panelEdge);
    g.drawLine(34.0f, 94.0f, getWidth() - 34.0f, 94.0f, 1.0f);

    auto selectorBay = juce::Rectangle<float>(26.0f, 108.0f, getWidth() - 52.0f, 66.0f);
    g.setColour(juce::Colour(0xff1b1f21));
    g.fillRoundedRectangle(selectorBay, 9.0f);
    g.setColour(juce::Colour(0xff2e3538));
    g.drawRoundedRectangle(selectorBay, 9.0f, 1.0f);

    auto controlBay = juce::Rectangle<float>(26.0f, 184.0f, getWidth() - 52.0f, 226.0f);
    g.setColour(juce::Colour(0xff1b1f21));
    g.fillRoundedRectangle(controlBay, 10.0f);
    g.setColour(juce::Colour(0xff2e3538));
    g.drawRoundedRectangle(controlBay, 10.0f, 1.0f);

    g.setColour(secondary);
    g.setFont(juce::Font(9.5f));
    g.drawText("ANALOG CHARACTER  /  DIGITAL PRECISION",
               30, getHeight() - 34, getWidth() - 60, 18,
               juce::Justification::centred);
}

void AnalogTapeAudioProcessorEditor::resized()
{
    instrumentLabel.setBounds(44, 115, 150, 16);
    instrumentBox.setBounds(44, 134, 220, 30);
    presetLabel.setBounds(292, 115, 180, 16);
    presetBox.setBounds(292, 134, 324, 30);

    const int margin = 30;
    const int gap = 12;
    const int controlWidth = (getWidth() - margin * 2 - gap * 3) / 4;

    juce::Slider* sliders[] = { &driveSlider, &toneSlider, &mixSlider, &outputSlider };
    juce::Label* labels[] = { &driveLabel, &toneLabel, &mixLabel, &outputLabel };

    for (int i = 0; i < 4; ++i)
    {
        const int x = margin + i * (controlWidth + gap);
        labels[i]->setBounds(x, 202, controlWidth, 22);
        sliders[i]->setBounds(x, 228, controlWidth, 164);
    }
}
