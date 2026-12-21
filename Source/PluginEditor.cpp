#include "PluginEditor.h"

namespace
{
    const juce::Colour background { 0xff111518 };
    const juce::Colour panel      { 0xff1b2226 };
    const juce::Colour panelEdge  { 0xff303b40 };
    const juce::Colour accent     { 0xffe0ad62 };
    const juce::Colour primary    { 0xfff1f3f2 };
    const juce::Colour secondary  { 0xff9aa7ad };


    class PremiumTapeLookAndFeel final : public juce::LookAndFeel_V4
    {
    public:
        void drawLinearSlider(juce::Graphics& g, int x, int y, int w, int h, float pos,
            float, float, const juce::Slider::SliderStyle, juce::Slider&) override
        {
            const float cy = y + h * 0.5f, left = x + 2.0f, right = x + w - 2.0f;
            juce::Rectangle<float> track(left, cy - 3.5f, right-left, 7.0f);
            g.setColour(juce::Colour(0xff080b0d)); g.fillRoundedRectangle(track, 3.5f);
            g.setColour(juce::Colour(0xff59636a)); g.drawRoundedRectangle(track, 3.5f, 0.8f);
            auto active = track.withWidth(juce::jlimit(0.0f, track.getWidth(), pos-left));
            g.setGradientFill(juce::ColourGradient(juce::Colour(0xffffd18b), active.getX(), active.getY(),
                juce::Colour(0xffb87532), active.getX(), active.getBottom(), false));
            g.fillRoundedRectangle(active, 3.5f);
            const float tx = juce::jlimit(left, right, pos);
            g.setColour(juce::Colour(0xff080a0b)); g.fillEllipse(tx-9, cy-9, 18, 18);
            g.setGradientFill(juce::ColourGradient(juce::Colour(0xfff4f0e8), tx-5, cy-7,
                juce::Colour(0xff777b7b), tx+5, cy+7, false));
            g.fillEllipse(tx-6.5f, cy-6.5f, 13, 13);
            g.setColour(juce::Colour(0xffffd59b)); g.drawEllipse(tx-6.5f, cy-6.5f, 13, 13, 0.8f);
        }
        void drawComboBox(juce::Graphics& g, int w, int h, bool, int, int, int, int, juce::ComboBox&) override
        {
            juce::Rectangle<float> r(0.5f, 0.5f, w-1.0f, h-1.0f);
            g.setGradientFill(juce::ColourGradient(juce::Colour(0xff293034), r.getX(), r.getY(),
                juce::Colour(0xff101518), r.getX(), r.getBottom(), false));
            g.fillRoundedRectangle(r, 5); g.setColour(juce::Colour(0xff687177));
            g.drawRoundedRectangle(r, 5, 1);
            juce::Path a; const float cx=w-16.0f, cy=h*0.5f;
            a.startNewSubPath(cx-4,cy-2); a.lineTo(cx+4,cy-2); a.lineTo(cx,cy+3); a.closeSubPath();
            g.setColour(juce::Colour(0xffe0ad62)); g.fillPath(a);
        }
    };
    PremiumTapeLookAndFeel premiumTapeLookAndFeel;

