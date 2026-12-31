#include "n64/resource/resource.h"
#include "n64/text/font.h"

void AllocateFontBatchBuffers(void) {
    g_pQueuedTextGlyphRecords = AllocatePermanentResourceBytes(0x1800);
    g_pQueuedTextGlyphGroups = AllocatePermanentResourceBytes(0x300);
}

void SetFontFamily(u8 family) {
    g_nFontFamily = family;
    g_pCachedFontCharacterRange = 0;
    g_pCachedFontFaceStrike = 0;
}
