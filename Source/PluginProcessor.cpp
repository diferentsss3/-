#include "PluginProcessor.h"
#include "PluginEditor.h"

FLOWSTATEAudioProcessor::FLOWSTATEAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

bool FLOWSTATEAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void FLOWSTATEAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    // FLOWSTATE is a MIDI/audio-effect-free writing assistant: pass audio through unchanged.
    juce::ignoreUnused(buffer);
}

juce::AudioProcessorEditor* FLOWSTATEAudioProcessor::createEditor()
{
    return new FLOWSTATEAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new FLOWSTATEAudioProcessor();
}
