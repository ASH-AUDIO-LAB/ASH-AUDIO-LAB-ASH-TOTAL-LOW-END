#include "PluginEditor.h"

ASHTotalLowEndAudioProcessorEditor::ASHTotalLowEndAudioProcessorEditor(
    ASHTotalLowEndAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(1240, 980);
    setResizable(true, true);
    setResizeLimits(1080, 900, 1680, 1300);
    const std::array<const char*, controlCount> ids {
        "kickLevel", "kickDecay", "kickClick", "kickTune",
        "subLevel", "subTune", "bassLevel", "bassTune",
        "rumbleLevel", "rumbleTune", "midRumbleLevel", "midRumbleTune",
        "highRumbleLevel", "highRumbleTune", "duckAmount", "duckRelease", "drive", "output",
        "kickHP", "kickLP", "subHP", "subLP", "bassHP", "bassLP",
        "rumbleHP", "rumbleLP", "midRumbleHP", "midRumbleLP",
        "highRumbleHP", "highRumbleLP", "mix", "eqLow", "eqLowMid", "eqHighMid", "eqHigh",
        "kickDrive", "subDrive", "bassDrive", "rumbleDrive", "midRumbleDrive", "highRumbleDrive", "kickDelay", "subDelay", "bassDelay", "rumbleDelay", "midRumbleDelay", "highRumbleDelay", "delayTime", "delayFeedback",
        "kickReverb", "subReverb", "bassReverb", "rumbleReverb", "midRumbleReverb", "highRumbleReverb", "reverbRoom", "reverbDamping", "reverbWidth", "modRate", "kickMod", "subMod", "bassMod", "rumbleMod", "midRumbleMod", "highRumbleMod", "subEnv", "bassEnv", "rumbleEnv", "midRumbleEnv", "highRumbleEnv", "kickPitchDrop", "kickPitchTime", "sidechainThreshold", "sidechainSensitivity"
    };
    const std::array<const char*, controlCount> names {
        "KICK LEVEL", "KICK DECAY", "KICK CLICK", "KICK TUNE",
        "SUB LEVEL", "SUB TUNE", "BASS LEVEL", "BASS TUNE",
        "RUMBLE LEVEL", "RUMBLE TUNE", "MID RUMBLE", "MID RUMBLE TUNE",
        "HIGH RUMBLE", "HIGH RUMBLE TUNE", "AUTO DUCK", "DUCK RELEASE", "DRIVE", "OUTPUT",
        "KICK HP", "KICK LP", "SUB HP", "SUB LP", "BASS HP", "BASS LP",
        "LOW RUMBLE HP", "LOW RUMBLE LP", "MID RUMBLE HP", "MID RUMBLE LP",
        "HIGH RUMBLE HP", "HIGH RUMBLE LP", "DRY / WET", "MASTER LOW", "MASTER LOW MID", "MASTER HIGH MID", "MASTER HIGH",
        "KICK DRIVE", "SUB DRIVE", "BASS DRIVE", "LOW RUMBLE DRIVE", "MID RUMBLE DRIVE", "HIGH RUMBLE DRIVE", "KICK DELAY", "SUB DELAY", "BASS DELAY", "LOW RUMBLE DELAY", "MID RUMBLE DELAY", "HIGH RUMBLE DELAY", "DELAY TIME", "DELAY FEEDBACK",
        "KICK REVERB", "SUB REVERB", "BASS REVERB", "LOW RUMBLE REVERB", "MID RUMBLE REVERB", "HIGH RUMBLE REVERB", "ROOM SIZE", "DAMPING", "STEREO WIDTH", "LFO RATE", "KICK MOD", "SUB MOD", "BASS MOD", "RUMBLE MOD", "MID MOD", "HIGH MOD", "SUB ENV", "BASS ENV", "RUMBLE ENV", "MID ENV", "HIGH ENV", "PITCH DROP", "PITCH TIME", "SC THRESHOLD", "SC SENSITIVITY"
    };

    engineAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        processor.parameters, "engineOn", engineButton);
    addAndMakeVisible(engineButton);
    engineButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xffe6e8eb));
    engineButton.setTooltip("Enable or bypass the ASH low-end engine");

    presetSelector.addItem("01  DARK FOUNDATION", 1);
    presetSelector.addItem("02  DRY PRESSURE", 2);
    presetSelector.addItem("03  INDUSTRIAL WEIGHT", 3);
    presetSelector.addItem("04  HYPNOTIC RUMBLE", 4);
    presetSelector.addItem("05  DEEP WAREHOUSE", 5);
    presetSelector.addItem("06  TRIBAL DRIVE", 6);
    presetSelector.addItem("07  SUB PRESSURE", 7);
    presetSelector.addItem("08  RAW IMPACT", 8);
    presetSelector.addItem("09  CONCRETE PULSE", 9);
    presetSelector.addItem("10  VAULT PRESSURE", 10);
    presetSelector.addItem("11  IRON FLOOR", 11);
    presetSelector.addItem("12  DEEP TENSION", 12);
    presetSelector.addItem("13  DRY MACHINE", 13);
    presetSelector.addItem("14  SUB TERRAIN", 14);
    presetSelector.addItem("15  DARK TRIBAL", 15);
    presetSelector.addItem("16  HOLLOW IMPACT", 16);
    presetSelector.addItem("17  HYPNOTIC GRID", 17);
    presetSelector.addItem("18  RAW WAREHOUSE", 18);
    presetSelector.addItem("19  DENSE RUMBLE", 19);
    presetSelector.addItem("20  LOW CEILING", 20);
    presetSelector.addItem("21  INDUSTRIAL AIR", 21);
    presetSelector.addItem("22  BASS LOCK", 22);
    presetSelector.addItem("23  NIGHT SHIFT", 23);
    presetSelector.addItem("24  TOTAL PRESSURE", 24);
    presetSelector.setSelectedId(1, juce::dontSendNotification);
    saturationSelector.addItem("TUBE", 1);
    saturationSelector.addItem("HARD CLIP", 2);
    saturationSelector.addItem("SOFT CLIP", 3);
    saturationSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff171a1f));
    saturationSelector.setColour(juce::ComboBox::textColourId, juce::Colour(0xffe6e8eb));
    saturationSelector.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff343941));
    saturationAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        processor.parameters, "saturationMode", saturationSelector);
    const std::array<const char*, 8> delaySyncNames {
        "FREE", "1 BAR", "1/2", "1/4", "1/8", "1/8 DOTTED", "1/16", "1/8 TRIPLET"
    };
    for (size_t i = 0; i < delaySyncNames.size(); ++i)
        delaySyncSelector.addItem(delaySyncNames[i], static_cast<int>(i) + 1);
    delaySyncSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff171a1f));
    delaySyncSelector.setColour(juce::ComboBox::textColourId, juce::Colour(0xffe6e8eb));
    delaySyncSelector.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff343941));
    delaySyncAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
        processor.parameters, "delaySync", delaySyncSelector);
    addAndMakeVisible(delaySyncSelector);
    const std::array<const char*, 4> chainIds { "chainSlot1", "chainSlot2", "chainSlot3", "chainSlot4" };
    const std::array<const char*, 4> chainLabels { "CHAIN 1", "CHAIN 2", "CHAIN 3", "CHAIN 4" };
    for (size_t i = 0; i < chainSlots.size(); ++i)
    {
        auto& slot = chainSlots[i];
        slot.addItem("BYPASS", 1);
        slot.addItem("SATURATION", 2);
        slot.addItem("LOW-PASS", 3);
        slot.addItem("HIGH-PASS", 4);
        slot.addItem("ECHO", 5);
        slot.setSelectedId(1, juce::dontSendNotification);
        slot.setTooltip(juce::String(chainLabels[i]) + " — serial master-chain module; reorder by changing the slot assignments");
        slot.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff171a1f));
        slot.setColour(juce::ComboBox::textColourId, juce::Colour(0xffe6e8eb));
        slot.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff343941));
        addAndMakeVisible(slot);
        chainAttachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            processor.parameters, chainIds[i], slot);
    }
    addAndMakeVisible(saturationSelector);
    presetSelector.setTooltip("Select one of 24 ASH low-end starting presets");
    randomButton.setTooltip("Generate a new low-end variation; locked layers are preserved");
    presetSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff171a1f));
    presetSelector.setColour(juce::ComboBox::textColourId, juce::Colour(0xffe6e8eb));
    presetSelector.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff343941));
    addAndMakeVisible(presetSelector);
    randomButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff34302c));
    randomButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffe6e8eb));
    addAndMakeVisible(randomButton);

    const std::array<const char*, 6> lockNames { "LOCK KICK", "LOCK SUB", "LOCK BASS",
                                                 "LOCK RUMBLE", "LOCK MID", "LOCK HIGH" };
    for (size_t i = 0; i < layerLocks.size(); ++i)
    {
        layerLocks[i].setButtonText(lockNames[i]);
        layerLocks[i].setColour(juce::ToggleButton::textColourId, juce::Colour(0xffc7cbd2));
        layerLocks[i].setColour(juce::ToggleButton::tickColourId, juce::Colour(0xffd66a36));
        addAndMakeVisible(layerLocks[i]);
    }

    auto styleHeaderButton = [](juce::TextButton& button)
    {
        button.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff292e35));
        button.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffe6e8eb));
    };

    styleHeaderButton(analyzeKickButton);
    analyzeKickButton.setTooltip("Analyze an external kick and build a complementary bass starting point");
    addAndMakeVisible(analyzeKickButton);
    analyzeKickButton.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser>("Analyze external kick",
            juce::File::getSpecialLocation(juce::File::userMusicDirectory),
            "*.wav;*.aif;*.aiff;*.flac;*.ogg;*.mp3");
        fileChooser->launchAsync(juce::FileBrowserComponent::openMode
                               | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& chooser)
            {
                const auto file = chooser.getResult();
                if (file.existsAsFile())
                {
                    const bool ok = processor.analyzeKickFile(file);
                    analyzeKickButton.setButtonText(ok ? "KICK ANALYZED" : "ANALYSIS FAILED");
                }
            });
    };

    for (auto* button : { &saveButton, &loadButton, &storeAButton, &storeBButton, &swapButton })
    {
        styleHeaderButton(*button);
        addAndMakeVisible(*button);
    }

    saveButton.setTooltip("Save all current parameters as an ASH preset");
    loadButton.setTooltip("Load an .ashpreset file");
    storeAButton.setTooltip("Store the current sound in snapshot A");
    storeBButton.setTooltip("Store the current sound in snapshot B");
    swapButton.setTooltip("Recall the other stored snapshot");

    saveButton.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Save ASH preset", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.ashpreset");
        fileChooser->launchAsync(juce::FileBrowserComponent::saveMode
                               | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& chooser)
            {
                auto file = chooser.getResult();
                if (file == juce::File{})
                    return;
                if (!file.hasFileExtension("ashpreset"))
                    file = file.withFileExtension("ashpreset");
                if (auto xml = processor.parameters.copyState().createXml())
                    file.replaceWithText(xml->toString());
            });
    };

    loadButton.onClick = [this]
    {
        fileChooser = std::make_unique<juce::FileChooser>(
            "Load ASH preset", juce::File::getSpecialLocation(juce::File::userDocumentsDirectory),
            "*.ashpreset");
        fileChooser->launchAsync(juce::FileBrowserComponent::openMode
                               | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& chooser)
            {
                const auto file = chooser.getResult();
                if (!file.existsAsFile())
                    return;
                if (auto xml = juce::XmlDocument::parse(file))
                    if (xml->hasTagName(processor.parameters.state.getType()))
                        processor.parameters.replaceState(juce::ValueTree::fromXml(*xml));
            });
    };

    storeAButton.onClick = [this] { snapshotA = processor.parameters.copyState(); };
    storeBButton.onClick = [this] { snapshotB = processor.parameters.copyState(); };
    swapButton.onClick = [this]
    {
        if (snapshotA.isValid() && snapshotB.isValid())
            std::swap(snapshotA, snapshotB);
        if (snapshotA.isValid())
            processor.parameters.replaceState(snapshotA.createCopy());
    };

    presetSelector.onChange = [this]
    {
        const std::array<const char*, 74> allIds {
            "kickLevel", "kickDecay", "kickClick", "kickTune", "subLevel", "subTune",
            "bassLevel", "bassTune", "rumbleLevel", "rumbleTune", "midRumbleLevel", "midRumbleTune",
            "highRumbleLevel", "highRumbleTune", "duckAmount", "duckRelease", "drive", "output", "mix",
            "eqLow", "eqLowMid", "eqHighMid", "eqHigh",
            "kickHP", "kickLP", "subHP", "subLP", "bassHP", "bassLP", "rumbleHP", "rumbleLP",
            "midRumbleHP", "midRumbleLP", "highRumbleHP", "highRumbleLP",
            "kickDrive", "subDrive", "bassDrive", "rumbleDrive", "midRumbleDrive", "highRumbleDrive",
            "kickDelay", "subDelay", "bassDelay", "rumbleDelay", "midRumbleDelay", "highRumbleDelay",
            "delayTime", "delayFeedback", "kickReverb", "subReverb", "bassReverb", "rumbleReverb", "midRumbleReverb", "highRumbleReverb", "reverbRoom", "reverbDamping", "reverbWidth", "modRate", "kickMod", "subMod", "bassMod", "rumbleMod", "midRumbleMod", "highRumbleMod", "subEnv", "bassEnv", "rumbleEnv", "midRumbleEnv", "highRumbleEnv", "kickPitchDrop", "kickPitchTime", "sidechainThreshold", "sidechainSensitivity"
        };
        for (const auto* id : allIds)
            if (auto* parameter = processor.parameters.getParameter(id))
                parameter->setValueNotifyingHost(parameter->getDefaultValue());
        auto set = [this](const char* id, float value)
        {
            if (auto* parameter = processor.parameters.getParameter(id))
                parameter->setValueNotifyingHost(parameter->getNormalisableRange().convertTo0to1(value));
        };
        switch (presetSelector.getSelectedId())
        {
            case 1:
                set("kickLevel", 0.82f); set("kickDecay", 0.46f); set("kickClick", 0.14f);
                set("kickTune", 49.0f); set("subLevel", 0.62f); set("subTune", 38.0f);
                set("bassLevel", 0.12f); set("rumbleLevel", 0.20f); set("midRumbleLevel", 0.05f);
                set("highRumbleLevel", 0.02f); set("drive", 0.15f); set("duckAmount", 0.78f);
                set("kickHP", 22.0f); set("kickLP", 11000.0f); set("subLP", 95.0f);
                set("rumbleLP", 150.0f); break;
            case 2:
                set("kickLevel", 0.88f); set("kickDecay", 0.30f); set("kickClick", 0.08f);
                set("kickTune", 54.0f); set("subLevel", 0.48f); set("subTune", 43.0f);
                set("bassLevel", 0.08f); set("rumbleLevel", 0.04f); set("midRumbleLevel", 0.0f);
                set("highRumbleLevel", 0.0f); set("drive", 0.08f); set("duckAmount", 0.62f);
                set("kickLP", 8500.0f); set("subLP", 82.0f); break;
            case 3:
                set("kickLevel", 0.78f); set("kickDecay", 0.58f); set("kickClick", 0.32f);
                set("kickTune", 46.0f); set("subLevel", 0.40f); set("subTune", 36.0f);
                set("bassLevel", 0.22f); set("rumbleLevel", 0.26f); set("midRumbleLevel", 0.18f);
                set("highRumbleLevel", 0.12f); set("drive", 0.42f); set("duckAmount", 0.82f);
                set("kickLP", 12500.0f); set("rumbleLP", 210.0f); set("highRumbleHP", 260.0f); break;
            case 4:
                set("kickLevel", 0.76f); set("kickDecay", 0.52f); set("kickClick", 0.10f);
                set("kickTune", 50.0f); set("subLevel", 0.55f); set("subTune", 40.0f);
                set("bassLevel", 0.10f); set("rumbleLevel", 0.36f); set("rumbleTune", 52.0f);
                set("midRumbleLevel", 0.24f); set("highRumbleLevel", 0.08f);
                set("drive", 0.18f); set("duckAmount", 0.74f); set("rumbleLP", 190.0f); break;
            case 5:
                set("kickLevel", 0.80f); set("kickDecay", 0.64f); set("kickClick", 0.12f);
                set("kickTune", 45.0f); set("subLevel", 0.68f); set("subTune", 34.0f);
                set("bassLevel", 0.16f); set("rumbleLevel", 0.30f); set("midRumbleLevel", 0.10f);
                set("highRumbleLevel", 0.04f); set("drive", 0.22f); set("duckAmount", 0.88f);
                set("subLP", 76.0f); set("rumbleLP", 125.0f); break;
            case 6:
                set("kickLevel", 0.76f); set("kickDecay", 0.40f); set("kickClick", 0.28f);
                set("kickTune", 58.0f); set("subLevel", 0.42f); set("subTune", 45.0f);
                set("bassLevel", 0.28f); set("bassTune", 82.0f); set("rumbleLevel", 0.12f);
                set("midRumbleLevel", 0.28f); set("highRumbleLevel", 0.22f);
                set("drive", 0.30f); set("duckAmount", 0.68f); break;
            case 7:
                set("kickLevel", 0.70f); set("kickDecay", 0.78f); set("kickClick", 0.05f);
                set("kickTune", 42.0f); set("subLevel", 0.82f); set("subTune", 30.0f);
                set("bassLevel", 0.04f); set("rumbleLevel", 0.18f); set("midRumbleLevel", 0.02f);
                set("highRumbleLevel", 0.0f); set("drive", 0.12f); set("duckAmount", 0.92f);
                set("subLP", 68.0f); break;
            case 8:
                set("kickLevel", 0.90f); set("kickDecay", 0.34f); set("kickClick", 0.42f);
                set("kickTune", 62.0f); set("subLevel", 0.38f); set("subTune", 48.0f);
                set("bassLevel", 0.12f); set("rumbleLevel", 0.08f); set("midRumbleLevel", 0.16f);
                set("highRumbleLevel", 0.18f); set("drive", 0.48f); set("duckAmount", 0.72f);
                set("kickLP", 16000.0f); break;
            case 9:
                set("kickLevel", 0.84f); set("kickDecay", 0.38f); set("kickClick", 0.16f);
                set("kickTune", 51.0f); set("subLevel", 0.56f); set("subTune", 40.0f);
                set("bassLevel", 0.18f); set("bassTune", 72.0f); set("rumbleLevel", 0.12f);
                set("drive", 0.22f); set("duckAmount", 0.78f); set("kickDrive", 0.12f); break;
            case 10:
                set("kickLevel", 0.78f); set("kickDecay", 0.72f); set("kickClick", 0.08f);
                set("kickTune", 44.0f); set("subLevel", 0.72f); set("subTune", 33.0f);
                set("rumbleLevel", 0.32f); set("rumbleTune", 42.0f); set("rumbleLP", 130.0f);
                set("drive", 0.18f); set("duckAmount", 0.90f); break;
            case 11:
                set("kickLevel", 0.92f); set("kickDecay", 0.30f); set("kickClick", 0.36f);
                set("kickTune", 60.0f); set("subLevel", 0.38f); set("bassLevel", 0.20f);
                set("bassTune", 88.0f); set("midRumbleLevel", 0.12f); set("drive", 0.48f);
                set("kickDrive", 0.32f); set("bassDrive", 0.24f); break;
            case 12:
                set("kickLevel", 0.74f); set("kickDecay", 0.58f); set("kickTune", 47.0f);
                set("subLevel", 0.60f); set("subTune", 37.0f); set("rumbleLevel", 0.26f);
                set("rumbleTune", 46.0f); set("midRumbleLevel", 0.16f); set("duckAmount", 0.82f);
                set("rumbleDrive", 0.18f); break;
            case 13:
                set("kickLevel", 0.90f); set("kickDecay", 0.26f); set("kickClick", 0.06f);
                set("kickTune", 56.0f); set("subLevel", 0.46f); set("bassLevel", 0.10f);
                set("bassTune", 74.0f); set("rumbleLevel", 0.02f); set("drive", 0.10f);
                set("duckAmount", 0.64f); break;
            case 14:
                set("kickLevel", 0.70f); set("kickDecay", 0.82f); set("kickTune", 40.0f);
                set("subLevel", 0.86f); set("subTune", 29.0f); set("subLP", 72.0f);
                set("bassLevel", 0.04f); set("rumbleLevel", 0.16f); set("duckAmount", 0.94f);
                set("subDrive", 0.10f); break;
            case 15:
                set("kickLevel", 0.78f); set("kickDecay", 0.42f); set("kickClick", 0.28f);
                set("kickTune", 55.0f); set("subLevel", 0.46f); set("bassLevel", 0.20f);
                set("bassTune", 92.0f); set("midRumbleLevel", 0.24f); set("highRumbleLevel", 0.12f);
                set("duckAmount", 0.70f); break;
            case 16:
                set("kickLevel", 0.88f); set("kickDecay", 0.36f); set("kickClick", 0.44f);
                set("kickTune", 64.0f); set("subLevel", 0.34f); set("bassLevel", 0.12f);
                set("midRumbleLevel", 0.18f); set("highRumbleLevel", 0.22f);
                set("drive", 0.42f); set("kickDrive", 0.28f); break;
            case 17:
                set("kickLevel", 0.76f); set("kickDecay", 0.50f); set("kickTune", 50.0f);
                set("subLevel", 0.54f); set("bassLevel", 0.12f); set("rumbleLevel", 0.30f);
                set("rumbleTune", 50.0f); set("midRumbleLevel", 0.20f); set("duckAmount", 0.76f);
                set("rumbleLP", 180.0f); break;
            case 18:
                set("kickLevel", 0.86f); set("kickDecay", 0.34f); set("kickClick", 0.22f);
                set("kickTune", 57.0f); set("subLevel", 0.42f); set("bassLevel", 0.16f);
                set("rumbleLevel", 0.10f); set("midRumbleLevel", 0.18f); set("drive", 0.36f);
                set("midRumbleDrive", 0.22f); break;
            case 19:
                set("kickLevel", 0.72f); set("kickDecay", 0.68f); set("kickTune", 43.0f);
                set("subLevel", 0.62f); set("rumbleLevel", 0.40f); set("rumbleTune", 55.0f);
                set("midRumbleLevel", 0.28f); set("highRumbleLevel", 0.08f);
                set("rumbleLP", 220.0f); set("duckAmount", 0.86f); break;
            case 20:
                set("kickLevel", 0.80f); set("kickDecay", 0.60f); set("kickTune", 48.0f);
                set("subLevel", 0.68f); set("subTune", 36.0f); set("rumbleLevel", 0.22f);
                set("rumbleLP", 115.0f); set("midRumbleLevel", 0.04f); set("highRumbleLevel", 0.0f);
                set("duckAmount", 0.88f); break;
            case 21:
                set("kickLevel", 0.78f); set("kickDecay", 0.44f); set("kickClick", 0.20f);
                set("kickTune", 52.0f); set("subLevel", 0.50f); set("bassLevel", 0.14f);
                set("rumbleLevel", 0.16f); set("midRumbleLevel", 0.20f); set("highRumbleLevel", 0.16f);
                set("highRumbleHP", 340.0f); set("highRumbleDrive", 0.18f); break;
            case 22:
                set("kickLevel", 0.84f); set("kickDecay", 0.40f); set("kickTune", 54.0f);
                set("subLevel", 0.58f); set("bassLevel", 0.30f); set("bassTune", 78.0f);
                set("bassHP", 42.0f); set("bassLP", 180.0f); set("duckAmount", 0.84f);
                set("bassDrive", 0.22f); break;
            case 23:
                set("kickLevel", 0.82f); set("kickDecay", 0.54f); set("kickClick", 0.12f);
                set("kickTune", 46.0f); set("subLevel", 0.58f); set("subTune", 38.0f);
                set("rumbleLevel", 0.28f); set("midRumbleLevel", 0.14f); set("drive", 0.24f);
                set("duckAmount", 0.80f); break;
            case 24:
                set("kickLevel", 0.88f); set("kickDecay", 0.48f); set("kickClick", 0.30f);
                set("kickTune", 53.0f); set("subLevel", 0.60f); set("bassLevel", 0.22f);
                set("rumbleLevel", 0.24f); set("midRumbleLevel", 0.20f); set("highRumbleLevel", 0.10f);
                set("drive", 0.38f); set("duckAmount", 0.86f); set("kickDrive", 0.18f);
                set("subDrive", 0.12f); set("rumbleDrive", 0.18f); break;
            default: break;
        }
    };

    randomButton.onClick = [this]
    {
        juce::Random random;
        const std::array<const char*, 68> ids {
            "kickLevel", "kickDecay", "kickClick", "kickTune", "subLevel", "subTune",
            "bassLevel", "bassTune", "rumbleLevel", "rumbleTune", "midRumbleLevel", "midRumbleTune",
            "highRumbleLevel", "highRumbleTune", "duckAmount", "duckRelease", "drive",
            "kickHP", "kickLP", "subHP", "subLP", "bassHP", "bassLP",
            "rumbleHP", "rumbleLP", "midRumbleHP", "midRumbleLP", "highRumbleHP", "highRumbleLP",
            "kickDrive", "subDrive", "bassDrive", "rumbleDrive", "midRumbleDrive", "highRumbleDrive",
            "kickDelay", "subDelay", "bassDelay", "rumbleDelay", "midRumbleDelay", "highRumbleDelay",
            "delayTime", "delayFeedback", "kickReverb", "subReverb", "bassReverb", "rumbleReverb", "midRumbleReverb", "highRumbleReverb", "reverbRoom", "reverbDamping", "reverbWidth", "modRate", "kickMod", "subMod", "bassMod", "rumbleMod", "midRumbleMod", "highRumbleMod", "subEnv", "bassEnv", "rumbleEnv", "midRumbleEnv", "highRumbleEnv", "kickPitchDrop", "kickPitchTime", "sidechainThreshold", "sidechainSensitivity"
        };
        auto isLocked = [this](const juce::String& id)
        {
            if (id.startsWith("kick")) return layerLocks[0].getToggleState();
            if (id.startsWith("sub")) return layerLocks[1].getToggleState();
            if (id.startsWith("bass")) return layerLocks[2].getToggleState();
            if (id.startsWith("midRumble")) return layerLocks[4].getToggleState();
            if (id.startsWith("highRumble")) return layerLocks[5].getToggleState();
            if (id.startsWith("rumble")) return layerLocks[3].getToggleState();
            return false;
        };
        for (const auto* id : ids)
            if (!isLocked(id))
                if (auto* parameter = processor.parameters.getParameter(id))
                    parameter->setValueNotifyingHost(random.nextFloat());
        presetSelector.setSelectedId(0, juce::dontSendNotification);
    };

    for (int i = 0; i < controlCount; ++i)
    {
        auto& slider = sliders[static_cast<size_t>(i)];
        auto& label = labels[static_cast<size_t>(i)];
        label.setText(names[static_cast<size_t>(i)], juce::dontSendNotification);
        label.setColour(juce::Label::textColourId, juce::Colour(0xffaeb3bd));
        label.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
        label.setJustificationType(juce::Justification::centredLeft);
        addAndMakeVisible(label);

        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTooltip(names[static_cast<size_t>(i)]);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 72, 20);
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffe0783e));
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
    g.fillAll(juce::Colour(0xff090b0e));
    juce::ColourGradient headerGlow(juce::Colour(0xff20252c), 0.0f, 0.0f,
                                    juce::Colour(0xff0b0d10), 0.0f, 118.0f, false);
    g.setGradientFill(headerGlow);
    g.fillRect(0, 0, getWidth(), 118);
    g.setColour(juce::Colour(0xfff0f1f3));
    g.setFont(juce::Font(juce::FontOptions(28.0f, juce::Font::bold)));
    g.drawText("ASH", 25, 16, 76, 35, juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffd66a36));
    g.drawText("TOTAL LOW-END", 102, 16, 310, 35, juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xff9299a3));
    g.setFont(juce::Font(juce::FontOptions(10.5f, juce::Font::bold)));
    g.drawText("ASH AUDIO LAB     /     INDUSTRIAL LOW FREQUENCY DESIGN", 27, 53, 560, 17,
               juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xffd66a36));
    g.fillRect(27, 78, 64, 2);
    g.setColour(juce::Colour(0xff737b86));
    g.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
    g.drawText("PRESET / RANDOM", 510, 14, 220, 12, juce::Justification::centredLeft);
    g.drawText("OUTPUT CHARACTER", 886, 14, 188, 12, juce::Justification::centredLeft);
    g.setColour(juce::Colour(0xff171b21));
    g.fillRoundedRectangle(18.0f, 98.0f, static_cast<float>(getWidth() - 36), 48.0f, 8.0f);
    g.setColour(juce::Colour(0xff303741));
    g.drawRoundedRectangle(18.0f, 98.0f, static_cast<float>(getWidth() - 36), 48.0f, 8.0f, 1.0f);
    g.setColour(juce::Colour(0xff11151a));
    g.fillRoundedRectangle(18.0f, 154.0f, static_cast<float>(getWidth() - 36),
                           static_cast<float>(getHeight() - 172), 9.0f);
    g.setColour(juce::Colour(0xff303741));
    g.drawRoundedRectangle(18.0f, 154.0f, static_cast<float>(getWidth() - 36),
                           static_cast<float>(getHeight() - 172), 9.0f, 1.0f);
    constexpr int columns = 8;
    constexpr int rows = 10;
    const float left = 27.0f;
    const float top = 164.0f;
    const float cellW = static_cast<float>(getWidth() - 54) / columns;
    const float cellH = static_cast<float>(getHeight() - 190) / rows;
    const std::array<int, 4> sectionStarts { 0, 18, 35, 49 };
    const std::array<const char*, 4> sectionNames {
        "01  KICK / CORE", "02  FILTERS / MASTER EQ",
        "03  DRIVE / DELAY", "04  SPACE / MODULATION"
    };
    const std::array<juce::Colour, 4> sectionAccents {
        juce::Colour(0xffd66a36), juce::Colour(0xffb77a48),
        juce::Colour(0xff8f694e), juce::Colour(0xffa45b42)
    };
    for (int i = 0; i < controlCount; ++i)
    {
        const int col = i % columns;
        const int row = i / columns;
        const float x = left + col * cellW;
        const float y = top + row * cellH;
        int section = (i >= 49) ? 3 : (i >= 35) ? 2 : (i >= 18) ? 1 : 0;
        g.setColour((row % 2 == 0) ? juce::Colour(0xff191e25) : juce::Colour(0xff151a20));
        g.fillRoundedRectangle(x + 2.0f, y + 2.0f, cellW - 5.0f, cellH - 5.0f, 5.0f);
        g.setColour(juce::Colour(0xff292f38));
        g.drawRoundedRectangle(x + 2.0f, y + 2.0f, cellW - 5.0f, cellH - 5.0f, 5.0f, 0.7f);
        g.setColour(sectionAccents[static_cast<size_t>(section)]);
        g.fillRoundedRectangle(x + 3.0f, y + 7.0f, 2.0f, cellH - 15.0f, 1.0f);
        if (i == sectionStarts[static_cast<size_t>(section)])
        {
            g.setColour(sectionAccents[static_cast<size_t>(section)]);
            g.setFont(juce::Font(juce::FontOptions(8.0f, juce::Font::bold)));
            g.drawText(sectionNames[static_cast<size_t>(section)],
                       static_cast<int>(x + 9.0f), static_cast<int>(y + 3.0f),
                       static_cast<int>(cellW - 15.0f), 12, juce::Justification::centredLeft,
                       true);
        }
    }
}

