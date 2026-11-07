#ifndef XG1_FONT_H
#define XG1_FONT_H

#include "gbi.h"

#define FONT_DEFAULT_CHARACTER_SPACING (-2)
#define FONT_SHADOW_HEIGHT_DIVISOR 8
#define FONT_MIN_SHADOW_OFFSET 1
#define FONT_MAX_SHADOW_OFFSET 3
#define FONT_ALIGN_LEFT 2
#define FONT_ALIGN_RIGHT 4
#define FONT_ALIGN_CENTER 0
#define FONT_OPAQUE_ALPHA 0xff000000U

/* The font database relocates these descriptors at an eight-byte stride. */
typedef struct {
    u8 width;
    u8 height;
    u8 baselineOffset;
    u8 *pixels;
} FontGlyphCandidate;

/** @ghidraAddress USA: 0x8015c8dc */
extern FontGlyphCandidate *g_pCachedFontGlyph;
/** @ghidraAddress USA: 0x8015c8e0 */
extern u32 g_dwCachedImmediateFontColor;
/** @ghidraAddress USA: 0x8015c8ec */
extern s32 g_nCachedFontGlyphPalette;
/** @ghidraAddress USA: 0x80168a90 */
extern s32 g_nFontDropShadowEnabled;

/**
 * @stub
 * @ghidraAddress USA: 0x8006202c
 */
u16 DrawScaledFontGlyph(
    Gfx **displayList, FontGlyphCandidate *glyph, u32 scaleFixed16, s16 x, s16 y, u32 color);

/** @ghidraAddress USA: 0x80062fe8 */
u16 CalculateFontTextWidth(const u16 *text);

/** @ghidraAddress USA: 0x80064404 */
s32 RenderFormattedStyledText(Gfx **displayList, const char *format, ...);

/** @ghidraAddress USA: 0x80175ff8 */
extern s32 g_nFontPixelHeight;

/** @ghidraAddress USA: 0x80175d40 */
extern s32 g_nFontShadowOffset;

/** @ghidraAddress USA: 0x80061c28 */
void SetFontPixelHeight(u32 height);

/** @ghidraAddress USA: 0x80062c80 */
void EndFontRendering(Gfx **displayList);

/** @ghidraAddress USA: 0x80062b78 */
void BeginFontRendering(Gfx **displayList);

/** @ghidraAddress USA: 0x80062e14 */
void SetTextBatchRenderMode(Gfx **displayList, s32 antialiasing);

/** @ghidraAddress USA: 0x80062ce0 */
void SetFontRectangleRenderMode(Gfx **displayList);

/** @ghidraAddress USA: 0x80062d70 */
void SetFontQuadRenderMode(Gfx **displayList, s32 depth);

/** @ghidraAddress USA: 0x80169adc */
extern s32 g_nFontQuadRenderingEnabled;

/** @ghidraAddress USA: 0x801689e8 */
extern s32 g_nFontQuadVertexDepth;

/** @ghidraAddress USA: 0x80062ea0 */
void FlushFontGlyphBatch(Gfx **displayList);

typedef struct {
    u16 nextAndColorIndex;
    s16 x;
    s16 y;
} FontGlyphRecord;

typedef struct {
    u32 firstGlyphIndex;
    u32 scaleFixed16;
    FontGlyphCandidate *glyph;
} FontGlyphGroup;

/** @ghidraAddress USA: 0x80061bcc */
void AllocateFontBatchBuffers(void);

/** @ghidraAddress USA: 0x8015c8f0 */
extern FontGlyphRecord *g_pQueuedTextGlyphRecords;

/** @ghidraAddress USA: 0x8015c8f8 */
extern FontGlyphGroup *g_pQueuedTextGlyphGroups;

/** @ghidraAddress USA: 0x80169ca8 */
extern u32 g_dwFontPrimaryColor;

/** @ghidraAddress USA: 0x8016312c */
extern u32 g_dwFontSecondaryColor;

/** @ghidraAddress USA: 0x80061ccc */
void SetFontTextColor(u32 color);

/** @ghidraAddress USA: 0x801676c0 */
extern s32 g_nFontFamily;

/** @ghidraAddress USA: 0x8015c8d4 */
extern void *g_pCachedFontCharacterRange;

/** @ghidraAddress USA: 0x8015c8d8 */
extern void *g_pCachedFontFaceStrike;

/** @ghidraAddress USA: 0x80061c04 */
void SetFontFamily(u8 family);

/** @ghidraAddress USA: 0x8016a530 */
extern s32 g_nFontCharacterSpacing;

/** @ghidraAddress USA: 0x8016a560 */
extern s32 g_nFontLineSpacing;

/** @ghidraAddress USA: 0x80175f3c */
extern s32 g_nFontBatchingEnabled;

/** @ghidraAddress USA: 0x80061cf4 */
void SetFontBatchingEnabled(s32 enabled);

/** @ghidraAddress USA: 0x80061cb8 */
void SetFontLineSpacing(u8 spacing);

/** @ghidraAddress USA: 0x80061ca0 */
void SetFontCharacterSpacing(s8 spacing);

#endif
