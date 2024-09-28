#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SpaceAndSoundAudioProcessorEditor::SpaceAndSoundAudioProcessorEditor (SpaceAndSoundAudioProcessor& p)
	: AudioProcessorEditor(&p), audioProcessor(p), tabbedComponent(juce::TabbedButtonBar::TabsAtTop)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);

    serverResultLabel.setText(audioProcessor.serverResult, juce::dontSendNotification);

	serverResultLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::black);

	tabbedComponent.addTab("Data", juce::Colours::lightgrey, &serverResultLabel, true);

	addAndMakeVisible(tabbedComponent);

}

SpaceAndSoundAudioProcessorEditor::~SpaceAndSoundAudioProcessorEditor()
{
}

//==============================================================================
void SpaceAndSoundAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::black);
    g.setFont (15.0f);


    juce::String displayText;

    for (const auto& anchor : audioProcessor.getAnchorData())
    {
        displayText << "ID: " << anchor.shortID << "\n"
            << "Role: " << anchor.role << "\n"
            << "Long ID: " << anchor.longID << "\n"
            << "Cell Size: " << anchor.cellSize << "\n"
            << "HW Version: " << anchor.hwVersion << "\n"
            << "SW Version: " << anchor.swVersion << "\n"
            << "Model: " << anchor.modelString << "\n"
            << "Coordinates: (" << anchor.coordX << ", " << anchor.coordY << ", " << anchor.coordZ << ")\n"
            << "Last Connection Established: " << anchor.lastConnectionEstablished << "\n"
            << "Last Connection Lost: " << anchor.lastConnectionLost << "\n"
            << "Connection Status: " << anchor.connectionStatus << "\n\n";
    }

	serverResultLabel.setText(displayText, juce::dontSendNotification);

    //serverResultLabel.setText(audioProcessor.serverResult, juce::dontSendNotification);
}

void SpaceAndSoundAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..

    tabbedComponent.setBounds(10, 10, getWidth() - 20, getHeight() - 20);
}
