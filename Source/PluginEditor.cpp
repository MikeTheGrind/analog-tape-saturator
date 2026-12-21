#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xff111518 };
    const juce::Colour panel      { 0xff1b2226 };
    const juce::Colour panelEdge  { 0xff303b40 };
    const juce::Colour accent     { 0xffe0ad62 };
    const juce::Colour primary    { 0xfff1f3f2 };
    const juce::Colour secondary  { 0xff9aa7ad };

    struct TapePreset
    {
        const char* name;
        float drive;
        float tone;
        float mix;
        float output;
    };

    // 8 presets per category. Values are Drive, Tone, Mix (%) and Output (dB).
    const TapePreset presets[6][8] =
    {
        { // Guitar
            { "Modern Sparkle",       18, 88, 30,  0 },
            { "Neon Edge",            36, 76, 46, -1 },
            { "Wide Indie",           42, 84, 38, -1 },
            { "Arena Stack",          64, 68, 58, -2 },
            { "Modern High Gain",     82, 61, 68, -3 },
            { "Glass Clean",          12, 96, 24,  0 },
            { "Velvet Lead",          52, 72, 54, -2 },
            { "Future Fuzz",          91, 48, 76, -4 }
        },
        { // Bass
            { "Modern Round",         22, 44, 42,  0 },
            { "Sub Focus",            16, 32, 28,  0 },
            { "Hi-Fi Fingerstyle",    28, 76, 34, -1 },
            { "Aggressive Pick",      58, 82, 56, -2 },
            { "Synth Bass Glue",      46, 52, 62, -2 },
            { "Parallel Grind",       78, 64, 70, -3 },
            { "Deep Foundation",      12, 38, 24,  0 },
            { "Modern Bass Bus",      36, 68, 48, -1 }
        },
        { // Drums
            { "Transient Pop",        26, 86, 34, -1 },
            { "Modern Drum Bus",      34, 76, 42, -1 },
            { "Punch Architect",      48, 82, 50, -2 },
            { "Parallel Smash",       88, 62, 78, -4 },
            { "Cymbal Silk",          16, 96, 26,  0 },
            { "Kick Weight",          42, 42, 46, -2 },
            { "Snare Forward",        56, 74, 58, -2 },
            { "Electronic Crush",     94, 56, 84, -5 }
        },
        { // Vocal
            { "Modern Intimate",      16, 82, 28,  0 },
            { "Pop Gloss",            24, 96, 34, -1 },
            { "Presence Lift",        32, 88, 38, -1 },
            { "Silky Lead",           28, 72, 42, -1 },
            { "Wide Vocal Bus",       38, 78, 48, -2 },
            { "Vintage Air",          20, 92, 32,  0 },
            { "Lo-Fi Character",      74, 42, 64, -3 },
            { "Modern Thickener",     48, 66, 56, -2 }
        },
        { // Mix
            { "Mix Bus Polish",       18, 82, 22,  0 },
            { "2-Bus Glue",           28, 74, 30, -1 },
            { "Console Density",      36, 68, 38, -1 },
            { "Drum & Bass Cohesion", 42, 76, 34, -2 },
            { "Harmonic Lift",        24, 94, 26,  0 },
            { "Parallel Energy",      62, 72, 52, -2 },
            { "Dense Modern Mix",     48, 62, 44, -2 },
            { "Tape Motion",          32, 54, 36, -1 }
        },
        { // Mastering
            { "Mastering Silk",       10, 88, 12,  0 },
            { "Open & Polished",      12, 96, 16,  0 },
            { "Low-End Authority",    18, 42, 14,  0 },
            { "Gentle Glue",          20, 76, 18,  0 },
            { "Harmonic Finish",      26, 84, 20, -1 },
            { "Streaming Ready",      16, 80, 14,  0 },
            { "Modern Density",       34, 68, 24, -1 },
            { "Subtle Tape Color",    14, 58, 12,  0 }
        }
    };

    const char* const instrumentNames[6] =
        { "Guitar", "Bass", "Drums", "Vocal", "Mix", "Mastering" };
}

