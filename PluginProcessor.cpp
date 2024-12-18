#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <thread>


ServerManager::ServerManager() {}

ServerManager::~ServerManager() {}

// Method to fetch anchor data from a given URL
std::vector<AnchorData> ServerManager::fetchAnchorData(const juce::String& url)
{
    std::vector<AnchorData> anchorDataList;
    juce::URL anchorUrl(url);
    juce::String result = getResultText(anchorUrl);

    if (result.isNotEmpty())
    {
        juce::var json = juce::JSON::parse(result);
        if (json.isArray())
        {
            for (const auto& item : *json.getArray())
            {
                anchorDataList.push_back(AnchorData::fromJson(item));
            }
        }
    }

    return anchorDataList;
}

// Method to fetch tag data from a given URL
std::vector<TagData> ServerManager::fetchTagData(const juce::String& url)
{
    std::vector<TagData> tagDataList;
    juce::URL tagUrl(url);
    juce::String result = getResultText(tagUrl);

    if (result.isNotEmpty())
    {
        juce::var json = juce::JSON::parse(result);
        if (json.isArray())
        {
            for (const auto& item : *json.getArray())
            {
                tagDataList.push_back(TagData::fromJson(item));
            }
        }
    }

    return tagDataList;
}

// Helper method to get result text from a URL
juce::String ServerManager::getResultText(const juce::URL& url)
{
    juce::String result;
    auto stream = url.createInputStream(false);
    if (stream != nullptr)
    {
        result = stream->readEntireStreamAsString();
    }
    return result;
}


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
    midiManager.closeMidiDevice();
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

    midiManager.getMidiMessageCollector().reset(sampleRate);

    midiManager.openMidiDevice(1);

	startTimer(100); //Timer that will trigger every 1000 milliseconds
}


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
    }

    midiManager.getMidiMessageCollector().removeNextBlockOfMessages(midiMessages, buffer.getNumSamples());
    midiManager.sendMidiMessages(midiMessages);
}

//==============================================================================
bool SpaceAndSoundAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* SpaceAndSoundAudioProcessor::createEditor()
{
    return new SpaceAndSoundAudioProcessorEditor (*this, midiManager.getMidiOutput());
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
    std::vector<AnchorData> returnAnchorData;

    for (int i = 0; i < anchors.size(); i++) {
        if (anchors[i].connectionStatus == 3) {
            returnAnchorData.push_back(anchors[i]);
        }
    }

    return returnAnchorData;
}

void SpaceAndSoundAudioProcessor::setAnchorData(std::vector<AnchorData> neweAnchors)
{
    juce::ScopedLock lock(dataMutex);
	this->anchors = neweAnchors;
}

std::vector<TagData> SpaceAndSoundAudioProcessor::getTagData()
{
    std::vector<TagData> returnTagData;

    for (int i = 0; i < tags.size(); i++) {
        if (tags[i].connectionStatus != 0) {
            returnTagData.push_back(tags[i]);
        }
    }
    return returnTagData;
}

void SpaceAndSoundAudioProcessor::setTagData(std::vector<TagData> newTags)
{
    juce::ScopedLock lock(dataMutex);
	this->tags = newTags;
}

juce::CriticalSection& SpaceAndSoundAudioProcessor::getDataMutex()
{
    return dataMutex;
}

std::chrono::steady_clock::time_point lastAlertTime = std::chrono::steady_clock::now();

void SpaceAndSoundAudioProcessor::fetchDataFromServer()
{

    std::thread([this]()
    {
            juce::String gridUrl = "http://localhost:3000/grid";
            juce::String tagUrl = "http://localhost:3000/tag";

            // Fetch anchor data using ServerManager
            auto fetchedAnchorData = serverManager.fetchAnchorData(gridUrl);
            auto currentTime = std::chrono::steady_clock::now();

            if (fetchedAnchorData.empty() &&
                std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastAlertTime).count() >= 10)
            {
                lastAlertTime = currentTime;

                juce::AlertWindow::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "Fetch Failed",
                    "Failed to fetch anchor data.",
                    "OK"
                );
            }

            // Fetch tag data using ServerManager
            auto fetchedTagData = serverManager.fetchTagData(tagUrl);
            currentTime = std::chrono::steady_clock::now();

            if (fetchedTagData.empty() &&
                std::chrono::duration_cast<std::chrono::seconds>(currentTime - lastAlertTime).count() >= 10)
            {
                lastAlertTime = currentTime;

                juce::AlertWindow::showMessageBoxAsync(
                    juce::MessageBoxIconType::WarningIcon,
                    "Fetch Failed",
                    "Failed to fetch tag data.",
                    "OK"
                );
            }

            setAnchorData(fetchedAnchorData);
            setTagData(fetchedTagData);

    }).detach();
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

MidiManager::MidiManager() {}

MidiManager::~MidiManager()
{
    closeMidiDevice();
}

bool MidiManager::openMidiDevice(int deviceId)
{
    midiOutput = juce::MidiOutput::openDevice(deviceId);
    if (midiOutput == nullptr)
    {
        juce::AlertWindow::showMessageBoxAsync(juce::AlertWindow::WarningIcon,
            "MIDI Device Error",
            "Failed to open MIDI device");
        return false;
    }
    return true;
}

void MidiManager::closeMidiDevice()
{
    if (midiOutput)
    {
        midiOutput.reset();
    }
}

void MidiManager::sendMidiMessages(const juce::MidiBuffer& midiMessages)
{
    if (midiOutput)
    {
        midiOutput->sendBlockOfMessagesNow(midiMessages);
    }
}

juce::MidiMessageCollector& MidiManager::getMidiMessageCollector() noexcept
{
    return midiMessageCollector;
}

juce::MidiOutput* MidiManager::getMidiOutput() const {
    return midiOutput.get();
}