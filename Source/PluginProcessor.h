/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <vector>
#include <Eigen/Dense>
#include <JuceHeader.h>
#include <optional>

//==============================================================================
/**
*/
class TestSynthAudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    TestSynthAudioProcessor();
    ~TestSynthAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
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
private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TestSynthAudioProcessor)

    
    class synthInstance{
        private:
        constexpr static float A0Frequency = 27.50;
        
        // f is frequency of this instance. (Will change in the future to not be just sine waves)
        // timeMs is time since instance creation to keep track of for example where in the sine it is
        double Frequency;
        double time;
        int noteNumber;
        
        public:
        //This static will be transered to individual synth objects when i figure out how to
        inline static int selectedWaveform = 1;
        synthInstance(double noteNumberActivated){
            noteNumber = noteNumberActivated;
            Frequency = A0Frequency*(double) pow(2,(double) (noteNumber-21)/12);
            time = 0;
        };
        

        
        
        
        //Returns the next "sampleAmmount" samples and shifts timeMs
        //Will be rewriten later to include waves other than simple sines
        Eigen::ArrayXf getNextSamples(int sampleAmmount, double sampleRate)
        {
            double timeShift = (sampleAmmount-1)/sampleRate;
            //Creates an array, fills it with equally spaced numbers based on timeMs and gives it a tone
            Eigen::ArrayXf samples = Eigen::VectorXf::LinSpaced(sampleAmmount, time, time + timeShift);

            switch(selectedWaveform){
                    
                case 1: //sine
                    samples = (samples*juce::MathConstants<double>::twoPi*Frequency).sin();
                    break;
                    
                case 2: //saw
                    //Eigen does not have an integraded function for modulo, so this is a recreated version
                    //The cast thing is just some magic i found online. Hope it works
                    samples = samples - (1/Frequency) * (samples/(1/Frequency)).floor();
                    samples = (samples*Frequency/2)-0.25;
            }
            
            //Shifting time since object creation
            time += timeShift;
            
            return samples;
        };
    };

    std::optional<synthInstance> activeSynths[128];
    
    
    
    
public:
    //Setters (Lest see if these are common enogh for a section)
    void setFullWaveformId(int id)  {synthInstance::selectedWaveform = id;}


};
