#pragma once

#include "ProcessorBase.h"

class ReverbProcessor : public ProcessorBase
{
public:
    ReverbProcessor(juce::AudioProcessorValueTreeState&);
    const juce::String getName() const override;
    void prepareToPlay(double, int) override;
    void processBlock(juce::AudioSampleBuffer&, juce::MidiBuffer&) override;
    void reset() override;
private:
    juce::AudioProcessorValueTreeState& valueTreeState;
    juce::dsp::Reverb reverb;
};
