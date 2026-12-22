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


bool ASHTotalLowEndAudioProcessor::analyzeKickFile(const juce::File& audioFile)
{
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader(formats.createReaderFor(audioFile));
    if (reader == nullptr || reader->lengthInSamples <= 0 || reader->sampleRate <= 0.0)
        return false;

    const int sampleCount = static_cast<int>(juce::jmin<int64>(
        reader->lengthInSamples, static_cast<int64>(reader->sampleRate * 3.0)));
    const int channels = juce::jlimit(1, 2, static_cast<int>(reader->numChannels));
    juce::AudioBuffer<float> audio(channels, sampleCount);
    audio.clear();
    if (!reader->read(&audio, 0, sampleCount, 0, true, channels > 1))
        return false;

    std::vector<float> mono(static_cast<size_t>(sampleCount), 0.0f);
    double sumSquares = 0.0;
    float peak = 0.0f, transientPeak = 0.0f;
    const int transientSamples = juce::jmin(sampleCount, static_cast<int>(reader->sampleRate * 0.08));
    for (int i = 0; i < sampleCount; ++i)
    {
        float value = audio.getSample(0, i);
        if (channels > 1)
            value = 0.5f * (value + audio.getSample(1, i));
        mono[static_cast<size_t>(i)] = value;
        const float magnitude = std::abs(value);
        peak = juce::jmax(peak, magnitude);
        if (i < transientSamples) transientPeak = juce::jmax(transientPeak, magnitude);
        sumSquares += static_cast<double>(value) * value;
    }
    const float rms = static_cast<float>(std::sqrt(sumSquares / juce::jmax(1, sampleCount)));
    if (peak < 1.0e-5f || rms < 1.0e-6f) return false;

    constexpr int decimation = 4;
    const int analysisCount = sampleCount / decimation;
    const double analysisRate = reader->sampleRate / decimation;
    const int minLag = juce::jmax(2, static_cast<int>(analysisRate / 140.0));
    const int maxLag = juce::jmin(analysisCount / 3, static_cast<int>(analysisRate / 35.0));
    const int window = juce::jmin(analysisCount / 2, static_cast<int>(analysisRate * 0.22));
    int bestLag = 0;
    double bestCorrelation = 0.0;
    for (int lag = minLag; lag <= maxLag; ++lag)
    {
        double corr = 0.0, energyA = 0.0, energyB = 0.0;
        for (int i = 0; i < window; ++i)
        {
            const float a = mono[static_cast<size_t>(i * decimation)];
            const float b = mono[static_cast<size_t>((i + lag) * decimation)];
            corr += static_cast<double>(a) * b;
            energyA += static_cast<double>(a) * a;
            energyB += static_cast<double>(b) * b;
        }
        const double normalised = corr / std::sqrt(energyA * energyB + 1.0e-18);
        if (normalised > bestCorrelation) { bestCorrelation = normalised; bestLag = lag; }
    }
    float estimatedHz = 52.0f;
    if (bestLag > 0 && bestCorrelation > 0.18)
        estimatedHz = static_cast<float>(analysisRate / bestLag);

    const int frameSize = juce::jmax(1, static_cast<int>(reader->sampleRate * 0.02));
    const int frameCount = sampleCount / frameSize;
    float peakFrameRms = 0.0f;
    std::vector<float> frameRms(static_cast<size_t>(frameCount), 0.0f);
    for (int frame = 0; frame < frameCount; ++frame)
    {
        double energy = 0.0;
        for (int i = 0; i < frameSize; ++i)
        {
            const float value = mono[static_cast<size_t>(frame * frameSize + i)];
            energy += static_cast<double>(value) * value;
        }
        const float level = static_cast<float>(std::sqrt(energy / frameSize));
        frameRms[static_cast<size_t>(frame)] = level;
        if (frame < 5) peakFrameRms = juce::jmax(peakFrameRms, level);
    }
    int tailFrame = 0;
    for (int frame = 2; frame < frameCount; ++frame)
        if (frameRms[static_cast<size_t>(frame)] > peakFrameRms * 0.1f) tailFrame = frame;
    const float decay = juce::jlimit(0.08f, 1.5f, juce::jmax(0.08f, tailFrame * 0.02f));
    const float crest = peak / juce::jmax(rms, 1.0e-5f);
    const float transientRatio = transientPeak / juce::jmax(peak, 1.0e-5f);
    const float click = juce::jlimit(0.04f, 0.75f,
        0.10f + 0.13f * juce::jlimit(0.0f, 4.0f, crest - 2.0f) + 0.22f * transientRatio);

    auto setValue = [this](const char* id, float value)
    {
        if (auto* parameter = parameters.getParameter(id))
            parameter->setValueNotifyingHost(parameter->getNormalisableRange().convertTo0to1(value));
    };
    const float kickHz = juce::jlimit(35.0f, 90.0f, estimatedHz);
    setValue("kickTune", kickHz);
    setValue("kickDecay", decay);
    setValue("kickClick", click);
    setValue("kickLevel", 0.82f);
    setValue("subTune", juce::jlimit(25.0f, 80.0f, kickHz * 0.78f));
    setValue("subLevel", 0.48f);
    setValue("bassTune", juce::jlimit(35.0f, 180.0f, kickHz * 1.65f));
    setValue("bassLevel", 0.16f);
    setValue("bassHP", juce::jlimit(35.0f, 120.0f, kickHz * 0.78f));
    setValue("bassLP", juce::jlimit(90.0f, 280.0f, kickHz * 3.4f));
    setValue("duckAmount", 0.82f);
    setValue("duckRelease", juce::jlimit(80.0f, 420.0f, decay * 260.0f));
    setValue("kickLP", juce::jlimit(3500.0f, 16000.0f, 4500.0f + transientRatio * 9000.0f));
    return true;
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
    p.push_back(std::make_unique<Float>("mix", "Dry Wet", juce::NormalisableRange<float>(0.0f, 1.0f), 1.0f));
    p.push_back(std::make_unique<Float>("eqLow", "EQ Low", juce::NormalisableRange<float>(-12.0f, 12.0f), 0.0f));
    p.push_back(std::make_unique<Float>("eqLowMid", "EQ Low Mid", juce::NormalisableRange<float>(-12.0f, 12.0f), 0.0f));
    p.push_back(std::make_unique<Float>("eqHighMid", "EQ High Mid", juce::NormalisableRange<float>(-12.0f, 12.0f), 0.0f));
    p.push_back(std::make_unique<Float>("eqHigh", "EQ High", juce::NormalisableRange<float>(-12.0f, 12.0f), 0.0f));
    p.push_back(std::make_unique<Float>("kickHP", "Kick HP", juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.35f), 20.0f));
    p.push_back(std::make_unique<Float>("kickLP", "Kick LP", juce::NormalisableRange<float>(40.0f, 20000.0f, 1.0f, 0.35f), 20000.0f));
    p.push_back(std::make_unique<Float>("subHP", "Sub HP", juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.35f), 20.0f));
    p.push_back(std::make_unique<Float>("subLP", "Sub LP", juce::NormalisableRange<float>(40.0f, 20000.0f, 1.0f, 0.35f), 20000.0f));
    p.push_back(std::make_unique<Float>("bassHP", "Bass HP", juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.35f), 20.0f));
    p.push_back(std::make_unique<Float>("bassLP", "Bass LP", juce::NormalisableRange<float>(40.0f, 20000.0f, 1.0f, 0.35f), 20000.0f));
    p.push_back(std::make_unique<Float>("rumbleHP", "Low Rumble HP", juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.35f), 20.0f));
    p.push_back(std::make_unique<Float>("rumbleLP", "Low Rumble LP", juce::NormalisableRange<float>(40.0f, 20000.0f, 1.0f, 0.35f), 20000.0f));
    p.push_back(std::make_unique<Float>("midRumbleHP", "Mid Rumble HP", juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.35f), 20.0f));
    p.push_back(std::make_unique<Float>("midRumbleLP", "Mid Rumble LP", juce::NormalisableRange<float>(40.0f, 20000.0f, 1.0f, 0.35f), 20000.0f));
    p.push_back(std::make_unique<Float>("highRumbleHP", "High Rumble HP", juce::NormalisableRange<float>(20.0f, 2000.0f, 1.0f, 0.35f), 20.0f));
    p.push_back(std::make_unique<Float>("highRumbleLP", "High Rumble LP", juce::NormalisableRange<float>(40.0f, 20000.0f, 1.0f, 0.35f), 20000.0f));
    p.push_back(std::make_unique<Float>("kickDrive", "Kick Saturation", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("subDrive", "Sub Saturation", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("bassDrive", "Bass Saturation", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("rumbleDrive", "Low Rumble Saturation", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("midRumbleDrive", "Mid Rumble Saturation", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("highRumbleDrive", "High Rumble Saturation", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("kickDelay", "Kick Delay Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("subDelay", "Sub Delay Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("bassDelay", "Bass Delay Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("rumbleDelay", "Low Rumble Delay Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("midRumbleDelay", "Mid Rumble Delay Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("highRumbleDelay", "High Rumble Delay Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("delayTime", "Layer Delay Time", juce::NormalisableRange<float>(1.0f, 1000.0f, 1.0f, 0.4f), 180.0f));
    p.push_back(std::make_unique<Float>("delayFeedback", "Layer Delay Feedback", juce::NormalisableRange<float>(0.0f, 0.85f), 0.28f));
    p.push_back(std::make_unique<Float>("kickReverb", "Kick Reverb Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("subReverb", "Sub Reverb Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("bassReverb", "Bass Reverb Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("rumbleReverb", "Low Rumble Reverb Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("midRumbleReverb", "Mid Rumble Reverb Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("highRumbleReverb", "High Rumble Reverb Send", juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));
    p.push_back(std::make_unique<Float>("reverbRoom", "Reverb Room", juce::NormalisableRange<float>(0.05f, 1.0f), 0.42f));
    p.push_back(std::make_unique<Float>("reverbDamping", "Reverb Damping", juce::NormalisableRange<float>(0.0f, 1.0f), 0.58f));
    p.push_back(std::make_unique<Float>("reverbWidth", "Reverb Width", juce::NormalisableRange<float>(0.0f, 1.0f), 1.0f));
    p.push_back(std::make_unique<Float>("modRate", "Modulation Rate", juce::NormalisableRange<float>(0.05f, 20.0f, 0.01f, 0.4f), 0.35f));
    p.push_back(std::make_unique<Float>("kickMod", "Kick Modulation", juce::NormalisableRange<float>(0.0f, 0.95f), 0.0f));
    p.push_back(std::make_unique<Float>("subMod", "Sub Modulation", juce::NormalisableRange<float>(0.0f, 0.95f), 0.0f));
    p.push_back(std::make_unique<Float>("bassMod", "Bass Modulation", juce::NormalisableRange<float>(0.0f, 0.95f), 0.0f));
    p.push_back(std::make_unique<Float>("rumbleMod", "Rumble Modulation", juce::NormalisableRange<float>(0.0f, 0.95f), 0.0f));
    p.push_back(std::make_unique<Float>("midRumbleMod", "Mid Rumble Modulation", juce::NormalisableRange<float>(0.0f, 0.95f), 0.0f));
    p.push_back(std::make_unique<Float>("highRumbleMod", "High Rumble Modulation", juce::NormalisableRange<float>(0.0f, 0.95f), 0.0f));
    p.push_back(std::make_unique<Float>("subEnv", "Sub Envelope Decay", juce::NormalisableRange<float>(0.05f, 10.0f, 0.01f, 0.4f), 10.0f));
    p.push_back(std::make_unique<Float>("bassEnv", "Bass Envelope Decay", juce::NormalisableRange<float>(0.05f, 10.0f, 0.01f, 0.4f), 10.0f));
    p.push_back(std::make_unique<Float>("rumbleEnv", "Rumble Envelope Decay", juce::NormalisableRange<float>(0.05f, 10.0f, 0.01f, 0.4f), 10.0f));
    p.push_back(std::make_unique<Float>("midRumbleEnv", "Mid Envelope Decay", juce::NormalisableRange<float>(0.05f, 10.0f, 0.01f, 0.4f), 10.0f));
    p.push_back(std::make_unique<Float>("highRumbleEnv", "High Envelope Decay", juce::NormalisableRange<float>(0.05f, 10.0f, 0.01f, 0.4f), 10.0f));
    p.push_back(std::make_unique<Float>("kickPitchDrop", "Kick Pitch Drop", juce::NormalisableRange<float>(0.0f, 300.0f, 0.1f, 0.5f), 115.0f));
    p.push_back(std::make_unique<Float>("kickPitchTime", "Kick Pitch Time", juce::NormalisableRange<float>(5.0f, 100.0f, 0.1f, 0.5f), 25.0f));
    p.push_back(std::make_unique<juce::AudioParameterChoice>("saturationMode", "Saturation Mode",
        juce::StringArray { "TUBE", "HARD CLIP", "SOFT CLIP" }, 0));
    p.push_back(std::make_unique<Float>("sidechainThreshold", "Sidechain Threshold", juce::NormalisableRange<float>(0.0001f, 0.05f, 0.0001f, 0.35f), 0.003f));
    p.push_back(std::make_unique<Float>("sidechainSensitivity", "Sidechain Sensitivity", juce::NormalisableRange<float>(0.5f, 20.0f, 0.1f, 0.5f), 5.0f));
    p.push_back(std::make_unique<juce::AudioParameterChoice>("delaySync", "Delay Sync",
        juce::StringArray { "FREE", "1 BAR", "1/2", "1/4", "1/8", "1/8 DOTTED", "1/16", "1/8 TRIPLET" }, 0));
    const juce::StringArray chainModules { "BYPASS", "SATURATION", "LOW-PASS", "HIGH-PASS", "ECHO" };
    for (int slot = 1; slot <= 4; ++slot)
        p.push_back(std::make_unique<juce::AudioParameterChoice>(
            "chainSlot" + juce::String(slot), "Chain Slot " + juce::String(slot), chainModules, 0));
    return { p.begin(), p.end() };
}

void ASHTotalLowEndAudioProcessor::prepareToPlay(double sr, int)
{
    sampleRateHz = sr;
    layerReverb.setSampleRate(sr);
    layerReverb.reset();
    kickPhase = subPhase = bassPhase = rumblePhase = midRumblePhase = highRumblePhase = modulationPhase = 0.0;
    kickEnvelope = duckEnvelope = externalDuckEnvelope = 0.0f;
    filterLowState.fill(0.0f);
    layerEnvelope.fill(1.0f);
    layerDelayWrite.fill(0);
    for (auto& delay : layerDelayBuffers)
        delay.assign(static_cast<size_t>(juce::jmax(1.0, sr * 1.1)), 0.0f);
    for (auto& stage : chainDelayBuffers)
        for (auto& channel : stage)
            channel.assign(static_cast<size_t>(juce::jmax(1.0, sr * 1.1)), 0.0f);
    for (auto& stage : chainDelayWrite) stage.fill(0);
    for (auto& stage : chainFilterState) stage.fill(0.0f);
    filterHighInputState.fill(0.0f);
    filterHighOutputState.fill(0.0f);
    filterHighCoefficient.fill(0.0f);
    filterLowCoefficient.fill(0.0f);
    constexpr std::array<float, 4> eqFrequencies {{ 90.0f, 300.0f, 1800.0f, 8000.0f }};
    for (size_t band = 0; band < masterEq.size(); ++band)
    {
        const float frequency = juce::jmin(eqFrequencies[band], static_cast<float>(sr * 0.45));
        const auto initialCoefficients =
            juce::dsp::IIR::ArrayCoefficients<float>::makePeakFilter(sr, frequency, 0.707f, 1.0f);
        for (auto& channel : masterEq[band])
        {
            channel.coefficients = new juce::dsp::IIR::Coefficients<float>(initialCoefficients);
            channel.reset();
        }
    }
    previousEqGain.fill(99.0f);
    previousBeat = -1;
    previousPpqPosition = -1.0;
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

float ASHTotalLowEndAudioProcessor::processLayerFilter(int layer, float input)
{
    const auto index = static_cast<size_t>(juce::jlimit(0, 5, layer));
    const float highPassed = filterHighCoefficient[index]
        * (filterHighOutputState[index] + input - filterHighInputState[index]);
    filterHighInputState[index] = input;
    filterHighOutputState[index] = highPassed;
    const float lowPassed = (1.0f - filterLowCoefficient[index]) * highPassed
                          + filterLowCoefficient[index] * filterLowState[index];
    filterLowState[index] = lowPassed;
    return lowPassed;
}

float ASHTotalLowEndAudioProcessor::processLayerDelay(int layer, float input, float send,
                                                        int delaySamples, float feedback)
{
    const auto index = static_cast<size_t>(juce::jlimit(0, 5, layer));
    auto& line = layerDelayBuffers[index];
    if (line.empty())
        return input;

    const int size = static_cast<int>(line.size());
    const int delay = juce::jlimit(1, size - 1, delaySamples);
    const int write = layerDelayWrite[index];
    const int read = (write - delay + size) % size;
    const float delayed = line[static_cast<size_t>(read)];

    // Keep the delay clock moving while a send is muted. This prevents a frozen
    // buffer from reappearing as an old echo when the user re-enables the send.
    const float excitation = send > 0.0001f ? input : 0.0f;
    line[static_cast<size_t>(write)] = excitation + delayed * feedback;
    layerDelayWrite[index] = (write + 1) % size;
    return input + delayed * send;
}

float ASHTotalLowEndAudioProcessor::nextKickSample(float base, float clickAmount, float decay, float pitchDrop, float pitchTime)
{
    if (kickEnvelope <= 0.00001f)
        return 0.0f;

    const float elapsed = 1.0f - kickEnvelope;
    kickPitchHz = base + pitchDrop * std::exp(-elapsed * pitchTime);
    const float body = nextSine(kickPhase, kickPitchHz) * kickEnvelope;
    const float click = (random.nextFloat() * 2.0f - 1.0f)
                      * clickAmount * std::exp(-elapsed * 190.0f);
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
                if (position->getIsPlaying() && ppq.hasValue()
                    && bpm.hasValue() && *bpm > 0.0)
                {
                    if (previousPpqPosition >= 0.0 && *ppq + 0.25 < previousPpqPosition)
                        previousBeat = static_cast<int64_t>(std::floor(*ppq)) - 1;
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
                    previousPpqPosition = *ppq;
                }
                else
                {
                    previousBeat = -1;
                    previousPpqPosition = -1.0;
                }
            }
        }
    }
    else
    {
        previousBeat = -1;
        previousPpqPosition = -1.0;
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
    const int saturationMode = static_cast<int>(parameters.getRawParameterValue("saturationMode")->load());
    auto saturate = [saturationMode](float input, float amount)
    {
        const float gain = 1.0f + amount * 12.0f;
        const float driven = input * gain;
        if (saturationMode == 1)
            return juce::jlimit(-1.0f, 1.0f, driven);
        if (saturationMode == 2)
            return driven / (1.0f + std::abs(driven));
        return std::tanh(driven);
    };
    const std::array<const char*, 6> layerDriveIds { "kickDrive", "subDrive", "bassDrive", "rumbleDrive", "midRumbleDrive", "highRumbleDrive" };
    std::array<float, 6> layerDrive {};
    for (size_t layer = 0; layer < layerDrive.size(); ++layer)
        layerDrive[layer] = parameters.getRawParameterValue(layerDriveIds[layer])->load();
    const std::array<const char*, 6> delayIds {
        "kickDelay", "subDelay", "bassDelay", "rumbleDelay", "midRumbleDelay", "highRumbleDelay"
    };
    std::array<float, 6> delaySend {};
    for (size_t layer = 0; layer < delaySend.size(); ++layer)
        delaySend[layer] = parameters.getRawParameterValue(delayIds[layer])->load();
    int layerDelaySamples = juce::jlimit(1, static_cast<int>(sampleRateHz),
        static_cast<int>(sampleRateHz * parameters.getRawParameterValue("delayTime")->load() * 0.001f));
    const int delaySync = static_cast<int>(parameters.getRawParameterValue("delaySync")->load());
    if (delaySync > 0)
    {
        constexpr std::array<double, 8> beatLengths {{ 0.0, 4.0, 2.0, 1.0, 0.5, 0.75, 0.25, 1.0 / 3.0 }};
        if (auto* head = getPlayHead())
            if (auto position = head->getPosition())
                if (auto bpm = position->getBpm(); bpm.hasValue() && *bpm > 0.0)
                    layerDelaySamples = juce::jlimit(1, static_cast<int>(sampleRateHz),
                        static_cast<int>(sampleRateHz * 60.0 / *bpm * beatLengths[static_cast<size_t>(delaySync)]));
    }
    const float layerDelayFeedback = parameters.getRawParameterValue("delayFeedback")->load();
    const float modulationRate = parameters.getRawParameterValue("modRate")->load();
    const std::array<const char*, 5> envelopeIds {
        "subEnv", "bassEnv", "rumbleEnv", "midRumbleEnv", "highRumbleEnv"
    };
    std::array<float, 5> envelopeCoefficients {};
    for (size_t layer = 0; layer < envelopeCoefficients.size(); ++layer)
    {
        const float seconds = parameters.getRawParameterValue(envelopeIds[layer])->load();
        envelopeCoefficients[layer] = std::exp(-1.0f / (static_cast<float>(sampleRateHz) * seconds));
    }
    const std::array<const char*, 6> modulationIds {
        "kickMod", "subMod", "bassMod", "rumbleMod", "midRumbleMod", "highRumbleMod"
    };
    std::array<float, 6> modulationDepth {};
    for (size_t layer = 0; layer < modulationDepth.size(); ++layer)
        modulationDepth[layer] = parameters.getRawParameterValue(modulationIds[layer])->load();
    const std::array<const char*, 6> reverbIds {
        "kickReverb", "subReverb", "bassReverb", "rumbleReverb", "midRumbleReverb", "highRumbleReverb"
    };
    std::array<float, 6> reverbSend {};
    for (size_t layer = 0; layer < reverbSend.size(); ++layer)
        reverbSend[layer] = parameters.getRawParameterValue(reverbIds[layer])->load();
    juce::Reverb::Parameters reverbParameters;
    reverbParameters.roomSize = parameters.getRawParameterValue("reverbRoom")->load();
    reverbParameters.damping = parameters.getRawParameterValue("reverbDamping")->load();
    reverbParameters.width = parameters.getRawParameterValue("reverbWidth")->load();
    reverbParameters.wetLevel = 1.0f;
    reverbParameters.dryLevel = 0.0f;
    reverbParameters.freezeMode = false;
    layerReverb.setParameters(reverbParameters);

    // Skip inactive voices entirely: no oscillator, filter, saturation or delay work.
    // A voice remains active when its delay send is enabled so existing tails can be generated.
    const std::array<float, 6> layerLevels {{
        kickLevel, subLevel, bassLevel, rumbleLevel, midRumbleLevel, highRumbleLevel
    }};
    std::array<bool, 6> layerActive {};
    for (size_t layer = 0; layer < layerActive.size(); ++layer)
        layerActive[layer] = enabled
            && (layerLevels[layer] > 0.0001f || delaySend[layer] > 0.0001f || reverbSend[layer] > 0.0001f);

    const float output = parameters.getRawParameterValue("output")->load();
    constexpr std::array<const char*, 4> chainSlotIds {
        "chainSlot1", "chainSlot2", "chainSlot3", "chainSlot4"
    };
    std::array<int, 4> chainModes {};
    for (size_t stage = 0; stage < chainModes.size(); ++stage)
        chainModes[stage] = static_cast<int>(
            parameters.getRawParameterValue(chainSlotIds[stage])->load());
    const int chainDelaySamples = juce::jlimit(1, static_cast<int>(sampleRateHz),
        static_cast<int>(sampleRateHz * parameters.getRawParameterValue("delayTime")->load() * 0.001f));
    const float chainFeedback = parameters.getRawParameterValue("delayFeedback")->load();
    const float chainDrive = drive;
    const float chainLowPassCoefficient = 1.0f - std::exp(-juce::MathConstants<float>::twoPi * 8500.0f
                                                    / static_cast<float>(sampleRateHz));
    const float chainHighPassCoefficient = 1.0f - std::exp(-juce::MathConstants<float>::twoPi * 35.0f
                                                          / static_cast<float>(sampleRateHz));
    const float mix = parameters.getRawParameterValue("mix")->load();
    const std::array<const char*, 4> eqIds { "eqLow", "eqLowMid", "eqHighMid", "eqHigh" };
    const std::array<float, 4> eqFrequencies {{ 90.0f, 300.0f, 1800.0f, 8000.0f }};
    for (size_t band = 0; band < 4; ++band)
    {
        const float gainDb = parameters.getRawParameterValue(eqIds[band])->load();
        if (std::abs(gainDb - previousEqGain[band]) > 0.001f)
        {
            const float frequency = juce::jmin(eqFrequencies[band],
                static_cast<float>(sampleRateHz * 0.45));
            const auto coefficients = juce::dsp::IIR::ArrayCoefficients<float>::makePeakFilter(
                sampleRateHz, frequency, 0.707f,
                juce::Decibels::decibelsToGain(gainDb));
            // Coefficient storage is allocated in prepareToPlay. Updating the
            // existing arrays avoids ref-counted heap allocation on EQ moves.
            for (auto& channel : masterEq[band])
                *channel.coefficients = coefficients;
            previousEqGain[band] = gainDb;
        }
    }
    const float kickBaseFrequency = parameters.getRawParameterValue("kickTune")->load();
    const float kickClickAmount = parameters.getRawParameterValue("kickClick")->load();
    const float kickDecaySeconds = parameters.getRawParameterValue("kickDecay")->load();
    const float kickPitchDrop = parameters.getRawParameterValue("kickPitchDrop")->load();
    const float kickPitchTime = parameters.getRawParameterValue("kickPitchTime")->load();
    const float duckCoefficient = std::exp(-1.0f /
        (static_cast<float>(sampleRateHz) * releaseMs * 0.001f));
    auto sidechainBuffer = getBusBuffer(buffer, true, 1);
    const int sidechainChannels = sidechainBuffer.getNumChannels();
    const bool externalSidechainActive = sidechainChannels > 0;
    const float sidechainThreshold = parameters.getRawParameterValue("sidechainThreshold")->load();
    const float sidechainSensitivity = parameters.getRawParameterValue("sidechainSensitivity")->load();
    const std::array<const char*, 6> hpIds {
        "kickHP", "subHP", "bassHP", "rumbleHP", "midRumbleHP", "highRumbleHP"
    };
    const std::array<const char*, 6> lpIds {
        "kickLP", "subLP", "bassLP", "rumbleLP", "midRumbleLP", "highRumbleLP"
    };
    for (size_t layer = 0; layer < 6; ++layer)
    {
        const float hp = juce::jlimit(20.0f, 0.45f * static_cast<float>(sampleRateHz),
            parameters.getRawParameterValue(hpIds[layer])->load());
        const float lp = juce::jlimit(hp, 0.45f * static_cast<float>(sampleRateHz),
            parameters.getRawParameterValue(lpIds[layer])->load());
        filterHighCoefficient[layer] = std::exp(-juce::MathConstants<float>::twoPi * hp
                                                  / static_cast<float>(sampleRateHz));
        filterLowCoefficient[layer] = std::exp(-juce::MathConstants<float>::twoPi * lp
                                                 / static_cast<float>(sampleRateHz));
    }

    std::array<float, 6> modulatedLevel {};
    for (int i = 0; i < numSamples; ++i)
    {
        if (i == kickTriggerSample)
        {
            // A transport beat must retrigger both the kick voice and the
            // companion layer envelopes. Without this assignment the kick
            // envelope remains at zero after prepareToPlay and is silent.
            kickEnvelope = 1.0f;
            layerEnvelope.fill(1.0f);
        }

        modulationPhase += juce::MathConstants<double>::twoPi
            * static_cast<double>(modulationRate) / sampleRateHz;
        if (modulationPhase >= juce::MathConstants<double>::twoPi)
            modulationPhase -= juce::MathConstants<double>::twoPi;
        const float modulationWave = 0.5f + 0.5f * std::sin(static_cast<float>(modulationPhase));
        for (size_t layer = 0; layer < modulatedLevel.size(); ++layer)
            modulatedLevel[layer] = 1.0f - modulationDepth[layer] * (1.0f - modulationWave);
        for (size_t layer = 0; layer < layerEnvelope.size(); ++layer)
            layerEnvelope[layer] *= envelopeCoefficients[layer];

        const float rawKick = layerActive[0]
            ? nextKickSample(kickBaseFrequency, kickClickAmount, kickDecaySeconds, kickPitchDrop, kickPitchTime) * kickLevel * modulatedLevel[0] : 0.0f;
        const float kickFiltered = layerActive[0] ? processLayerFilter(0, rawKick) : 0.0f;
        const float kick = processLayerDelay(0, saturate(kickFiltered, layerDrive[0]), delaySend[0], layerDelaySamples, layerDelayFeedback);
        std::array<float, 6> layerSignal {};
        layerSignal[0] = kick;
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
            ? juce::jlimit(0.0f, 1.0f, (sidechainPeak - sidechainThreshold) * sidechainSensitivity)
            : 0.0f;
        if (externalTarget > externalDuckEnvelope)
            externalDuckEnvelope = externalTarget;
        else
            externalDuckEnvelope *= duckCoefficient;

        const float combinedDuck = juce::jmax(duckEnvelope, externalDuckEnvelope);
        const float lowDuck = 1.0f - duckAmount * combinedDuck;
        float generated = 0.0f;
        if (layerActive[1])
        {
            const float sub = processLayerDelay(1, saturate(processLayerFilter(1, nextSine(subPhase, subTune)), layerDrive[1]), delaySend[1], layerDelaySamples, layerDelayFeedback);
            layerSignal[1] = sub;
            generated += sub * subLevel * modulatedLevel[1] * layerEnvelope[0];
        }
        if (layerActive[2])
        {
            const float bass = processLayerDelay(2, saturate(processLayerFilter(2, nextSine(bassPhase, bassTune)), layerDrive[2]), delaySend[2], layerDelaySamples, layerDelayFeedback);
            layerSignal[2] = bass;
            generated += bass * bassLevel * modulatedLevel[2] * layerEnvelope[1];
        }
        if (layerActive[3])
        {
            const float lowRumble = processLayerDelay(3, saturate(processLayerFilter(3, nextSine(rumblePhase, rumbleTune)), layerDrive[3]), delaySend[3], layerDelaySamples, layerDelayFeedback);
            layerSignal[3] = lowRumble;
            generated += lowRumble * rumbleLevel * modulatedLevel[3] * layerEnvelope[2];
        }
        if (layerActive[4])
        {
            const float midSource = nextSine(midRumblePhase, midRumbleTune)
                + 0.32f * std::sin(static_cast<float>(midRumblePhase * 1.503));
            const float midRumble = processLayerDelay(4, saturate(processLayerFilter(4, midSource), layerDrive[4]), delaySend[4], layerDelaySamples, layerDelayFeedback);
            layerSignal[4] = midRumble;
            generated += midRumble * midRumbleLevel * 0.62f * modulatedLevel[4] * layerEnvelope[3];
        }
        if (layerActive[5])
        {
            const float highSource = nextSine(highRumblePhase, highRumbleTune)
                + 0.22f * std::sin(static_cast<float>(highRumblePhase * 1.997));
            const float highRumble = processLayerDelay(5, saturate(processLayerFilter(5, highSource), layerDrive[5]), delaySend[5], layerDelaySamples, layerDelayFeedback);
            layerSignal[5] = highRumble;
            generated += highRumble * highRumbleLevel * 0.42f * modulatedLevel[5] * layerEnvelope[4];
        }

        float reverbInput = 0.0f;
        for (size_t layer = 0; layer < layerSignal.size(); ++layer)
            reverbInput += layerSignal[layer] * reverbSend[layer] * modulatedLevel[layer];
        float reverbLeft = reverbInput;
        float reverbRight = reverbInput;
        layerReverb.processStereo(&reverbLeft, &reverbRight, 1);
        generated += 0.5f * (reverbLeft + reverbRight);

        const float wet = saturate(kick + generated * lowDuck, drive * (8.0f / 12.0f))
                        * output;
        for (int ch = 0; ch < outputChannels; ++ch)
        {
            const float dry = buffer.getSample(ch, i);
            // The engine toggle is a true effect bypass: preserve the
            // incoming signal instead of blending it against a silent synth.
            float mixed = enabled ? dry + (wet - dry) * mix : dry;
            // Four genuinely serial, user-reorderable master-chain slots.
            for (size_t stage = 0; stage < chainModes.size(); ++stage)
            {
                const int mode = chainModes[stage];
                if (mode == 1) // Saturation
                    mixed = std::tanh(mixed * (1.0f + chainDrive * 10.0f));
                else if (mode == 2) // Low-pass
                {
                    auto& state = chainFilterState[stage][static_cast<size_t>(ch)];
                    state += chainLowPassCoefficient * (mixed - state);
                    mixed = state;
                }
                else if (mode == 3) // High-pass
                {
                    auto& state = chainFilterState[stage][static_cast<size_t>(ch)];
                    state += chainHighPassCoefficient * (mixed - state);
                    mixed -= state;
                }
                else if (mode == 4) // Echo
                {
                    auto& delay = chainDelayBuffers[stage][static_cast<size_t>(ch)];
                    auto& write = chainDelayWrite[stage][static_cast<size_t>(ch)];
                    const int size = static_cast<int>(delay.size());
                    const int read = (write - chainDelaySamples + size) % size;
                    const float delayed = delay[static_cast<size_t>(read)];
                    delay[static_cast<size_t>(write)] = mixed + delayed * chainFeedback;
                    mixed += delayed * 0.5f;
                    write = (write + 1) % size;
                }
            }
            for (size_t band = 0; band < 4; ++band)
                mixed = masterEq[band][static_cast<size_t>(ch)].processSample(mixed);
            buffer.setSample(ch, i, mixed);
        }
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
