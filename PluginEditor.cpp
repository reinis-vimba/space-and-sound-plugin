#include "PluginProcessor.h"
#include "PluginEditor.h"




//==============================================================================
SpaceAndSoundAudioProcessorEditor::SpaceAndSoundAudioProcessorEditor (SpaceAndSoundAudioProcessor& p, juce::MidiOutput* midiOut)
	: AudioProcessorEditor(&p), audioProcessor(p), midiOutput(midiOut), tabbedComponent(juce::TabbedButtonBar::TabsAtTop)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);

    dataLabel.setText(audioProcessor.serverResult, juce::dontSendNotification);
	dataLabel.setColour(juce::Label::ColourIds::textColourId, juce::Colours::black);

	dataViewport.setViewedComponent(&dataLabel, false);

	tabbedComponent.addTab("Data", juce::Colours::lightgrey, &dataViewport, true);
    tabbedComponent.addTab("Segments", juce::Colours::lightgrey, &segmentTabComponent, true);
	addAndMakeVisible(tabbedComponent);

	segmentTabComponent.addAndMakeVisible(segmentManager.tagComboBox);
	segmentTabComponent.addAndMakeVisible(segmentManager.grid);

    segmentTabComponent.addAndMakeVisible(addSegmentButton);
	addSegmentButton.setButtonText("Add Segment");
    addSegmentButton.onClick = [this] { 
        openNewSegmentWindow(); 
    };

	segmentTabComponent.addAndMakeVisible(segmentListBox);

	segmentListBoxViewport.setViewedComponent(&segmentListBox, false);
	segmentTabComponent.addAndMakeVisible(segmentListBoxViewport);

    segmentListBox.setModel(this);

    startTimer(100); //Timer that will trigger every 100 milliseconds
}

SpaceAndSoundAudioProcessorEditor::~SpaceAndSoundAudioProcessorEditor()
{
	stopTimer();
}

