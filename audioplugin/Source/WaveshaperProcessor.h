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
        preGainIndex,
        waveshaperIndex,
        postGainIndex
    };
    
    juce::AudioProcessorValueTreeState& valueTreeState;
    juce::dsp::ProcessorChain<juce::dsp::Gain<Type>, 
                              juce::dsp::WaveShaper<Type>,
                              juce::dsp::Gain<Type>>
                              processorChain;
};

#include "WaveshaperProcessor.tpp"
