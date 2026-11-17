#include "FilePlayer.h"

FilePlayer::FilePlayer()
{
    formats.registerBasicFormats();
    readAhead.startThread();
}

FilePlayer::~FilePlayer()
{
    transport.setSource(nullptr);
    readAhead.stopThread(-1);
}

bool FilePlayer::open(const juce::File& file)
{
    std::unique_ptr<juce::AudioFormatReader> newReader(formats.createReaderFor(file));
    if (!newReader) return false;
    const auto rate = newReader->sampleRate;
    auto source = std::make_unique<juce::AudioFormatReaderSource>(newReader.release(), true);
    transport.setSource(source.get(), 32768, &readAhead, rate);
    reader = std::move(source);
    name = file.getFileName();
    loaded = true;
    return true;
}

void FilePlayer::toggle()
{
    if (transport.isPlaying()) transport.stop();
    else if (loaded)
    {
        if (transport.hasStreamFinished() || transport.getCurrentPosition() >= transport.getLengthInSeconds())
            transport.setPosition(0);
        transport.start();
    }
}

void FilePlayer::render(juce::AudioBuffer<float>& audio)
{
    if (loaded)
        transport.getNextAudioBlock({&audio, 0, audio.getNumSamples()});
}

PlaybackBar::PlaybackBar(FilePlayer& source) : player(source)
{
    addAndMakeVisible(play);
    addAndMakeVisible(label);
    addAndMakeVisible(position);
    label.setText(player.name.isEmpty() ? "Drop an audio file here" : player.name, juce::dontSendNotification);
    play.onClick = [this] { player.toggle(); };
    position.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    position.onValueChange = [this] { player.transport.setPosition(position.getValue()); };
    timerCallback();
    startTimerHz(15);
}

bool PlaybackBar::isInterestedInFileDrag(const juce::StringArray& files) { return files.size() == 1; }

void PlaybackBar::filesDropped(const juce::StringArray& files, int, int)
{
    if (files.size() == 1)
        label.setText(player.open(juce::File(files[0])) ? player.name : "Could not read this file", juce::dontSendNotification);
    timerCallback();
}

void PlaybackBar::timerCallback()
{
    auto length = player.transport.getLengthInSeconds();
    play.setEnabled(length > 0);
    play.setButtonText(player.transport.isPlaying() ? "Pause" : "Play");
    position.setEnabled(length > 0);
    position.setRange(0, juce::jmax(0.01, length));
    if (!position.isMouseButtonDown())
        position.setValue(player.transport.getCurrentPosition(), juce::dontSendNotification);
}

void PlaybackBar::resized()
{
    auto area = getLocalBounds().reduced(4);
    play.setBounds(area.removeFromLeft(70));
    label.setBounds(area.removeFromLeft(area.getWidth() / 2));
    position.setBounds(area);
}
