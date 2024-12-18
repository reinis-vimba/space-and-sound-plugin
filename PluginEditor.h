#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <set>

class CustomDocumentWindow : public juce::DocumentWindow
{
public:
    CustomDocumentWindow(const juce::String& name, std::function<void(int, int)> onCloseCallback, std::function<void()> onWindowClosed)
        : juce::DocumentWindow(name, juce::Colours::lightgrey, juce::DocumentWindow::allButtons),
        onWindowClosed(onWindowClosed)
    {
        setUsingNativeTitleBar(true);
        setResizable(true, true);
        centreWithSize(getWidth(), getHeight());
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        setVisible(false);
        onWindowClosed();
    }

private:
    std::function<void()> onWindowClosed;
};


//Class to manage segments
class SegmentManager {
public:

	//Class to visualize the coordinate grid
    class Grid : public juce::Component {

    public:
        Grid(SegmentManager& segmentManager) : segmentManager(segmentManager) {
        }
        ~Grid() {
        }
        void paint(juce::Graphics& g) override
        {

            g.setColour(juce::Colours::black);
            g.setFont(15.0f);

            int gridX = getX();
            int gridY = getY();
            int gridWidth = getWidth();
            int gridHeight = getHeight();

            g.drawLine(gridX, gridHeight, gridWidth, gridHeight, 2);
            g.drawLine(gridX, gridY, gridX, gridHeight, 2);
            g.drawLine(gridWidth, gridY, gridWidth, gridHeight, 2);
            g.drawLine(gridWidth, gridY, gridWidth, gridHeight, 2);
            g.drawLine(gridX, gridY, gridWidth, gridY, 2);

            int selectedTagId = segmentManager.tagComboBox.getSelectedId();

            if (selectedTagId > 0 && selectedTagId <= segmentManager.tags.size())
            {

                g.setColour(juce::Colours::red);
                float pointX = juce::jmap((segmentManager.tags[selectedTagId - 1].x), 0.0f, getMaxX(), static_cast<float>(segmentManager.grid.getX()), static_cast<float>(segmentManager.grid.getWidth()));
                float pointY = juce::jmap((segmentManager.tags[selectedTagId - 1].y), getMaxY(), 0.0f, static_cast<float>(segmentManager.grid.getY()), static_cast<float>(segmentManager.grid.getHeight()));

                g.fillEllipse(pointX - 10 / 2, pointY - 10 / 2, 10, 10);
            }

            auto pointer = segmentManager.GetTagSegments(selectedTagId);

            double lastx = 0;
            double lasty = 0;

            if (!pointer.empty()) {
                g.setColour(juce::Colours::blue);
                for (int j = 0; j < pointer.size(); j++) {
                    for (int i = 0; i < pointer[j].getCornerCoordinates().size(); i++)
                    {
                        float pointXmodel = juce::jmap((pointer[j].getCornerCoordinates()[i].x), 0.0f, getMaxX(), static_cast<float>(segmentManager.grid.getX()), static_cast<float>(segmentManager.grid.getWidth()));
                        float pointYmodel = juce::jmap((pointer[j].getCornerCoordinates()[i].y), getMaxY(), 0.0f, static_cast<float>(segmentManager.grid.getY()), static_cast<float>(segmentManager.grid.getHeight()));

                        g.fillEllipse(pointXmodel - 10 / 2, pointYmodel - 10 / 2, 10, 10);
                        if (i != 0)
                        {
                            g.drawLine(pointXmodel, pointYmodel, lastx, lasty, 2);
                        }
                        lastx = pointXmodel;
                        lasty = pointYmodel;

                    }

                }
            }

        }

    private:
        SegmentManager& segmentManager;

        float getMaxX() {
            float maxX = 0.0f;
            for (const auto& point : segmentManager.mainSegment.getCornerCoordinates()) {
                if (point.x > maxX) {
                    maxX = point.x;
                }
            }
            return maxX;
        }

        float getMaxY() {
            float maxY = 0.0f;
            for (const auto& point : segmentManager.mainSegment.getCornerCoordinates()) {
                if (point.y > maxY) {
                    maxY = point.y;
                }
            }
            return maxY;
        }
    };

    std::vector<Segment> SegmentManager::GetTagSegments(int tagId) {
        std::vector<Segment> tagSegments;
        for (int i = 0; i < segments.size(); i++) {
            if (segments[i].getTagId() == tagId) {
                segments[i].setIndex(i);
                tagSegments.push_back(segments[i]);
            }
        }
        return tagSegments;
    };

