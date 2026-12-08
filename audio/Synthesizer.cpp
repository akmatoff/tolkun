
#include "Synthesizer.h"

Synthesizer::Synthesizer(double sampleRate)
    : voices{
        Voice(sampleRate),
        Voice(sampleRate),
        Voice(sampleRate),
        Voice(sampleRate),
        Voice(sampleRate),
        Voice(sampleRate),
        Voice(sampleRate),
        Voice(sampleRate)
    }
{
}

void Synthesizer::noteOn(int midiNote)
{
    Voice* selectedVoice = nullptr;

    for (std::size_t i = 0; i < maxVoices; ++i)
    {
        const std::size_t index =
            (nextVoiceIndex + i) % maxVoices;

        if (!voices[index].isActive())
        {
            selectedVoice = &voices[index];
            nextVoiceIndex = (index + 1) % maxVoices;
            break;
        }
    }

    // If every voice is busy, reuse the next voice.
    if (selectedVoice == nullptr)
    {
        selectedVoice = &voices[nextVoiceIndex];
        nextVoiceIndex = (nextVoiceIndex + 1) % maxVoices;
    }

    selectedVoice->startNote(midiNote, config);
}

void Synthesizer::noteOff(int midiNote)
{
    for (auto& voice : voices)
    {
        if (voice.isActive() &&
            voice.getCurrentNote() == midiNote)
        {
            voice.stopNote();
        }
    }
}

double Synthesizer::nextSample()
{
    double mixedSample = 0.0;

    for (auto& voice : voices)
    {
        mixedSample += voice.nextSample();
    }

    return mixedSample;
}

void Synthesizer::setConfig(const VoiceConfig& newConfig)
{
    config = newConfig;
}
