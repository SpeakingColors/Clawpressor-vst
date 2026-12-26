#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <S87Fonts.h>

// The fonts of the suite (Barlow Condensed for words, JetBrains Mono for numbers, both SIL OFL) and its level colours.
namespace s87
{
inline juce::Typeface::Ptr face (int k)
{
    static const juce::Typeface::Ptr f[3] = { juce::Typeface::createSystemTypefaceFor (s87fonts::BarlowCondensedSemiBold_ttf, s87fonts::BarlowCondensedSemiBold_ttfSize),
                                              juce::Typeface::createSystemTypefaceFor (s87fonts::BarlowCondensedBold_ttf, s87fonts::BarlowCondensedBold_ttfSize),
                                              juce::Typeface::createSystemTypefaceFor (s87fonts::JetBrainsMonoRegular_ttf, s87fonts::JetBrainsMonoRegular_ttfSize) };
    return f[k];
}
// Barlow Condensed is narrow: a bit taller gives the same reading size.
inline juce::Font words (float h, bool bold = false, float kern = 0.0f)
{ juce::Font f (juce::FontOptions (face (bold ? 1 : 0)).withHeight (h * 1.2f)); if (kern > 0.0f) f.setExtraKerningFactor (kern); return f; }
inline juce::Font numbers (float h) { return juce::Font (juce::FontOptions (face (2)).withHeight (h)); }

// Level bar: blue up to -12 dB, purple up to 0 dB, pink at 0 dB. The colours sit at fixed levels.
inline void levelBar (juce::Graphics& g, juce::Rectangle<float> track, float db, float lo, float hi = 0.0f, bool horizontal = false)
{
    struct Zone { float a, b; juce::uint32 c; }; const Zone zones[3] = { { lo, -12.0f, 0xff6CC9F5 }, { -12.0f, -0.05f, 0xffA43DFF }, { -0.05f, juce::jmax (hi, 0.0f), 0xffFF1383 } };
    auto at = [&] (float d) { return juce::jlimit (0.0f, 1.0f, (d - lo) / (hi - lo)); };
    for (const auto& z : zones)
    {
        const float a = at (z.a), b = at (juce::jmin (db, z.b)); if (db <= z.a) break;
        g.setColour (juce::Colour (z.c));
        if (horizontal) g.fillRect (track.getX() + a * track.getWidth(), track.getY(), (b - a) * track.getWidth(), track.getHeight());
        else            g.fillRect (track.getX(), track.getBottom() - b * track.getHeight(), track.getWidth(), (b - a) * track.getHeight());
    }
    if (db >= -0.05f) { g.setColour (juce::Colour (0xffFF1383)); if (horizontal) g.fillRect (track.getRight() - 3.0f, track.getY(), 3.0f, track.getHeight()); else g.fillRect (track.getX(), track.getY(), track.getWidth(), 3.0f); }
}
}
