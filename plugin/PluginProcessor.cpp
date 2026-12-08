
#include "PluginProcessor.h"
#include "PluginEditor.h"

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
    synthesizer = std::make_unique<Synthesizer>(sampleRate);

    VoiceConfig voiceConfig;

    voiceConfig.oscillatorA.waveform = Waveform::Sine;
    voiceConfig.oscillatorB.waveform = Waveform::Triangle;

    synthesizer->setConfig(voiceConfig);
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

    buffer.clear();

    if (!synthesizer)
        return;

    const int numSamples = buffer.getNumSamples();

    keyboardState.processNextMidiBuffer(
        midiMessages,
        0,
        buffer.getNumSamples(),
        true
    );

    // Render a range of samples.
    auto renderRange = [&](int start, int end)
    {
        for (int sample = start; sample < end; ++sample)
        {
            const auto output = static_cast<float>(
                synthesizer->nextSample()
            );

            for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
                buffer.setSample(channel, sample, output);
        }
    };

    int currentSample = 0;

    for (const auto metadata : midiMessages)
    {
        const int eventSample = juce::jlimit(
            0,
            numSamples,
            metadata.samplePosition
        );

        renderRange(currentSample, eventSample);

        const auto& message = metadata.getMessage();

        if (message.isNoteOn())
        {
            synthesizer->noteOn(message.getNoteNumber());
        }
        else if (message.isNoteOff())
        {
            synthesizer->noteOff(message.getNoteNumber());
        }

        currentSample = eventSample;
    }

    renderRange(currentSample, numSamples);
}

juce::AudioProcessorEditor*
TolkunAudioProcessor::createEditor()
{
    return new TolkunAudioProcessorEditor(*this);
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
