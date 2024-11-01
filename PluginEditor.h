#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include <set>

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
                float pointX = juce::jmap((segmentManager.tags[selectedTagId - 1].x), 0.0f, getMaxX(), static_cast<float>(segmentManager.grid2.getX()), static_cast<float>(segmentManager.grid2.getWidth()));
                float pointY = juce::jmap((segmentManager.tags[selectedTagId - 1].y), getMaxY(), 0.0f, static_cast<float>(segmentManager.grid2.getY()), static_cast<float>(segmentManager.grid2.getHeight()));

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
                        float pointXmodel = juce::jmap((pointer[j].getCornerCoordinates()[i].x), 0.0f, getMaxX(), static_cast<float>(segmentManager.grid2.getX()), static_cast<float>(segmentManager.grid2.getWidth()));
                        float pointYmodel = juce::jmap((pointer[j].getCornerCoordinates()[i].y), getMaxY(), 0.0f, static_cast<float>(segmentManager.grid2.getY()), static_cast<float>(segmentManager.grid2.getHeight()));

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

	std::vector<Segment> getSegments() { return segments; }
	void setSegments(std::vector<Segment> newSegments) { segments = newSegments; }

	void addSegment(Segment newSegment) { segments.push_back(newSegment); }

	std::vector<Point> getTags() { return tags; }
	void setTags(std::vector<Point> newTags) { tags = newTags; }
	void clearTags() { tags.clear(); }
    void addTag(Point newTag) { tags.push_back(newTag); }

    Grid grid2{*this};

	juce::ComboBox tagComboBox;

    Segment mainSegment = Segment(1, {});

private:

	std::vector<Segment> segments;

    std::vector<Point> tags;

};
//==============================================================================
/**
*/
class SpaceAndSoundAudioProcessorEditor : public juce::AudioProcessorEditor, public juce::Timer
{
public:
    SpaceAndSoundAudioProcessorEditor (SpaceAndSoundAudioProcessor&);
    ~SpaceAndSoundAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

    //Function that will trigger when the timer is up
	void timerCallback() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    SpaceAndSoundAudioProcessor& audioProcessor;

	juce::TabbedComponent tabbedComponent;

	juce::Viewport dataViewport;    

    juce::Label dataLabel;

    juce::Component segmentTabComponent;

	SegmentManager segmentManager;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpaceAndSoundAudioProcessorEditor)
};

