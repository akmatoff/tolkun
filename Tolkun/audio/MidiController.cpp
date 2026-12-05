#include "MidiController.h"
#include <cmath>

double MidiController::noteToFrequency(int noteNumber)
{
	constexpr double referenceFrequency = 440.0;
	constexpr int referenceNoteNumber = 69; // A4
	constexpr double semitonesPerOctave = 12.0;

	return referenceFrequency * std::pow(2.0, (noteNumber - referenceNoteNumber) / semitonesPerOctave);
}