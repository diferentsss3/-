#include "PluginEditor.h"
#include <thread>

FLOWSTATEAudioProcessorEditor::FLOWSTATEAudioProcessorEditor(FLOWSTATEAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(820, 590);

    brand.setText("FLOWSTATE", juce::dontSendNotification);
    brand.setFont(juce::Font(juce::FontOptions(30.0f)));
    brand.setColour(juce::Label::textColourId, juce::Colour(0xffff334f));
    addAndMakeVisible(brand);

    subtitle.setText("AI LYRIC ASSISTANT  /  WRITE IN YOUR FLOW", juce::dontSendNotification);
    subtitle.setColour(juce::Label::textColourId, juce::Colour(0xffaaa4ad));
    addAndMakeVisible(subtitle);

    inputLabel.setText("YOUR LINE", juce::dontSendNotification);
    inputLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(inputLabel);

    lyricInput.setMultiLine(true);
    lyricInput.setReturnKeyStartsNewLine(true);
    lyricInput.setTextToShowWhenEmpty("Drop a line here…", juce::Colour(0xff77717b));
    lyricInput.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff171316));
    lyricInput.setColour(juce::TextEditor::outlineColourId, juce::Colour(0xff493039));
    lyricInput.setColour(juce::TextEditor::textColourId, juce::Colours::white);
    addAndMakeVisible(lyricInput);

    style.addItem("TRAP", 1); style.addItem("DRILL", 2);
    style.addItem("CLOUD RAP", 3); style.addItem("BOOM BAP", 4);
    style.setSelectedId(1); addAndMakeVisible(style);

    language.addItem("RU + EN + MIXED SLANG", 1);
    language.addItem("RUSSIAN", 2); language.addItem("ENGLISH", 3);
    language.setSelectedId(1); addAndMakeVisible(language);

    mode.addItem("HYBRID / AI", 1); mode.addItem("LOCAL", 2);
    mode.setSelectedId(1); addAndMakeVisible(mode);

    generateButton.setButtonText("FIND FLOW  →");
    generateButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xffe51e3a));
    generateButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    generateButton.onClick = [this] { generate(); };
    addAndMakeVisible(generateButton);

    resultsLabel.setText("AI WRITING SUGGESTIONS", juce::dontSendNotification);
    resultsLabel.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(resultsLabel);

    results.setMultiLine(true);
    results.setReadOnly(true);
    results.setScrollbarsShown(true);
    results.setColour(juce::TextEditor::backgroundColourId, juce::Colour(0xff171316));
    results.setColour(juce::TextEditor::outlineColourId, juce::Colour(0xff493039));
    results.setColour(juce::TextEditor::textColourId, juce::Colour(0xffeee8ed));
    results.setText("Start the FLOWSTATE AI backend to generate original suggestions.");
    addAndMakeVisible(results);

    copyButton.setButtonText("COPY ALL");
    copyButton.onClick = [this] { juce::SystemClipboard::copyTextToClipboard(results.getText()); };
    addAndMakeVisible(copyButton);

    status.setText("AI BACKEND: 127.0.0.1:8787", juce::dontSendNotification);
    status.setColour(juce::Label::textColourId, juce::Colour(0xffa49aa2));
    addAndMakeVisible(status);
}

void FLOWSTATEAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0d0b0d));
    g.setColour(juce::Colour(0xff24151a));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 14.0f);
    g.setColour(juce::Colour(0xff8f172b));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(8.0f), 14.0f, 1.5f);
    g.setColour(juce::Colour(0xffe51e3a));
    g.fillRect(22, 104, getWidth() - 44, 2);
}

void FLOWSTATEAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(24);
    brand.setBounds(area.removeFromTop(42));
    subtitle.setBounds(area.removeFromTop(28));
    area.removeFromTop(18);
    inputLabel.setBounds(area.removeFromTop(24));
    lyricInput.setBounds(area.removeFromTop(88));
    area.removeFromTop(12);

    auto controls = area.removeFromTop(38);
    style.setBounds(controls.removeFromLeft(150));
    controls.removeFromLeft(10);
    language.setBounds(controls.removeFromLeft(245));
    controls.removeFromLeft(10);
    mode.setBounds(controls.removeFromLeft(130));
    controls.removeFromLeft(10);
    generateButton.setBounds(controls);

    area.removeFromTop(20);
    resultsLabel.setBounds(area.removeFromTop(26));
    copyButton.setBounds(area.removeFromTop(34).removeFromRight(110));
    area.removeFromTop(6);
    results.setBounds(area.removeFromTop(205));
    status.setBounds(area.removeFromTop(30));
}

