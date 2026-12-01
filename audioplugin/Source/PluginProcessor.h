#pragma once

#include "AudioEngine.h"
#include "ReverbProcessor.h"
#include "ReverbProcessor.h"

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_devices/juce_audio_devices.h>

using AudioGraphIOProcessor = juce::AudioProcessorGraph::AudioGraphIOProcessor;
using Node = juce::AudioProcessorGraph::Node;

//==============================================================================
class AudioPluginAudioProcessor final : public juce::AudioProcessor,
                                        private juce::AsyncUpdater,
                                        private juce::AudioProcessorParameter::Listener

{
public:
    float noteOnVel;
    //==============================================================================
    AudioPluginAudioProcessor();
    ~AudioPluginAudioProcessor() override;

    //==============================================================================
    void initialiseGraph();
    void updateGraph();
    void connectAudioNodes();
    void connectMidiNodes();

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    using AudioProcessor::processBlock;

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

    juce::MidiMessageCollector& getMidiMessageCollector() noexcept;

private:
    //==============================================================================
    void parameterValueChanged (int, float) override;
    void parameterGestureChanged (int, bool) override;
    void handleAsyncUpdate() override;
    juce::Random random;
    
    juce::StringArray processorChoices { "Empty", "Reverb", "Gain", "Filter", "Waveshaper"};
    juce::StringArray oscillatorWaveformChoices { "sinewave", "sawtooth" };
    std::unique_ptr<juce::AudioProcessorGraph> mainProcessor;

    std::atomic<float>* gain = nullptr;

    juce::AudioParameterBool* muteInput = nullptr;
    
    juce::AudioParameterChoice* fxSlot1 = nullptr;
    juce::AudioParameterChoice* fxSlot2 = nullptr;
    juce::AudioParameterChoice* fxSlot3 = nullptr;
    juce::AudioParameterChoice* fxSlot4 = nullptr;
    
    juce::AudioParameterBool* fxBypass1 = nullptr;
    juce::AudioParameterBool* fxBypass2 = nullptr;
    juce::AudioParameterBool* fxBypass3 = nullptr;
    juce::AudioParameterBool* fxBypass4 = nullptr;
    
    Node::Ptr audioEngineNode; 
    Node::Ptr audioInputNode;
    Node::Ptr audioOutputNode;
    Node::Ptr midiInputNode;
    Node::Ptr midiOutputNode;

    Node::Ptr slot1Node;
    Node::Ptr slot2Node;
    Node::Ptr slot3Node;
    Node::Ptr slot4Node;

    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState parameters;
    
    juce::MidiMessageCollector midiMessageCollector;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessor)
};

