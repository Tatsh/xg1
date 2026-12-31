#include "n64/text/fontlookup.h"

static __inline__ s32 StrikeCost(FontFaceStrike *strike) {
    if (strike->pixelHeight < g_nFontPixelHeight) {
        s32 heightCost = (g_nFontPixelHeight - strike->pixelHeight) * FONT_LOOKUP_UPSCALE_PENALTY;
        if (strike->family != g_nFontFamily) {
            heightCost += FONT_LOOKUP_FAMILY_PENALTY;
        }
        return heightCost;
    } else {
        s32 heightCost = strike->pixelHeight - g_nFontPixelHeight;
        if (strike->family != g_nFontFamily) {
            heightCost += FONT_LOOKUP_FAMILY_PENALTY;
        }
        return heightCost;
    }
}

static __inline__ void CacheFontStrike(FontFaceStrike *strike, s32 *scaleFixed16) {
    g_pCachedFontFaceStrike = strike;
    *scaleFixed16 = (g_nFontPixelHeight << FONT_LOOKUP_SCALE_SHIFT) / strike->pixelHeight;
}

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
                best = 0;
                cost = StrikeCost(&range->strikes[0]);
                for (j = 1; j < range->strikeCount; j++) {
                    strike = &range->strikes[j];
                    candidateCost = StrikeCost(strike);
                    if (candidateCost < cost) {
                        cost = candidateCost;
                        best = j;
                    }
                }
                strike = &range->strikes[best];
                g_pCachedFontCharacterRange = range;
                CacheFontStrike(strike, scaleFixed16);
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
