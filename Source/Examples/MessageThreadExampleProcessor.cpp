#include "MessageThreadExampleProcessor.h"
#include "MessageThreadExampleEditor.h"

void MessageThreadExampleProcessor::loadLongFile()
{
    const auto start = juce::Time::getMillisecondCounterHiRes();
    const bool loaded = file.load(lessonFile("long.wav"));
    result = loaded ? "Loaded 10 minutes in " + juce::String(juce::Time::getMillisecondCounterHiRes() - start, 1) + " ms"
                    : "Could not read long.wav";
}

juce::AudioProcessorEditor* MessageThreadExampleProcessor::createEditor() { return new MessageThreadExampleEditor(*this); }
