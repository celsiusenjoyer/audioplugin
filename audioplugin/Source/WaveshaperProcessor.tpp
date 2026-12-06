#include "WaveshaperProcessor.h"

template<typename Type>
WaveshaperProcessor<Type>::WaveshaperProcessor(juce::AudioProcessorValueTreeState& vts)
    : valueTreeState(vts),
    ProcessorBase(BusesProperties()
                  .withInput("Input", juce::AudioChannelSet::stereo(), true)
                  .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    auto& waveshaper = processorChain.template get<waveshaperIndex>();
    waveshaper.functionToUse = [] (Type x) {
        return juce::jlimit (Type (-0.1), Type (0.1), x);
    };
    auto& preGain = processorChain.template get<preGainIndex>();
    preGain.setGainDecibels(30.0f);
    auto& postGain = processorChain.template get<postGainIndex>();
    postGain.setGainDecibels(-20.0f);
}

template<typename Type>
void WaveshaperProcessor<Type>::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32>(samplesPerBlock), 2 };
    prepare(spec);
}

template<typename Type>
void WaveshaperProcessor<Type>::prepare(const juce::dsp::ProcessSpec& spec)
{
    processorChain.prepare(spec);
}

template<typename Type>
const juce::String WaveshaperProcessor<Type>::getName() const { return "Waveshaper"; }

template<typename Type>
void WaveshaperProcessor<Type>::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiBuffer)
{
    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    process(context);
}

template<typename Type>
template<typename ProcessContext>
void WaveshaperProcessor<Type>::process(const ProcessContext& context)
{
    processorChain.process(context);
}

template<typename Type>
void WaveshaperProcessor<Type>::reset()
{
    processorChain.reset();
}
