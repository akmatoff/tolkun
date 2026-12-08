#pragma once

class Envelope
{
public:
    explicit Envelope(double sampleRate);

    void setAttack(double seconds);
    void setDecay(double seconds);
    void setSustain(double level);
    void setRelease(double seconds);

    void noteOn();
    void noteOff();

    double nextSample();

    bool isIdle() const;

private:
    enum class Stage
    {
        Idle,
        Attack,
        Decay,
        Sustain,
        Release
    };

    Stage stage = Stage::Idle;

    double sampleRate;

    double attack = 0.1;
    double decay = 0.3;
    double sustain = 0.6;
    double release = 0.5;

    double currentLevel = 0.0;
    double releaseRate = 0.0;
};