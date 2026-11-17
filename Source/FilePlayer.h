#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

class FilePlayer
{
public:
    FilePlayer();
    ~FilePlayer();
    bool open(const juce::File&);
    void toggle();
    void render(juce::AudioBuffer<float>&);
    juce::String name;
    juce::AudioTransportSource transport;
private:
    juce::AudioFormatManager formats;
    juce::TimeSliceThread readAhead { "Playback file reader" };
    std::unique_ptr<juce::AudioFormatReaderSource> reader;
    std::atomic<bool> loaded { false };
};

class PlaybackBar final : public juce::Component, public juce::FileDragAndDropTarget, private juce::Timer
{
public:
    explicit PlaybackBar(FilePlayer&);
    bool isInterestedInFileDrag(const juce::StringArray&) override;
    void filesDropped(const juce::StringArray&, int, int) override;
    void resized() override;
private:
    void timerCallback() override;
    FilePlayer& player;
    juce::TextButton play { "Play" };
    juce::Label label;
    juce::Slider position;
};
