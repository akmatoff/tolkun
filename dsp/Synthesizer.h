#pragma once

#include "Voice.h"
#include "VoiceConfig.h"

#include <array>
#include <cstddef>

class Synthesizer
{
public:
    static constexpr std::size_t maxVoices = 8;

    explicit Synthesizer(double sampleRate);

    void noteOn(int midiNote);
    void noteOff(int midiNote);

    double nextSample();

    void setConfig(const VoiceConfig& config);

private:
    std::array<Voice, maxVoices> voices;

    std::size_t nextVoiceIndex = 0;

    VoiceConfig config;
};