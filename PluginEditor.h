#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class SegmentManager {
public:

	juce::ComboBox tagComboBox;

	std::vector<Segment> getSegments() { return segments; }
	void setSegments(std::vector<Segment> newSegments) { segments = newSegments; }

    Segment getMainSegment() { return mainSegment; }
    void setMainSegment(Segment newMainSegment) { mainSegment = newMainSegment; }

	std::vector<Point> getTags() { return tags; }
	void setTags(std::vector<Point> newTags) { tags = newTags; }

	void addSegment(Segment newSegment) { segments.push_back(newSegment); }

private:

    Segment mainSegment = Segment(1, {});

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

