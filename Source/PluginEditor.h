/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class TestSynthAudioProcessorEditor  : public juce::AudioProcessorEditor, public juce::ComboBox::Listener
{
public:
    TestSynthAudioProcessorEditor (TestSynthAudioProcessor&);
    ~TestSynthAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    TestSynthAudioProcessor& audioProcessor;
    
    juce::ComboBox baseWaveform;
    void comboBoxChanged (juce::ComboBox* comboBoxThatHasChanged) override
    {
        if (comboBoxThatHasChanged == &baseWaveform)
        {
            audioProcessor.setFullWaveformId(baseWaveform.getSelectedId());
        }
        
        
    }

    
    
    

    
    
    //Layout
    
    
    
    
    
    
    
    
    
    
    
    
    

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TestSynthAudioProcessorEditor)
};