AnalogTapeAudioProcessorEditor::AnalogTapeAudioProcessorEditor(
    AnalogTapeAudioProcessor& processor)
    : AudioProcessorEditor(&processor), audioProcessor(processor)
{
    setSize(760, 1080);

    setupSlider(driveSlider, driveLabel, "DRIVE");
    setupSlider(toneSlider, toneLabel, "TONE");
    setupSlider(mixSlider, mixLabel, "MIX");
    setupSlider(outputSlider, outputLabel, "OUTPUT");
    setupSlider(tapeCharacterSlider, tapeCharacterLabel, "TAPE CHARACTER");
    setupSlider(wowSlider, wowLabel, "WOW");
    setupSlider(flutterSlider, flutterLabel, "FLUTTER");
    setupSlider(biasSlider, biasLabel, "BIAS");
    setupSlider(noiseLevelSlider, noiseLevelLabel, "NOISE LEVEL");
    setupSlider(inputTrimSlider, inputTrimLabel, "INPUT TRIM");
    setupSlider(transientSlider, transientLabel, "TRANSIENT");
    inputTrimSlider.setTextValueSuffix(" dB");
    setupTapeSpeedSelector();
    setupMotionControls();
    setupOutputControls();

    addAndMakeVisible(instrumentBox);
    addAndMakeVisible(presetBox);
    addAndMakeVisible(instrumentLabel);
    addAndMakeVisible(presetLabel);

    instrumentLabel.setText("PROCESSING", juce::dontSendNotification);
    presetLabel.setText("PRESET", juce::dontSendNotification);
    for (auto* label : { &instrumentLabel, &presetLabel })
    {
        label->setJustificationType(juce::Justification::centredLeft);
        label->setColour(juce::Label::textColourId, secondary);
        label->setFont(juce::Font(10.0f, juce::Font::bold));
    }

    instrumentBox.addItemList(
        { "Guitar", "Bass", "Drums", "Vocal", "Mix", "Mastering" }, 1);

    for (auto* box : { &instrumentBox, &presetBox })
    {
        box->setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff141a1d));
        box->setColour(juce::ComboBox::textColourId, primary);
        box->setColour(juce::ComboBox::outlineColourId, panelEdge);
        box->setColour(juce::ComboBox::arrowColourId, accent);
    }

    const int instrumentIndex = juce::jlimit(0, 5,
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("INSTRUMENT")->load()));
    const int presetIndex = juce::jlimit(0, 7,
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
    tapeCharacterAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "TAPE_CHARACTER", tapeCharacterSlider);
    wowAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "WOW", wowSlider);
    flutterAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "FLUTTER", flutterSlider);
    biasAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "BIAS", biasSlider);
    noiseLevelAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "NOISE_LEVEL", noiseLevelSlider);
    inputTrimAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "INPUT_TRIM", inputTrimSlider);
    transientAttachment = std::make_unique<Attachment>(
        audioProcessor.parameters, "TRANSIENT", transientSlider);
}

void AnalogTapeAudioProcessorEditor::setupTapeSpeedSelector()
{
    addAndMakeVisible(tapeSpeedBox);
    addAndMakeVisible(tapeSpeedLabel);
    tapeSpeedLabel.setText("TAPE SPEED", juce::dontSendNotification);
    tapeSpeedLabel.setJustificationType(juce::Justification::centredLeft);
    tapeSpeedLabel.setColour(juce::Label::textColourId, secondary);
    tapeSpeedLabel.setFont(juce::Font(11.0f, juce::Font::bold));

    tapeSpeedBox.addItemList({ "7.5 IPS", "15 IPS", "30 IPS" }, 1);
    tapeSpeedBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff141a1d));
    tapeSpeedBox.setColour(juce::ComboBox::textColourId, primary);
    tapeSpeedBox.setColour(juce::ComboBox::outlineColourId, panelEdge);
    tapeSpeedBox.setColour(juce::ComboBox::arrowColourId, accent);
    tapeSpeedBox.setSelectedId(
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("TAPE_SPEED")->load()) + 1,
        juce::dontSendNotification);
    tapeSpeedBox.onChange = [this]
    {
        if (auto* parameter = audioProcessor.parameters.getParameter("TAPE_SPEED"))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(
                static_cast<float>(tapeSpeedBox.getSelectedId() - 1)));
    };
}

void AnalogTapeAudioProcessorEditor::setupMotionControls()
{
    addAndMakeVisible(motionModeBox);
    addAndMakeVisible(motionModeLabel);
    motionModeLabel.setText("MOTION CHARACTER", juce::dontSendNotification);
    motionModeLabel.setJustificationType(juce::Justification::centredLeft);
    motionModeLabel.setColour(juce::Label::textColourId, secondary);
    motionModeLabel.setFont(juce::Font(11.0f, juce::Font::bold));

    motionModeBox.addItemList({ "Subtle", "Vintage" }, 1);
    motionModeBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff141a1d));
    motionModeBox.setColour(juce::ComboBox::textColourId, primary);
    motionModeBox.setColour(juce::ComboBox::outlineColourId, panelEdge);
    motionModeBox.setColour(juce::ComboBox::arrowColourId, accent);
    motionModeBox.setSelectedId(
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("MOTION_MODE")->load()) + 1,
        juce::dontSendNotification);
    motionModeBox.onChange = [this]
    {
        if (auto* parameter = audioProcessor.parameters.getParameter("MOTION_MODE"))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(
                static_cast<float>(motionModeBox.getSelectedId() - 1)));
    };
}

