#include "PluginEditor.h"

ASHTotalLowEndAudioProcessorEditor::ASHTotalLowEndAudioProcessorEditor(
    ASHTotalLowEndAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(680, 460);
}

void ASHTotalLowEndAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff101114));
    g.setColour(juce::Colour(0xffe2e2e5));
    g.setFont(juce::Font(juce::FontOptions(25.0f, juce::Font::bold)));
    g.drawText("ASH TOTAL LOW-END", 26, 22, getWidth() - 52, 36,
               juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xff898d95));
    g.setFont(juce::Font(juce::FontOptions(11.0f)));
    g.drawText("ASH AUDIO LAB   /   LOW-END ENGINE", 28, 58, getWidth() - 56, 20,
               juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xff292c32));
    g.drawRoundedRectangle(22.0f, 94.0f, static_cast<float>(getWidth() - 44),
                           static_cast<float>(getHeight() - 116), 8.0f, 1.0f);
    g.setColour(juce::Colour(0xffb5b8bf));
    g.drawText("DSP foundation — use the host parameter panel for this milestone",
               38, 112, getWidth() - 76, 24, juce::Justification::centredLeft);
}

void ASHTotalLowEndAudioProcessorEditor::resized() {}
