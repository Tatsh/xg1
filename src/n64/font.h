#ifndef XG1_FONT_H
#define XG1_FONT_H

#include "gbi.h"

/** Default additional spacing between glyphs, in pixels. */
#define FONT_DEFAULT_CHARACTER_SPACING (-2)
/** Pixel-height divisor used to derive the shadow offset. */
#define FONT_SHADOW_HEIGHT_DIVISOR 8
/** Minimum drop-shadow offset in pixels. */
#define FONT_MIN_SHADOW_OFFSET 1
/** Maximum drop-shadow offset in pixels. */
#define FONT_MAX_SHADOW_OFFSET 3
/** Layout flag value selecting left alignment. */
#define FONT_ALIGN_LEFT 2
/** Layout flag enabling automatic wrapping of prepared text. */
#define FONT_LAYOUT_WRAP 1
/** Layout flag value selecting right alignment. */
#define FONT_ALIGN_RIGHT 4
/** Layout flag value selecting centred alignment. */
#define FONT_ALIGN_CENTER 0
/** Layout flag value selecting justified alignment when a line permits it. */
#define FONT_ALIGN_JUSTIFIED 6
/** Mask selecting the two horizontal-alignment flag bits. */
#define FONT_ALIGNMENT_MASK (FONT_ALIGN_LEFT | FONT_ALIGN_RIGHT)
/** Packed ARGB mask for fully opaque alpha. */
#define FONT_OPAQUE_ALPHA 0xff000000U
/** Number of graphics commands in the font drawing setup list. */
#define FONT_DRAWING_SETUP_COMMANDS 13

/**
 * Font drawing setup display list, ending after thirteen graphics commands.
 * @ghidraAddress USA: 0x80096588
 */
extern const Gfx g_adFontDrawingSetupDisplayList[FONT_DRAWING_SETUP_COMMANDS];

/** Relocated font-database glyph descriptor with an eight-byte N64 stride. */
typedef struct {
    u8 width;          /*!< Glyph bitmap width in pixels. */
    u8 height;         /*!< Glyph bitmap height in pixels. */
    u8 baselineOffset; /*!< Vertical placement offset from the font baseline, in pixels. */
    u8 *pixels;        /*!< Relocated glyph bitmap data. */
} FontGlyphCandidate;

/** One font family and native pixel height, followed by its relocated glyph array. */
typedef struct {
    u8 family;                  /*!< Font family identifier compared with the current selection. */
    u8 pixelHeight;             /*!< Native bitmap height; positive for a selectable strike. */
    u16 glyphCount;             /*!< Glyph descriptors relocated by the database loader. */
    FontGlyphCandidate *glyphs; /*!< Contiguous eight-byte N64 glyph descriptors. */
} FontFaceStrike;

/** Contiguous character interval and its available family/height strikes. */
typedef struct {
    u16 firstCharacter;      /*!< First included 16-bit character code. */
    u16 characterCount;      /*!< Number of included codes; the upper bound is exclusive. */
    u16 strikeCount;         /*!< Positive number of selectable strike records. */
    FontFaceStrike *strikes; /*!< Relocated array of eight-byte N64 strike records. */
} FontCharacterRange;

/** Relocated database header loaded from the USA ROM font resource. */
typedef struct {
    u16 rangeCount;             /*!< Number of character-range records. */
    FontCharacterRange *ranges; /*!< Relocated array of twelve-byte N64 range records. */
} FontDatabase;

/**
 * Last glyph descriptor cached for immediate drawing.
 * @ghidraAddress USA: 0x8015c8dc
 */
extern FontGlyphCandidate *g_pCachedFontGlyph;
/**
 * Packed ARGB colour cached for immediate glyph drawing.
 * @ghidraAddress USA: 0x8015c8e0
 */
extern u32 g_dwCachedImmediateFontColor;
/**
 * Palette selection cached for the immediate glyph bitmap.
 * @ghidraAddress USA: 0x8015c8ec
 */
extern s32 g_nCachedFontGlyphPalette;
/**
 * Nonzero enables drop-shadow rendering for text.
 * @ghidraAddress USA: 0x80168a90
 */
extern s32 g_nFontDropShadowEnabled;

/**
 * Draw one scaled glyph using the current font render mode.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @param[in] glyph Nonnull relocated glyph bitmap descriptor.
 * @param[in] scaleFixed16 Glyph scale in unsigned 16.16 fixed point.
 * @param[in] x Horizontal drawing coordinate in pixels.
 * @param[in] y Vertical drawing coordinate in pixels.
 * @param[in] color Packed ARGB colour for the glyph.
 * @return Horizontal glyph advance in pixels.
 * @stub
 * @ghidraAddress USA: 0x8006202c
 */