    void drawAnalogVu(juce::Graphics& g, juce::Rectangle<float> area, float level, const juce::String& title)
    {
        g.setColour(juce::Colour(0xff080a0b)); g.fillRoundedRectangle(area, 5);
        auto face=area.reduced(2.5f);
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xffffe2ad), face.getX(), face.getY(),
            juce::Colour(0xffb57942), face.getX(), face.getBottom(), false));
        g.fillRoundedRectangle(face, 4);
        juce::Point<float> centre(area.getCentreX(), area.getBottom()-5.0f);
        const float radius=juce::jmin(area.getWidth()*0.43f, area.getHeight()*0.92f);
        for(int i=0;i<=10;++i) {
            float a=juce::degreesToRadians(-150.0f+i*12.0f);
            g.setColour(i>=8 ? juce::Colour(0xffa53a25) : juce::Colour(0xff3d2818));
            g.drawLine(centre.x+std::cos(a)*(radius-7),centre.y+std::sin(a)*(radius-7),
                       centre.x+std::cos(a)*(radius-2),centre.y+std::sin(a)*(radius-2),1.0f);
        }
        float a=juce::degreesToRadians(-150.0f+juce::jlimit(0.0f,1.0f,level)*120.0f);
        g.setColour(juce::Colour(0xff26180f));
        g.drawLine(centre.x,centre.y,centre.x+std::cos(a)*(radius-8),
                   centre.y+std::sin(a)*(radius-8),2.0f);
        g.fillEllipse(centre.x-2.5f,centre.y-2.5f,5,5);
        g.setFont(juce::Font(8.5f,juce::Font::bold)); g.drawText(title,area.getX()+3,area.getY()+2,area.getWidth()-6,12,juce::Justification::centred);
    }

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
    setSize(760, 1210);
    setLookAndFeel(&premiumTapeLookAndFeel);
    startTimerHz(30);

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
        box->setLookAndFeel(&premiumTapeLookAndFeel);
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

    tapeSpeedBox.setLookAndFeel(&premiumTapeLookAndFeel);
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

    motionModeBox.setLookAndFeel(&premiumTapeLookAndFeel);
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
        box.setLookAndFeel(&premiumTapeLookAndFeel);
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

    slider.setLookAndFeel(&premiumTapeLookAndFeel);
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
    const auto bounds = getLocalBounds().toFloat();
    g.setColour(panelEdge); g.fillRoundedRectangle(bounds.reduced(10.0f), 16.0f);
    g.setGradientFill(juce::ColourGradient(juce::Colour(0xff283034),0.0f,0.0f,
        juce::Colour(0xff101518),0.0f,(float)getHeight(),false));
    g.fillRoundedRectangle(bounds.reduced(11.5f), 15.0f);
    g.setColour(juce::Colour(0xff778087).withAlpha(0.22f));
    g.drawRoundedRectangle(bounds.reduced(13.0f),13.0f,1.0f);

    // Restrained tape-machine identity: twin reel hubs and a warm signal accent.
    g.setColour(juce::Colour(0xff263238));
    g.drawEllipse(548.0f, 20.0f, 66.0f, 66.0f, 3.0f);
    g.drawEllipse(635.0f, 20.0f, 66.0f, 66.0f, 3.0f);
    g.setColour(accent.withAlpha(0.75f));
    g.drawEllipse(566.0f, 38.0f, 30.0f, 30.0f, 2.0f);
    g.drawEllipse(653.0f, 38.0f, 30.0f, 30.0f, 2.0f);
    g.fillEllipse(578.0f, 50.0f, 6.0f, 6.0f); g.fillEllipse(665.0f, 50.0f, 6.0f, 6.0f);

    g.setColour(primary); g.setFont(juce::Font(27.0f, juce::Font::bold));
    g.drawText("ANALOG TAPE", 34, 22, 450, 36, juce::Justification::centredLeft);
    g.setColour(accent); g.setFont(juce::Font(10.5f, juce::Font::bold));
    g.drawText("MIKETHEGRIND AUDIO  /  ANALOG SERIES", 36, 61, 440, 18, juce::Justification::centredLeft);
    g.setColour(secondary); g.setFont(juce::Font(9.5f));
    g.drawText("STEREO  /  TAPE PROCESSOR", 36, 86, 360, 15, juce::Justification::centredLeft);

    const auto section = [&g](juce::Rectangle<float> r, const juce::String& name)
    {
        g.setGradientFill(juce::ColourGradient(juce::Colour(0xff293034),r.getX(),r.getY(),
            juce::Colour(0xff121719),r.getX(),r.getBottom(),false));
        g.fillRoundedRectangle(r, 9.0f);
        g.setColour(panelEdge); g.drawRoundedRectangle(r, 9.0f, 1.0f);
        g.setColour(accent); g.setFont(juce::Font(10.0f, juce::Font::bold));
        g.drawText(name, r.getX()+16.0f, r.getY()+8.0f, r.getWidth()-32.0f, 16.0f, juce::Justification::centredLeft);
    };
    section({26,112,708,76},"SIGNAL MONITOR");
    section({26,198,708,104},"PRESETS & SOURCE");
    section({26,312,708,150},"01  /  INPUT");
    section({26,472,708,238},"02  /  TAPE ENGINE");
    section({26,720,708,142},"03  /  TAPE MOTION");
    section({26,872,708,126},"04  /  NOISE & BIAS");
    section({26,1008,708,166},"05  /  OUTPUT");

    const auto meter = [&g](int x,int y,const juce::String& label,float value)
    {
        const int w=104; g.setColour(secondary); g.setFont(juce::Font(9.0f,juce::Font::bold));
        g.drawText(label,x,y,w,13,juce::Justification::centredLeft);
        g.setColour(juce::Colour(0xff303b40)); g.fillRoundedRectangle((float)x,(float)y+18.0f,(float)w,9.0f,4.0f);
        g.setColour(accent); g.fillRoundedRectangle((float)x,(float)y+18.0f,(float)w*juce::jlimit(0.0f,1.0f,value),9.0f,4.0f);
    };
    drawAnalogVu(g, {42.0f,122.0f,138.0f,61.0f}, meterInput, "INPUT VU");
    drawAnalogVu(g, {190.0f,122.0f,138.0f,61.0f}, meterOutput, "OUTPUT VU");
    meter(356,137,"INPUT LED",meterInput);
    meter(476,137,"OUTPUT LED",meterOutput);
    meter(596,137,"NOISE LED",meterNoise);
    g.setColour(secondary); g.setFont(juce::Font(9.0f));
    g.drawText("AUTO GAIN",48,1090,90,14,juce::Justification::centredLeft);
    g.setColour(accent); g.setFont(juce::Font(12.0f,juce::Font::bold));
    g.drawText(juce::String(meterAutoGain,1)+" dB",142,1088,100,18,juce::Justification::centredLeft);
    g.setColour(secondary); g.setFont(juce::Font(9.0f));
    g.drawText("ANALOG CHARACTER  /  DIGITAL PRECISION",300,1180,300,14,juce::Justification::centred);
}

