#pragma once

#include "ProcessorBase.h"

template<typename Type>
class WaveshaperProcessor : public ProcessorBase
{
public:
    WaveshaperProcessor(juce::AudioProcessorValueTreeState&);
    void prepareToPlay(double, int);
    void prepare(const juce::dsp::ProcessSpec&);
    const juce::String getName() const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&);
    template<typename ProcessContext>
    void process(const ProcessContext&);
    void reset() noexcept;
private:
    enum {
        waveshaperIndex
    };
    
    juce::AudioProcessorValueTreeState& valueTreeState;
    juce::dsp::ProcessorChain<juce::dsp::WaveShaper<Type>> processorChain;
};

#include "WaveshaperProcessor.tpp"
