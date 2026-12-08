#include "Oscillator.h"
#include "WaveformGenerator.h"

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
    if (waveform == Waveform::Wavetable) {
        return amplitude * wavetable.getSampleAtPhase(phase);
    }

    return WaveformGenerator::generate(waveform, phase, amplitude);
}

double Oscillator::nextSample()
{
    const double sample = generateSample();

    phase += phaseIncrement;

    if (phase >= 2.0 * std::numbers::pi)
        phase -= 2.0 * std::numbers::pi;

    return sample;
}

void Oscillator::setWavetablePosition(double position)
{
    wavetable.setPosition(position);
}