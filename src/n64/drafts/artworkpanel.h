#ifndef XG1_ARTWORKPANEL_DRAFT_H
#define XG1_ARTWORKPANEL_DRAFT_H

#include "font.h"
#include "graphicsmemory.h"
#include "gu.h"
#include "localization.h"
#include "menuentry.h"
#include "menuquad.h"
#include "resource.h"
#include "sprite.h"

enum {
    ARTWORK_OPACITY_MAX = 255,
    ARTWORK_BACKGROUND_FADE_START = 128,
    ARTWORK_MIN_TEXT_OPACITY = 9,
    ARTWORK_SPRITE_BASE_BRIGHTNESS = 170,
    ARTWORK_TEXT_BASE_BRIGHTNESS = 191,
    ARTWORK_TEXT_BASE_RED = 192,
    ARTWORK_TEXT_Y = 3,
    ARTWORK_TEXT_HEIGHT = 16,
    ARTWORK_TEXT_REGION_SIZE = 1,
    ARTWORK_SHADOW_OFFSET = 4,
    ARTWORK_SHADOW_EXTENT = 8,
    ARTWORK_BORDER_THICKNESS = 4,
    ARTWORK_SHADOW_OPACITY_DIVISOR = 512,
    ARTWORK_BORDER_BLUE_NUMERATOR = 7,
    ARTWORK_BORDER_BLUE_DIVISOR = 8,
    ARTWORK_ANIMATING = 8,
    ARTWORK_SCALE_ONE = 0x10000,
    ARTWORK_MARQUEE_TEXT = 141,
    ARTWORK_MARQUEE_HEIGHT = 5,
    ARTWORK_MARQUEE_FADE_CENTER = 512,
    ARTWORK_MARQUEE_FADE_STEP = 13,
    ARTWORK_MARQUEE_ALPHA_DIVISOR = 65025
};

#define ARTWORK_FIXED_TO_FLOAT (1.0 / 65536.0)
#define ARTWORK_SUBPIXELS 4.0f
#define ARTWORK_GRADIENT_TOP_LEFT 0x202020U
#define ARTWORK_GRADIENT_TOP_RIGHT 0x606060U
#define ARTWORK_GRADIENT_BOTTOM_RIGHT 0xc0c0c0U
#define ARTWORK_GRADIENT_BOTTOM_LEFT 0x404040U

/** @ghidraAddress USA: 0x800e0b3c */
void RenderAnimatedMenuArtworkPanel(MenuEntry *panel,
                                    s32 width,
                                    s32 height,
                                    s32 overlaySprite,
                                    u32 artworkHandle,
                                    u32 overlayHandle,
                                    s32 drawBackground,
                                    s32 drawMarquee,
                                    s32 scrollPosition);

#endif
