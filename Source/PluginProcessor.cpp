#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

ASHTotalLowEndAudioProcessor::ASHTotalLowEndAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withInput("Sidechain", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "ASH_PARAMETERS", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
ASHTotalLowEndAudioProcessor::createParameterLayout()
{
    using Float = juce::AudioParameterFloat;
    using Bool = juce::AudioParameterBool;
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;
    p.push_back(std::make_unique<Bool>("engineOn", "Engine On", true));
    p.push_back(std::make_unique<Float>("kickLevel", "Kick", juce::NormalisableRange<float>(0.0f, 1.0f), 0.8f));
    p.push_back(std::make_unique<Float>("kickDecay", "Kick Decay", juce::NormalisableRange<float>(0.08f, 1.5f), 0.42f));
    p.push_back(std::make_unique<Float>("kickClick", "Kick Click", juce::NormalisableRange<float>(0.0f, 1.0f), 0.18f));
    p.push_back(std::make_unique<Float>("kickTune", "Kick Tune", juce::NormalisableRange<float>(35.0f, 90.0f), 52.0f));
    p.push_back(std::make_unique<Float>("subLevel", "Sub Level", juce::NormalisableRange<float>(0.0f, 1.0f), 0.55f));
    p.push_back(std::make_unique<Float>("subTune", "Sub Tune", juce::NormalisableRange<float>(25.0f, 80.0f), 42.0f));
    p.push_back(std::make_unique<Float>("bassLevel", "Bass Level", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("bassTune", "Bass Tune", juce::NormalisableRange<float>(35.0f, 180.0f), 68.0f));
    p.push_back(std::make_unique<Float>("rumbleLevel", "Rumble Level", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("rumbleTune", "Rumble Tune", juce::NormalisableRange<float>(30.0f, 120.0f), 48.0f));
    p.push_back(std::make_unique<Float>("midRumbleLevel", "Mid Rumble", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("midRumbleTune", "Mid Rumble Tune", juce::NormalisableRange<float>(80.0f, 320.0f), 145.0f));
    p.push_back(std::make_unique<Float>("highRumbleLevel", "High Rumble", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("highRumbleTune", "High Rumble Tune", juce::NormalisableRange<float>(180.0f, 900.0f), 320.0f));
    p.push_back(std::make_unique<Float>("duckAmount", "Auto Duck", juce::NormalisableRange<float>(0.0f, 1.0f), 0.75f));
    p.push_back(std::make_unique<Float>("duckRelease", "Duck Release", juce::NormalisableRange<float>(40.0f, 500.0f), 180.0f));
    p.push_back(std::make_unique<Float>("drive", "Drive", juce::NormalisableRange<float>(0.0f, 1.0f), 0.12f));
    p.push_back(std::make_unique<Float>("output", "Output", juce::NormalisableRange<float>(0.0f, 1.5f), 0.8f));
    return { p.begin(), p.end() };
}

void ASHTotalLowEndAudioProcessor::prepareToPlay(double sr, int)
{
    sampleRateHz = sr;
    kickPhase = subPhase = bassPhase = rumblePhase = midRumblePhase = highRumblePhase = 0.0;
    kickEnvelope = duckEnvelope = externalDuckEnvelope = 0.0f;
    previousBeat = -1;
}

void ASHTotalLowEndAudioProcessor::releaseResources() {}

bool ASHTotalLowEndAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto mainIn = layouts.getMainInputChannelSet();
    const auto mainOut = layouts.getMainOutputChannelSet();
    const auto sidechain = layouts.getChannelSet(true, 1);
    return mainIn == juce::AudioChannelSet::stereo()
        && mainOut == juce::AudioChannelSet::stereo()
        && (sidechain.isDisabled() || sidechain == juce::AudioChannelSet::mono()
            || sidechain == juce::AudioChannelSet::stereo());
}

float ASHTotalLowEndAudioProcessor::nextSine(double& phase, float frequency)
{
    phase += juce::MathConstants<double>::twoPi * static_cast<double>(frequency) / sampleRateHz;
    if (phase >= juce::MathConstants<double>::twoPi)
        phase -= juce::MathConstants<double>::twoPi;
    return std::sin(static_cast<float>(phase));
}

float ASHTotalLowEndAudioProcessor::nextKickSample()
{
    if (kickEnvelope <= 0.00001f)
        return 0.0f;

    const float elapsed = 1.0f - kickEnvelope;
    const float base = parameters.getRawParameterValue("kickTune")->load();
    kickPitchHz = base + 115.0f * std::exp(-elapsed * 25.0f);
    const float body = nextSine(kickPhase, kickPitchHz) * kickEnvelope;
    const float clickAmount = parameters.getRawParameterValue("kickClick")->load();
    const float click = (random.nextFloat() * 2.0f - 1.0f)
                      * clickAmount * std::exp(-elapsed * 190.0f);
    const float decay = parameters.getRawParameterValue("kickDecay")->load();
    kickEnvelope *= std::exp(-1.0f / (static_cast<float>(sampleRateHz) * decay));
    return body + click * 0.22f;
}

void ASHTotalLowEndAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    const int inputChannels = getTotalNumInputChannels();
    const int outputChannels = getTotalNumOutputChannels();
    const int numSamples = buffer.getNumSamples();

    for (int ch = inputChannels; ch < outputChannels; ++ch)
        buffer.clear(ch, 0, numSamples);

    const bool enabled = parameters.getRawParameterValue("engineOn")->load() > 0.5f;
    int kickTriggerSample = -1;

    if (enabled)
    {
        if (auto* head = getPlayHead())
        {
            if (auto position = head->getPosition())
            {
                const auto ppq = position->getPpqPosition();
                const auto bpm = position->getBpm();
                if (position->getIsPlaying() && ppq.has_value()
                    && bpm.has_value() && *bpm > 0.0)
                {
                    auto targetBeat = static_cast<int64_t>(std::ceil(*ppq - 1.0e-7));
                    if (previousBeat >= targetBeat)
                        targetBeat = previousBeat + 1;

                    const double beatsToTarget = juce::jmax(
                        0.0, static_cast<double>(targetBeat) - *ppq);
                    const auto samplesToTarget = static_cast<int>(
                        std::llround(beatsToTarget * 60.0 / *bpm * sampleRateHz));
                    if (samplesToTarget >= 0 && samplesToTarget < numSamples)
                    {
                        kickTriggerSample = samplesToTarget;
                        previousBeat = targetBeat;
                    }
                }
                else
                {
                    previousBeat = -1;
                }
            }
        }
    }
    else
    {
        previousBeat = -1;
    }

    const float kickLevel = parameters.getRawParameterValue("kickLevel")->load();
    const float subLevel = parameters.getRawParameterValue("subLevel")->load();
    const float bassLevel = parameters.getRawParameterValue("bassLevel")->load();
    const float rumbleLevel = parameters.getRawParameterValue("rumbleLevel")->load();
    const float subTune = parameters.getRawParameterValue("subTune")->load();
    const float bassTune = parameters.getRawParameterValue("bassTune")->load();
    const float rumbleTune = parameters.getRawParameterValue("rumbleTune")->load();
    const float midRumbleLevel = parameters.getRawParameterValue("midRumbleLevel")->load();
    const float midRumbleTune = parameters.getRawParameterValue("midRumbleTune")->load();
    const float highRumbleLevel = parameters.getRawParameterValue("highRumbleLevel")->load();
    const float highRumbleTune = parameters.getRawParameterValue("highRumbleTune")->load();
    const float duckAmount = parameters.getRawParameterValue("duckAmount")->load();
    const float releaseMs = parameters.getRawParameterValue("duckRelease")->load();
    const float drive = parameters.getRawParameterValue("drive")->load();
    const float output = parameters.getRawParameterValue("output")->load();
    const float duckCoefficient = std::exp(-1.0f /
        (static_cast<float>(sampleRateHz) * releaseMs * 0.001f));
    auto sidechainBuffer = getBusBuffer(buffer, true, 1);
    const int sidechainChannels = sidechainBuffer.getNumChannels();
    const bool externalSidechainActive = isBusEnabled(true, 1) && sidechainChannels > 0;
    constexpr float sidechainThreshold = 0.003f;
    const float sidechainAttack = 0.0f;

    for (int i = 0; i < numSamples; ++i)
    {
        if (enabled && i == kickTriggerSample)
            kickEnvelope = 1.0f;

        const float kick = enabled ? nextKickSample() * kickLevel : 0.0f;
        const float duckTarget = std::abs(kick) > 0.025f ? 1.0f : 0.0f;
        if (duckTarget > duckEnvelope)
            duckEnvelope = duckTarget;
        else
            duckEnvelope *= duckCoefficient;

        float sidechainPeak = 0.0f;
        if (externalSidechainActive)
        {
            for (int sc = 0; sc < sidechainChannels; ++sc)
                sidechainPeak = juce::jmax(sidechainPeak,
                    std::abs(sidechainBuffer.getSample(sc, i)));
        }
        const float externalTarget = sidechainPeak > sidechainThreshold
            ? juce::jlimit(0.0f, 1.0f, (sidechainPeak - sidechainThreshold) * 5.0f)
            : 0.0f;
        if (externalTarget > externalDuckEnvelope)
            externalDuckEnvelope = externalTarget;
        else
            externalDuckEnvelope *= duckCoefficient;

        const float combinedDuck = juce::jmax(duckEnvelope, externalDuckEnvelope);
        const float lowDuck = 1.0f - duckAmount * combinedDuck;
        float generated = 0.0f;
        if (enabled)
        {
            generated += nextSine(subPhase, subTune) * subLevel;
            generated += nextSine(bassPhase, bassTune) * bassLevel;
            generated += nextSine(rumblePhase, rumbleTune) * rumbleLevel;
            generated += (nextSine(midRumblePhase, midRumbleTune)
                         + 0.32f * std::sin(static_cast<float>(midRumblePhase * 1.503)))
                         * midRumbleLevel * 0.62f;
            generated += (nextSine(highRumblePhase, highRumbleTune)
                         + 0.22f * std::sin(static_cast<float>(highRumblePhase * 1.997)))
                         * highRumbleLevel * 0.42f;
        }

        const float wet = std::tanh((kick + generated * lowDuck) * (1.0f + drive * 8.0f))
                        * output;
        for (int ch = 0; ch < outputChannels; ++ch)
            buffer.addSample(ch, i, wet);
    }
}

juce::AudioProcessorEditor* ASHTotalLowEndAudioProcessor::createEditor()
{
    return new ASHTotalLowEndAudioProcessorEditor(*this);
}

void ASHTotalLowEndAudioProcessor::getStateInformation(juce::MemoryBlock& destination)
{
    const auto state = parameters.copyState();
    if (auto xml = state.createXml())
        copyXmlToBinary(*xml, destination);
}

void ASHTotalLowEndAudioProcessor::setStateInformation(const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size))
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ASHTotalLowEndAudioProcessor();
}
