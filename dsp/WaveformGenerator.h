#pragma once 

#include "Waveform.h"

class WaveformGenerator
{
public:
	static double generate(
		Waveform waveform,
		double phase,
		double amplitude = 1.0
	);
};