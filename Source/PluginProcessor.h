#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "TitGainCore.h"

class TitGainProcessor : public juce::AudioProcessor
{
public:
    TitGainProcessor();
    void prepareToPlay (double sr, int) override { fs = sr; first = true; }
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override
    { return l.getMainOutputChannelSet() == l.getMainInputChannelSet() && (l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo() || l.getMainOutputChannelSet() == juce::AudioChannelSet::mono()); }
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "TIT GAIN"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}
    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout layout();
    std::atomic<float> inPeak { 0.f }, outPeak { 0.f };   // medidores de pico (lineal), de entrada y de salida
private:
    titgain::Params currentParams() const;
    double fs = 48000.0; bool first = true; float sg = 1.f, sgl = 1.f, sgr = 1.f;   // ganancias suavizadas
};
