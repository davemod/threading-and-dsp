#include "MessageThreadExampleEditor.h"

MessageThreadExampleEditor::MessageThreadExampleEditor(MessageThreadExampleProcessor& p) : AudioProcessorEditor(p), processor(p)
{
    addAndMakeVisible(load);
    load.onClick = [this] { 
        // ==========================================================================
        // EXAMPLE 1: run a function on an anonymous thread using juce::Thread::launch
        // ==========================================================================

        // !!! ATTENTION !!!
        // Capturing 'this' does not keep the editor alive.
        // Closing the editor while this thread runs can leave a dangling pointer.

        // juce::Thread::launch ([this](){
        //     DBG ("HEY HOOOOOO");
        //     processor.loadLongFile();
        //     // Acquires the message-manager lock before calling repaint().
        //     // Deadlock is possible if the message thread is waiting for this worker.
        //     // It also does not protect the earlier write to processor.result.
        //     juce::MessageManagerLock mml;
        //     repaint(); 
        // });

        // ==========================================================================
        // EXAMPLE 2: run the function on a dedicated named thread using a class
        // deriving from juce::Thread
        // ==========================================================================

        // fileLoader = std::make_unique<FileLoader> ( [this](){ processor.loadLongFile (); });

        // ==========================================================================
        // EXAMPLE 3: run on a pool of threads by adding jobs to a juce::ThreadPool.
        // ==========================================================================



        fileLoaderPool.addJob ([this](){
            // !!! ATTENTION !!!
            // Repeated clicks can start overlapping loads into the same buffer
            // within processor.loadLongFile().
            // Those concurrent writes need synchronisation. This example deliberately
            // leaves that problem unresolved to focus on moving work between threads.

            // loadLongFile() also writes processor.result.
            // paint() reads that String on the message thread.
            // Moving the call creates a data race on this shared result.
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
