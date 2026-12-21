#include "PluginEditor.h"

ASHTotalLowEndAudioProcessorEditor::ASHTotalLowEndAudioProcessorEditor(
    ASHTotalLowEndAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(1040, 850);
    const std::array<const char*, controlCount> ids {
        "kickLevel", "kickDecay", "kickClick", "kickTune",
        "subLevel", "subTune", "bassLevel", "bassTune",
        "rumbleLevel", "rumbleTune", "midRumbleLevel", "midRumbleTune",
        "highRumbleLevel", "highRumbleTune", "duckAmount", "duckRelease", "drive", "output",
        "kickHP", "kickLP", "subHP", "subLP", "bassHP", "bassLP",
        "rumbleHP", "rumbleLP", "midRumbleHP", "midRumbleLP",
        "highRumbleHP", "highRumbleLP", "mix"
    };
    const std::array<const char*, controlCount> names {
        "KICK LEVEL", "KICK DECAY", "KICK CLICK", "KICK TUNE",
        "SUB LEVEL", "SUB TUNE", "BASS LEVEL", "BASS TUNE",
        "RUMBLE LEVEL", "RUMBLE TUNE", "MID RUMBLE", "MID RUMBLE TUNE",
        "HIGH RUMBLE", "HIGH RUMBLE TUNE", "AUTO DUCK", "DUCK RELEASE", "DRIVE", "OUTPUT",
        "KICK HP", "KICK LP", "SUB HP", "SUB LP", "BASS HP", "BASS LP",
        "LOW RUMBLE HP", "LOW RUMBLE LP", "MID RUMBLE HP", "MID RUMBLE LP",
        "HIGH RUMBLE HP", "HIGH RUMBLE LP", "DRY / WET"
    };

    engineAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        processor.parameters, "engineOn", engineButton);
    addAndMakeVisible(engineButton);
    engineButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xffe6e8eb));

    for (int i = 0; i < controlCount; ++i)
    {
        auto& slider = sliders[static_cast<size_t>(i)];
        auto& label = labels[static_cast<size_t>(i)];
        label.setText(names[static_cast<size_t>(i)], juce::dontSendNotification);
        label.setColour(juce::Label::textColourId, juce::Colour(0xffaeb3bd));
        label.setFont(juce::Font(juce::FontOptions(10.5f, juce::Font::bold)));
        label.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 72, 20);
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffd66a36));
        slider.setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0xff343941));
        slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe6e8eb));
        slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xff171a1f));
        slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xff343941));
        addAndMakeVisible(slider);
        attachments[static_cast<size_t>(i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
                processor.parameters, ids[static_cast<size_t>(i)], slider);
    }
}

void ASHTotalLowEndAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff0d0f12));
    g.setColour(juce::Colour(0xffe7e9ed));
    g.setFont(juce::Font(juce::FontOptions(25.0f, juce::Font::bold)));
    g.drawText("ASH TOTAL LOW-END", 24, 18, 470, 34, juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xff858b95));
    g.setFont(juce::Font(juce::FontOptions(10.5f)));
    g.drawText("ASH AUDIO LAB   /   SYNTHESIS • LOW-END DESIGN", 26, 52, 500, 18,
               juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffd66a36));
    g.fillRect(26, 79, 52, 2);
    g.setColour(juce::Colour(0xff1a1e24));
    g.fillRoundedRectangle(18.0f, 98.0f, static_cast<float>(getWidth() - 36),
                           static_cast<float>(getHeight() - 116), 9.0f);
    g.setColour(juce::Colour(0xff343941));
    g.drawRoundedRectangle(18.0f, 98.0f, static_cast<float>(getWidth() - 36),
                           static_cast<float>(getHeight() - 116), 9.0f, 1.0f);
}

void ASHTotalLowEndAudioProcessorEditor::resized()
{
    engineButton.setBounds(getWidth() - 154, 28, 126, 28);
    constexpr int columns = 5;
    constexpr int rows = 7;
    const int left = 30;
    const int top = 108;
    const int cellW = (getWidth() - 60) / columns;
    const int cellH = (getHeight() - 132) / rows;
    for (int i = 0; i < controlCount; ++i)
    {
        const int col = i % columns;
        const int row = i / columns;
        const int x = left + col * cellW;
        const int y = top + row * cellH;
        labels[static_cast<size_t>(i)].setBounds(x + 5, y, cellW - 10, 18);
        sliders[static_cast<size_t>(i)].setBounds(x + 5, y + 14, cellW - 10, cellH - 16);
    }
}
