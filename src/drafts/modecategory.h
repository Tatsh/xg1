#ifndef XG1_MODECATEGORY_DRAFT_H
#define XG1_MODECATEGORY_DRAFT_H

#include "font.h"
#include "graphicsmemory.h"
#include "gu.h"
#include "localization.h"
#include "menuentry.h"
#include "menuquad.h"
#include "resource.h"
#include "sprite.h"

typedef struct {
    s32 spriteIndex;
    s32 age;
    f32 x;
    f32 y;
    f32 velocityX;
    f32 velocityY;
    f32 scale;
    s32 opacity;
} ModeCategoryDecoration;

enum {
    MODE_CATEGORY_COUNT = 4,
    MODE_PANEL_FULL_OPACITY = 255,
    MODE_PANEL_BACKGROUND_FADE_START = 128,
    MODE_PANEL_SPRITE_CLIP_THRESHOLD = 192,
    MODE_PANEL_TEXT_FADE_START = 127,
    MODE_PANEL_MIN_TEXT_OPACITY = 9,
    MODE_PANEL_QUARTER_PIXEL_MASK = 0xfffc,
    MODE_PANEL_WIDTH = 352,
    MODE_PANEL_HEIGHT = 288,
    MODE_PANEL_SHADOW_OFFSET = 4,
    MODE_PANEL_SHADOW_EXTENT = 8,
    MODE_PANEL_SPRITE_SCALE = 0x10000,
    MODE_PANEL_TEXT_BASE_BRIGHTNESS = 191,
    MODE_PANEL_TEXT_BASE_RED = 192,
    MODE_PANEL_TEXT_SINGLE_LINE_Y = 3,
    MODE_PANEL_TEXT_MULTILINE_Y = -6,
    MODE_PANEL_TEXT_REGION_WIDTH = 1,
    MODE_PANEL_TEXT_REGION_HEIGHT = 32,
    MODE_PANEL_TEXT_HEIGHT = 14,
    MODE_PANEL_TEXT_LINE_SPACING = 16,
    MODE_PANEL_BORDER_THICKNESS = 4,
    MODE_PANEL_SCREEN_WIDTH = 320,
    MODE_PANEL_SCREEN_HEIGHT = 240,
    MODE_PANEL_SPRITE_BASE_BRIGHTNESS = 170,
    MODE_PANEL_SHADOW_OPACITY_DIVISOR = 512,
    MODE_PANEL_BORDER_BLUE_NUMERATOR = 7,
    MODE_PANEL_BORDER_BLUE_DIVISOR = 8,
    MODE_PANEL_ANIMATING = 8
};

#define MODE_PANEL_FIXED_TO_FLOAT (1.0 / 65536.0)
#define MODE_PANEL_SUBPIXELS 4.0f
#define MODE_PANEL_GRADIENT_TOP_LEFT 0x202020U
#define MODE_PANEL_GRADIENT_TOP_RIGHT 0x606060U
#define MODE_PANEL_GRADIENT_BOTTOM_RIGHT 0xc0c0c0U
#define MODE_PANEL_GRADIENT_BOTTOM_LEFT 0x404040U

/** @ghidraAddress USA: 0x8010caa4 */
extern ModeCategoryDecoration *g_apModeCategoryDecorations[MODE_CATEGORY_COUNT];
/** @ghidraAddress USA: 0x8017a9c0 */
extern u16 g_wRaceModeSelectionItemSpriteHandle;
/** @ghidraAddress USA: 0x8017a9c8 */
extern s32 g_nExpandedModeCategory;

/** @ghidraAddress USA: 0x800de0c0 */
void RenderModeCategoryPanel(MenuEntry *panel, s32 category);

#endif
