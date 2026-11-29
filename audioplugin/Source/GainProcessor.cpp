#include "GainProcessor.h"

GainProcessor::GainProcessor()
            : ProcessorBase(BusesProperties()
                            .withInput("Input", juce::AudioChannelSet::stereo(), true)
                            .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    gain.setGainDecibels (-6.0f);
}

const juce::String GainProcessor::getName() const { return "Gain"; }

void GainProcessor::setLevel(float newValue)
{
    gain.setGainLinear(newValue);
}

void GainProcessor::prepareToPlay (double sampleRate, int samplesPerBlock) 
{
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 2 };
    gain.prepare (spec);
}

void GainProcessor::processBlock (juce::AudioSampleBuffer& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    gain.process (context);
}

void GainProcessor::reset(){
    gain.reset();
}


