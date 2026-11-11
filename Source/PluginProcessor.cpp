/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/
#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TestSynthAudioProcessor::TestSynthAudioProcessor()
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

TestSynthAudioProcessor::~TestSynthAudioProcessor()
{
}

//==============================================================================
const juce::String TestSynthAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TestSynthAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool TestSynthAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool TestSynthAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double TestSynthAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TestSynthAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int TestSynthAudioProcessor::getCurrentProgram()
{
    return 0;
}

void TestSynthAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String TestSynthAudioProcessor::getProgramName (int index)
{
    return {};
}

void TestSynthAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void TestSynthAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void TestSynthAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool TestSynthAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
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

void TestSynthAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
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
    //for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        //buffer.clear (i, 0, buffer.getNumSamples());

    // Loop through all midi messages
    for (const juce::MidiMessageMetadata metadata : midiMessages)
    {
        juce::MidiMessage message = metadata.getMessage();
        // If the midi message wants a note on, create synth object instance
        int messageNoteNumber = message.getNoteNumber();
        if (message.isNoteOn() && !activeSynths[messageNoteNumber].has_value())
            activeSynths[messageNoteNumber] = synthInstance(messageNoteNumber);
        
        // If midi message wants a note off, delete the given object
        else if (message.isNoteOff())
            activeSynths[messageNoteNumber].reset();
    }

    
    // Get the next samples from all sythInstance's and add together
    const double sampleRate = getSampleRate();
    const int sampleAmmount = buffer.getNumSamples();
    int activesCount = 0;
    Eigen::ArrayXf samples = Eigen::ArrayXf::Zero(sampleAmmount);
    for (int i = 0; i < 128; i++)
    {
        if(activeSynths[i].has_value())
        {
            Eigen::ArrayXf currentSynthSamples = activeSynths[i]->getNextSamples(sampleAmmount,sampleRate);
            samples += currentSynthSamples;
            activesCount++;
        }
    }
    
    //Reduces volume to acceptable levels (Hopefully)
    //I need to find a better way to do this later. Remember to remove activesCount from the earlier two times
    if (activesCount > 0)
    samples /= activesCount;
    
    
    
    // Loop for each audio sample
    for(int sample = 0; sample < buffer.getNumSamples(); sample++)
    {
        
        // Put generated sample value in each channel of the buffer
        for (int channel = 0; channel < totalNumOutputChannels; channel++)
        {
            buffer.getWritePointer(channel)[sample] = samples[sample];
        }
        // Change phase for next loop
    }
    
    
}

//==============================================================================
bool TestSynthAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* TestSynthAudioProcessor::createEditor()
{
    return new TestSynthAudioProcessorEditor (*this);
}

//==============================================================================
void TestSynthAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.¢
}

void TestSynthAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TestSynthAudioProcessor();
}
