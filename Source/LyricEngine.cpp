#include "LyricEngine.h"

juce::Array<LyricEngine::Result> LyricEngine::generate(
    const juce::String& line, const juce::String& style,
    const juce::String& language) const
{
    juce::ignoreUnused(style, language);

    juce::Array<Result> results;
    if (line.trim().isEmpty())
        results.add({ "Enter a line to get AI writing suggestions.", "INPUT" });
    else
        results.add({
            "AI backend is not connected. Start FLOWSTATE Backend on 127.0.0.1:8787.",
            "BACKEND REQUIRED"
        });

    return results;
}
