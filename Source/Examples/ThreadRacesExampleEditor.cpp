#include "ThreadRacesExampleEditor.h"

ThreadRacesExampleEditor::ThreadRacesExampleEditor(ThreadRacesExampleProcessor& p) : AudioProcessorEditor(p), processor(p)
{
    addAndMakeVisible(start);
    start.onClick = [this] { processor.start(); update(); };
    startTimerHz(25);
    update();
}

void ThreadRacesExampleEditor::resized() { start.setBounds(getWidth() / 2 - 60, getHeight() / 2 + 30, 120, 34); }

void ThreadRacesExampleEditor::paint(juce::Graphics& g)
{
    g.setColour(juce::Colours::white);
    g.setFont(30.0f);
    g.drawText(value, 0, getHeight() / 2 - 44, getWidth(), 40, juce::Justification::centred);
    g.setFont(16.0f);
    g.drawText("Expected 20,000", 0, getHeight() / 2, getWidth(), 24, juce::Justification::centred);
}

void ThreadRacesExampleEditor::timerCallback() { update(); }

void ThreadRacesExampleEditor::update()
{
    auto busy = processor.running();
    start.setEnabled(!busy);
    value = busy ? "Running..." : juce::String(juce::jmax(0, processor.lastResult()));
    repaint();
}
