#include <iostream>
#include <vector>

#include "audio/Oscillator.h"
#include "io/WavWriter.h"

int main()
{
    constexpr double sampleRate = 44100.0;
    constexpr double duration = 3.0;

    const int totalSamples = static_cast<int>(sampleRate * duration);

    Oscillator oscillator(sampleRate);

    oscillator.setFrequency(440.0);
    oscillator.setAmplitude(0.5);

    std::vector<double> samples;
    samples.reserve(totalSamples);

    for (int i = 0; i < totalSamples; i++)
    {
        samples.push_back(oscillator.nextSample());
    }

    const bool success = WavWriter::writeMono16("sine.wav", samples, sampleRate);

    std::cout << (success ? "WAV file created successfully!\n" : "Failed to generate WAV!\n");

    return success ? 0 : 1;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
