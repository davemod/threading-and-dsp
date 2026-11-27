#include "MessageThreadExampleEditor.h"

MessageThreadExampleEditor::MessageThreadExampleEditor(MessageThreadExampleProcessor& p) : AudioProcessorEditor(p), processor(p)
{
    addAndMakeVisible(load);
    load.onClick = [this] { 
        // juce::Thread::launch ([this](){
        //     DBG ("HEY HOOOOOO");
        //     processor.loadLongFile();
        //     juce::MessageManagerLock mml;
        //     repaint(); 
        // });

        // fileLoader = std::make_unique<FileLoader> ( [this](){ processor.loadLongFile (); });
        fileLoaderPool.addJob ([this](){
            processor.loadLongFile ();
        });
    };


    startTimerHz(60);
}

void MessageThreadExampleEditor::resized() { load.setBounds(getWidth() / 2 - 80, getHeight() / 2, 160, 34); }

void MessageThreadExampleEditor::paint(juce::Graphics& g)
{
    getLookAndFeel().drawSpinningWaitAnimation(g, juce::Colours::skyblue,
                                              getWidth() / 2 - 24, getHeight() / 2 - 65, 48, 48);
    g.setColour(juce::Colours::white);
    g.drawText(processor.result, 0, getHeight() / 2 + 48, getWidth(), 24, juce::Justification::centred);
}

void MessageThreadExampleEditor::timerCallback() { repaint(); }
