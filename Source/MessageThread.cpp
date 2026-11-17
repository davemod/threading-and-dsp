#include "MessageThread.h"

void MessageThreadProcessor::loadLongFile()
{
    const auto start = juce::Time::getMillisecondCounterHiRes();
    const bool loaded = file.load(lessonFile("long.wav"));
    result = loaded ? "Loaded 10 minutes in " + juce::String(juce::Time::getMillisecondCounterHiRes() - start, 1) + " ms"
                    : "Could not read long.wav";
}

namespace
{
class MessageEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MessageEditor(MessageThreadProcessor& p) : AudioProcessorEditor(p), processor(p)
    {
        addAndMakeVisible(load);
        load.onClick = [this] { processor.loadLongFile(); repaint(); };
        startTimerHz(60);
    }

    void resized() override { load.setBounds(getWidth() / 2 - 80, getHeight() / 2, 160, 34); }

    void paint(juce::Graphics& g) override
    {
        getLookAndFeel().drawSpinningWaitAnimation(g, juce::Colours::skyblue,
                                                  getWidth() / 2 - 24, getHeight() / 2 - 65, 48, 48);
        g.setColour(juce::Colours::white);
        g.drawText(processor.result, 0, getHeight() / 2 + 48, getWidth(), 24, juce::Justification::centred);
    }

private:
    void timerCallback() override { repaint(); }
    MessageThreadProcessor& processor;
    juce::TextButton load { "Load long file" };
};
}
juce::AudioProcessorEditor* MessageThreadProcessor::createEditor() { return new MessageEditor(*this); }
