#include <iostream>
#include <vector>

#include "audio/Oscillator.h"
#include "io/WavWriter.h"

int main()
{
    constexpr double sampleRate = 44100.0;
    constexpr double duration = 3.0;
    constexpr double frequency = 90;
    constexpr double amplitude = 0.5;

    const int totalSamples = static_cast<int>(sampleRate * duration);

    Oscillator oscillator(sampleRate);

    oscillator.setFrequency(frequency);
    oscillator.setAmplitude(amplitude);

    std::vector<double> samples;
    samples.reserve(totalSamples);

    for (int i = 0; i < totalSamples; i++)
    {
        samples.push_back(oscillator.nextSample());
    }

    const bool success = WavWriter::writeMono16("output/sine.wav", samples, sampleRate);

    std::cout << (success ? "WAV file created successfully!\n" : "Failed to generate WAV!\n");

    return success ? 0 : 1;
}
