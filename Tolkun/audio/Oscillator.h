#pragma once

class Oscillator
{
public:
    Oscillator(double sampleRate);

    void setFrequency(double frequency);
    void setAmplitude(double amplitude);

    double nextSample();

private:
    double sampleRate;
    double frequency = 440.0;
    double amplitude = 0.5;

    double phase = 0.0;
    double phaseIncrement = 0.0;

    void updatePhaseIncrement();
};