void AnalogTapeAudioProcessorEditor::setupOutputControls()
{
    const auto styleLabel = [this](juce::Label& label, const juce::String& text)
    {
        addAndMakeVisible(label);
        label.setText(text, juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centredLeft);
        label.setColour(juce::Label::textColourId, secondary);
        label.setFont(juce::Font(10.0f, juce::Font::bold));
    };
    const auto styleBox = [](juce::ComboBox& box)
    {
        box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff141a1d));
        box.setColour(juce::ComboBox::textColourId, primary);
        box.setColour(juce::ComboBox::outlineColourId, panelEdge);
        box.setColour(juce::ComboBox::arrowColourId, accent);
    };

    addAndMakeVisible(noiseModeBox);
    addAndMakeVisible(autoGainBox);
    addAndMakeVisible(qualityBox);
    styleLabel(noiseModeLabel, "TAPE NOISE MODE");
    styleLabel(autoGainLabel, "AUTO GAIN");
    styleLabel(qualityLabel, "PROCESSING QUALITY");

    noiseModeBox.addItemList({ "Off", "Constant", "Signal-linked" }, 1);
    autoGainBox.addItemList({ "Off", "On" }, 1);
    qualityBox.addItemList({ "4x", "8x" }, 1);
    styleBox(noiseModeBox);
    styleBox(autoGainBox);
    styleBox(qualityBox);

    noiseModeBox.setSelectedId(
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("NOISE_MODE")->load()) + 1,
        juce::dontSendNotification);
    autoGainBox.setSelectedId(
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("AUTO_GAIN")->load()) + 1,
        juce::dontSendNotification);
    qualityBox.setSelectedId(
        juce::roundToInt(audioProcessor.parameters.getRawParameterValue("QUALITY")->load()) + 1,
        juce::dontSendNotification);

    noiseModeBox.onChange = [this]
    {
        if (auto* p = audioProcessor.parameters.getParameter("NOISE_MODE"))
            p->setValueNotifyingHost(p->convertTo0to1(static_cast<float>(noiseModeBox.getSelectedId() - 1)));
    };
    autoGainBox.onChange = [this]
    {
        if (auto* p = audioProcessor.parameters.getParameter("AUTO_GAIN"))
            p->setValueNotifyingHost(p->convertTo0to1(static_cast<float>(autoGainBox.getSelectedId() - 1)));
    };
    qualityBox.onChange = [this]
    {
        if (auto* p = audioProcessor.parameters.getParameter("QUALITY"))
            p->setValueNotifyingHost(p->convertTo0to1(static_cast<float>(qualityBox.getSelectedId() - 1)));
    };
}

void AnalogTapeAudioProcessorEditor::setupSlider(
    juce::Slider& slider, juce::Label& label, const juce::String& name)
{
    addAndMakeVisible(slider);
    addAndMakeVisible(label);

    slider.setSliderStyle(juce::Slider::LinearHorizontal);
    slider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 58, 26);
    slider.setNumDecimalPlacesToDisplay(0);
    slider.setColour(juce::Slider::trackColourId, juce::Colour(0xff46545a));
    slider.setColour(juce::Slider::backgroundColourId, juce::Colour(0xff303b40));
    slider.setColour(juce::Slider::thumbColourId, accent);
    slider.setColour(juce::Slider::textBoxTextColourId, primary);
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff141a1d));
    slider.setColour(juce::Slider::textBoxOutlineColourId, panelEdge);
    if (name == "OUTPUT")
        slider.setTextValueSuffix(" dB");

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centredLeft);
    label.setColour(juce::Label::textColourId, secondary);
    label.setFont(juce::Font(11.0f, juce::Font::bold));
}

void AnalogTapeAudioProcessorEditor::refreshPresetList()
{
    const int instrument = juce::jlimit(0, 5, instrumentBox.getSelectedId() - 1);
    const int selectedPreset = juce::jlimit(1, 8,
        presetBox.getSelectedId() == 0 ? 1 : presetBox.getSelectedId());

    presetBox.clear(juce::dontSendNotification);
    for (int i = 0; i < 8; ++i)
        presetBox.addItem(presets[instrument][i].name, i + 1);

    presetBox.setSelectedId(selectedPreset, juce::dontSendNotification);
}

