
#include "PluginEditor.h"

TolkunAudioProcessorEditor::TolkunAudioProcessorEditor(
    TolkunAudioProcessor& processor
)
    : AudioProcessorEditor(processor),
      keyboard(processor.getKeyboardState(),
               juce::MidiKeyboardComponent::horizontalKeyboard)
{
    addAndMakeVisible(keyboard);

    keyboard.setKeyPressBaseOctave(4);

    setSize(600, 180);
}

void TolkunAudioProcessorEditor::resized()
{
    keyboard.setBounds(getLocalBounds().reduced(10));
}
