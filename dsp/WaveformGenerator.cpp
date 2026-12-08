#include "WaveformGenerator.h"

#include <cmath>
#include <numbers>

double WaveformGenerator::generate(
    Waveform waveform,
    double phase,
    double amplitude
)
{
    constexpr double halfCycle = std::numbers::pi;
    const double normalizedPhase = phase / halfCycle;

    switch (waveform)
    {
    case Waveform::Sine:
        return amplitude * std::sin(phase);

    case Waveform::Square:
        return phase < halfCycle
            ? amplitude
            : -amplitude;

    case Waveform::Sawtooth:
        return amplitude * (
            2.0 * normalizedPhase - 1.0
            );

    case Waveform::Triangle:
        return amplitude * (
            1.0 - 2.0 * std::abs(normalizedPhase - 1.0)
            );
    }

    return 0.0;
}