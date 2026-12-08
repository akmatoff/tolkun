#pragma once

#include <portaudio.h>
#include "Synthesizer.h"

class AudioStream
{
public:
    bool initSynth();
    bool open();
    void start();
    void stop();
    void close();

private:
    static constexpr double sampleRate = 44100.0;

    PaStream* stream = nullptr;
    Synthesizer synthesizer{ sampleRate };

    static int audioCallback(
        const void* input,
        void* output,
        unsigned long frameCount,
        const PaStreamCallbackTimeInfo* timeInfo,
        PaStreamCallbackFlags statusFlags,
        void* userData
    );
};