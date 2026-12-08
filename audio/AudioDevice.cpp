#include "AudioDevice.h"
#include <iostream>
#include <portaudio.h>

void AudioDevice::listDevices()
{
    PaError error = Pa_Initialize();

    if (error != paNoError)
    {
        std::cout << "PortAudio initialization failed: "
            << Pa_GetErrorText(error) << '\n';
        return;
    }

    int deviceCount = Pa_GetDeviceCount();

    std::cout << "Available audio devices:\n\n";

    for (int i = 0; i < deviceCount; ++i)
    {
        const PaDeviceInfo* deviceInfo = Pa_GetDeviceInfo(i);

        std::cout << i << ": " << deviceInfo->name << '\n';

        if (deviceInfo->maxInputChannels > 0)
            std::cout << "   Input channels: "
            << deviceInfo->maxInputChannels << '\n';

        if (deviceInfo->maxOutputChannels > 0)
            std::cout << "   Output channels: "
            << deviceInfo->maxOutputChannels << '\n';
    }

    Pa_Terminate();
}