#include <iostream>
#include <vector>

#include "audio/Oscillator.h"
#include "io/WavWriter.h"
#include "audio/AudioDevice.h"
#include "audio/AudioStream.h"
#include "audio/MidiController.h"
#include "audio/Wavetable.h"

int main()

{
    AudioStream audio;

    if (!audio.initSynth())
        return 1;

    if (!audio.open())
        return 1;

    audio.start();

    std::cout << "Press Enter to exit...\n";
    std::cin.get();

    audio.stop();
    audio.close();

    return 0;
}
