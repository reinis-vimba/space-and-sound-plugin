#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
SpaceAndSoundAudioProcessor::SpaceAndSoundAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
}

SpaceAndSoundAudioProcessor::~SpaceAndSoundAudioProcessor()
{
}

//==============================================================================
const juce::String SpaceAndSoundAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool SpaceAndSoundAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool SpaceAndSoundAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool SpaceAndSoundAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double SpaceAndSoundAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int SpaceAndSoundAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int SpaceAndSoundAudioProcessor::getCurrentProgram()
{
    return 0;
}

void SpaceAndSoundAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String SpaceAndSoundAudioProcessor::getProgramName (int index)
{
    return {};
}

void SpaceAndSoundAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void SpaceAndSoundAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..


	startTimer(1000); //Timer that will trigger every 1000 milliseconds
}

//Function that will trigger when the timer is up
void SpaceAndSoundAudioProcessor::timerCallback()
{
    fetchDataFromServer();
}

void SpaceAndSoundAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool SpaceAndSoundAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void SpaceAndSoundAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);

        // ..do something to the data...
    }
}

//==============================================================================
bool SpaceAndSoundAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* SpaceAndSoundAudioProcessor::createEditor()
{
    return new SpaceAndSoundAudioProcessorEditor (*this);
}

//==============================================================================
void SpaceAndSoundAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void SpaceAndSoundAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SpaceAndSoundAudioProcessor();
}

std::vector<AnchorData> SpaceAndSoundAudioProcessor::getAnchorData()
{
	return anchors;
}

void SpaceAndSoundAudioProcessor::setAnchorData(std::vector<AnchorData> anchors)
{
	this->anchors = anchors;
}

std::vector<TagData> SpaceAndSoundAudioProcessor::getTagData()
{
	return tags;
}

void SpaceAndSoundAudioProcessor::setTagData(std::vector<TagData> tags)
{
	this->tags = tags;
}


void SpaceAndSoundAudioProcessor::fetchDataFromServer()
{
    juce::String result;

	std::vector<AnchorData> fetchedAnchors;
	std::vector<TagData> fetchedTags;

    juce::URL gridUrl = "http://localhost:3000/grid";
	juce::URL tagUrl = "http://localhost:3000/tag";

    auto stream = gridUrl.createInputStream(false);
    result = stream->readEntireStreamAsString();
	juce::var resultJson = juce::JSON::parse(result);



	for (const auto& item : *resultJson.getArray())
	{
        AnchorData anchor;
		anchor.fromJson(item);
		fetchedAnchors.push_back(anchor);
	}

    stream = tagUrl.createInputStream(false);
    result = stream->readEntireStreamAsString();
    resultJson = juce::JSON::parse(result);

	for (const auto& item : *resultJson.getArray())
	{
		TagData tag;
		tag.fromJson(item);
		tags.push_back(tag);
		fetchedTags.push_back(tag);
	}

	setAnchorData(fetchedAnchors);
	setTagData(fetchedTags);
}


AnchorData AnchorData::fromJson(juce::var json)
{
	AnchorData anchor;
	anchor.shortID = json["shortID"].toString();
	anchor.role = json["role"].toString();
	anchor.longID = json["longID"].toString();
	anchor.cellSize = json["cellSize"];
	anchor.hwVersion = json["hwVersion"].toString();
	anchor.swVersion = json["swVersion"].toString();
	anchor.modelString = json["modelString"].toString();
	anchor.coordX = json["coordX"];
	anchor.coordY = json["coordY"];
	anchor.coordZ = json["coordZ"];
	anchor.lastConnectionEstablished = json["lastConnectionEstablished"];
	anchor.lastConnectionLost = json["lastConnectionLost"];
	anchor.connectionStatus = json["connectionStatus"];
	return anchor;
}

TagData TagData::fromJson(juce::var json)
{
	TagData tag;
	tag.tagID = json["tagID"].toString();
	tag.alias = json["alias"].toString();
	tag.positioningMode = json["positioningMode"].toString();
	tag.fixedHeight = json["fixedHeight"].toString();
	tag.highUpdateInterval = json["highUpdateInterval"].toString();
	tag.lowUpdateInterval = json["lowUpdateInterval"].toString();
	tag.useDynamicUpdate = json["useDynamicUpdate"];
	tag.currentRate = json["currentRate"].toString();
	tag.lastSeen = json["lastSeen"];
	tag.current = json["current"];
	tag.connectionStatus = json["connectionStatus"];
	tag.battery = json["battery"].toString();
	tag.coordX = json["coordX"];
	tag.coordY = json["coordY"];
	tag.coordZ = json["coordZ"];
	return tag;
}
