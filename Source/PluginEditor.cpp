#include "PluginEditor.h"
#include "BinaryData.h"

static const juce::Colour kPink (0xffff2fb0), kPink2 (0xffff7ac0);

void TitGainEditor::addKnob (Knob& k, const char* id, const char* text)
{
    k.s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k.s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 110, 22);   // el cuadro de abajo se puede escribir: clic, teclear "+5.23" o "-6.44" y Intro
    k.s.setTextBoxIsEditable (true);
    k.s.setRotaryParameters (juce::degreesToRadians (225.f), juce::degreesToRadians (495.f), true);
    k.s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white); k.s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xcc101016));
    k.s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0x55ffffff));
    k.s.setColour (juce::Slider::textBoxHighlightColourId, kPink);
    k.s.setDoubleClickReturnValue (true, proc.apvts.getParameter (id)->convertFrom0to1 (proc.apvts.getParameter (id)->getDefaultValue()));
    k.s.setMouseDragSensitivity (400);   // arrastre fino: el rango de la ganancia es grande (120 dB)
    k.l.setText (text, juce::dontSendNotification); k.l.setJustificationType (juce::Justification::centred); k.l.setFont (juce::FontOptions (14.f, juce::Font::bold)); k.l.setColour (juce::Label::textColourId, juce::Colours::white);
    content.addAndMakeVisible (k.s); content.addAndMakeVisible (k.l);
    k.a = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (proc.apvts, id, k.s);
}

void TitGainEditor::addToggle (juce::TextButton& b, const char* id, std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>& a)
{
    b.setClickingTogglesState (true); b.setColour (juce::TextButton::textColourOffId, juce::Colours::white); b.setColour (juce::TextButton::textColourOnId, juce::Colours::white);
    content.addAndMakeVisible (b); a = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (proc.apvts, id, b);
}

TitGainEditor::TitGainEditor (TitGainProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&laf);
    addAndMakeVisible (content); content.onPaint = [this] (juce::Graphics& g) { paintContent (g); };
    bg = juce::ImageCache::getFromMemory (BinaryData::bg_v1_jpg, BinaryData::bg_v1_jpgSize);
    addKnob (gain, "gain", "GAIN"); addKnob (bal, "balance", "BALANCE");
    const juce::String phi = juce::String (juce::CharPointer_UTF8 ("\xc3\x98")) + " ";   // simbolo de fase
    invL.setButtonText (phi + "L"); invR.setButtonText (phi + "R"); swap.setButtonText ("SWAP L/R"); mono.setButtonText ("MONO");
    lMid.setButtonText ("MID"); lSide.setButtonText ("SIDE"); lL.setButtonText ("L"); lR.setButtonText ("R");
    addToggle (invL, "invL", invLA); addToggle (invR, "invR", invRA); addToggle (swap, "swap", swapA); addToggle (mono, "mono", monoA);
    int idx = 1;
    for (auto* b : { &lMid, &lSide, &lL, &lR })
    {   // escucha: solo una a la vez; pulsar la que esta encendida la apaga
        b->setClickingTogglesState (false); b->setColour (juce::TextButton::textColourOffId, juce::Colours::white); b->setColour (juce::TextButton::textColourOnId, juce::Colours::white);
        const int i = idx++; b->onClick = [this, i, b] { setListen (b->getToggleState() ? 0 : i); };
        content.addAndMakeVisible (*b);
    }
    proc.apvts.addParameterListener ("listen", &watch); syncListen();
    setResizeLimits (608, 403, 1520, 1008); setResizable (true, true); if (auto* c = getConstrainer()) c->setFixedAspectRatio (760.0 / 504.0);
    setSize (760, 504); startTimerHz (30);
}

