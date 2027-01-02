#ifndef XG1_N64_MODECATEGORY_H
#define XG1_N64_MODECATEGORY_H

/**
 * @file
 * Decorative sprites and the gradient panel renderer of the race-mode categories.
 */

#include "gu.h"
#include "n64/frontend/menuentry.h"
#include "n64/frontend/menuquad.h"
#include "n64/frontend/racemodeselection.h"
#include "n64/graphics/sprite.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

/** Complete decorative-sprite record with a thirty-two-byte N64 stride.
 * A negative sprite index terminates a list. Negative age disables a drawable record.
 * Motion, scale, and opacity remain allocated and are reused when a record is activated.
 */
typedef struct {
    s32 spriteIndex; /*!< Resource sprite index, or a negative list terminator. */
    s32 age;         /*!< Update count since activation; negative means inactive. */
    f32 x;           /*!< Horizontal panel-relative translation in pixels. */
    f32 y;           /*!< Vertical panel-relative translation in pixels. */
    f32 velocityX;   /*!< Horizontal pixels per update, quantised towards zero in eighths. */
    f32 velocityY;   /*!< Vertical pixels per update, quantised towards zero in eighths. */
    f32 scale;       /*!< Uniform sprite scale selected on activation. */
    s32 opacity;     /*!< Fade multiplier, combined with panel opacity by the renderer. */
} ModeCategoryDecoration;

/** Category counts and panel rendering dimensions, fades, and graphics parameters. */
enum {
    MODE_CATEGORY_COUNT = 4,       /*!< Entries in the category decoration-pointer table. */
    MODE_PANEL_FULL_OPACITY = 255, /*!< Full eight-bit panel opacity. */
    MODE_PANEL_BACKGROUND_FADE_START = 128, /*!< Background appears strictly above this opacity. */
    MODE_PANEL_SPRITE_CLIP_THRESHOLD = 192, /*!< Expanded-category clipping starts above this. */
    MODE_PANEL_TEXT_FADE_START = 127, /*!< Panel opacity subtracted before text fade scaling. */
    MODE_PANEL_MIN_TEXT_OPACITY = 9,  /*!< Minimum computed opacity for drawing panel text. */
    MODE_PANEL_QUARTER_PIXEL_MASK = 0xfffc,  /*!< Clear subpixel bits and upper coordinate bits. */
    MODE_PANEL_WIDTH = 352,                  /*!< Unscaled panel width in pixels. */
    MODE_PANEL_HEIGHT = 288,                 /*!< Unscaled panel height in pixels. */
    MODE_PANEL_SHADOW_OFFSET = 4,            /*!< Shadow displacement in quarter pixels. */
    MODE_PANEL_SHADOW_EXTENT = 8,            /*!< Outer shadow displacement in quarter pixels. */
    MODE_PANEL_SPRITE_SCALE = 0x10000,       /*!< Unit unsigned 16.16 sprite-renderer scale. */
    MODE_PANEL_TEXT_BASE_BRIGHTNESS = 191,   /*!< Text green/blue base before highlighting. */
    MODE_PANEL_TEXT_BASE_RED = 192,          /*!< Text red base before highlight subtraction. */
    MODE_PANEL_TEXT_SINGLE_LINE_Y = 3,       /*!< Single-line text baseline in pixels. */
    MODE_PANEL_TEXT_MULTILINE_Y = -6,        /*!< Multiline text baseline in pixels. */
    MODE_PANEL_TEXT_REGION_WIDTH = 1,        /*!< Styled-text region width argument. */
    MODE_PANEL_TEXT_REGION_HEIGHT = 32,      /*!< Styled-text region height argument. */
    MODE_PANEL_TEXT_HEIGHT = 14,             /*!< Font pixel height. */
    MODE_PANEL_TEXT_LINE_SPACING = 16,       /*!< Multiline baseline spacing in pixels. */
    MODE_PANEL_BORDER_THICKNESS = 4,         /*!< Border thickness in quarter pixels. */
    MODE_PANEL_SCREEN_WIDTH = 320,           /*!< Restored scissor width in pixels. */
    MODE_PANEL_SCREEN_HEIGHT = 240,          /*!< Restored scissor height in pixels. */
    MODE_PANEL_SPRITE_BASE_BRIGHTNESS = 170, /*!< Sprite RGB base before highlighting. */
    MODE_PANEL_SHADOW_OPACITY_DIVISOR = 512, /*!< Divisor of panel/highlight opacity product. */
    MODE_PANEL_BORDER_BLUE_NUMERATOR = 7,    /*!< Border blue fraction numerator. */
    MODE_PANEL_BORDER_BLUE_DIVISOR = 8,      /*!< Border blue fraction denominator. */
    MODE_PANEL_ANIMATING = 8 /*!< Entry flag suppressing the panel shadow during animation. */
};

/** Convert signed 16.16 panel coordinates to floating-point pixels. */
#define MODE_PANEL_FIXED_TO_FLOAT (1.0 / 65536.0)
/** Quarter pixels per whole screen pixel. */
#define MODE_PANEL_SUBPIXELS 4.0f
/** Top-left background RGB. */
#define MODE_PANEL_GRADIENT_TOP_LEFT 0x202020U
/** Top-right background RGB. */
#define MODE_PANEL_GRADIENT_TOP_RIGHT 0x606060U
/** Bottom-right background RGB. */
#define MODE_PANEL_GRADIENT_BOTTOM_RIGHT 0xc0c0c0U
/** Bottom-left background RGB. */
#define MODE_PANEL_GRADIENT_BOTTOM_LEFT 0x404040U

/** Four sentinel-terminated writable decoration lists with one, two, three, and three sprites.
 * Every list has a readable negative sprite-index terminator after its drawable records.
 * @ghidraAddress USA: 0x8010caa4
 */
extern ModeCategoryDecoration *g_apModeCategoryDecorations[MODE_CATEGORY_COUNT];
/** Loaded sprite-resource handle shared by category decorations.
 * @ghidraAddress USA: 0x8017a9c0
 */
extern u16 g_wRaceModeSelectionItemSpriteHandle;
/** Draw a category background, active decorative sprites, text, and selection border.
 * @param panel Readable panel with valid fixed-point coordinates, scale, and fade fields.
 * @param category Decoration-list index zero through three.
 * @pre Graphics command and matrix storage, sprite resources, localisation, and text services
 * are initialised. Decoration lists have readable sentinels. Panel text identifiers are valid
 * whenever positive. The caller supplies sufficient command and matrix capacity.
 * @ghidraAddress USA: 0x800de0c0
 */
void RenderModeCategoryPanel(MenuEntry *panel, s32 category);

#endif
