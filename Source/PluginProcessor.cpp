#include "PluginProcessor.h"

#include "PluginEditor.h"

VocalChainVSTAudioProcessor::VocalChainVSTAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

void VocalChainVSTAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    deEsser.prepare(sampleRate, samplesPerBlock, getTotalNumOutputChannels());
    pingPongDelay.prepare(sampleRate, samplesPerBlock, getTotalNumOutputChannels());
}

void VocalChainVSTAudioProcessor::releaseResources()
{
    deEsser.reset();
    pingPongDelay.reset();
}

bool VocalChainVSTAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
}

void VocalChainVSTAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                               juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    const auto inputChannels = getTotalNumInputChannels();
    const auto outputChannels = getTotalNumOutputChannels();

    for (auto channel = inputChannels; channel < outputChannels; ++channel)
        buffer.clear(channel, 0, buffer.getNumSamples());

    deEsser.processBlock(buffer);
    pingPongDelay.processBlock(buffer);
}

juce::AudioProcessorEditor* VocalChainVSTAudioProcessor::createEditor()
{
    return new VocalChainVSTAudioProcessorEditor(*this);
}

bool VocalChainVSTAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String VocalChainVSTAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool VocalChainVSTAudioProcessor::acceptsMidi() const
{
    return false;
}

bool VocalChainVSTAudioProcessor::producesMidi() const
{
    return false;
}

bool VocalChainVSTAudioProcessor::isMidiEffect() const
{
    return false;
}

double VocalChainVSTAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int VocalChainVSTAudioProcessor::getNumPrograms()
{
    return 1;
}

int VocalChainVSTAudioProcessor::getCurrentProgram()
{
    return 0;
}

void VocalChainVSTAudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String VocalChainVSTAudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void VocalChainVSTAudioProcessor::changeProgramName(int index, const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void VocalChainVSTAudioProcessor::getStateInformation(juce::MemoryBlock& destinationData)
{
    destinationData.reset();
}

void VocalChainVSTAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    juce::ignoreUnused(data, sizeInBytes);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VocalChainVSTAudioProcessor();
}