void AnalogTapeAudioProcessorEditor::timerCallback()
{
    const auto smooth = [](float target,float& current) { current=juce::jmax(target,current*0.88f); };
    const float in=audioProcessor.inputPeakMeter.load(std::memory_order_relaxed);
    const float out=audioProcessor.outputPeakMeter.load(std::memory_order_relaxed);
    const float noise=audioProcessor.noisePeakMeter.load(std::memory_order_relaxed);
    smooth(juce::jlimit(0.0f,1.0f,(juce::Decibels::gainToDecibels(in,-60.0f)+60.0f)/60.0f),meterInput);
    smooth(juce::jlimit(0.0f,1.0f,(juce::Decibels::gainToDecibels(out,-60.0f)+60.0f)/60.0f),meterOutput);
    smooth(juce::jlimit(0.0f,1.0f,noise*400.0f),meterNoise);
    meterAutoGain=audioProcessor.autoGainMeterDb.load(std::memory_order_relaxed);
    repaint();
}

void AnalogTapeAudioProcessorEditor::resized()
{
    instrumentLabel.setBounds(44,222,150,15); instrumentBox.setBounds(44,242,260,30);
    presetLabel.setBounds(326,222,150,15); presetBox.setBounds(326,242,390,30);
    const int x1=48,x2=394,w=318;
    const auto place=[](juce::Label& l,juce::Slider& s,int x,int y,int width)
    { l.setBounds(x,y,width,18); s.setBounds(x,y+22,width,34); };
    place(inputTrimLabel,inputTrimSlider,x1,342,w); place(driveLabel,driveSlider,x2,342,w);
    place(tapeCharacterLabel,tapeCharacterSlider,x1,504,w); place(toneLabel,toneSlider,x2,504,w);
    tapeSpeedLabel.setBounds(x1,574,w,18); tapeSpeedBox.setBounds(x1,596,w,30);
    place(mixLabel,mixSlider,x2,574,w);
    place(wowLabel,wowSlider,x1,752,w); place(flutterLabel,flutterSlider,x2,752,w);
    motionModeLabel.setBounds(x1,812,150,16); motionModeBox.setBounds(x1,832,180,26);
    place(biasLabel,biasSlider,x1,904,w); place(noiseLevelLabel,noiseLevelSlider,x2,904,w);
    noiseModeLabel.setBounds(x1,962,160,16); noiseModeBox.setBounds(x1,980,220,28);
    transientLabel.setBounds(x1,1034,250,18); transientSlider.setBounds(x1,1056,250,34);
    outputLabel.setBounds(x2,1034,150,18); outputSlider.setBounds(x2,1056,250,34);
    autoGainLabel.setBounds(48,1100,90,14); autoGainBox.setBounds(48,1118,150,28);
    qualityLabel.setBounds(394,1100,180,14); qualityBox.setBounds(394,1118,150,28);
}
