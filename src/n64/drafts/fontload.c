#include "n64/fontload.h"

#include "common/memory.h"
#include "n64/drafts/fontlookup.h"
#include "n64/drafts/styledtext.h"
#include "n64/romdma.h"

enum {
    FONT_INITIAL_PIXEL_HEIGHT = 8,
    FONT_INITIAL_REGION_WIDTH = 320,
    FONT_INITIAL_REGION_HEIGHT = 240,
    FONT_FIRST_QUEUED_GLYPH = 1,
    FONT_INVALID_CACHED_COLOR = -1
};

void LoadAndRelocateFontDatabase(void) {
    u32 size = g_dwFontDatabaseRomSize;
    u32 romAddress = g_dwFontDatabaseRomAddress;
    u32 i, j, k;
    FontCharacterRange *range;
    FontFaceStrike *strike;
    FontGlyphCandidate *glyph;

    g_pFontDatabase = AllocateMainResourceArena(size);
    ReadRomDmaBlocking(romAddress, g_pFontDatabase, size);
    g_pFontDatabase->ranges =
        (FontCharacterRange *)((u8 *)g_pFontDatabase + (u32)g_pFontDatabase->ranges);
    for (i = 0; i < g_pFontDatabase->rangeCount; i++) {
        range = &g_pFontDatabase->ranges[i];
        range->strikes = (FontFaceStrike *)((u8 *)g_pFontDatabase + (u32)range->strikes);
        for (j = 0; j < range->strikeCount; j++) {
            strike = &range->strikes[j];
            strike->glyphs = (FontGlyphCandidate *)((u8 *)g_pFontDatabase + (u32)strike->glyphs);
            for (k = 0; k < strike->glyphCount; k++) {
                glyph = strike->glyphs + k;
                glyph->pixels = (u8 *)g_pFontDatabase + (u32)glyph->pixels;
            }
        }
    }
    SetFontFamily(0);
    SetFontPixelHeight(FONT_INITIAL_PIXEL_HEIGHT);
    SetFontTextColor(0);
    SetFontBatchingEnabled(1);
    g_nFontRegionWidth = FONT_INITIAL_REGION_WIDTH;
    g_nFontRegionHeight = FONT_INITIAL_REGION_HEIGHT;
    g_bFontLayoutFlags = FONT_ALIGN_LEFT;
    g_nLastQueuedGlyphColorIndex = FONT_INVALID_CACHED_COLOR;
    g_nFontDropShadowEnabled = 0;
    g_nFontCursorY = 0;
    g_nFontCursorX = 0;
    g_nFontRegionX = 0;
    g_nFontRegionY = 0;
    g_nFontQuadRenderingEnabled = 0;
    g_nFontQuadVertexDepth = 0;
    g_dwCachedImmediateFontColor = STYLED_TEXT_SECONDARY_DISABLED;
    g_dwLastQueuedGlyphColor = STYLED_TEXT_SECONDARY_DISABLED;
    g_wNextQueuedTextGlyphIndex = FONT_FIRST_QUEUED_GLYPH;
    g_wQueuedTextGlyphColorCount = 0;
    g_wQueuedTextGlyphGroupCount = 0;
}
