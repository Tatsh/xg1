#ifndef XG1_N64_PLAYLISTENTRY_H
#define XG1_N64_PLAYLISTENTRY_H

/**
 * @file
 * Constants, text, and render mode of the titles drawn over scene playlist entries.
 */

#include "n64/graphics/sprite.h"
#include "n64/resource/resource.h"
#include "n64/scene/lensflare.h"
#include "n64/scene/playlistoverlay.h"
#include "n64/scene/playlistrender.h"
#include "n64/transition/framebuffertransition.h"

/** Fog range, title entries and timing, text layout, colours, and lens flare limits. */
enum {
    PLAYLIST_ENTRY_FOG_NEAR = 950,         /*!< Near fog position of every entry. */
    PLAYLIST_ENTRY_FOG_FAR = 1000,         /*!< Far fog position of every entry. */
    PLAYLIST_ENTRY_FIRST_TITLE = 0,        /*!< Animation record drawing the first title. */
    PLAYLIST_ENTRY_SECOND_TITLE = 6,       /*!< Animation record drawing the second title. */
    PLAYLIST_ENTRY_FIRST_TITLE_DELAY = 90, /*!< Animation frame at which the first title starts. */
    PLAYLIST_ENTRY_SECOND_TITLE_DELAY = 138, /*!< Animation frame at which the second starts. */
    PLAYLIST_ENTRY_TITLE_FADE_RATE = 12,     /*!< Trademark alpha gained per frame. */
    PLAYLIST_ENTRY_SPRITE_FADE_RATE = 8,     /*!< Sprite alpha gained per frame. */
    PLAYLIST_ENTRY_GLYPH_FADE_SHIFT = 4, /*!< Glyph alpha is its delayed frame count times 16. */
    PLAYLIST_ENTRY_SECOND_GLYPH_DELAY_NUMERATOR = 2,   /*!< Numerator of the delay per glyph. */
    PLAYLIST_ENTRY_SECOND_GLYPH_DELAY_DENOMINATOR = 3, /*!< Divisor of the delay per glyph. */
    PLAYLIST_ENTRY_TITLE_FONT_HEIGHT = 13,             /*!< Font height of both titles. */
    PLAYLIST_ENTRY_FIRST_CHARACTER_SPACING = 1,        /*!< Character spacing of the first title. */
    PLAYLIST_ENTRY_SECOND_CHARACTER_SPACING = 3,  /*!< Character spacing of the second title. */
    PLAYLIST_ENTRY_TITLE_DEPTH = 0x3fff,          /*!< Primitive depth of titles and the sprite. */
    PLAYLIST_ENTRY_FIRST_TITLE_Y = 156,           /*!< Screen Y of the first title. */
    PLAYLIST_ENTRY_SECOND_TITLE_Y = 148,          /*!< Screen Y of the second title. */
    PLAYLIST_ENTRY_WHITE = 255,                   /*!< Maximum alpha and channel value. */
    PLAYLIST_ENTRY_FOREGROUND_RGB = 0x808080,     /*!< Title and trademark RGB. */
    PLAYLIST_ENTRY_SHADOW_RGB = 0x404040,         /*!< Title shadow RGB. */
    PLAYLIST_ENTRY_TM_FONT_HEIGHT = 5,            /*!< Font height of the trademark text. */
    PLAYLIST_ENTRY_TM_X = 228,                    /*!< Screen X of the trademark text. */
    PLAYLIST_ENTRY_TM_Y = 104,                    /*!< Screen Y of the trademark text. */
    PLAYLIST_ENTRY_LENS_FLARE_KIND = 42,          /*!< Slot kind bound to a lens flare source. */
    PLAYLIST_ENTRY_FLARE_PROGRESS_LIMIT = 0xdfff, /*!< Last transition progress drawing flares. */
    PLAYLIST_ENTRY_SPRITE_X = 0x480,              /*!< Sprite X coordinate of the second title. */
    PLAYLIST_ENTRY_SPRITE_Y = 0x120,              /*!< Sprite Y coordinate of the second title. */
    PLAYLIST_ENTRY_SPRITE_SCALE = 0x10000         /*!< Unit sprite scale in 16.16 units. */
};

/**
 * Greater of two values.
 * @param a First value, evaluated again when it is the result.
 * @param b Second value, evaluated again when it is the result.
 */
#define PLAYLIST_ENTRY_MAX(a, b) ((a) > (b) ? (a) : (b))
/**
 * Lesser of two values.
 * @param a First value, evaluated again when it is the result.
 * @param b Second value, evaluated again when it is the result.
 */
#define PLAYLIST_ENTRY_MIN(a, b) ((a) < (b) ? (a) : (b))
/** Depth-compared translucent render mode of the titles and the sprite. */
#define PLAYLIST_ENTRY_TRANSLUCENT_RENDER_MODE                                                     \
    (Z_CMP | IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL |                                         \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA) |                                      \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/**
 * Styled-text format of the trademark, taking height, colour, alpha, position, and text.
 * @ghidraAddress USA: 0x8009df5c
 */
extern const char g_szPlaylistTrademarkFormat[6];
/**
 * Trademark text drawn beside the first title.
 * @ghidraAddress USA: 0x8009df64
 */
extern const char g_szPlaylistTrademarkText[3];
/**
 * Styled-text format selecting the title height, spacing, colour, and shadow.
 * @ghidraAddress USA: 0x8009df68
 */
extern const char g_szPlaylistTitleStyleFormat[5];
/**
 * Styled-text format of one title glyph, taking alpha, position, and the glyph.
 * @ghidraAddress USA: 0x8009df70
 */
extern const char g_szPlaylistTitleGlyphFormat[4];
/**
 * Zero-terminated 16-bit glyph string of the first title.
 * @ghidraAddress USA: 0x8010b854
 */
extern u16 g_awPlaylistFirstTitle[14];
/**
 * Zero-terminated 16-bit glyph string of the second title.
 * @ghidraAddress USA: 0x8010b870
 */
extern u16 g_awPlaylistSecondTitle[20];

#endif
