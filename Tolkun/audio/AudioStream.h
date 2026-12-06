#pragma once

#include <portaudio.h>

#include "Oscillator.h"
#include "Wavetable.h"

class AudioStream
{
public:
    bool open();
    void start();
    void stop();
    void close();
    

private:
    PaStream* stream = nullptr;
    Oscillator oscillatorA{ 44100.0 };
    Oscillator oscillatorB{ 44100.0 };

    Wavetable wavetable;

    static int audioCallback(
        const void* input,
        void* output,
        unsigned long frameCount,
        const PaStreamCallbackTimeInfo* timeInfo,
        PaStreamCallbackFlags statusFlags,
        void* userData
    );
};