void AnalogTapeAudioProcessorEditor::applySelectedPreset()
{
    const int instrument = juce::jlimit(0, 5, instrumentBox.getSelectedId() - 1);
    const int preset = juce::jlimit(0, 7, presetBox.getSelectedId() - 1);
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
    g.setFont(juce::Font(27.0f, juce::Font::bold));
    g.drawText("ANALOG TAPE", 34, 22, 340, 36, juce::Justification::centredLeft);

    g.setColour(accent);
    g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawText("MIKETHEGRIND AUDIO  /  ANALOG SERIES", 36, 61, 390, 18,
               juce::Justification::centredLeft);

    g.setColour(secondary);
    g.setFont(juce::Font(10.0f));
    g.drawText("STEREO  /  V2.0", getWidth() - 170, 34, 128, 20,
               juce::Justification::centredRight);

    g.setColour(panelEdge);
    g.drawLine(34.0f, 94.0f, getWidth() - 34.0f, 94.0f, 1.0f);

    auto selectorBay = juce::Rectangle<float>(26.0f, 108.0f, getWidth() - 52.0f, 76.0f);
    g.setColour(juce::Colour(0xff171e21));
    g.fillRoundedRectangle(selectorBay, 9.0f);
    g.setColour(panelEdge);
    g.drawRoundedRectangle(selectorBay, 9.0f, 1.0f);

    auto controlBay = juce::Rectangle<float>(26.0f, 196.0f, getWidth() - 52.0f, 812.0f);
    g.setColour(juce::Colour(0xff171e21));
    g.fillRoundedRectangle(controlBay, 10.0f);
    g.setColour(panelEdge);
    g.drawRoundedRectangle(controlBay, 10.0f, 1.0f);

    g.setColour(secondary);
    g.setFont(juce::Font(9.5f));
    g.drawText("ANALOG CHARACTER  /  DIGITAL PRECISION",
               30, getHeight() - 34, getWidth() - 60, 18,
               juce::Justification::centred);
}

void AnalogTapeAudioProcessorEditor::resized()
{
    instrumentLabel.setBounds(44, 116, 210, 16);
    instrumentBox.setBounds(44, 137, 250, 30);
    presetLabel.setBounds(326, 116, 180, 16);
    presetBox.setBounds(326, 137, 390, 30);

    const int left = 48;
    const int top = 218;
    const int columnWidth = 306;
    const int rowHeight = 104;
    const int columnGap = 44;

    juce::Slider* sliders[] = {
        &driveSlider, &toneSlider, &mixSlider, &outputSlider, &tapeCharacterSlider
    };
    juce::Label* labels[] = {
        &driveLabel, &toneLabel, &mixLabel, &outputLabel, &tapeCharacterLabel
    };

    for (int i = 0; i < 5; ++i)
    {
        const int column = i % 2;
        const int row = i / 2;
        const int x = left + column * (columnWidth + columnGap);
        const int y = top + row * rowHeight;

        labels[i]->setBounds(x, y, columnWidth, 20);
        sliders[i]->setBounds(x, y + 28, columnWidth, 38);
    }

    const int speedX = left + columnWidth + columnGap;
    const int speedY = top + 2 * rowHeight;
    tapeSpeedLabel.setBounds(speedX, speedY, columnWidth, 20);
    tapeSpeedBox.setBounds(speedX, speedY + 28, columnWidth, 34);

    const int motionControlsY = top + 3 * rowHeight;
    wowLabel.setBounds(left, motionControlsY, columnWidth, 20);
    wowSlider.setBounds(left, motionControlsY + 28, columnWidth, 38);
    flutterLabel.setBounds(speedX, motionControlsY, columnWidth, 20);
    flutterSlider.setBounds(speedX, motionControlsY + 28, columnWidth, 38);

    const int biasNoiseY = top + 4 * rowHeight;
    biasLabel.setBounds(left, biasNoiseY, columnWidth, 20);
    biasSlider.setBounds(left, biasNoiseY + 28, columnWidth, 38);
    noiseLevelLabel.setBounds(speedX, biasNoiseY, columnWidth, 20);
    noiseLevelSlider.setBounds(speedX, biasNoiseY + 28, columnWidth, 38);

    const int outputControlY = top + 5 * rowHeight;
    inputTrimLabel.setBounds(left, outputControlY, columnWidth, 20);
    inputTrimSlider.setBounds(left, outputControlY + 28, columnWidth, 38);
    transientLabel.setBounds(speedX, outputControlY, columnWidth, 20);
    transientSlider.setBounds(speedX, outputControlY + 28, columnWidth, 38);

    const int modeY = top + 6 * rowHeight;
    motionModeLabel.setBounds(left, modeY, columnWidth, 18);
    motionModeBox.setBounds(left, modeY + 24, 190, 32);
    noiseModeLabel.setBounds(left + 210, modeY, 170, 18);
    noiseModeBox.setBounds(left + 210, modeY + 24, 170, 32);
    autoGainLabel.setBounds(left + 400, modeY, 120, 18);
    autoGainBox.setBounds(left + 400, modeY + 24, 120, 32);
    qualityLabel.setBounds(left + 540, modeY, 170, 18);
    qualityBox.setBounds(left + 540, modeY + 24, 170, 32);
}
