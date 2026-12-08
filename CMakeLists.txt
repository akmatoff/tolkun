
cmake_minimum_required(VERSION 3.22)

project(Tolkun LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/JUCE)

# JUCE plugin
juce_add_plugin(TolkunPlugin
        COMPANY_NAME "Oilonomun"
        PLUGIN_MANUFACTURER_CODE Oilo
        PLUGIN_CODE Tolk
        FORMATS VST3 Standalone
        PRODUCT_NAME "Tolkun"
        IS_SYNTH TRUE
        NEEDS_MIDI_INPUT TRUE
        NEEDS_MIDI_OUTPUT FALSE
        IS_MIDI_EFFECT FALSE
        VERSION 0.1.0
)

file(GLOB_RECURSE DSP_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/dsp/*.cpp"
)

file(GLOB_RECURSE DSP_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/dsp/*.h"
)

target_sources(TolkunPlugin
        PRIVATE
        plugin/PluginProcessor.cpp
        plugin/PluginProcessor.h
        plugin/PluginEditor.cpp
        plugin/PluginEditor.h

        ${DSP_SOURCES}
        ${DSP_HEADERS}
)

target_link_libraries(TolkunPlugin
        PRIVATE
        juce::juce_audio_utils
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