void TitGainEditor::setListen (int idx)
{
    if (auto* pr = proc.apvts.getParameter ("listen")) { pr->beginChangeGesture(); pr->setValueNotifyingHost (pr->convertTo0to1 ((float) idx)); pr->endChangeGesture(); }
}
void TitGainEditor::syncListen()
{
    const int v = (int) proc.apvts.getRawParameterValue ("listen")->load(); int i = 1;
    for (auto* b : { &lMid, &lSide, &lL, &lR }) b->setToggleState (v == i++, juce::dontSendNotification);
}

void TitGainEditor::resized()
{
    const double sc = juce::jmin (getWidth() / 760.0, getHeight() / 504.0);
    content.setBounds (0, 0, 760, 504); content.setTransform (juce::AffineTransform::scale ((float) sc));
    auto r = juce::Rectangle<int> (0, 0, 760, 504).reduced (12); r.removeFromTop (44);
    meterArea = r.removeFromTop (76); r.removeFromTop (8);
    auto top = r.removeFromTop (252); r.removeFromTop (8);
    panelListen = r;
    panelGain = top.removeFromLeft (300); top.removeFromLeft (8);
    panelBal = top.removeFromLeft (190); top.removeFromLeft (8);
    panelOpt = top;
    auto place = [] (Knob& k, juce::Rectangle<int> b) { k.l.setBounds (b.removeFromTop (20)); k.s.setBounds (b); };
    place (gain, panelGain.reduced (14, 6).withTrimmedTop (6)); place (bal, panelBal.reduced (10, 6).withTrimmedTop (6));
    auto o = panelOpt.reduced (14, 6); o.removeFromTop (22);
    const int h = (o.getHeight() - 24) / 4;
    auto row = o.removeFromTop (h); invL.setBounds (row.removeFromLeft (row.getWidth() / 2 - 4)); row.removeFromLeft (8); invR.setBounds (row);
    o.removeFromTop (8); swap.setBounds (o.removeFromTop (h)); o.removeFromTop (8); mono.setBounds (o.removeFromTop (h));
    auto l = panelListen.reduced (14, 6); l.removeFromTop (20); const int w = (l.getWidth() - 3 * 10) / 4;
    for (auto* b : { &lMid, &lSide, &lL, &lR }) { b->setBounds (l.removeFromLeft (w).reduced (0, 4)); l.removeFromLeft (10); }
}

void TitGainEditor::timerCallback()
{   // 30 fps como maximo, y solo se repinta si algun medidor se ha movido de verdad (en reposo no gasta CPU)
    const float in = juce::Decibels::gainToDecibels (proc.inPeak.load(), -60.f), out = juce::Decibels::gainToDecibels (proc.outPeak.load(), -60.f);
    const float oi = inShown, oo = outShown;
    inShown += (in > inShown ? 0.6f : 0.08f) * (in - inShown); outShown += (out > outShown ? 0.6f : 0.08f) * (out - outShown);
    if (std::abs (inShown - oi) > 0.02f || std::abs (outShown - oo) > 0.02f) content.repaint (meterArea.expanded (4));
}

void TitGainEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::black);
    if (bg.isValid())
    {   // la imagen cubre toda la ventana sin deformarse (se recorta lo que sobra, centrado); se escala una sola vez por tamano
        const int W = getWidth(), H = getHeight();
        if (bgScaled.getWidth() != W || bgScaled.getHeight() != H)
        {
            const int iw = bg.getWidth(), ih = bg.getHeight();
            const double sc = juce::jmax ((double) W / iw, (double) H / ih); const int sw = juce::jmin (iw, (int) std::ceil (W / sc)), sh = juce::jmin (ih, (int) std::ceil (H / sc));
            bgScaled = juce::Image (juce::Image::RGB, W, H, false);
            juce::Graphics gg (bgScaled); gg.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            gg.drawImage (bg, 0, 0, W, H, (iw - sw) / 2, (ih - sh) / 2, sw, sh);
        }
        g.drawImageAt (bgScaled, 0, 0);
    }
}

