#pragma once

#include "Waveform.h"
#include "Wavetable.h"

class Oscillator
{
public:
    Oscillator(double sampleRate);

    void setFrequency(double frequency);
    void setAmplitude(double amplitude);
    void setPhase(double phase);
    void setWaveform(Waveform waveform);
    void setWavetablePosition(double position);

    double nextSample();

private:
    Waveform waveform = Waveform::Sawtooth;
    Wavetable wavetable;

    double sampleRate;
    double frequency = 440.0;
    double amplitude = 0.5;

    double phase = 0.0;
    double phaseIncrement = 0.0;

    double generateSample() const;

    void updatePhaseIncrement();
};
