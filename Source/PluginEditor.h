#pragma once
#include "PluginProcessor.h"

// mismo aspecto que el resto de plugins TIT: potenciometros con anillo rosa sobre cuerpo oscuro
class TitGainLook : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, juce::Slider&) override
    {
        auto b = juce::Rectangle<float> ((float) x, (float) y, (float) w, (float) h).reduced (4.f);
        const float d = juce::jmin (b.getWidth(), b.getHeight()); b = b.withSizeKeepingCentre (d, d);
        const float cx = b.getCentreX(), cy = b.getCentreY(), r = d * 0.5f, th = juce::jmax (5.f, d * 0.09f), ar = r - th * 0.5f, ang = a0 + pos * (a1 - a0);
        juce::Path track; track.addCentredArc (cx, cy, ar, ar, 0.f, a0, a1, true);
        g.setColour (juce::Colour (0x552c2c38)); g.strokePath (track, juce::PathStrokeType (th, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        juce::Path val; val.addCentredArc (cx, cy, ar, ar, 0.f, a0, ang, true);
        g.setColour (juce::Colour (0xffff2fb0)); g.strokePath (val, juce::PathStrokeType (th, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        const float br = ar - th - 3.f;
        g.setColour (juce::Colour (0x40101016)); g.fillEllipse (cx - br, cy - br, br * 2.f, br * 2.f);   // cuerpo muy transparente: se ve el fondo
        g.setColour (juce::Colour (0x77ffffff)); g.drawEllipse (cx - br, cy - br, br * 2.f, br * 2.f, 1.2f);
        juce::Path p; p.addRoundedRectangle (-2.f, -br + 3.f, 4.f, br * 0.5f, 2.f);
        g.setColour (juce::Colours::white); g.fillPath (p, juce::AffineTransform::rotation (ang).translated (cx, cy));
    }
    // interruptores: rosa cuando estan encendidos, oscuros cuando no (se ven bien de un vistazo)
    void drawButtonBackground (juce::Graphics& g, juce::Button& b, const juce::Colour&, bool over, bool down) override
    {
        auto r = b.getLocalBounds().toFloat().reduced (1.f); const bool on = b.getToggleState();
        const bool clear = (bool) b.getProperties().getWithDefault ("clear", false);   // botones transparentes: sin relleno oscuro cuando estan apagados
        g.setColour (on ? juce::Colour (0xffff2fb0) : clear ? juce::Colour (0x18000000) : juce::Colour (0xcc101016)); g.fillRoundedRectangle (r, 7.f);
        g.setColour (on ? juce::Colour (0xffff7ac0) : juce::Colour (down ? 0xffffffff : over ? 0xaaffffff : 0x77ffffff)); g.drawRoundedRectangle (r.reduced (0.5f), 7.f, 1.3f);
    }
};

class TitGainEditor : public juce::AudioProcessorEditor
{
public:
    explicit TitGainEditor (TitGainProcessor&);
    ~TitGainEditor() override { setLookAndFeel (nullptr); }
    void paint (juce::Graphics&) override;
    void resized() override;
private:
    // el contenido vive en un diseño fijo de 760x420 que se escala entero al redimensionar;
    // el fondo se dibuja aparte, cubriendo toda la ventana, asi que ni se mueve ni se deforma
    struct Content : juce::Component { std::function<void (juce::Graphics&)> onPaint; void paint (juce::Graphics& g) override { if (onPaint) onPaint (g); } } content;
    void paintContent (juce::Graphics&);
    juce::Image bgScaled;   // fondo ya escalado al tamano de la ventana: se rehace solo al redimensionar
    struct Knob { juce::Slider s; juce::Label l; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> a; };
    void addKnob (Knob&, const char* id, const char* text);
    void addToggle (juce::TextButton&, const char* id, std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>&);
    void setListen (int idx);
    TitGainProcessor& proc; TitGainLook laf; juce::Image bg;
    Knob gain, bal;
    juce::TextButton invL, invR, swap, mono, lMid, lSide, lL, lR;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> invLA, invRA, swapA, monoA;
    juce::Rectangle<int> panelGain, panelPhase, panelBal, panelOpt, panelListen;
    struct ListenWatch : juce::AudioProcessorValueTreeState::Listener { TitGainEditor& e; explicit ListenWatch (TitGainEditor& x) : e (x) {} void parameterChanged (const juce::String&, float) override { juce::MessageManager::callAsync ([w = juce::Component::SafePointer<TitGainEditor> (&e)] { if (w != nullptr) w->syncListen(); }); } } watch { *this };
    void syncListen();
};
