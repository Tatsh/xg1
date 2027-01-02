#ifndef XG1_N64_STYLEDTEXT_H
#define XG1_N64_STYLEDTEXT_H

/**
 * @file
 * Prepared glyph lines, the text cursor and region, layout flags, and line rendering.
 */

#include "common/widestring.h"
#include "n64/text/font.h"

/** One resolved character in a prepared line, with a 16-byte N64 stride. */
typedef struct {
    FontGlyphCandidate *glyph;       /*!< Primary glyph, or null for an unresolved character. */
    FontGlyphCandidate *secondGlyph; /*!< Optional companion glyph returned by glyph lookup. */
    u32 scaleFixed16;                /*!< Glyph scale in unsigned 16.16 fixed point. */
    u32 color;                       /*!< Per-character colour in packed ARGB format. */
} PreparedFontGlyph;

/** Text buffers, fixed-point precision, and prepared-line layout limits. */
enum {
    STYLED_TEXT_BUFFER_LENGTH = 128,   /*!< Code units in the temporary formatting buffer. */
    STYLED_TEXT_FLUSH_THRESHOLD = 121, /*!< Prepared count triggering a flush after a command. */
    STYLED_TEXT_FIXED_SHIFT = 16,      /*!< Fractional bits in a prepared glyph scale. */
    STYLED_TEXT_MISSING_ADVANCE = 6,   /*!< Base width in pixels for a missing glyph. */
    STYLED_TEXT_MISSING_HEIGHT_DIVISOR = 4, /*!< Height divisor for missing-glyph width. */
    STYLED_TEXT_JUSTIFY_WORD_DIVISOR = 4, /*!< Fraction of spare width distributed across spaces. */
    STYLED_TEXT_CURSOR_Y_LIMIT = 255 /*!< Lines at or below this pixel coordinate are discarded. */
};

/** Secondary-colour sentinel disabling two-colour rendering. */
#define STYLED_TEXT_SECONDARY_DISABLED 0x00ff00ffU
/** Mask selecting RGB bytes while discarding packed ARGB alpha. */
#define STYLED_TEXT_RGB_MASK 0x00ffffffU

/**
 * Shared prepared-character storage for the active text line.
 * The element stride is verified; the original array bound has not been recovered.
 * @ghidraAddress USA: 0x8015c950
 */
extern PreparedFontGlyph g_adPreparedFontGlyphs[];
/**
 * Number of prepared characters pending line rendering.
 * @ghidraAddress USA: 0x8015d350
 */
extern u16 g_wPreparedFontGlyphCount;
/**
 * Current horizontal text cursor in pixels.
 * @ghidraAddress USA: 0x80168988
 */
extern s16 g_nFontCursorX;
/**
 * Current vertical text cursor in pixels.
 * @ghidraAddress USA: 0x80168998
 */
extern s16 g_nFontCursorY;
/**
 * Horizontal origin of the text region in pixels.
 * @ghidraAddress USA: 0x801755aa
 */
extern s16 g_nFontRegionX;
/**
 * Vertical origin of the text region in pixels.
 * @ghidraAddress USA: 0x801755b8
 */
extern s16 g_nFontRegionY;
/**
 * Width of the text region in pixels, used for wrapping and alignment.
 * @ghidraAddress USA: 0x801755a8
 */
extern s16 g_nFontRegionWidth;
/**
 * Height of the text region in pixels, used for vertical clipping.
 * @ghidraAddress USA: 0x8017138c
 */
extern s16 g_nFontRegionHeight;
/**
 * Text layout flags; bit zero enables wrapping and bits one and two select alignment.
 * @ghidraAddress USA: 0x80175f38
 */
extern u8 g_bFontLayoutFlags;

/**
 * Render a prepared line with the current layout, clipping, shadow, and batching settings.
 *
 * Advances cursor X after drawing and clears the prepared count.
 * Clipped lines clear the count without advancing the cursor.
 * Width measurement excludes final character spacing, but cursor advancement includes it.
 * Missing glyphs use six pixels plus one quarter of the font height. Justification distributes
 * a quarter of spare width across missing glyphs, then spreads the remainder across all records.
 * Right and justified layout finish at region X plus region width. A rejected deferred glyph
 * is drawn immediately; a companion glyph has its own deferred/immediate fallback.
 * Width measurement interprets the prepared count as signed, then drawing uses its unsigned value.
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @param[in] glyphs Prepared records; at least the current count must be readable.
 * @param[in] justify Nonzero permits full justification when alignment flags request it.
 * @ghidraAddress USA: 0x80063820
 */
void RenderPreparedTextLine(Gfx **displayList, PreparedFontGlyph *glyphs, s32 justify);
/**
 * Emit wrapped lines and compact records remaining on the current line.
 * Wrapping requires FONT_LAYOUT_WRAP. Prefer the last missing-glyph record as a word break,
 * discarding that record; when its prefix occupies less than half the region width, choose
 * the longest fitting character prefix instead. Emitted prefixes permit justified alignment.
 * A word prefix can exceed the region width; only character fallback searches for a fit.
 * Reset cursor X to the region origin and advance Y by line spacing, capped above at 255.
 * Width excludes trailing character spacing. The prepared count describes the unrendered suffix
 * on return. A line already fitting the region is retained without rendering.
 * @param displayList Writable display-list cursor forwarded to the prepared-line renderer.
 * @param glyphs Writable records for the complete current count; compaction may overlap.
 * @pre Count is at most 32767 and indexes readable records. Region width is positive and each
 * individual record fits. The renderer clears the emitted count. Font state and rendering
 * storage are initialised. Integer width arithmetic and coordinate additions are representable.
 * A single record wider than the region can cause the original loop to make no progress.
 * @ghidraAddress USA: 0x80063e78
 */
void WrapPreparedTextLine(Gfx **displayList, PreparedFontGlyph *glyphs);
/**
 * Resolve a 16-bit string into a prepared line with wrapping and explicit line breaks.
 *
 * Newline and carriage return render the line and reset cursor X to the region origin.
 * Carriage return permits justified alignment. Line breaks advance cursor Y, capped at 255.
 * @param[in,out] displayList Writable display-list cursor with sufficient command storage.
 * @param[in,out] glyphs Writable prepared records with sufficient space for added characters.
 * @param[in] text Zero-terminated 16-bit character string.
 * @ghidraAddress USA: 0x800642a4
 */
void AppendWideTextToLayout(Gfx **displayList, PreparedFontGlyph *glyphs, const u16 *text);

#endif
