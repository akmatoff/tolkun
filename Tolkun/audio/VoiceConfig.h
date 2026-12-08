#pragma once

#include "OscillatorConfig.h"
#include "EnvelopeConfig.h"

struct VoiceConfig
{
    OscillatorConfig oscillatorA;
    OscillatorConfig oscillatorB;

    EnvelopeConfig envelope;
};