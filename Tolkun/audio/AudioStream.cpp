#include "AudioStream.h"
#include <iostream>

bool AudioStream::open()
{
    PaError error = Pa_Initialize();

    if (error != paNoError)
    {
        std::cout << "Initialization failed: "
            << Pa_GetErrorText(error) << '\n';
        return false;
    }

    PaStreamParameters outputParameters{};

    outputParameters.device = Pa_GetDefaultOutputDevice();

    if (outputParameters.device == paNoDevice)
    {
        std::cout << "No default output device found.\n";
        Pa_Terminate();
        return false;
    }

    const PaDeviceInfo* deviceInfo =
        Pa_GetDeviceInfo(outputParameters.device);

    outputParameters.channelCount = 2;
    outputParameters.sampleFormat = paFloat32;
    outputParameters.suggestedLatency =
        deviceInfo->defaultLowOutputLatency;
    outputParameters.hostApiSpecificStreamInfo = nullptr;

    error = Pa_OpenStream(
        &stream,
        nullptr,
        &outputParameters,
        44100,
        512,
        paClipOff,
        &AudioStream::audioCallback,
        this
    );

    if (error != paNoError)
    {
        std::cout << "Stream opening failed: "
            << Pa_GetErrorText(error) << '\n';

        Pa_Terminate();
        return false;
    }

    std::cout << "Audio stream opened successfully!\n";
    return true;
}

bool AudioStream::initSynth()
{
    VoiceConfig config;

    config.oscillatorA.waveform = Waveform::Wavetable;
    config.oscillatorA.amplitude = 0.25;
    config.oscillatorA.wavetablePosition = 0.0;

    config.oscillatorB.waveform = Waveform::Sine;
    config.oscillatorB.amplitude = 0.25;

    synthesizer.setConfig(config);

    synthesizer.noteOn(69);

    return true;
}

void AudioStream::start()
{
    Pa_StartStream(stream);
}

void AudioStream::stop()
{
    Pa_StopStream(stream);
}

void AudioStream::close()
{
    if (stream != nullptr)
    {
        Pa_CloseStream(stream);
        stream = nullptr;
    }

    Pa_Terminate();
}

int AudioStream::audioCallback(
    const void* input,
    void* output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void* userData
)
{
    constexpr int channelCount = 2;

    // Get access to the AudioStream instance that opened this stream.
    auto* audioStream = static_cast<AudioStream*>(userData);

    // Interpret the output buffer as an array of 32-bit floating-point samples.
    auto* outputSamples = static_cast<float*>(output);

    // Generate audio frames.
    for (unsigned long i = 0; i < frameCount; ++i)
    {
        const float sample = static_cast<float>(audioStream->synthesizer.nextSample());
            
        // Each stereo frame contains two samples: left and right;
        const int leftChannelIndex = i * channelCount;
        const int rightChannelIndex = leftChannelIndex + 1;

        outputSamples[leftChannelIndex] = sample;
        outputSamples[rightChannelIndex] = sample;
    }
       
    // Tell PortAudio to continue requesting audio.
    return paContinue;
}