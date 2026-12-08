
#include "PluginProcessor.h"

namespace juce {
    class MidiBuffer;
}

TolkunAudioProcessor::TolkunAudioProcessor()
    : AudioProcessor(
        BusesProperties()
            .withOutput("Output", juce::AudioChannelSet::stereo(), true)
    )
{
}

void TolkunAudioProcessor::prepareToPlay(
    double sampleRate,
    int samplesPerBlock
)
{
    // We'll initialize our synthesizer here.
}

void TolkunAudioProcessor::releaseResources()
{
    // Nothing to release yet.
}

bool TolkunAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts
) const
{
    const auto output = layouts.getMainOutputChannelSet();

    return output == juce::AudioChannelSet::mono()
        || output == juce::AudioChannelSet::stereo();
}

void TolkunAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages
)
{
    juce::ScopedNoDenormals noDenormals;

    // This is an instrument, so we generate our own audio.
    buffer.clear();

    // MIDI processing will go here.
}

juce::AudioProcessorEditor*
TolkunAudioProcessor::createEditor()
{
    return new juce::GenericAudioProcessorEditor(*this);
}

bool TolkunAudioProcessor::hasEditor() const
{
    return true;
}

const juce::String TolkunAudioProcessor::getName() const
{
    return "Tolkun";
}

bool TolkunAudioProcessor::acceptsMidi() const
{
    return true;
}

bool TolkunAudioProcessor::producesMidi() const
{
    return false;
}

bool TolkunAudioProcessor::isMidiEffect() const
{
    return false;
}

double TolkunAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TolkunAudioProcessor::getNumPrograms()
{
    return 1;
}

int TolkunAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TolkunAudioProcessor::setCurrentProgram(int index)
{
}

const juce::String TolkunAudioProcessor::getProgramName(int index)
{
    return {};
}

void TolkunAudioProcessor::changeProgramName(
    int index,
    const juce::String& newName
)
{
}

void TolkunAudioProcessor::getStateInformation(
    juce::MemoryBlock& destData
)
{
}

void TolkunAudioProcessor::setStateInformation(
    const void* data,
    int sizeInBytes
)
{
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TolkunAudioProcessor();
}