//==============================================================================
void SpaceAndSoundAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::black);
    g.setFont (15.0f);

    this->segmentListBox.setColour(juce::ListBox::backgroundColourId, juce::Colours::lightgrey);


    juce::String displayText;

    static int lastTagSegmentSize = -1;

    if (audioProcessor.getAnchorData().size() != 0)
    {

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
    }
    else {
        displayText << "No anchor data available\n\n";
    }

    if (audioProcessor.getTagData().size() != 0)
    {

        for (const auto& tag : audioProcessor.getTagData())
        {
            displayText << "Tag ID: " << tag.tagID << "\n"
                << "Alias: " << tag.alias << "\n"
                << "Positioning Mode: " << tag.positioningMode << "\n"
                << "Fixed Height: " << tag.fixedHeight << "\n"
                << "High Update Interval: " << tag.highUpdateInterval << "\n"
                << "Low Update Interval: " << tag.lowUpdateInterval << "\n"
                << "Current Rate: " << tag.currentRate << "\n"
                << "Last Seen: " << tag.lastSeen << "\n"
                << "Current: " << tag.current << "\n"
                << "Connection Status: " << tag.connectionStatus << "\n"
                << "Battery: " << tag.battery << "\n"
                << "Coordinates: (" << tag.coordX << ", " << tag.coordY << ", " << tag.coordZ << ")\n\n";
        }
    }
    else {
        displayText << "No tag data available\n\n";
    }

    if (midiOutput)
    {
        displayText << "MIDI Device: " << midiOutput->getName() << "\n";
    }
    else
    {
        displayText << "MIDI Device: Not opened\n";
    }


	dataLabel.setText(displayText, juce::dontSendNotification);
	//Update the size of the dataLabel based on its content
    dataLabel.setSize(dataViewport.getWidth() - dataViewport.getScrollBarThickness(),
        dataLabel.getFont().getHeight() * ((audioProcessor.getAnchorData().size()) * 13 + (audioProcessor.getTagData().size()) * 15));

    std::vector<AnchorData> anchors = audioProcessor.getAnchorData();

    //Create the main segment
    if (segmentManager.mainSegment.getCornerCoordinates().size() == 0) {
        if (anchors.size() > 0) {
            for (int i = 0; i < anchors.size(); i++) {
                if (anchors[i].connectionStatus == 3) {
                    segmentManager.mainSegment.getCornerCoordinates().push_back(Point(anchors[i].coordX, anchors[i].coordY));
                }
            }
            segmentManager.mainSegment.sortListClockwise();

            //Add first value twice to draw full shape
            segmentManager.mainSegment.getCornerCoordinates().push_back(segmentManager.mainSegment.getCornerCoordinates()[0]);

            segmentManager.mainSegment.setIsMainSegment(true);

        }
    }

    auto selectedTag = segmentManager.tagComboBox.getSelectedId();

    segmentManager.tagComboBox.clear();

    segmentManager.clearTags();

    std::vector<TagData> tags = audioProcessor.getTagData();


    //Add main segment to tags
    if (tags.size() > 0) {
        for (int i = 1; i <= tags.size(); i++) {

            segmentManager.tagComboBox.addItem(juce::String("Tag ") + juce::String(i), i);

            segmentManager.addTag(Point(tags[i - 1].coordX, tags[i - 1].coordY));

            if (segmentManager.segments.size() < tags.size())
            {

                segmentManager.mainSegment.setIsMainSegment(i);

                segmentManager.mainSegment.setTagId(i);

				segmentManager.addSegment(segmentManager.mainSegment);
            }
        }
    }


    segmentManager.tagComboBox.setSelectedId(selectedTag, juce::dontSendNotification);

    int tagSegmentSize = segmentManager.GetTagSegments(segmentManager.tagComboBox.getSelectedId()).size();

    if (segmentManager.segments.size() != 0 && selectedTag > 0)
    {
        auto seg = segmentManager.GetTagSegments(selectedTag);
        if (seg.size() != 0)
        {
            for (int i = 0; i < seg.size(); i++) {

                bool is = seg[i].isPointInsideSegment(segmentManager.getTags()[selectedTag - 1]);
                seg[i].setTagInside(is);
            }

            for (int i = 0; i < seg.size(); i++) {
                if (seg[i].getOutputChannel() != 0)
                {
                    auto note = std::make_pair(seg[i].getOutputChannel(), seg[i].getMidiNote());

                    if (seg[i].getIsTagInside()) {
                        if (activeNotes.find(note) == activeNotes.end()) {
                            auto message = juce::MidiMessage::noteOn(seg[i].getOutputChannel(), seg[i].getMidiNote(), (juce::uint8)100);
                            message.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - 0.0);
                            audioProcessor.midiManager.getMidiMessageCollector().addMessageToQueue(message);
                            activeNotes.insert(note);
                        }
                    }
                    else {
                        if (activeNotes.find(note) != activeNotes.end()) {
                            auto message = juce::MidiMessage::noteOff(seg[i].getOutputChannel(), seg[i].getMidiNote(), (juce::uint8)100);
                            message.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - 0.0);
                            audioProcessor.midiManager.getMidiMessageCollector().addMessageToQueue(message);
                            activeNotes.erase(note);
                        }
                    }

                }

                if (seg[i].getIsTagInside()) {
                    juce::Logger::writeToLog(juce::String(selectedTag) + " is inside " + juce::String(i));

                }

            }

        }
    }

    if (tagSegmentSize != lastTagSegmentSize)
    {
        lastTagSegmentSize = tagSegmentSize;
        segmentListBox.setBounds(0, 
            150, 
            tabbedComponent.getWidth(), 
            tagSegmentSize * 30); // Each segment has a height of 30 
    }

    segmentManager.grid.repaint();
    segmentListBox.updateContent();
}

void SpaceAndSoundAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..

    tabbedComponent.setBounds(
        10, 
        10, 
        getWidth() - 20, 
        getHeight() - 20);

    segmentManager.grid.setBounds(
        0,
        0, 
        tabbedComponent.getWidth() / 2, 
        tabbedComponent.getHeight() / 2);

	segmentManager.tagComboBox.setBounds(
        200, 
        10, 
        getWidth() - 250, 
        20);

    addSegmentButton.setBounds(
        200, 
        40, 
        getWidth() - 250, 
        20);

    int tagSegmentSize = segmentManager.GetTagSegments(segmentManager.tagComboBox.getSelectedId()).size();

    segmentListBox.setBounds(
        0, 
        150, 
        tabbedComponent.getWidth(), 
        tagSegmentSize * 30); // Each segment has a height of 30

    segmentListBoxViewport.setBounds(
        0,
        tabbedComponent.getHeight() / 2,
        tabbedComponent.getWidth(),
        tabbedComponent.getHeight() / 2
    );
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

    auto* newSegmentComponent = new SegmentEditorComponent(false, *this);


    window.reset(new CustomDocumentWindow("New Segment",
        [this](int newOutputChannel, int newMidiNote) {
        },
        [this]() {
            window.reset();
        }));

    newSegmentComponent->setCoordinatesCallback([this](std::vector<Point> vector, int channelNumber, int midiNote) {

        // Create a new segment and initialize it
        auto segment = Segment(segmentManager.tagComboBox.getSelectedId(), vector);

        // Sort and close the polygon for the new segment
        segment.sortListClockwise();
        if (!segment.getCornerCoordinates().empty())
        {
            segment.getCornerCoordinates().push_back(segment.getCornerCoordinates()[0]);
        }

        // Add the new segment to the model
        //segmentManager.getSegments().push_back(segment);
        segmentManager.addSegment(segment);

        // Close the window and refresh the UI
        window->setVisible(false);
        repaint();
        resized();
        });


    window->setUsingNativeTitleBar(true);
	window->setContentOwned(newSegmentComponent, true);
    window->centreWithSize(400, 300);
    window->setVisible(true);
}

void SpaceAndSoundAudioProcessorEditor::openEditSegmentWindow(int segmentIndex, bool isMainSegment)
{
    if (segmentManager.tagComboBox.getSelectedId() == 0)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "No Tag Selected", "Please select a tag before editing a segment.");
        return;
    }

    auto* editComponent = new SegmentEditorComponent(isMainSegment, *this);
    window.reset(new CustomDocumentWindow("Edit Segment",
        [this, segmentIndex](int newOutputChannel, int newMidiNote) {


            segmentManager.segments[segmentIndex].setOutputChannel(newOutputChannel);
            segmentManager.segments[segmentIndex].setMidiNote(newMidiNote);
            window.reset();
        },
        [this]() {
            window.reset();
        }));

    editComponent->setCoordinatesCallback([this, segmentIndex](std::vector<Point> vector, int channelNumber, int midiNote) {

        segmentManager.segments[segmentIndex].setCornerCoordinates(vector);
        segmentManager.segments[segmentIndex].setOutputChannel(channelNumber);
        segmentManager.segments[segmentIndex].setMidiNote(midiNote);
        segmentManager.segments[segmentIndex].sortListClockwise();
        segmentManager.segments[segmentIndex].getCornerCoordinates().push_back(segmentManager.segments[segmentIndex].getCornerCoordinates()[0]);
        window->setVisible(false);
        repaint();
        resized();
        });


    editComponent->setValues(segmentManager.segments[segmentIndex].getCornerCoordinates(), segmentManager.segments[segmentIndex].getOutputChannel(), segmentManager.segments[segmentIndex].getMidiNote());
    editComponent->setButtonText("Apply changes");

    window->setUsingNativeTitleBar(true);
    window->setContentOwned(editComponent, true);
    window->centreWithSize(400, 300);
    window->setVisible(true);
}

void SpaceAndSoundAudioProcessorEditor::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected) {
        g.fillAll(juce::Colours::lightblue);
    }

    auto segments = segmentManager.GetTagSegments(segmentManager.tagComboBox.getSelectedId());
    if (rowNumber < segments.size()) {
        g.setColour(juce::Colours::white);
    }
}

int SpaceAndSoundAudioProcessorEditor::getNumRows()
{
    return segmentManager.GetTagSegments(segmentManager.tagComboBox.getSelectedId()).size();
}

