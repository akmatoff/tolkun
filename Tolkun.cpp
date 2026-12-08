#include <iostream>

#include "audio/Oscillator.h"
#include "audio/Envelope.h"
#include "audio/Synthesizer.h"

int main()
{
    constexpr double sampleRate = 44100.0;

    Synthesizer synth(sampleRate);
    synth.noteOn(69);

    for (int i = 0; i < 10; ++i)
        std::cout << synth.nextSample() << '\n';

    return 0;
}