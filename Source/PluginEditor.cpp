#include "PluginEditor.h"
#include "BinaryData.h"

static const juce::Colour kPink (0xffff2fb0);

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
    b.getProperties().set ("clear", true);   // phase / routing: botones transparentes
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
    setResizeLimits (608, 336, 1520, 840); setResizable (true, true); if (auto* c = getConstrainer()) c->setFixedAspectRatio (760.0 / 420.0);
    setSize (760, 420);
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
    const double sc = juce::jmin (getWidth() / 760.0, getHeight() / 420.0);
    content.setBounds (0, 0, 760, 420); content.setTransform (juce::AffineTransform::scale ((float) sc));
    auto r = juce::Rectangle<int> (0, 0, 760, 420).reduced (12); r.removeFromTop (44);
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
    box (panelGain, ""); box (panelBal, ""); box (panelOpt, "PHASE / ROUTING", juce::Colours::white); box (panelListen, "LISTEN (monitor only)", juce::Colours::white);
}
