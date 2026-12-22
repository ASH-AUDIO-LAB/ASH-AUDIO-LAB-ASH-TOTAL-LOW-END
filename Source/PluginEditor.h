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
    static constexpr int controlCount = 74;
    ASHTotalLowEndAudioProcessor& processor;
    std::array<juce::Slider, controlCount> sliders;
    std::array<juce::Label, controlCount> labels;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>, controlCount> attachments;
    juce::ToggleButton engineButton { "ENGINE ON" };
    juce::ComboBox presetSelector;
    juce::ComboBox saturationSelector;
    juce::ComboBox delaySyncSelector;
    std::array<juce::ComboBox, 4> chainSlots;
    std::array<std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>, 4> chainAttachments;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> delaySyncAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> saturationAttachment;
    juce::TextButton randomButton { "RANDOMIZE" };
    std::array<juce::ToggleButton, 6> layerLocks;
    juce::TextButton saveButton { "SAVE" };
    juce::TextButton loadButton { "LOAD" };
    juce::TextButton storeAButton { "STORE A" };
    juce::TextButton storeBButton { "STORE B" };
    juce::TextButton swapButton { "A / B" };
    juce::TextButton analyzeKickButton { "ANALYZE KICK + BASS" };
    juce::ValueTree snapshotA, snapshotB;
    std::unique_ptr<juce::FileChooser> fileChooser;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> engineAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ASHTotalLowEndAudioProcessorEditor)
};
