
#include "PluginProcessor.h"
#include "PluginEditor.h"

AnalogTapeAudioProcessor::AnalogTapeAudioProcessor()
    : AudioProcessor(
        BusesProperties()
            .withInput("Input", juce::AudioChannelSet::stereo(), true)
            .withOutput("Output", juce::AudioChannelSet::stereo(), true)
      ),
      parameters(*this, nullptr, "Parameters", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
AnalogTapeAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"DRIVE", 1},
        "Drive", juce::NormalisableRange<float>(0.0f, 100.0f),
        30.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"TONE", 1},
        "Tone", juce::NormalisableRange<float>(0.0f, 100.0f),
        70.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"MIX", 1},
        "Mix", juce::NormalisableRange<float>(0.0f, 100.0f),
        100.0f));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{"OUTPUT", 1},
        "Output", juce::NormalisableRange<float>(-24.0f, 12.0f),
        0.0f));

    return layout;
}

void AnalogTapeAudioProcessor::prepareToPlay(
    double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);

    currentSampleRate = sampleRate;
    tapeMemory[0] = 0.0f;
    tapeMemory[1] = 0.0f;
}

void AnalogTapeAudioProcessor::releaseResources()
{
}

void AnalogTapeAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);
    juce::ScopedNoDenormals noDenormals;

    const float drive =
        parameters.getRawParameterValue("DRIVE")->load();

    const float tone =
        parameters.getRawParameterValue("TONE")->load();

    const float mix =
        parameters.getRawParameterValue("MIX")->load() / 100.0f;

    const float output =
        juce::Decibels::decibelsToGain(
            parameters.getRawParameterValue("OUTPUT")->load());

    const float driveAmount = 1.0f + drive * 0.09f;

    const float cutoff = juce::jmap(
        tone, 6000.0f, 20000.0f);

    const float coefficient = 1.0f - std::exp(
        -2.0f * juce::MathConstants<float>::pi
        * cutoff / static_cast<float>(currentSampleRate));

    const int channels = juce::jmin(
        buffer.getNumChannels(), 2);

    for (int channel = 0; channel < channels; ++channel)
    {
        float* samples = buffer.getWritePointer(channel);
        float& memory = tapeMemory[channel];

        for (int i = 0; i < buffer.getNumSamples(); ++i)
        {
            const float dry = samples[i];

            // Magnetic tape-style saturation
            const float driven = dry * driveAmount;

            const float saturated =
                std::tanh(driven) / std::tanh(driveAmount);

            // Gentle high-frequency smoothing
            memory += coefficient * (saturated - memory);

            // Dry / Wet blend
            const float blended =
                dry * (1.0f - mix) + memory * mix;

            samples[i] = blended * output;
        }
    }

    for (int channel = channels;
         channel < buffer.getNumChannels(); ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }
}

void AnalogTapeAudioProcessor::getStateInformation(
    juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();

    std::unique_ptr<juce::XmlElement> xml(state.createXml());

    copyXmlToBinary(*xml, destData);
}

void AnalogTapeAudioProcessor::setStateInformation(
    const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(
        getXmlFromBinary(data, sizeInBytes));

    if (xml != nullptr &&
        xml->hasTagName(parameters.state.getType()))
    {
        parameters.replaceState(
            juce::ValueTree::fromXml(*xml));
    }
}

juce::AudioProcessorEditor*
AnalogTapeAudioProcessor::createEditor()
{
    return new AnalogTapeAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new AnalogTapeAudioProcessor();
}