juce::Component* SpaceAndSoundAudioProcessorEditor::refreshComponentForRow(int rowNumber, bool isRowSelected, juce::Component* existingComponentToUpdate)
{
    auto selectedTag = segmentManager.tagComboBox.getSelectedId();
    auto tagSegments = segmentManager.GetTagSegments(selectedTag);

    if (rowNumber < 0 || rowNumber >= tagSegments.size())
        return nullptr;

    if (existingComponentToUpdate == nullptr)
    {
        auto* rowComponent = new juce::Component();

        auto segmentLabel = std::make_unique<juce::Label>();
        segmentLabel->setText("Segment " + juce::String(tagSegments[rowNumber].getIndex()), juce::dontSendNotification);
        segmentLabel->setComponentID("segmentLabel");
        segmentLabel->setColour(juce::Label::textColourId, juce::Colours::black);

        auto editButton = std::make_unique<juce::TextButton>("Edit");
        editButton->setComponentID("editButton");
        editButton->onClick = [this, rowNumber, tagSegments]() {
            openEditSegmentWindow(tagSegments[rowNumber].getIndex(), tagSegments[rowNumber].getIsMainSegment());
        };

        if (!tagSegments[rowNumber].getIsMainSegment())
        {
            auto deleteButton = std::make_unique<juce::TextButton>("Delete");
            deleteButton->setComponentID("deleteButton");
            deleteButton->onClick = [this, rowNumber, tagSegments]() {
                deleteSegment(tagSegments[rowNumber].getIndex());
                };
            deleteButton->setBounds(180, 5, 50, 20);
            rowComponent->addAndMakeVisible(deleteButton.get());
            rowComponent->addChildComponent(deleteButton.release());
        }

        segmentLabel->setBounds(10, 5, 100, 20);
        editButton->setBounds(120, 5, 50, 20);

        rowComponent->addAndMakeVisible(segmentLabel.get());
        rowComponent->addAndMakeVisible(editButton.get());

        rowComponent->addChildComponent(segmentLabel.release());
        rowComponent->addChildComponent(editButton.release());

        return rowComponent;
    }
    else
    {
        if (auto* segmentLabel = dynamic_cast<juce::Label*>(existingComponentToUpdate->findChildWithID("segmentLabel")))
        {
            segmentLabel->setText("Segment " + juce::String(tagSegments[rowNumber].getIndex()), juce::dontSendNotification);
        }

        if (auto* editButton = dynamic_cast<juce::TextButton*>(existingComponentToUpdate->findChildWithID("editButton")))
        {
            editButton->onClick = [this, rowNumber, tagSegments]() {
                window.reset();
                openEditSegmentWindow(tagSegments[rowNumber].getIndex(), tagSegments[rowNumber].getIsMainSegment());
                };
        }

        if (auto* deleteButton = dynamic_cast<juce::TextButton*>(existingComponentToUpdate->findChildWithID("deleteButton")))
        {
            deleteButton->onClick = [this, rowNumber, tagSegments]() {
                window.reset();
                deleteSegment(tagSegments[rowNumber].getIndex());
                };
        }

        return existingComponentToUpdate;
    }
}

std::set<std::pair<int, int>> SpaceAndSoundAudioProcessorEditor::getActiveNotes()
{
    return activeNotes;
}

SpaceAndSoundAudioProcessor& SpaceAndSoundAudioProcessorEditor::getProcessor() const
{
    return audioProcessor;
}

SegmentManager& SpaceAndSoundAudioProcessorEditor::getSegmentManager()
{
    return segmentManager;
}

void SpaceAndSoundAudioProcessorEditor::setActiveNotes(std::set<std::pair<int, int>> activeNotes)
{
    this->activeNotes = activeNotes;
}

