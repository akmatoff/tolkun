#include "Oscillator.h"

#include <cmath>
#include <numbers>

Oscillator::Oscillator(double sampleRate)
	: sampleRate(sampleRate)
{
	updatePhaseIncrement();
}

void Oscillator::setFrequency(double frequency)
{
	this->frequency = frequency;
	updatePhaseIncrement();
}

void Oscillator::setAmplitude(double amplitude)
{
	this->amplitude = amplitude;
}

void Oscillator::setPhase(double phase)
{
    this->phase = phase;
}

void Oscillator::setWaveform(Waveform waveform)
{
    this->waveform = waveform;
}

void Oscillator::updatePhaseIncrement()
{
    phaseIncrement =
        2.0 * std::numbers::pi * frequency / sampleRate;
}

double Oscillator::generateSample() const
{
    constexpr double halfCycle = std::numbers::pi;
    constexpr double maximumAmplitude = 1.0;

    const double normalizedPhase = phase / halfCycle;

    switch (waveform)
    {
    case Waveform::Sine:
        return amplitude * std::sin(phase);

    case Waveform::Square:
        return phase < halfCycle ? amplitude : -amplitude;

    case Waveform::Sawtooth:
        return amplitude * (2.0 * normalizedPhase - maximumAmplitude);

    case Waveform::Triangle:
        return amplitude * (maximumAmplitude - 2.0 * std::abs(normalizedPhase - 1.0));
    }

    return 0.0;
}

double Oscillator::nextSample()
{
    const double sample = generateSample();

    phase += phaseIncrement;

    if (phase >= 2.0 * std::numbers::pi)
        phase -= 2.0 * std::numbers::pi;

    return sample;
}