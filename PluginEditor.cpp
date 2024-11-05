#include "PluginProcessor.h"
#include "PluginEditor.h"




//==============================================================================
SpaceAndSoundAudioProcessorEditor::SpaceAndSoundAudioProcessorEditor (SpaceAndSoundAudioProcessor& p)
	: AudioProcessorEditor(&p), audioProcessor(p), tabbedComponent(juce::TabbedButtonBar::TabsAtTop)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);

    dataLabel.setText(audioProcessor.serverResult, juce::dontSendNotification);
	dataLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::black);

	dataViewport.setViewedComponent(&dataLabel, false);

	tabbedComponent.addTab("Data", juce::Colours::lightgrey, &dataViewport, true);
	addAndMakeVisible(tabbedComponent);

	segmentTabComponent.addAndMakeVisible(segmentManager.tagComboBox);
	segmentTabComponent.addAndMakeVisible(segmentManager.grid);

    segmentTabComponent.addAndMakeVisible(addSegmentButton);
	addSegmentButton.setButtonText("Add Segment");

    addSegmentButton.onClick = [this] { openNewSegmentWindow(); };

    tabbedComponent.addTab("Segments", juce::Colours::lightgrey, &segmentTabComponent, true);

    startTimer(1000); //Timer that will trigger every 1000 milliseconds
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

	for (const auto& tag : audioProcessor.getTagData())
	{
        displayText << "ID: " << tag.tagID << "\n"
            << "Alias: " << tag.alias << "\n"
            << "Positioning Mode: " << tag.positioningMode << "\n"
            << "Fixed Height: " << tag.fixedHeight << "\n"
            << "High Update Interval: " << tag.highUpdateInterval << "\n"
            << "Low Update Interval: " << tag.lowUpdateInterval << "\n"
            << "Use Dynamic Update: " << juce::int32(tag.useDynamicUpdate) << "\n"
			<< "Current Rate: " << tag.currentRate << "\n"
			<< "Last Seen: " << tag.lastSeen << "\n"
			<< "Current: " << tag.current << "\n"
			<< "Connection Status: " << tag.connectionStatus << "\n"
			<< "Battery: " << tag.battery << "\n"
			<< "Coordinates: (" << tag.coordX << ", " << tag.coordY << ", " << tag.coordZ << ")\n\n";
	}


	dataLabel.setText(displayText, juce::dontSendNotification);
	//Update the size of the dataLabel based on its content
    dataLabel.setSize(dataViewport.getWidth() - dataViewport.getScrollBarThickness(), dataLabel.getFont().getHeight() * ((audioProcessor.getAnchorData().size() + 1) * 13 + (audioProcessor.getTagData().size() + 1) * 15));

    std::vector<AnchorData> anchors = audioProcessor.getAnchorData();

    if (segmentManager.mainSegment.getCornerCoordinates().size() == 0) {
        if (anchors.size() > 0) {
            for (int i = 0; i < anchors.size(); i++) {
                if (anchors[i].connectionStatus == 3) {
                    segmentManager.mainSegment.getCornerCoordinates().push_back(Point(anchors[i].coordX, anchors[i].coordY));
                }
            }
            segmentManager.mainSegment.sortListClockwise();
            segmentManager.mainSegment.getCornerCoordinates().push_back(segmentManager.mainSegment.getCornerCoordinates()[0]);
            segmentManager.mainSegment.setIsMainSegment(true);
        }
    }

    auto selectedTag = segmentManager.tagComboBox.getSelectedId();

    segmentManager.tagComboBox.clear();
    //segmentManager.tags.clear();
    segmentManager.clearTags();

    std::vector<TagData> tags = audioProcessor.getTagData();

    if (tags.size() > 0) {
        for (int i = 1; i <= tags.size(); i++) {
            segmentManager.tagComboBox.addItem(juce::String("Tag ") + juce::String(i), i);
            segmentManager.addTag(Point(tags[i - 1].coordX, tags[i - 1].coordY));

            if (segmentManager.getSegments().size() < tags.size())
            {

				//segmentManager.addSegment(segmentManager.getMainSegment());
				//segmentManager.segments.push_back(segmentManager.mainSegment);

                segmentManager.mainSegment.setIsMainSegment(i);
                segmentManager.mainSegment.setTagId(i);

                //segmentManager.segments.push_back(segmentManager.mainSegment);
				segmentManager.addSegment(segmentManager.mainSegment);
            }
        }
    }


    segmentManager.tagComboBox.setSelectedId(selectedTag, juce::dontSendNotification);

}

void SpaceAndSoundAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..

    tabbedComponent.setBounds(10, 10, getWidth() - 20, getHeight() - 20);

    segmentManager.grid.setBounds(0, 0, tabbedComponent.getWidth() / 2, tabbedComponent.getHeight() / 2);

	segmentManager.tagComboBox.setBounds(200, 10, getWidth() - 250, 20);

    addSegmentButton.setBounds(200, 40, getWidth() - 250, 20);
}

void SpaceAndSoundAudioProcessorEditor::timerCallback()
{
	repaint();
}

void SpaceAndSoundAudioProcessorEditor::openNewSegmentWindow() {

    if (segmentManager.tagComboBox.getSelectedId() == 0)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "No Tag Selected", "Please select a tag before adding a segment.");
        return;
    }

    window.reset(new CustomDocumentWindow("New Segment",
        [this](int newOutputChannel, int newMidiNote) {
        },
        [this]() {
            window.reset();
        }));


    window->setUsingNativeTitleBar(true);
    window->centreWithSize(400, 300);
    window->setVisible(true);
}