#pragma once

#include <vector>

class Wavetable
{
public:
    Wavetable();

    int getFrameCount() const;

    const std::vector<double>& getFrame(int frameIndex) const;

    void setPosition(double position);

    double getSample(int sampleIndex) const;

    double getSampleAtPhase(double phase) const;

private:
    static constexpr int frameSize = 2048;

    double position = 0.0;

    std::vector<std::vector<double>> frames;

    void generateFrames();
};