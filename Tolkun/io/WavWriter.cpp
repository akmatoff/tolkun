#include "WavWriter.h"

#include <algorithm>
#include <fstream>
#include <cstdint>

bool WavWriter::writeMono16(
	const std::string& filename,
	const std::vector<double>& samples,
	int sampleRate
) {
	std::ofstream file(filename, std::ios::binary);

	if (!file) return false;

	const int16_t channels = 1;
	const int16_t bitsPerSample = 16;
	const int16_t blockAlign = channels * (bitsPerSample / 8);
	const int32_t byteRate = sampleRate * blockAlign;

	const int32_t dataSize = static_cast<int32_t>(samples.size() * blockAlign);

	const int32_t fileSize = 36 + dataSize;

    // RIFF header
    file.write("RIFF", 4);
    file.write(reinterpret_cast<const char*>(&fileSize), 4);
    file.write("WAVE", 4);

    // Format chunk
    file.write("fmt ", 4);

    const int32_t subchunk1Size = 16;
    const int16_t audioFormat = 1;

    file.write(reinterpret_cast<const char*>(&subchunk1Size), 4);
    file.write(reinterpret_cast<const char*>(&audioFormat), 2);
    file.write(reinterpret_cast<const char*>(&channels), 2);
    file.write(reinterpret_cast<const char*>(&sampleRate), 4);
    file.write(reinterpret_cast<const char*>(&byteRate), 4);
    file.write(reinterpret_cast<const char*>(&blockAlign), 2);
    file.write(reinterpret_cast<const char*>(&bitsPerSample), 2);

    // Data chunk
    file.write("data", 4);
    file.write(reinterpret_cast<const char*>(&dataSize), 4);

    for (double sample : samples)
    {
        const double clamped = std::clamp(sample, -1.0, 1.0);

        const int16_t pcmSample =
            static_cast<int16_t>(clamped * 32767.0);

        file.write(
            reinterpret_cast<const char*>(&pcmSample),
            sizeof(pcmSample)
        );
    }

    return file.good();
}