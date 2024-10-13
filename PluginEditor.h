#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"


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

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpaceAndSoundAudioProcessorEditor)
};

