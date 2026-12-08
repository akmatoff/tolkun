
#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include "PluginProcessor.h"

class TolkunAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit TolkunAudioProcessorEditor(TolkunAudioProcessor& processor);

    void resized() override;

private:
    juce::MidiKeyboardComponent keyboard;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        TolkunAudioProcessorEditor
    )
};
