#include "n64/drafts/fontlookup.h"

FontGlyphCandidate *
LookupFontGlyph(u16 character, s32 *scaleFixed16, FontGlyphCandidate **companion) {
    u32 i, j, best, cost, candidateCost;
    FontCharacterRange *range;
    FontFaceStrike *strike;

    if (character != ' ') {
        if (g_pCachedFontCharacterRange && g_pCachedFontFaceStrike &&
            character >= g_pCachedFontCharacterRange->firstCharacter &&
            character < g_pCachedFontCharacterRange->firstCharacter +
                            g_pCachedFontCharacterRange->characterCount) {
            *scaleFixed16 = (g_nFontPixelHeight << FONT_LOOKUP_SCALE_SHIFT) /
                            g_pCachedFontFaceStrike->pixelHeight;
            if (companion) {
                *companion = 0;
            }
            return &g_pCachedFontFaceStrike
                        ->glyphs[character - g_pCachedFontCharacterRange->firstCharacter];
        }
        for (i = 0; i < g_pFontDatabase->rangeCount; i++) {
            range = &g_pFontDatabase->ranges[i];
            if (character >= range->firstCharacter &&
                character < range->firstCharacter + range->characterCount) {
                strike = range->strikes;
                best = 0;
                if (strike->pixelHeight < g_nFontPixelHeight) {
                    s32 heightCost =
                        (g_nFontPixelHeight - strike->pixelHeight) * FONT_LOOKUP_UPSCALE_PENALTY;
                    if (strike->family != g_nFontFamily) {
                        heightCost += FONT_LOOKUP_FAMILY_PENALTY;
                    }
                    cost = heightCost;
                } else {
                    s32 heightCost = strike->pixelHeight - g_nFontPixelHeight;
                    if (strike->family != g_nFontFamily) {
                        heightCost += FONT_LOOKUP_FAMILY_PENALTY;
                    }
                    cost = heightCost;
                }
                for (j = 1; j < range->strikeCount; j++) {
                    strike = &range->strikes[j];
                    if (strike->pixelHeight < g_nFontPixelHeight) {
                        s32 heightCost = (g_nFontPixelHeight - strike->pixelHeight) *
                                         FONT_LOOKUP_UPSCALE_PENALTY;
                        if (strike->family != g_nFontFamily) {
                            heightCost += FONT_LOOKUP_FAMILY_PENALTY;
                        }
                        candidateCost = heightCost;
                    } else {
                        s32 heightCost = strike->pixelHeight - g_nFontPixelHeight;
                        if (strike->family != g_nFontFamily) {
                            heightCost += FONT_LOOKUP_FAMILY_PENALTY;
                        }
                        candidateCost = heightCost;
                    }
                    if (candidateCost < cost) {
                        cost = candidateCost;
                        best = j;
                    }
                }
                strike = &range->strikes[best];
                g_pCachedFontCharacterRange = range;
                g_pCachedFontFaceStrike = strike;
                *scaleFixed16 =
                    (g_nFontPixelHeight << FONT_LOOKUP_SCALE_SHIFT) / strike->pixelHeight;
                if (companion) {
                    *companion = 0;
                }
                return &strike->glyphs[character - range->firstCharacter];
            }
        }
        for (i = 0; i < FONT_LOOKUP_FALLBACK_COUNT; i++) {
            if (character == g_adFontCharacterFallbacks[i].character) {
                if (companion) {
                    *companion =
                        LookupFontGlyph(g_adFontCharacterFallbacks[i].companion, scaleFixed16, 0);
                }
                return LookupFontGlyph(g_adFontCharacterFallbacks[i].primary, scaleFixed16, 0);
            }
        }
    }
    *scaleFixed16 = 0;
    return 0;
}
