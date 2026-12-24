#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
// texto <-> valor: se puede teclear "+5.23", "-6.44", "5,23", "-3 dB" o "-inf"
juce::String gainText (float v, int)
{
    if (v <= titgain::kMinDb + 0.005f) return "-inf dB";
    return (v > 0.f ? "+" : "") + juce::String (v, 2) + " dB";
}
float gainFromText (const juce::String& t0)
{
    auto t = t0.trim().toLowerCase().replace (",", ".");
    if (t.contains ("inf")) return titgain::kMinDb;
    t = t.replace ("db", "").trim();
    return juce::jlimit (titgain::kMinDb, titgain::kMaxDb, (float) t.getDoubleValue());
}
juce::String balText (float v, int) { return (v > 0.f ? "+" : "") + juce::String (v, 1) + " %"; }
float balFromText (const juce::String& t0)
{
    auto t = t0.trim().toLowerCase().replace (",", ".").replace ("%", "").trim();
    float sign = 1.f;
    if (t.startsWithChar ('l')) { sign = -1.f; t = t.substring (1).trim(); }   // "l30" = 30 % a la izquierda
    else if (t.startsWithChar ('r')) t = t.substring (1).trim();
    return juce::jlimit (-100.f, 100.f, sign * (float) t.getDoubleValue());
}
}

juce::AudioProcessorValueTreeState::ParameterLayout TitGainProcessor::layout()
{
    using namespace juce;
    std::vector<std::unique_ptr<RangedAudioParameter>> p;
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "gain", 1 }, "Gain", NormalisableRange<float> (titgain::kMinDb, titgain::kMaxDb, 0.01f), 0.f,
                 AudioParameterFloatAttributes().withStringFromValueFunction (gainText).withValueFromStringFunction (gainFromText)));
    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { "invL", 1 }, "Phase invert L", false));
    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { "invR", 1 }, "Phase invert R", false));
    p.push_back (std::make_unique<AudioParameterFloat> (ParameterID { "balance", 1 }, "Balance", NormalisableRange<float> (-100.f, 100.f, 0.1f), 0.f,
                 AudioParameterFloatAttributes().withStringFromValueFunction (balText).withValueFromStringFunction (balFromText)));
    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { "swap", 1 }, "Swap L/R", false));
    p.push_back (std::make_unique<AudioParameterBool> (ParameterID { "mono", 1 }, "Mono", false));
    p.push_back (std::make_unique<AudioParameterChoice> (ParameterID { "listen", 1 }, "Listen", StringArray { "Off", "Mid", "Side", "L", "R" }, 0));
    return { p.begin(), p.end() };
}

TitGainProcessor::TitGainProcessor()
    : AudioProcessor (BusesProperties().withInput ("Input", juce::AudioChannelSet::stereo(), true).withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "TITGAIN", layout()) {}

titgain::Params TitGainProcessor::currentParams() const
{
    auto g = [this] (const char* id) { return apvts.getRawParameterValue (id)->load(); };
    titgain::Params p; p.gainDb = g ("gain"); p.invL = g ("invL") > 0.5f; p.invR = g ("invR") > 0.5f; p.balance = g ("balance");
    p.swap = g ("swap") > 0.5f; p.mono = g ("mono") > 0.5f; p.listen = (int) g ("listen"); return p;
}

void TitGainProcessor::processBlock (juce::AudioBuffer<float>& b, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals nd;
    const int n = b.getNumSamples(), nc = juce::jmin (2, b.getNumChannels()); if (nc < 1 || n < 1) return;
    inPeak = b.getMagnitude (0, n);   // pico de entrada (solo mide, no toca la senal)
    const auto p = currentParams();
    const float tg = titgain::gainToLin (p.gainDb); float tgl, tgr; titgain::balanceGains (p.balance, tgl, tgr);
    if (first) { sg = tg; sgl = tgl; sgr = tgr; first = false; }
    const float k = 1.f - std::exp (-1.f / (float) (fs * 0.008));   // suavizado de unos 8 ms para que no haya clics al mover los mandos
    float* l = b.getWritePointer (0); float* r = nc > 1 ? b.getWritePointer (1) : nullptr;
    for (int i = 0; i < n; ++i)
    {
        titgain::approach (sg, tg, k); titgain::approach (sgl, tgl, k); titgain::approach (sgr, tgr, k);
        if (r != nullptr) titgain::frame (l[i], r[i], p, sgl, sgr, sg);
        else { float a = p.invL ? -l[i] : l[i]; l[i] = a * sg; }   // canal mono: solo invertir fase y ganancia
    }
    outPeak = b.getMagnitude (0, n);
}

juce::AudioProcessorEditor* TitGainProcessor::createEditor() { return new TitGainEditor (*this); }
void TitGainProcessor::getStateInformation (juce::MemoryBlock& d) { if (auto x = apvts.copyState().createXml()) copyXmlToBinary (*x, d); }
void TitGainProcessor::setStateInformation (const void* d, int s)
{
    if (auto x = getXmlFromBinary (d, s)) apvts.replaceState (juce::ValueTree::fromXml (*x));
    if (auto* pr = apvts.getParameter ("listen")) pr->setValue (0.f);   // Listen arranca SIEMPRE apagado al abrir un proyecto: asi nunca se exporta por olvido con una sola parte de la senal
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new TitGainProcessor(); }