void ASHTotalLowEndAudioProcessorEditor::resized()
{
    engineButton.setBounds(getWidth() - 142, 28, 116, 28);
    saveButton.setBounds(510, 64, 72, 24);
    loadButton.setBounds(588, 64, 72, 24);
    storeAButton.setBounds(666, 64, 82, 24);
    storeBButton.setBounds(754, 64, 82, 24);
    swapButton.setBounds(842, 64, 72, 24);
    analyzeKickButton.setBounds(920, 64, 154, 24);
    presetSelector.setBounds(510, 28, 230, 28);
    saturationSelector.setBounds(886, 28, 138, 28);
    delaySyncSelector.setBounds(510, 88, 190, 24);
    for (size_t i = 0; i < chainSlots.size(); ++i)
        chainSlots[i].setBounds(710 + static_cast<int>(i) * 91, 88, 86, 24);
    randomButton.setBounds(750, 28, 130, 28);
    for (size_t i = 0; i < layerLocks.size(); ++i)
        layerLocks[i].setBounds(28 + static_cast<int>(i) * 78, 88, 76, 18);
    constexpr int columns = 8;
    constexpr int rows = 10;
    const int left = 27;
    const int top = 164;
    const int cellW = (getWidth() - 54) / columns;
    const int cellH = (getHeight() - 190) / rows;
    for (int i = 0; i < controlCount; ++i)
    {
        const int col = i % columns;
        const int row = i / columns;
        const int x = left + col * cellW;
        const int y = top + row * cellH;
        const bool sectionStart = (i == 0 || i == 18 || i == 35 || i == 49);
        labels[static_cast<size_t>(i)].setBounds(x + 8, y + (sectionStart ? 17 : 7),
                                                  cellW - 16, 17);
        sliders[static_cast<size_t>(i)].setBounds(x + 7, y + (sectionStart ? 34 : 24),
                                                   cellW - 14, cellH - (sectionStart ? 38 : 28));
    }
}
