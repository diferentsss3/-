#pragma once
#include <JuceHeader.h>

class LyricEngine
{
public:
    enum class Mode { Local, Hybrid };
    struct Result { juce::String text; juce::String tag; };

    void setMode(Mode newMode) { mode = newMode; }
    Mode getMode() const { return mode; }

    // The VST UI calls the companion backend in Hybrid mode.
    // Provider credentials must stay on the backend, never in the plugin.
    juce::Array<Result> generate(const juce::String& line,
                                 const juce::String& style,
                                 const juce::String& language) const;

private:
    Mode mode = Mode::Hybrid;
};