void SpaceAndSoundAudioProcessorEditor::deleteSegment(int segmentIndex)
{

    // Handle active notes associated with the segment being deleted
    auto& segmentToDelete = segmentManager.segments[segmentIndex];
    if (segmentToDelete.getOutputChannel() != 0) {
        std::pair<int, int> notePair = std::make_pair(segmentToDelete.getOutputChannel(), segmentToDelete.getMidiNote());

        if (activeNotes.find(notePair) != activeNotes.end()) 
        {
            auto message = juce::MidiMessage::noteOff(segmentToDelete.getOutputChannel(), segmentToDelete.getMidiNote(), (juce::uint8)100);
            message.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - 0.0);
            audioProcessor.midiManager.getMidiMessageCollector().addMessageToQueue(message);
            activeNotes.erase(notePair);
        }
    }

	// Remove the segment from the list
    segmentManager.segments.erase(segmentManager.segments.begin() + segmentIndex);

    // Update the segment list
    segmentListBox.updateContent();
    window.reset();
    repaint();
}

//==============================================================================

SegmentEditorComponent::SegmentEditorComponent(bool isMainSegment, SpaceAndSoundAudioProcessorEditor& editor)
    : isMainSegment(isMainSegment), editor(editor)
{
    setSize(400, 400);
    addButton.setButtonText("Add shape");
    newPoint.setButtonText("Add Point");

    addAndMakeVisible(addButton);
    if (!isMainSegment)
    {
        addAndMakeVisible(newPoint);
    }
    addAndMakeVisible(xCoordinateInput);
    addAndMakeVisible(yCoordinateInput);
    addAndMakeVisible(channelNumberInput);
    addAndMakeVisible(midiNoteInput);
    addAndMakeVisible(addedPointsListBox);
    addAndMakeVisible(xCoordinateLabel);
    addAndMakeVisible(yCoordinateLabel);
    addAndMakeVisible(channelNumberLabel);
    addAndMakeVisible(midiNoteLabel);

    xCoordinateLabel.setText("X Coordinate:", juce::dontSendNotification);
    xCoordinateLabel.setColour(juce::Label::textColourId, juce::Colours::black);
    yCoordinateLabel.setText("Y Coordinate:", juce::dontSendNotification);
    yCoordinateLabel.setColour(juce::Label::textColourId, juce::Colours::black);
    channelNumberLabel.setText("Channel value (1-16):", juce::dontSendNotification);
    channelNumberLabel.setColour(juce::Label::textColourId, juce::Colours::black);
    midiNoteLabel.setText("MIDI Note (0-127):", juce::dontSendNotification);
    midiNoteLabel.setColour(juce::Label::textColourId, juce::Colours::black);

    addButton.onClick = [this] { addSegment(); };
    newPoint.onClick = [this] { addPoint(); };

    addedPointsListBox.setModel(this);
}

void SegmentEditorComponent::resized()
{
    if (!isMainSegment)
    {
        xCoordinateLabel.setBounds(10, 10, 120, 20);
        xCoordinateInput.setBounds(10, 30, 120, 20);
        yCoordinateLabel.setBounds(10, 50, 120, 20);
        yCoordinateInput.setBounds(10, 70, 120, 20);
        newPoint.setBounds(10, 100, 120, 30);
        channelNumberLabel.setBounds(10, 130, 120, 20);
        channelNumberInput.setBounds(10, 150, 120, 20);
        midiNoteLabel.setBounds(10, 170, 120, 20);
        midiNoteInput.setBounds(10, 190, 120, 20);
        addButton.setBounds(10, 220, 120, 30);
    }
    else
    {
        channelNumberLabel.setBounds(10, 10, 120, 20);
        channelNumberInput.setBounds(10, 30, 120, 20);
        midiNoteLabel.setBounds(10, 50, 120, 20);
        midiNoteInput.setBounds(10, 70, 120, 20);
        addButton.setBounds(10, 100, 120, 30);
    }

    addedPointsListBox.setBounds(
        140, 
        10, 
        getWidth() - 150, 
        getHeight() - 20);
}

int SegmentEditorComponent::getNumRows()
{
    return shapeVector.size();
}

void SegmentEditorComponent::setCoordinatesCallback(CoordinatesCallback callback)
{
    coordinatesCallback = callback;
}


