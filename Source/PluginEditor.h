#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class ASHTotalLowEndAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit ASHTotalLowEndAudioProcessorEditor(ASHTotalLowEndAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    ASHTotalLowEndAudioProcessor& processor;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ASHTotalLowEndAudioProcessorEditor)
};
