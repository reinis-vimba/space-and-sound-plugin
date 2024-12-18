#pragma once

#include <JuceHeader.h>
#include <vector>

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
    static AnchorData fromJson(juce::var json);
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
    static TagData fromJson(juce::var json);
};

//Class to manage the Tag and Anchor server
class ServerManager
{
public:
    ServerManager();
    ~ServerManager();

    // Method to fetch anchor data from a given URL
    std::vector<AnchorData> fetchAnchorData(const juce::String& url);
    // Method to fetch tag data from a given URL
    std::vector<TagData> fetchTagData(const juce::String& url);

private:
    juce::String getResultText(const juce::URL& url);
    std::chrono::steady_clock::time_point lastAlertTime; //Timestamp of the last alert
};

//Class to manage MIDI
class MidiManager
{
public:
    MidiManager();
    ~MidiManager();

    // Method to open a MIDI device by its ID
    bool openMidiDevice(int deviceId);
    // Method to close the currently opened MIDI device
    void closeMidiDevice();
    // Method to send MIDI messages
    void sendMidiMessages(const juce::MidiBuffer& midiMessages);
    // Method to get the MIDI message collector
    juce::MidiMessageCollector& getMidiMessageCollector() noexcept;
    // Method to get the MIDI output
    juce::MidiOutput* getMidiOutput() const;

private:
    std::unique_ptr<juce::MidiOutput> midiOutput = nullptr;
    juce::MidiMessageCollector midiMessageCollector;
};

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

    std::vector<Point> sortListClockwise() {
        //Find the center point of the polygon        
        Point centroid = findCenterPoint(cornerCoordinates);

        //Sort the cornerCoordinates based on the angle with the reference points
        std::sort(cornerCoordinates.begin(), cornerCoordinates.end(), [&](const Point& a, const Point& b) {
            return angleWithReference(a, centroid) < angleWithReference(b, centroid);
            });

        return cornerCoordinates;
    }

    //Find the center point of the polygon
    Point findCenterPoint(std::vector<Point>& points) {
        double totalX = 0;
        double totalY = 0;
        for (const Point& point : points) {
            totalX += point.x;
            totalY += point.y;
        }
        Point centroidPoint = Point(totalX / points.size(), totalY / points.size());
        return centroidPoint;
    }

    //Find the angle with the reference point
    double angleWithReference(const Point& point, const Point& referencePoint) {
        double dx = point.x - referencePoint.x;
        double dy = point.y - referencePoint.y;
        return atan2(dy, dx);
    }

    //Check if the point is inside the segment
    bool isPointInsideSegment(Point point) {
        int n = this->getCornerCoordinates().size();
        bool inside = false;

        for (int i = 0, j = n - 1; i < n; j = i++) {
            auto& p1 = this->getCornerCoordinates()[i];
            auto& p2 = this->getCornerCoordinates()[j];

            bool intersect = ((p1.y > point.y) != (p2.y > point.y)) &&
                (point.x < (p2.x - p1.x) * (point.y - p1.y) / (p2.y - p1.y) + p1.x);
            if (intersect) inside = !inside;
        }
        return inside;
    }

    int getIndex() const { 
        return index; 
    }
    void setIndex(int idx) { 
        index = idx; 
    }

    int getTagId() const { 
        return tagId; 
    }
    void setTagId(int id) { 
        tagId = id; 
    }

    bool getIsTagInside() const { 
        return isTagInside; 
    }
    void setTagInside(bool inside) { 
        isTagInside = inside; 
    }

    int getOutputChannel() const { 
        return outputChannel; 
    }
    void setOutputChannel(int channel) { 
        outputChannel = channel; 
    }

    int getMidiNote() const { 
        return midiNote; 
    }
    void setMidiNote(int note) { 
        midiNote = note; 
    }

    bool getIsMainSegment() const {
         return isMainSegment;
    }
    void setIsMainSegment(bool newIsMainSegment) { 
        isMainSegment = newIsMainSegment; 
    }

    std::vector<Point>& getCornerCoordinates() { 
        return cornerCoordinates; 
    }
    void setCornerCoordinates(const std::vector<Point>& coordinates) {
         cornerCoordinates = coordinates; 
    }

private:
    int index = 0;
    int tagId;
    bool isTagInside;
    int outputChannel = 0; //Set to 0 if the segment should play any MIDI note
    int midiNote = 0;
    bool isMainSegment = false;
    std::vector<Point> cornerCoordinates;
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

    juce::CriticalSection& getDataMutex();

    ServerManager serverManager;

    MidiManager midiManager;

private:

    
	std::vector<AnchorData> anchors;
	std::vector<TagData> tags;  

    //Data mutex to lock the data
    juce::CriticalSection dataMutex;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SpaceAndSoundAudioProcessor)
};


