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

    oscAttack = dynamic_cast<juce::AudioParameterFloat*>(valueTreeState.getParameter("oscAttack"));
    oscDecay = dynamic_cast<juce::AudioParameterFloat*>(valueTreeState.getParameter("oscDecay"));
    oscSustain = dynamic_cast<juce::AudioParameterFloat*>(valueTreeState.getParameter("oscSustain"));
    oscRelease = dynamic_cast<juce::AudioParameterFloat*>(valueTreeState.getParameter("oscRelease"));

    juce::ScopedNoDenormals noDenormals;

    auto& filter = processorChain.get<filterIndex>();
    filter.setCutoffFrequencyHz (100.0f);
    filter.setResonance(0.7f);
    
    //lfo.initialise ([] (float x) { return std::sin(x); }, 128);
    //lfo.setFrequency (3.0f);
}

void Voice::prepare(const juce::dsp::ProcessSpec& spec)
{
    processorChain.prepare(spec);
    //lfo.prepare ({ spec.sampleRate / lfoUpdateRate, spec.maximumBlockSize, spec.numChannels });
    sampleRate = spec.sampleRate;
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
    ampEnv.reset();
    ampEnv.setSampleRate(juce::MPESynthesiserVoice::getSampleRate());
    triggerADSR(sampleRate);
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

void Voice::noteStopped(bool allowTailOff)
{
    if(allowTailOff)
    {
        ampEnv.noteOff();
    }
    else
    {
        ampEnv.reset();
        clearCurrentNote();
    }
}

void Voice::notePressureChanged() {}
void Voice::noteTimbreChanged() {}
void Voice::noteKeyStateChanged() {}

void Voice::triggerADSR(double sampleRate)
{
    ampEnv.setParameters(juce::ADSR::Parameters(
                oscAttack->get(),
                oscDecay->get(),
                oscRelease->get(),
                oscSustain->get())
                );

    ampEnv.noteOn();
}

void Voice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer, int startSample, int numSamples)
{
    // Save CPU if the voice is not currently playing
    if(!ampEnv.isActive())
    {
        clearCurrentNote();
        return;
    }

    tempBuffer.setSize(1, numSamples, false, false, true);
    tempBuffer.clear();
    
    juce::dsp::AudioBlock<float> tempBlock (tempBuffer);
    juce::dsp::ProcessContextReplacing<float> context (tempBlock);
      
    processorChain.process(context);

    ampEnv.applyEnvelopeToBuffer(tempBuffer, 0, numSamples);
    
    for (int ch = 0; ch < outputBuffer.getNumChannels(); ++ch)
    {
        outputBuffer.addFrom(ch, startSample, tempBuffer, 0, 0, numSamples);
    }
}

