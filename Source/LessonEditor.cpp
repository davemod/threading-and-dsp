#include "LessonEditor.h"

LessonEditor::LessonEditor(LessonProcessor& p) : AudioProcessorEditor(p), lesson(p)
{
    if (p.player)
    {
        bar = std::make_unique<PlaybackBar>(*p.player);
        addAndMakeVisible(*bar);
    }
    for (int i = 0; i < 4; ++i)
    {
        auto& button = buttons[static_cast<size_t>(i)];
        addAndMakeVisible(button);
        button.setButtonText(juce::String(i + 1) + ". " + p.examples[static_cast<size_t>(i)]->getName());
        button.onClick = [this, i] { lesson.selected = i; refresh(); };
    }
    setSize(840, 360);
    refresh();
    startTimerHz(15);
}

void LessonEditor::paint(juce::Graphics& g) { g.fillAll(juce::Colour(0xff232830)); }

void LessonEditor::resized()
{
    auto area = getLocalBounds().reduced(10);
    if (bar) bar->setBounds(area.removeFromTop(40));
    auto row = area.removeFromTop(38);
    const std::array<int, 4> widths { 175, 285, 170, 190 };
    for (size_t i = 0; i < buttons.size(); ++i)
        buttons[i].setBounds(row.removeFromLeft(widths[i]).reduced(2));
    if (page) page->setBounds(area.reduced(2));
}

void LessonEditor::timerCallback() { refresh(); }
void LessonEditor::refresh()
{
    const auto index = lesson.selected.load();
    if (index == displayed) return;
    displayed = index;
    page.reset();
    for (int i = 0; i < 4; ++i)
        buttons[static_cast<size_t>(i)].setToggleState(i == index, juce::dontSendNotification);
    if (index >= 0)
    {
        page.reset(lesson.examples[static_cast<size_t>(index)]->createEditor());
        addAndMakeVisible(*page);
    }
    resized();
}
