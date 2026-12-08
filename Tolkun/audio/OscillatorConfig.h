
#pragma once

#include "Waveform.h"

struct OscillatorConfig
{
    Waveform waveform = Waveform::Sawtooth;

    double amplitude = 0.5;
    double detune = 0.0; // Cents

    double wavetablePosition = 0.0;
};