void TitGainEditor::paintContent (juce::Graphics& g)
{
    auto box = [&] (juce::Rectangle<int> r, const char* title, juce::Colour tc = kPink)
    {
        g.setColour (juce::Colour (0x22000000)); g.fillRoundedRectangle (r.toFloat(), 10.f);
        g.setColour (juce::Colour (0x55ffffff)); g.drawRoundedRectangle (r.toFloat().reduced (0.5f), 10.f, 1.f);
        g.setColour (tc); g.setFont (juce::FontOptions (12.f, juce::Font::bold)); g.drawText (title, r.getX() + 14, r.getY() + 4, r.getWidth() - 28, 16, juce::Justification::centredLeft);
    };
    g.setColour (juce::Colours::white); g.setFont (juce::FontOptions (24.f, juce::Font::bold)); g.drawText ("TIT GAIN", 28, 10, 200, 32, juce::Justification::centredLeft);
    g.setColour (juce::Colours::white.withAlpha (0.7f)); g.setFont (juce::FontOptions (13.f)); g.drawText ("Gain", 140, 14, 200, 32, juce::Justification::centredLeft);
    {   // medidores de pico IN y OUT (para ajustar niveles antes o despues de otro plugin)
        const auto m = meterArea.toFloat();
        g.setColour (juce::Colours::black.withAlpha (0.32f)); g.fillRoundedRectangle (m, 10.f);
        g.setColour (kPink.withAlpha (0.6f)); g.drawRoundedRectangle (m.reduced (0.5f), 10.f, 1.2f);
        const char* names[2] = { "IN", "OUT" }; const float vals[2] = { inShown, outShown };
        for (int i = 0; i < 2; ++i)
        {
            const float y = m.getY() + 4.f + (float) i * 33.f, rowH = 30.f;
            const juce::Rectangle<float> r (m.getX() + 46.f, y, m.getWidth() - 46.f - 88.f, rowH);
            g.setFont (juce::Font (juce::FontOptions (15.f, juce::Font::bold))); g.setColour (juce::Colours::white);
            g.drawText (names[i], (int) (m.getX() + 10.f), (int) y, 40, (int) rowH, juce::Justification::centredLeft);
            g.setColour (juce::Colours::black.withAlpha (0.55f)); g.fillRoundedRectangle (r, 4.f);
            const float frac = juce::jlimit (0.f, 1.f, (vals[i] + 60.f) / 60.f);
            g.setGradientFill (juce::ColourGradient (kPink, r.getX(), 0.f, kPink2, r.getRight(), 0.f, false));
            g.fillRoundedRectangle (r.withWidth (juce::jmax (0.f, r.getWidth() * frac)), 4.f);
            g.setColour (kPink2.withAlpha (0.8f)); g.drawRoundedRectangle (r, 4.f, 1.f);
            g.setFont (9.f);
            for (float v : { -60.f, -48.f, -36.f, -24.f, -18.f, -12.f, -6.f, -3.f, 0.f })
            {
                const float x = r.getX() + r.getWidth() * (v + 60.f) / 60.f;
                g.setColour (juce::Colours::white.withAlpha (0.28f)); g.drawVerticalLine ((int) x, r.getY() + 2.f, r.getBottom() - 2.f);
                g.setColour (juce::Colours::white.withAlpha (0.75f)); g.drawText (juce::String ((int) v), (int) (x - 14.f), (int) (r.getBottom() - 11.f), 28, 10, juce::Justification::centred);
            }
            g.setFont (juce::Font (juce::FontOptions (14.f, juce::Font::bold))); g.setColour (juce::Colours::white);
            g.drawText (vals[i] <= -59.9f ? juce::String ("-inf dB") : juce::String (vals[i], 1) + " dB", (int) (r.getRight() + 6.f), (int) y, 78, (int) rowH, juce::Justification::centredRight);
        }
    }
    box (panelGain, ""); box (panelBal, ""); box (panelOpt, "PHASE / ROUTING", juce::Colours::white); box (panelListen, "LISTEN (monitor only)", juce::Colours::white);
}
