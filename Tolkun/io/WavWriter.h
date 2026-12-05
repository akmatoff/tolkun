#pragma once

#include <cstdint>
#include <string>
#include <vector>

class WavWriter
{
public:
	static bool writeMono16(const std::string& filename, const std::vector<double>& samples, int sampleRate);
};