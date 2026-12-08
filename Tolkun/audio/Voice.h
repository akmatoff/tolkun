#pragma once

#include "Oscillator.h"
#include "Envelope.h"
#include "VoiceConfig.h"

class Voice
{
public:
    explicit Voice(double sampleRate);

    void startNote(int midiNote, const VoiceConfig& config);
    void stopNote();

    double nextSample();

    int getCurrentNote() const;

    bool isActive() const;


private:
    Oscillator oscillatorA;
    Oscillator oscillatorB;
    Envelope envelope;

    int currentNote = -1;
    bool active = false;
};