u16 DrawScaledFontGlyph(
    Gfx **displayList, FontGlyphCandidate *glyph, u32 scaleFixed16, s16 x, s16 y, u32 color);

/**
 * Measure a zero-terminated 16-bit string with the current font settings.
 *
 * @param[in] text Nonnull zero-terminated 16-bit character string.
 * @return Text width in pixels, returned as an unsigned 16-bit value.
 * @ghidraAddress USA: 0x80062fe8
 */
u16 CalculateFontTextWidth(const u16 *text);

/**
 * Render text by interpreting a sequence of layout, style, and text commands.
 *
 * Commands consume successive arguments without a percent prefix. The commands are
 * `r` (four region integers), `x` and `y` (cursor coordinate), `m` (layout flags),
 * `t` (font family), `z` (pixel height), `p` (character spacing), and `h` (line spacing).
 * Colour commands are `c` (opaque RGB), `C` (RGB with preserved alpha), `g` (secondary
 * colour), and `l` (alpha byte). A slash enables shadows; a backslash disables shadows.
 * Text commands are `s` (16-bit string), `a` (byte string), `b` (code unit), `d` (signed
 * decimal), `i` (two digit arithmetic), `#` and `$` (hexadecimal with a dollar prefix),
 * and `f` (double with two fractional digits). A newline inserts a line break.
 * Other bytes are ignored. The routine updates shared font state and is not reentrant.
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @param[in] format Zero-terminated command string.
 * @param ... Arguments required by the commands, with integer default promotions.
 * @return Final signed 16-bit cursor X minus its initial signed 16-bit value.
 * @pre Byte strings have at most 127 characters. Text and glyph buffers must have sufficient
 * storage. Original N64 variadic doubles occupy consecutive words without additional alignment.
 * @ghidraAddress USA: 0x80064404
 */
s32 RenderFormattedStyledText(Gfx **displayList, const char *format, ...);

/** Styled-text command string for the on-screen free-heap byte count.
 * @ghidraAddress USA: 0x8009c8c8
 */
extern const char g_szFreeHeapByteCounterFormat[];

/** Draw the bytes remaining between the work-heap cursor and race depth storage.
 * @param x Horizontal text position, with a one-pixel border offset.
 * @param y Vertical text position, with a one-pixel border offset.
 * @pre The font renderer is initialized and the work-heap cursor lies below the depth buffer.
 * @ghidraAddress USA: 0x800ba448
 */
void DrawFreeHeapByteCounter(s32 x, s32 y);

/**
 * Requested font height in pixels, stored from the low eight bits.
 * @ghidraAddress USA: 0x80175ff8
 */
extern s32 g_nFontPixelHeight;

/**
 * Drop-shadow displacement in pixels, clamped from one through three.
 * @ghidraAddress USA: 0x80175d40
 */
extern s32 g_nFontShadowOffset;

/**
 * Set pixel height and reset character spacing, line spacing, shadow offset, and lookup caches.
 *
 * @param[in] height Requested height; only the low eight bits are used.
 * @ghidraAddress USA: 0x80061c28
 */
void SetFontPixelHeight(u32 height);

/**
 * Flush queued glyphs and restore perspective texture coordinates.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @ghidraAddress USA: 0x80062c80
 */
void EndFontRendering(Gfx **displayList);

/**
 * Initialise font drawing with family zero, height eight, opaque black, and batching enabled.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @ghidraAddress USA: 0x80062b78
 */
void BeginFontRendering(Gfx **displayList);

/**
 * Flush queued glyphs and select translucent rendering with optional anti-aliasing.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @param[in] antialiasing Nonzero selects anti-aliased translucent rendering.
 * @ghidraAddress USA: 0x80062e14
 */
void SetTextBatchRenderMode(Gfx **displayList, s32 antialiasing);

/**
 * Flush queued glyphs and select screen-rectangle drawing without texture perspective.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @ghidraAddress USA: 0x80062ce0
 */
void SetFontRectangleRenderMode(Gfx **displayList);

/**
 * Flush queued glyphs and select textured quadrilaterals with perspective coordinates.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @param[in] depth Vertex depth for textured glyph quadrilaterals.
 * @ghidraAddress USA: 0x80062d70
 */
void SetFontQuadRenderMode(Gfx **displayList, s32 depth);