void SegmentEditorComponent::paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
    {
        g.fillAll(juce::Colours::lightblue);
    }

    if (rowNumber < shapeVector.size())
    {
        g.setColour(juce::Colours::white);
        g.drawText("Point (" + juce::String(shapeVector[rowNumber].x) + ", " + juce::String(shapeVector[rowNumber].y) + ")",
            0, 0, width - 50, height, juce::Justification::centredLeft);
    }
}

void SegmentEditorComponent::addSegment()
{
    if (shapeVector.empty())
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "A shape must have at least one point.");
        return;
    }

    if (!validateMidiInput(midiNoteInput) || !validateChannelInput(channelNumberInput))
    {
        return;
    }

    setNoteNumber(midiNoteInput.getText().getIntValue());

    setChannelNumber(channelNumberInput.getText().getIntValue());

    if (coordinatesCallback)
    {
        // Call the callback function with the shape vector, channel number, and midi note
        coordinatesCallback(shapeVector, channelNumberInput.getText().getIntValue(), midiNoteInput.getText().getIntValue());
    }
}

void SegmentEditorComponent::addPoint()
{
    if (!validateXCoordinateInput(xCoordinateInput) || !validateYCoordinateInput(yCoordinateInput))
    {
        return;
    }

    float x = xCoordinateInput.getText().getFloatValue();
    float y = yCoordinateInput.getText().getFloatValue();
    Point point = Point(x, y);

    if (!validatePoint(shapeVector, point))
    {
        return;
    }

    shapeVector.push_back(point);
    addedPointsListBox.updateContent();
}

void SegmentEditorComponent::deletePoint(int index)
{
    if (index >= 0 && index < shapeVector.size())
    {
        shapeVector.erase(shapeVector.begin() + index);
        addedPointsListBox.updateContent();
    }
}

juce::Component* SegmentEditorComponent::refreshComponentForRow(int rowNumber, bool isRowSelected, juce::Component* existingComponentToUpdate)
{
    if (existingComponentToUpdate == nullptr)
    {
        auto* rowComponent = new juce::Component();

        if (!isMainSegment)
        {
            auto deleteButton = std::make_unique<juce::TextButton>("Delete");
            deleteButton->setComponentID("deleteButton");
            deleteButton->onClick = [this, rowNumber] { deletePoint(rowNumber); };

            deleteButton->setBounds(100, 0, 50, 20);
            rowComponent->addAndMakeVisible(deleteButton.get());
            rowComponent->addChildComponent(deleteButton.release());
        }


        return rowComponent;
    }
    else
    {
        if (!isMainSegment)
        {
            if (auto* deleteButton = dynamic_cast<juce::TextButton*>(existingComponentToUpdate->findChildWithID("deleteButton")))
            {
                deleteButton->onClick = [this, rowNumber] { deletePoint(rowNumber); };
            }
        }

        return existingComponentToUpdate;
    }
};

void SegmentEditorComponent::setValues(const std::vector<Point>& points, int channelNumber, int midiNote)
{
    std::vector<Point> pointsWithoutLoop = points;
    if (!pointsWithoutLoop.empty())
    {
        pointsWithoutLoop.pop_back();
    }
    shapeVector = pointsWithoutLoop;
    channelNumberInput.setText(juce::String(channelNumber), juce::dontSendNotification);
    midiNoteInput.setText(juce::String(midiNote), juce::dontSendNotification);
    addedPointsListBox.updateContent();

    lastMidiNoteNumber = midiNote;
    lastChannelNumber = channelNumber;
}

void SegmentEditorComponent::setButtonText(const juce::String& text)
{
    addButton.setButtonText(text);
}

