#pragma once
#include "MessageThreadExampleProcessor.h"

class FileLoader : public juce::Thread
{
public:
    FileLoader (std::function<void()> functionToCall) 
    :
    juce::Thread ("FileLoaderThread"),
    functionToCallOnThread (functionToCall)
    {
        startThread ();
    }

    ~FileLoader ()
    {
        // Requests an exit and waits up to 500 ms.
        // The file read does not check threadShouldExit(), so it may still be running.
        // On timeout, JUCE may forcibly terminate it during a read or allocation.
        stopThread (500);
    }

    void run () override
    {
        // while (! threadShouldExit ())
        // {
        // }

        if (functionToCallOnThread)
            functionToCallOnThread ();
    }

private:
    std::function<void()> functionToCallOnThread;
};

class MessageThreadExampleEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MessageThreadExampleEditor(MessageThreadExampleProcessor& p);

    void resized() override;

    void paint(juce::Graphics& g) override;

private:
    void timerCallback() override;
    MessageThreadExampleProcessor& processor;
    juce::TextButton load { "Load long file" };
    
    std::unique_ptr<FileLoader> fileLoader;
    juce::ThreadPool fileLoaderPool{ juce::ThreadPoolOptions ().withThreadName ("FileLoaderPool") };
};
