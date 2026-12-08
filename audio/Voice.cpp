#include "Voice.h"
#include "MidiController.h"

#include <cmath>

Voice::Voice(double sampleRate)
    : oscillatorA(sampleRate),
    oscillatorB(sampleRate),
    envelope(sampleRate)
{
}

void Voice::startNote(int midiNote, const VoiceConfig& config)
{
    currentNote = midiNote;

    const double baseFrequency =
        MidiController::noteToFrequency(midiNote);

    // Oscillator A
    oscillatorA.setWaveform(config.oscillatorA.waveform);
    oscillatorA.setAmplitude(config.oscillatorA.amplitude);
    oscillatorA.setWavetablePosition(config.oscillatorA.wavetablePosition);

    const double frequencyA =
        baseFrequency * std::pow(2.0, config.oscillatorA.detune / 1200.0);

    oscillatorA.setFrequency(frequencyA);
    oscillatorA.setPhase(0.0);

    // Oscillator B
    oscillatorB.setWaveform(config.oscillatorB.waveform);
    oscillatorB.setAmplitude(config.oscillatorB.amplitude);
    oscillatorB.setWavetablePosition(config.oscillatorB.wavetablePosition);

    const double frequencyB =
        baseFrequency * std::pow(2.0, config.oscillatorB.detune / 1200.0);

    oscillatorB.setFrequency(frequencyB);
    oscillatorB.setPhase(0.0);

    // Envelope
    envelope.setAttack(config.envelope.attack);
    envelope.setDecay(config.envelope.decay);
    envelope.setSustain(config.envelope.sustain);
    envelope.setRelease(config.envelope.release);

    envelope.noteOn();

    active = true;
}

void Voice::stopNote()
{
    envelope.noteOff();
}

double Voice::nextSample()
{
    if (!active)
        return 0.0;

    const double oscillatorSample =
        oscillatorA.nextSample() +
        oscillatorB.nextSample();

    const double envelopeLevel = envelope.nextSample();

    if (envelope.isIdle())
    {
        active = false;
        currentNote = -1;
    }

    return oscillatorSample * envelopeLevel;
}

bool Voice::isActive() const
{
    return active;
}

int Voice::getCurrentNote() const
{
    return currentNote;
}