	std::vector<Segment> getSegments() { 
        return segments; 
    }
	void setSegments(std::vector<Segment> newSegments) { 
        segments = newSegments; 
    }
	void setSegment(Segment newSegment, int index) { 
        segments[index] = newSegment; 
    }
	Segment getSegment(int index) { 
        return segments[index]; 
    }   

	void addSegment(Segment newSegment) { 
        segments.push_back(newSegment); 
    }

	std::vector<Point> getTags() { 
        return tags; 
    }
	void setTags(std::vector<Point> newTags) { 
        tags = newTags; 
    }
	void clearTags() { 
        tags.clear(); 
    }
    void addTag(Point newTag) { 
        tags.push_back(newTag); 
    }

    Grid grid{*this};

	juce::ComboBox tagComboBox;

    Segment mainSegment = Segment(1, {});

	std::vector<Segment> segments;

private:

    std::vector<Point> tags;

};
//==============================================================================
/**
*/
class SpaceAndSoundAudioProcessorEditor : public juce::AudioProcessorEditor, public juce::Timer, public juce::ListBoxModel
{
public:
    SpaceAndSoundAudioProcessorEditor (SpaceAndSoundAudioProcessor&, juce::MidiOutput*);
    ~SpaceAndSoundAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    //Function that will trigger when the timer is up
	void timerCallback() override;

    //Function to open a window to add a new segment
    void openNewSegmentWindow();

    //Function to open a window to edit a segment
    void openEditSegmentWindow(int segmentIndex, bool isMainSegment);

    void deleteSegment(int segmentIndex);

    int getNumRows() override;
    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
    juce::Component* refreshComponentForRow(int rowNumber, bool isRowSelected, Component* existingComponentToUpdate) override;

    std::set<std::pair<int, int>> getActiveNotes();

    void setActiveNotes(std::set<std::pair<int, int>> activeNotes);

    SpaceAndSoundAudioProcessor& getProcessor() const;

	SegmentManager& getSegmentManager();

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    SpaceAndSoundAudioProcessor& audioProcessor;

	juce::TabbedComponent tabbedComponent;

	juce::Viewport dataViewport;    

    juce::Label dataLabel;

    juce::Component segmentTabComponent;

	SegmentManager segmentManager;

    juce::TextButton addSegmentButton;

    std::unique_ptr<CustomDocumentWindow> window;

    juce::ListBox segmentListBox;

    juce::Viewport segmentListBoxViewport;

    //List of active notes
    std::set<std::pair<int, int>> activeNotes;

    juce::MidiOutput* midiOutput;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpaceAndSoundAudioProcessorEditor)
};

class SegmentEditorComponent : public juce::Component, public juce::ListBoxModel
{
public:
    SegmentEditorComponent(bool isMainSegment, SpaceAndSoundAudioProcessorEditor& editor);

    using CoordinatesCallback = std::function<void(std::vector<Point>, int, int)>;

    void setCoordinatesCallback(CoordinatesCallback callback);

    void resized() override;

    int getNumRows() override;

    void paintListBoxItem(int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;

    juce::Component* refreshComponentForRow(int rowNumber, bool isRowSelected, juce::Component* existingComponentToUpdate) override;

    void setValues(const std::vector<Point>& points, int channelNumber, int midiNote);

	void setButtonText(const juce::String& text);

    bool validateMidiInput(juce::TextEditor& midiNoteInput);

    bool validateChannelInput(juce::TextEditor& channelNumberInput);

    bool validateXCoordinateInput(juce::TextEditor& xCoordinateInput);

    bool validateYCoordinateInput(juce::TextEditor& yCoordinateInput);

    bool validatePoint(std::vector<Point> points, Point point);

    void setNoteNumber(int newNoteNumber);

    void setChannelNumber(int newChannelNumber);

private:
    SpaceAndSoundAudioProcessorEditor& editor;

    void addSegment();

    void addPoint();

    void deletePoint(int index);

    CoordinatesCallback coordinatesCallback;

    juce::TextButton addButton;

    juce::TextButton newPoint;

    juce::Label xCoordinateLabel;

    juce::TextEditor xCoordinateInput;

    juce::Label yCoordinateLabel;

    juce::TextEditor yCoordinateInput;

    juce::Label channelNumberLabel;

    juce::TextEditor channelNumberInput;

    juce::Label midiNoteLabel;

    juce::TextEditor midiNoteInput;

    juce::ListBox addedPointsListBox;

    std::vector<Point> shapeVector;

    bool isMainSegment;

    int lastMidiNoteNumber;

    int lastChannelNumber;
};

