#include "Envelope.h"

#include <algorithm>

Envelope::Envelope(const double sampleRate)
	: sampleRate(sampleRate)
{}

void Envelope::setAttack(const double seconds)
{
	attack = std::max(0.0, seconds);
}

void Envelope::setDecay(const double seconds)
{
	decay = std::max(0.0, seconds);
}

void Envelope::setSustain(const double level)
{
	sustain = std::max(0.0, std::min(level, 1.0));
}

void Envelope::setRelease(const double seconds)
{
	release = std::max(0.0, seconds);
}

void Envelope::noteOn()
{
	currentLevel = 0.0;
	stage = Stage::Attack;
}

void Envelope::noteOff()
{
	if (stage == Stage::Idle)
		return;

	if (release <= 0.0)
	{
		currentLevel = 0.0;
		stage = Stage::Idle;
		return;
	}

	releaseRate = currentLevel / (release * sampleRate);
	stage = Stage::Release;
}

double Envelope::nextSample()
{
	switch (stage)
	{
	case Stage::Idle:
		currentLevel = 0.0;
		break;

	case Stage::Attack:
		if (attack <= 0.0)
		{
			currentLevel = 1.0;
			stage = Stage::Decay;
		}
		else
		{
			currentLevel += 1.0 / (attack * sampleRate);

			if (currentLevel >= 1.0)
			{
				currentLevel = 1.0;
				stage = Stage::Decay;
			}
		}
		break;

	case Stage::Decay:
		if (decay <= 0.0)
		{
			currentLevel = sustain;
			stage = Stage::Sustain;
		}
		else
		{
			currentLevel -= (1.0 - sustain) / (decay * sampleRate);

			if (currentLevel <= sustain)
			{
				currentLevel = sustain;
				stage = Stage::Sustain;
			}
		}
		break;

	case Stage::Sustain:
		currentLevel = sustain;
		break;

	case Stage::Release:
		currentLevel -= releaseRate;

		if (currentLevel <= 0.0)
		{
			currentLevel = 0.0;
			stage = Stage::Idle;
		}
		break;
	}

	return currentLevel;
}

bool Envelope::isIdle() const
{
	return stage == Stage::Idle;
}