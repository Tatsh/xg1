#ifndef XG1_N64_PLAYLISTENTRY_H
#define XG1_N64_PLAYLISTENTRY_H

#include "n64/graphics/sprite.h"
#include "n64/resource/resource.h"
#include "n64/scene/lensflare.h"
#include "n64/scene/playlistoverlay.h"
#include "n64/scene/playlistrender.h"
#include "n64/transition/framebuffertransition.h"

enum {
    PLAYLIST_ENTRY_FOG_NEAR = 950,
    PLAYLIST_ENTRY_FOG_FAR = 1000,
    PLAYLIST_ENTRY_FIRST_TITLE = 0,
    PLAYLIST_ENTRY_SECOND_TITLE = 6,
    PLAYLIST_ENTRY_FIRST_TITLE_DELAY = 90,
    PLAYLIST_ENTRY_SECOND_TITLE_DELAY = 138,
    PLAYLIST_ENTRY_TITLE_FADE_RATE = 12,
    PLAYLIST_ENTRY_SPRITE_FADE_RATE = 8,
    PLAYLIST_ENTRY_GLYPH_FADE_SHIFT = 4,
    PLAYLIST_ENTRY_SECOND_GLYPH_DELAY_NUMERATOR = 2,
    PLAYLIST_ENTRY_SECOND_GLYPH_DELAY_DENOMINATOR = 3,
    PLAYLIST_ENTRY_TITLE_FONT_HEIGHT = 13,
    PLAYLIST_ENTRY_FIRST_CHARACTER_SPACING = 1,
    PLAYLIST_ENTRY_SECOND_CHARACTER_SPACING = 3,
    PLAYLIST_ENTRY_TITLE_DEPTH = 0x3fff,
    PLAYLIST_ENTRY_FIRST_TITLE_Y = 156,
    PLAYLIST_ENTRY_SECOND_TITLE_Y = 148,
    PLAYLIST_ENTRY_WHITE = 255,
    PLAYLIST_ENTRY_FOREGROUND_RGB = 0x808080,
    PLAYLIST_ENTRY_SHADOW_RGB = 0x404040,
    PLAYLIST_ENTRY_TM_FONT_HEIGHT = 5,
    PLAYLIST_ENTRY_TM_X = 228,
    PLAYLIST_ENTRY_TM_Y = 104,
    PLAYLIST_ENTRY_LENS_FLARE_KIND = 42,
    PLAYLIST_ENTRY_FLARE_PROGRESS_LIMIT = 0xdfff,
    PLAYLIST_ENTRY_SPRITE_X = 0x480,
    PLAYLIST_ENTRY_SPRITE_Y = 0x120,
    PLAYLIST_ENTRY_SPRITE_SCALE = 0x10000
};

#define PLAYLIST_ENTRY_MAX(a, b) ((a) > (b) ? (a) : (b))
#define PLAYLIST_ENTRY_MIN(a, b) ((a) < (b) ? (a) : (b))
#define PLAYLIST_ENTRY_TRANSLUCENT_RENDER_MODE                                                     \
    (Z_CMP | IM_RD | CVG_DST_FULL | ZMODE_XLU | FORCE_BL |                                         \
     GBL_c1(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA) |                                      \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/** @ghidraAddress USA: 0x8009df5c */
extern const char g_szPlaylistTrademarkFormat[6];
/** @ghidraAddress USA: 0x8009df64 */
extern const char g_szPlaylistTrademarkText[3];
/** @ghidraAddress USA: 0x8009df68 */
extern const char g_szPlaylistTitleStyleFormat[5];
/** @ghidraAddress USA: 0x8009df70 */
extern const char g_szPlaylistTitleGlyphFormat[4];
/** @ghidraAddress USA: 0x8010b854 */
extern u16 g_awPlaylistFirstTitle[14];
/** @ghidraAddress USA: 0x8010b870 */
extern u16 g_awPlaylistSecondTitle[20];

#endif
