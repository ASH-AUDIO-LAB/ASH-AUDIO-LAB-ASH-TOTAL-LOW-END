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
        "highRumbleHP", "highRumbleLP", "mix", "eqLow", "eqLowMid", "eqHighMid", "eqHigh",
        "kickDrive", "subDrive", "bassDrive", "rumbleDrive", "midRumbleDrive", "highRumbleDrive"
    };
    const std::array<const char*, controlCount> names {
        "KICK LEVEL", "KICK DECAY", "KICK CLICK", "KICK TUNE",
        "SUB LEVEL", "SUB TUNE", "BASS LEVEL", "BASS TUNE",
        "RUMBLE LEVEL", "RUMBLE TUNE", "MID RUMBLE", "MID RUMBLE TUNE",
        "HIGH RUMBLE", "HIGH RUMBLE TUNE", "AUTO DUCK", "DUCK RELEASE", "DRIVE", "OUTPUT",
        "KICK HP", "KICK LP", "SUB HP", "SUB LP", "BASS HP", "BASS LP",
        "LOW RUMBLE HP", "LOW RUMBLE LP", "MID RUMBLE HP", "MID RUMBLE LP",
        "HIGH RUMBLE HP", "HIGH RUMBLE LP", "DRY / WET", "MASTER LOW", "MASTER LOW MID", "MASTER HIGH MID", "MASTER HIGH",
        "KICK DRIVE", "SUB DRIVE", "BASS DRIVE", "LOW RUMBLE DRIVE", "MID RUMBLE DRIVE", "HIGH RUMBLE DRIVE"
    };

    engineAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        processor.parameters, "engineOn", engineButton);
    addAndMakeVisible(engineButton);
    engineButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xffe6e8eb));

    presetSelector.addItem("01  DARK FOUNDATION", 1);
    presetSelector.addItem("02  DRY PRESSURE", 2);
    presetSelector.addItem("03  INDUSTRIAL WEIGHT", 3);
    presetSelector.addItem("04  HYPNOTIC RUMBLE", 4);
    presetSelector.addItem("05  DEEP WAREHOUSE", 5);
    presetSelector.addItem("06  TRIBAL DRIVE", 6);
    presetSelector.addItem("07  SUB PRESSURE", 7);
    presetSelector.addItem("08  RAW IMPACT", 8);
    presetSelector.setSelectedId(1, juce::dontSendNotification);
    presetSelector.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xff171a1f));
    presetSelector.setColour(juce::ComboBox::textColourId, juce::Colour(0xffe6e8eb));
    presetSelector.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xff343941));
    addAndMakeVisible(presetSelector);
    randomButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff34302c));
    randomButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffe6e8eb));
    addAndMakeVisible(randomButton);


    auto styleHeaderButton = [](juce::TextButton& button)
    {
        button.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff292e35));
        button.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffe6e8eb));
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
            default: break;
        }
    };

    randomButton.onClick = [this]
    {
        juce::Random random;
        const std::array<const char*, 14> ids {
            "kickLevel", "kickDecay", "kickClick", "kickTune", "subLevel", "subTune",
            "bassLevel", "bassTune", "rumbleLevel", "rumbleTune", "midRumbleLevel",
            "highRumbleLevel", "drive", "duckAmount"
        };
        for (const auto* id : ids)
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
    engineButton.setBounds(getWidth() - 142, 28, 116, 28);
    saveButton.setBounds(510, 64, 72, 24);
    loadButton.setBounds(588, 64, 72, 24);
    storeAButton.setBounds(666, 64, 82, 24);
    storeBButton.setBounds(754, 64, 82, 24);
    swapButton.setBounds(842, 64, 72, 24);
    presetSelector.setBounds(510, 28, 230, 28);
    randomButton.setBounds(750, 28, 130, 28);
    constexpr int columns = 6;
    constexpr int rows = 7;
    const int left = 30;
    const int top = 116;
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
