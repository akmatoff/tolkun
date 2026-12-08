cmake_minimum_required(VERSION 3.22)

project(Tolkun LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)

add_executable(Tolkun
        Tolkun.cpp
        audio/Oscillator.cpp
        audio/Envelope.cpp
        audio/Synthesizer.cpp
        Tolkun.cpp
        audio/Envelope.h
        audio/EnvelopeConfig.h
        audio/MidiController.cpp
        audio/MidiController.h
        audio/Oscillator.h
        audio/OscillatorConfig.h
        audio/Synthesizer.h
        audio/Voice.cpp
        audio/Voice.h
        audio/VoiceConfig.h
        audio/Waveform.h
        audio/WaveformGenerator.cpp
        audio/WaveformGenerator.h
        audio/Wavetable.cpp
        audio/Wavetable.h
        io/WavWriter.cpp
        io/WavWriter.h
)
add_subdirectory(external/JUCE)
juce_add_plugin(TolkunPlugin
        COMPANY_NAME "Oilonomun"
        PLUGIN_MANUFACTURER_CODE Oilo
        PLUGIN_CODE Tolk
        FORMATS VST3
        PRODUCT_NAME "Tolkun"
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        VERSION 0.1.0
)