#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class FLOWSTATEAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit FLOWSTATEAudioProcessorEditor(FLOWSTATEAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    FLOWSTATEAudioProcessor& audioProcessor;
    juce::Label brand, subtitle, inputLabel, resultsLabel, status;
    juce::TextEditor lyricInput;
    juce::ComboBox style, language, mode;
    juce::TextButton generateButton { "FIND FLOW  →" };
    juce::TextEditor results;
    juce::TextButton copyButton { "COPY ALL" };

    void generate();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(FLOWSTATEAudioProcessorEditor)
};