/**
 * Nonzero selects textured quadrilaterals instead of screen rectangles.
 * @ghidraAddress USA: 0x80169adc
 */
extern s32 g_nFontQuadRenderingEnabled;

/**
 * Vertex depth used for textured glyph quadrilaterals.
 * @ghidraAddress USA: 0x801689e8
 */
extern s32 g_nFontQuadVertexDepth;

/**
 * Emit deferred glyph drawing commands from the shared batch buffers.
 *
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @ghidraAddress USA: 0x80062ea0
 */
void FlushFontGlyphBatch(Gfx **displayList);

/** Deferred glyph storage limits, link encoding, and coarse culling dimensions. */
enum {
    FONT_BATCH_GLYPH_CAPACITY = 1024, /*!< Record slots, including terminator slot zero. */
    FONT_BATCH_GROUP_CAPACITY = 64,   /*!< Distinct bitmap-descriptor and scale pairs. */
    FONT_BATCH_COLOR_CAPACITY = 16,   /*!< Distinct packed ARGB colours per batch. */
    FONT_BATCH_LINK_SHIFT = 4,        /*!< Low colour-index bits below the previous-record link. */
    FONT_BATCH_COLOR_MASK = 0x000f,   /*!< Palette-index bits in a glyph record. */
    FONT_BATCH_LINK_MASK = 0xfff0,    /*!< Previous-record link bits in a glyph record. */
    FONT_BATCH_LIST_END = 0,          /*!< Empty group or end of a linked glyph list. */
    FONT_BATCH_CULL_WIDTH = 320,      /*!< Horizontal unit for the coarse queue acceptance box. */
    FONT_BATCH_CULL_HEIGHT = 240      /*!< Vertical unit for the coarse queue acceptance box. */
};

/** Most recently resolved deferred glyph colour, compared only when its cached index is valid.
 * @ghidraAddress USA: 0x8015c8e4
 */
extern u32 g_dwLastQueuedGlyphColor;
/** Cached deferred colour-table index; a negative value requires a palette search.
 * Valid cached indices are below FONT_BATCH_COLOR_CAPACITY and identify the cached colour.
 * @ghidraAddress USA: 0x8015c8e8
 */
extern s32 g_nLastQueuedGlyphColorIndex;
/** Next unused record index, initialised to one because zero terminates glyph lists.
 * FONT_BATCH_GLYPH_CAPACITY denotes a full queue; the counter is not a live-record count.
 * @ghidraAddress USA: 0x8015c8f4
 */
extern u16 g_wNextQueuedTextGlyphIndex;
/** Number of valid bitmap/scale groups, from zero through FONT_BATCH_GROUP_CAPACITY.
 * @ghidraAddress USA: 0x8015c8fc
 */
extern u16 g_wQueuedTextGlyphGroupCount;
/** Deferred glyph palette; searches examine g_wQueuedTextGlyphColorCount entries.
 * A matching cached colour can reuse an entry beyond the search count after a flush.
 * @ghidraAddress USA: 0x8015c900
 */
extern u32 g_adQueuedTextGlyphColors[FONT_BATCH_COLOR_CAPACITY];
/** Number of valid palette entries, from zero through FONT_BATCH_COLOR_CAPACITY.
 * @ghidraAddress USA: 0x8015c940
 */
extern u16 g_wQueuedTextGlyphColorCount;

/** Queue a positioned glyph, or accept an out-of-box glyph without consuming storage.
 * Accept positions from -320 through 640 horizontally and -240 through 480 vertically,
 * including the boundaries. Culling precedes every capacity check and does not change the queue.
 * Resolve the colour cache or search/add a palette entry, then search/add a bitmap/scale group.
 * Prepend a six-byte record to the group's list. Bits 15 through four link the previous record;
 * bits three through zero select the palette colour. Record zero terminates every list.
 * A full group table can reject a glyph after its new colour and cache have been published.
 * @param[in] glyph Descriptor identity used as a group key; the descriptor is not dereferenced.
 * A glyph retained for later rendering must identify a valid relocated bitmap descriptor.
 * @param[in] scaleFixed16 Glyph scale in unsigned 16.16 fixed point.
 * @param[in] x Signed 16-bit horizontal drawing coordinate in pixels.
 * @param[in] y Signed 16-bit vertical drawing coordinate in pixels.
 * @param[in] color Packed ARGB glyph colour.
 * @return One if queued or culled; zero if record, colour, or group capacity prevents queuing.
 * @pre Live queues start at record index one and use complete allocated record/group arrays.
 * Counts, links, and cache entries are consistent with the palette and group contents. Shared
 * state, descriptors, and queue storage are disjoint and accessed serially. Culled calls do not
 * require queue storage or a valid descriptor.
 * @ghidraAddress USA: 0x80062940
 */
