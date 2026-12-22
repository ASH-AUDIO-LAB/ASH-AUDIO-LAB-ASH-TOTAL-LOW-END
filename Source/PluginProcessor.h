#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>

class ASHTotalLowEndAudioProcessor final : public juce::AudioProcessor
{
public:
    ASHTotalLowEndAudioProcessor();
    ~ASHTotalLowEndAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    using juce::AudioProcessor::processBlock;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "ASH TOTAL LOW-END"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 5.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;
    bool analyzeKickFile(const juce::File& audioFile);

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    float nextKickSample(float baseFrequency, float clickAmount, float decaySeconds, float pitchDrop, float pitchTime);
    float nextSine(double& phase, float frequency);
    float processLayerFilter(int layer, float input);
    float processLayerDelay(int layer, float input, float send, int delaySamples, float feedback);

    double sampleRateHz = 44100.0;
    double kickPhase = 0.0;
    double subPhase = 0.0;
    double bassPhase = 0.0;
    double rumblePhase = 0.0;
    double midRumblePhase = 0.0;
    double highRumblePhase = 0.0;
    double modulationPhase = 0.0;
    std::array<float, 5> layerEnvelope {{ 1.0f, 1.0f, 1.0f, 1.0f, 1.0f }};
    float kickEnvelope = 0.0f;
    float duckEnvelope = 0.0f;
    float externalDuckEnvelope = 0.0f;
    float kickPitchHz = 150.0f;
    std::array<float, 6> filterLowState {};
    std::array<float, 6> filterHighCoefficient {};
    std::array<float, 6> filterLowCoefficient {};
    std::array<float, 6> filterHighInputState {};
    std::array<float, 6> filterHighOutputState {};
    std::array<std::vector<float>, 6> layerDelayBuffers;
    std::array<int, 6> layerDelayWrite {};
    std::array<std::array<juce::dsp::IIR::Filter<float>, 2>, 4> masterEq;
    juce::Reverb layerReverb;
    std::array<std::array<std::vector<float>, 2>, 4> chainDelayBuffers;
    std::array<std::array<int, 2>, 4> chainDelayWrite {};
    std::array<std::array<float, 2>, 4> chainFilterState {};
    std::array<float, 4> previousEqGain {{ 99.0f, 99.0f, 99.0f, 99.0f }};
    int64_t previousBeat = -1;
    double previousPpqPosition = -1.0;
    juce::Random random;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ASHTotalLowEndAudioProcessor)
};
