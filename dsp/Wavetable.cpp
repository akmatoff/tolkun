#include "Wavetable.h"
#include "WaveformGenerator.h"

#include <cmath>
#include <numbers>
#include <algorithm>

Wavetable::Wavetable()
{
	constexpr int frameCount = 4;

	frames.resize(frameCount);

	for (auto& frame : frames)
	{
		frame.resize(frameSize);
	}

	generateFrames();
}

void Wavetable::generateFrames()
{
	constexpr double fullCycle = std::numbers::pi * 2.0;

	constexpr Waveform waveforms[] = {
		Waveform::Sine,
		Waveform::Triangle,
		Waveform::Sawtooth,
		Waveform::Square
	};

	for (int frameIndex = 0; frameIndex < frames.size(); frameIndex++)
	{
		for (int sampleIndex = 0; sampleIndex < frameSize; ++sampleIndex)
		{
			const double phase = fullCycle * sampleIndex / frameSize;

			frames[frameIndex][sampleIndex] = WaveformGenerator::generate(
				waveforms[frameIndex],
				phase
			);
		}
	}
}

int Wavetable::getFrameCount() const
{
	return static_cast<int>(frames.size());
}

const std::vector<double>& Wavetable::getFrame(int frameIndex) const
{
	return frames.at(frameIndex);
}

void Wavetable::setPosition(double position)
{
	this->position = std::clamp(
		position,
		0.0,
		static_cast<double>(frames.size() - 1)
	);
}

double Wavetable::getSample(int sampleIndex) const
{
	const int firstFrame = static_cast<int>(position);
	const int secondFrame = std::min(
		firstFrame + 1,
		static_cast<int>(frames.size()) - 1
	);

	const double blend = position - firstFrame;

	const double firstSample = frames[firstFrame][sampleIndex];
	const double secondSample = frames[secondFrame][sampleIndex];

	return firstSample + (secondSample - firstSample) * blend;
}

double Wavetable::getSampleAtPhase(double phase) const
{
	constexpr double fullCycle = 2.0 * std::numbers::pi;

	const double tablePosition = phase / fullCycle * frameSize;

	const int firstSample = static_cast<int>(tablePosition);
	const int secondSample = (firstSample + 1) % frameSize;

	const double blend = tablePosition - firstSample;

	const double firstValue = getSample(firstSample);
	const double secondValue = getSample(secondSample);

	return firstValue + (secondValue - firstValue) * blend;
}