void FLOWSTATEAudioProcessorEditor::generate()
{
    const auto line = lyricInput.getText().trim();
    if (line.isEmpty())
    {
        results.setText("Write a line first.", juce::dontSendNotification);
        return;
    }

    if (mode.getSelectedId() == 2)
    {
        results.setText(
            "LOCAL mode is not an AI model yet. Choose HYBRID / AI and start the backend.",
            juce::dontSendNotification);
        status.setText("LOCAL PHONETIC ENGINE IS NOT IMPLEMENTED YET", juce::dontSendNotification);
        return;
    }

    juce::DynamicObject::Ptr payload = new juce::DynamicObject();
    payload->setProperty("line", line);
    payload->setProperty("style", style.getText());
    payload->setProperty("language", language.getText());
    payload->setProperty("count", 6);

    const auto body = juce::JSON::toString(juce::var(payload.get()));
    const auto safeThis = juce::Component::SafePointer<FLOWSTATEAudioProcessorEditor>(this);

    generateButton.setEnabled(false);
    generateButton.setButtonText("THINKING...");
    status.setText("AI IS WORKING — PLEASE WAIT", juce::dontSendNotification);

    std::thread([safeThis, body]()
    {
        juce::String responseText;
        int statusCode = 0;

        auto url = juce::URL("http://127.0.0.1:8787/v1/suggestions").withPOSTData(body);
        juce::URL::InputStreamOptions options(juce::URL::ParameterHandling::inPostData);
        options = options.withExtraHeaders("Content-Type: application/json\r\n")
                         .withConnectionTimeoutMs(60000)
                         .withStatusCode(&statusCode);

        auto stream = url.createInputStream(options);
        if (stream != nullptr)
            responseText = stream->readEntireStreamAsString();

        juce::MessageManager::callAsync([safeThis, responseText, statusCode]()
        {
            if (safeThis == nullptr)
                return;

            safeThis->generateButton.setEnabled(true);
            safeThis->generateButton.setButtonText("FIND FLOW  →");

            if (statusCode < 200 || statusCode >= 300 || responseText.isEmpty())
            {
                safeThis->results.setText(
                    "Could not reach FLOWSTATE AI. Start the backend and check its API key.\n\n"
                    + responseText,
                    juce::dontSendNotification);
                safeThis->status.setText("BACKEND ERROR  •  CHECK BACKEND WINDOW", juce::dontSendNotification);
                return;
            }

            auto parsed = juce::JSON::parse(responseText);
            if (!parsed.isObject())
            {
                safeThis->results.setText("The AI backend returned an invalid response.", juce::dontSendNotification);
                safeThis->status.setText("INVALID AI RESPONSE", juce::dontSendNotification);
                return;
            }

            const auto suggestions = parsed.getProperty("suggestions", {});
            juce::String output;
            int number = 1;

            if (auto* array = suggestions.getArray())
            {
                for (const auto& item : *array)
                {
                    const auto text = item.getProperty("text", "").toString();
                    const auto technique = item.getProperty("technique", "FLOW").toString();
                    const auto note = item.getProperty("rhyme_note", "").toString();

                    if (text.isNotEmpty())
                    {
                        output << number++ << ". " << text << "\n";
                        output << "   " << technique;
                        if (note.isNotEmpty())
                            output << "  •  " << note;
                        output << "\n\n";
                    }
                }
            }

            if (output.isEmpty())
                output = "The AI returned no suggestions. Try another prompt.";

            safeThis->results.setText(output, juce::dontSendNotification);
            safeThis->status.setText("AI CONNECTED  •  ORIGINAL SUGGESTIONS", juce::dontSendNotification);
        });
    }).detach();
}