s32 QueueDeferredFontGlyph(FontGlyphCandidate *glyph, u32 scaleFixed16, s16 x, s16 y, u32 color);

/** One positioned glyph record in the deferred drawing queue. */
typedef struct {
    u16 nextAndColorIndex; /*!< Previous record in bits 15..4; colour index in bits 3..0. */
    s16 x;                 /*!< Horizontal drawing coordinate in pixels. */
    s16 y;                 /*!< Vertical drawing coordinate in pixels. */
} FontGlyphRecord;

/** Deferred glyph group sharing a bitmap descriptor and scale. */
typedef struct {
    u32 firstGlyphIndex;       /*!< Newest queued record, or zero for an empty list. */
    u32 scaleFixed16;          /*!< Shared glyph scale in unsigned 16.16 fixed point. */
    FontGlyphCandidate *glyph; /*!< Glyph bitmap descriptor shared by the group. */
} FontGlyphGroup;

/**
 * Allocate permanent storage for 1,024 glyph records and 64 glyph groups.
 *
 * @ghidraAddress USA: 0x80061bcc
 */
void AllocateFontBatchBuffers(void);

/**
 * Writable deferred glyph-record storage allocated for 1,024 records.
 * @ghidraAddress USA: 0x8015c8f0
 */
extern FontGlyphRecord *g_pQueuedTextGlyphRecords;

/**
 * Writable deferred glyph-group storage allocated for 64 groups.
 * @ghidraAddress USA: 0x8015c8f8
 */
extern FontGlyphGroup *g_pQueuedTextGlyphGroups;

/**
 * Current primary text colour in packed ARGB format.
 * @ghidraAddress USA: 0x80169ca8
 */
extern u32 g_dwFontPrimaryColor;

/**
 * Secondary text colour, or 0x00ff00ff to disable two-colour rendering.
 * @ghidraAddress USA: 0x8016312c
 */
extern u32 g_dwFontSecondaryColor;

/**
 * Set an opaque primary RGB colour and disable secondary-colour rendering.
 *
 * @param[in] color Packed ARGB colour; SetFontTextColor forces its alpha byte opaque.
 * @ghidraAddress USA: 0x80061ccc
 */
void SetFontTextColor(u32 color);

/**
 * Current font family identifier, set from an unsigned byte.
 * @ghidraAddress USA: 0x801676c0
 */
extern s32 g_nFontFamily;

/**
 * Cached character-range lookup result; null requires another lookup.
 * @ghidraAddress USA: 0x8015c8d4
 */
extern FontCharacterRange *g_pCachedFontCharacterRange;

/**
 * Cached font-strike lookup result; null requires another lookup.
 * @ghidraAddress USA: 0x8015c8d8
 */
extern FontFaceStrike *g_pCachedFontFaceStrike;

/**
 * Set the font family and invalidate character-range and strike lookup caches.
 *
 * @param[in] family Unsigned font family identifier.
 * @ghidraAddress USA: 0x80061c04
 */
void SetFontFamily(u8 family);

/**
 * Additional horizontal spacing between characters, in signed pixels.
 * @ghidraAddress USA: 0x8016a530
 */
extern s32 g_nFontCharacterSpacing;

/**
 * Vertical advance between explicit text lines, in pixels.
 * @ghidraAddress USA: 0x8016a560
 */
extern s32 g_nFontLineSpacing;

/**
 * Nonzero queues glyphs for deferred batch rendering.
 * @ghidraAddress USA: 0x80175f3c
 */
extern s32 g_nFontBatchingEnabled;

/**
 * Set whether glyph drawing uses the deferred batch buffers.
 *
 * @param[in] enabled Zero disables batching; nonzero enables batching.
 * @ghidraAddress USA: 0x80061cf4
 */
void SetFontBatchingEnabled(s32 enabled);

/**
 * Set the vertical advance between text lines.
 *
 * @param[in] spacing Vertical line advance in pixels, from zero through 255.
 * @ghidraAddress USA: 0x80061cb8
 */
void SetFontLineSpacing(u8 spacing);

/**
 * Set additional horizontal spacing between glyphs.
 *
 * @param[in] spacing Spacing in pixels; negative character spacing permits overlap.
 * @ghidraAddress USA: 0x80061ca0
 */
void SetFontCharacterSpacing(s8 spacing);

#endif