void SegmentEditorComponent::setNoteNumber(int newNoteNumber)
{
    int currentChannel = channelNumberInput.getText().getIntValue();
    int currentNote = midiNoteInput.getText().getIntValue();

    std::pair<int, int> notePair = std::make_pair(lastChannelNumber, lastMidiNoteNumber);

    std::set<std::pair<int, int>> activeNotes = editor.getActiveNotes();

    SpaceAndSoundAudioProcessor& audioProcessor = editor.getProcessor();


    if ((activeNotes.find(notePair) != activeNotes.end()) && lastMidiNoteNumber != currentNote)
    {
        auto message = juce::MidiMessage::noteOff(currentChannel, currentNote, (juce::uint8)100);
        message.setTimeStamp(juce::Time::getMillisecondCounterHiRes() * 0.001 - 0.0);
        audioProcessor.midiManager.getMidiMessageCollector().addMessageToQueue(message);
        activeNotes.erase(notePair);
        editor.setActiveNotes(activeNotes);
    }

    midiNoteInput.setText(juce::String(newNoteNumber), juce::dontSendNotification);
}

void SegmentEditorComponent::setChannelNumber(int newChannelNumber)
{
    int currentChannel = channelNumberInput.getText().getIntValue();

    channelNumberInput.setText(juce::String(newChannelNumber), juce::dontSendNotification);
}

bool SegmentEditorComponent::validateMidiInput(juce::TextEditor& midiNoteInput)
{
    if (midiNoteInput.getText().isEmpty())
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "MIDI Note must be provided.");
        return false;
    }

    if (!midiNoteInput.getText().containsOnly("0123456789"))
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "MIDI Note must be a valid integer.");
        return false;
    }

    int midiNoteValue = midiNoteInput.getText().getIntValue();
    if (midiNoteValue < 0 || midiNoteValue > 127)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "MIDI Note must be between 0 and 127.");
        return false;
    }

    return true;
}

bool SegmentEditorComponent::validateChannelInput(juce::TextEditor& channelNumberInput) {

    if (channelNumberInput.getText().isEmpty())
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "Channel number must be provided.");
        return false;
    }

    if (!channelNumberInput.getText().containsOnly("0123456789"))
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "Channel number must be a valid integer.");
        return false;
    }

    int channelNumberValue = channelNumberInput.getText().getIntValue();

    if (channelNumberValue < 0 || channelNumberValue > 16)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "Output Channel must be between 1 and 16.");
        return false;
    }

    return true;
}

bool SegmentEditorComponent::validateXCoordinateInput(juce::TextEditor& xCoordinateInput)
{
    if (xCoordinateInput.getText().isEmpty())
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "X coordinate must be provided.");
        return false;
    }
    if (!xCoordinateInput.getText().containsOnly("0123456789"))
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "X coordinate must be a valid integer.");
        return false;
    }

    float x = xCoordinateInput.getText().getFloatValue();
    float maxX = 0.0f;

    // Get the maximum X value from the main segment's corner coordinates
    for (const auto& point : editor.getSegmentManager().mainSegment.getCornerCoordinates())
    {
        if (point.x > maxX)
        {
            maxX = point.x;
        }
    }

    if (x > maxX)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "X coordinate must not be greater than " + juce::String(maxX) + ".");
        return false;
    }

    return true;
}

bool SegmentEditorComponent::validateYCoordinateInput(juce::TextEditor& yCoordinateInput)
{
    if (yCoordinateInput.getText().isEmpty())
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "Y coordinate must be provided.");
        return false;
    }
    if (!yCoordinateInput.getText().containsOnly("0123456789"))
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "Y coordinate must be a valid integer.");
        return false;
    }

    float y = yCoordinateInput.getText().getFloatValue();
    float maxY = 0.0f;

    // Get the maximum X value from the main segment's corner coordinates
    for (const auto& point : editor.getSegmentManager().mainSegment.getCornerCoordinates())
    {
        if (point.x > maxY)
        {
            maxY = point.x;
        }
    }

    if (y > maxY)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "Invalid Input", "Y coordinate must not be greater than " + juce::String(maxY) + ".");
        return false;
    }

    return true;
}

bool SegmentEditorComponent::validatePoint(std::vector<Point> points, Point point)
{
    for (const auto& existingPoint : points)
    {
        if (existingPoint.x == point.x && existingPoint.y == point.y)
        {
            juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
                "Duplicate Point", "This point already exists in the shape.");
            return false;
        }
    }
    return true;
}