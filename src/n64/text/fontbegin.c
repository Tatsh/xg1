#include "n64/text/font.h"
#include "n64/text/styledtext.h"

enum {
    FONT_BEGIN_PIXEL_HEIGHT = 8,
    FONT_BEGIN_REGION_WIDTH = 320,
    FONT_BEGIN_REGION_HEIGHT = 240,
    FONT_BEGIN_QUEUED_GLYPH_INDEX = 1,
    FONT_BEGIN_INVALID_COLOR_INDEX = -1
};

void BeginFontRendering(Gfx **displayList) {
    gSPDisplayList((*displayList)++, g_adFontDrawingSetupDisplayList);
    SetFontFamily(0);
    SetFontPixelHeight(FONT_BEGIN_PIXEL_HEIGHT);
    SetFontTextColor(0);
    SetFontBatchingEnabled(1);
    g_nFontRegionWidth = FONT_BEGIN_REGION_WIDTH;
    g_nFontRegionHeight = FONT_BEGIN_REGION_HEIGHT;
    g_dwCachedImmediateFontColor = STYLED_TEXT_SECONDARY_DISABLED;
    g_dwLastQueuedGlyphColor = STYLED_TEXT_SECONDARY_DISABLED;
    g_bFontLayoutFlags = FONT_ALIGN_LEFT;
    g_nFontDropShadowEnabled = 0;
    g_nFontCursorY = 0;
    g_nFontCursorX = 0;
    g_nFontRegionX = 0;
    g_nFontRegionY = 0;
    g_nFontQuadRenderingEnabled = 0;
    g_nFontQuadVertexDepth = 0;
    g_nLastQueuedGlyphColorIndex = FONT_BEGIN_INVALID_COLOR_INDEX;
    g_wNextQueuedTextGlyphIndex = FONT_BEGIN_QUEUED_GLYPH_INDEX;
    g_wQueuedTextGlyphColorCount = 0;
    g_wQueuedTextGlyphGroupCount = 0;
    g_pCachedFontGlyph = 0;
    g_nCachedFontGlyphPalette = FONT_BEGIN_INVALID_COLOR_INDEX;
}
