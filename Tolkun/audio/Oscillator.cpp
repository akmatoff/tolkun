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

void Oscillator::updatePhaseIncrement()
{
    phaseIncrement =
        2.0 * std::numbers::pi * frequency / sampleRate;
}

double Oscillator::nextSample()
{
    double sample = amplitude * std::sin(phase);

    phase += phaseIncrement;

    if (phase >= 2.0 * std::numbers::pi)
        phase -= 2.0 * std::numbers::pi;

    return sample;
}