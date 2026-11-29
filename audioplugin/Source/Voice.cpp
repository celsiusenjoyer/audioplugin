#include "Voice.h"

Voice::Voice(juce::AudioProcessorValueTreeState& vts) 
        : valueTreeState(vts),
        ProcessorBase(BusesProperties()
                      .withInput("Input", juce::AudioChannelSet::stereo(), true)
                      .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
    
    osc1Enabled = dynamic_cast<juce::AudioParameterBool*>(valueTreeState.getParameter("osc1Enabled"));
    osc2Enabled = dynamic_cast<juce::AudioParameterBool*>(valueTreeState.getParameter("osc2Enabled"));
    osc1Waveform = dynamic_cast<juce::AudioParameterChoice*>(valueTreeState.getParameter("osc1Waveform"));
    osc2Waveform = dynamic_cast<juce::AudioParameterChoice*>(valueTreeState.getParameter("osc2Waveform"));
    
    juce::ScopedNoDenormals noDenormals;

    auto& filter = processorChain.get<filterIndex>();
    filter.setCutoffFrequencyHz (100.0f);
    filter.setResonance(0.7f);
    
    //lfo.initialise ([] (float x) { return std::sin(x); }, 128);
    //lfo.setFrequency (3.0f);
}

void Voice::prepare(const juce::dsp::ProcessSpec& spec)
{
    tempBlock = juce::dsp::AudioBlock<float> (heapBlock, spec.numChannels, spec.maximumBlockSize);
    processorChain.prepare(spec);

    //lfo.prepare ({ spec.sampleRate / lfoUpdateRate, spec.maximumBlockSize, spec.numChannels });
}

void Voice::noteStarted()
{
    auto& masterGain = processorChain.get<masterGainIndex>();
    masterGain.setGainLinear(valueTreeState.getRawParameterValue("gain")->load());

    auto velocity = getCurrentlyPlayingNote().noteOnVelocity.asUnsignedFloat();
    auto freqHz = (float) getCurrentlyPlayingNote().getFrequencyInHertz();

    processorChain.get<osc1Index>().setWaveform(osc1Waveform);
    processorChain.get<osc2Index>().setWaveform(osc2Waveform);

    if(osc1Enabled->get() == true){
        processorChain.get<osc1Index>().setFrequency(freqHz, true);
        processorChain.get<osc1Index>().setLevel (velocity);
    }
    else
    {
        processorChain.get<osc1Index>().setFrequency(0.0, true);
        processorChain.get<osc1Index>().setLevel (velocity);
    }

    if(osc2Enabled->get() == true){
        processorChain.get<osc2Index>().setFrequency(freqHz * 1.01f, true);
        processorChain.get<osc2Index>().setLevel(velocity);
    }
    else
    {
        processorChain.get<osc2Index>().setFrequency(0.0, true);
        processorChain.get<osc2Index>().setLevel (velocity);
    }
}

void Voice::notePitchbendChanged()
{
    auto freqHz = (float) getCurrentlyPlayingNote().getFrequencyInHertz();

    processorChain.get<osc1Index>().setWaveform(osc1Waveform);
    processorChain.get<osc2Index>().setWaveform(osc2Waveform);

    if(osc1Enabled->get() == true){
        processorChain.get<osc1Index>().setFrequency(freqHz, false);
    }
    else
    {
        processorChain.get<osc1Index>().setFrequency(0.0, false);
    }

    if(osc2Enabled->get() == true){
        processorChain.get<osc2Index>().setFrequency(freqHz * 1.01f, false);
    }
    else
    {
        processorChain.get<osc2Index>().setFrequency(0.0, false);
    }
}

void Voice::noteStopped(bool)
{
    clearCurrentNote();
}

void Voice::notePressureChanged() {}
void Voice::noteTimbreChanged() {}
void Voice::noteKeyStateChanged() {}

void Voice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples)
{
    auto block = tempBlock.getSubBlock (0, (size_t) numSamples);
    block.clear();
    
    juce::dsp::ProcessContextReplacing<float> context (block);
    processorChain.process(context);

    juce::dsp::AudioBlock<float> (outputBuffer)
        .getSubBlock ((size_t) startSample, (size_t) numSamples)
        .add(tempBlock);
}

