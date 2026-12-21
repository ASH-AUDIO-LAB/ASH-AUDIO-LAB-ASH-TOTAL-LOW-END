#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <array>
#include <memory>

class ASHTotalLowEndAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit ASHTotalLowEndAudioProcessorEditor(ASHTotalLowEndAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    static constexpr int controlCount = 18;
    ASHTotalLowEndAudioProcessor& processor;
    std::array<juce::Slider, controlCount> sliders;
    std::array<juce::Label, controlCount> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, controlCount> attachments;
    juce::ToggleButton engineButton { "ENGINE ON" };
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> engineAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ASHTotalLowEndAudioProcessorEditor)
};
