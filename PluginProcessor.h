#pragma once

#include <JuceHeader.h>
#include <vector>

//Struct to hold coordinates of a point
struct Point {
    float x, y;
    Point(double x, double y) : x(x), y(y) {};
};

//Class to hold the data of a segment
class Segment {
public:
    Segment(int tagId, std::vector<Point> cornerCorrdinates) : tagId(tagId), cornerCoordinates(cornerCorrdinates) {
        setTagInside(false);
    };

    int getIndex() const { return index; }
    void setIndex(int idx) { index = idx; }

    int getTagId() const { return tagId; }
    void setTagId(int id) { tagId = id; }

    bool getIsTagInside() const { return isTagInside; }
    void setTagInside(bool inside) { isTagInside = inside; }

    bool getIsMainSegment() const { return isMainSegment; }
    void setIsMainSegment(bool newIsMainSegment) { isMainSegment = newIsMainSegment; }

    std::vector<Point>& getCornerCoordinates() { return cornerCoordinates; }
    void setCornerCoordinates(const std::vector<Point>& coordinates) { cornerCoordinates = coordinates; }

private:
    int index;
    int tagId;
    bool isTagInside;
    bool isMainSegment;
    std::vector<Point> cornerCoordinates;
};

// Data structure to hold information about an anchor
struct AnchorData
{
    juce::String shortID;
    juce::String role;
    juce::String longID;
    juce::int32 cellSize;
    juce::String hwVersion;
    juce::String swVersion;
    juce::String modelString;
    double coordX;
    double coordY;
    double coordZ;
    juce::int64 lastConnectionEstablished;
    juce::int64 lastConnectionLost;
    juce::int32 connectionStatus;

	//Map JSON data to AnchorData object
    AnchorData fromJson(juce::var json);
};

//Data structure to hold information about a tag
struct TagData {
    juce::String tagID;
    juce::String alias;
    juce::String positioningMode;
    juce::String fixedHeight;
    juce::String highUpdateInterval;
    juce::String lowUpdateInterval;
    bool useDynamicUpdate;
    juce::String currentRate;
    juce::int64 lastSeen;
    juce::int32 current;
    juce::int32 connectionStatus;
    juce::String battery;
    double coordX;
    double coordY;
    double coordZ;

	//Map JSON data to TagData object
	TagData fromJson(juce::var json);
};

// AudioProcessor class
class SpaceAndSoundAudioProcessor : public juce::AudioProcessor, public juce::Timer
{
public:
    //==============================================================================
    SpaceAndSoundAudioProcessor();
    ~SpaceAndSoundAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;

    //Function that will trigger when the timer is up
	void timerCallback() override;

    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void fetchDataFromServer();
    juce::String serverResult;

	std::vector<AnchorData> getAnchorData();
	void setAnchorData(std::vector<AnchorData> anchors);

	std::vector<TagData> getTagData();  
	void setTagData(std::vector<TagData> tags);

private:

	std::vector<AnchorData> anchors;
	std::vector<TagData> tags;  

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpaceAndSoundAudioProcessor)
};


