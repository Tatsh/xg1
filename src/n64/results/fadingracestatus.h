#ifndef XG1_N64_FADINGRACESTATUS_H
#define XG1_N64_FADINGRACESTATUS_H
#include "n64/frontend/pausemenu.h"
#include "n64/results/resultsinit.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/runtime/raceworker.h"
#include "n64/text/font.h"

enum {
    PAUSE_PANEL_MAX_ALPHA = 255,
    PAUSE_PANEL_BACKGROUND_GRAY = 64,
    PAUSE_PANEL_WHITE = 255,
    PAUSE_PANEL_FONT_SCALE = 16,
    PAUSE_PANEL_TEXT_REGION_WIDTH = 2,
    PAUSE_PANEL_TEXT_REGION_HEIGHT = 2,
    PAUSE_PANEL_EXPANDED_OFFSET = 10,
    PAUSE_PANEL_TEXT_X_OFFSET = 1,
    PAUSE_PANEL_TITLE_OFFSET = -28,
    PAUSE_PANEL_FIRST_ROW_OFFSET = 6,
    PAUSE_PANEL_SECOND_ROW_OFFSET = 30,
    PAUSE_PANEL_THIRD_ROW_OFFSET = 54,
    PAUSE_PANEL_CONFIRM_FIRST_OFFSET = 16,
    PAUSE_PANEL_CONFIRM_SECOND_OFFSET = 40,
    PAUSE_PANEL_TEXT_BASE = 169,
    PAUSE_PANEL_TEXT_RED_BASE = 170,
    PAUSE_PANEL_TEXT_SHADOW = 0xc0c0c0,
    PAUSE_PANEL_LEFT = 80,
    PAUSE_PANEL_RIGHT = 240,
    PAUSE_PANEL_TOP = 76,
    PAUSE_PANEL_BOTTOM = 164,
    PAUSE_PANEL_EXPANDED_TOP = 66,
    PAUSE_PANEL_EXPANDED_BOTTOM = 174,
    PAUSE_PANEL_DIVIDER = 100,
    PAUSE_PANEL_EXPANDED_DIVIDER = 90
};
#define PAUSE_PANEL_MIN(a, b) ((a) <= (b) ? (a) : (b))
#define PAUSE_PANEL_MAX(a, b) ((a) >= (b) ? (a) : (b))
#define PAUSE_PANEL_CLAMP(a) PAUSE_PANEL_MAX(0, PAUSE_PANEL_MIN(a, PAUSE_PANEL_MAX_ALPHA))
#define PAUSE_PANEL_ABS(a) ((a) < 0 ? -(a) : (a))
#define PAUSE_PANEL_TRIANGLE(a)                                                                    \
    (PAUSE_PANEL_MAX_ALPHA - PAUSE_PANEL_ABS((a) - PAUSE_PANEL_MAX_ALPHA))
#define PAUSE_PANEL_COLOR(a)                                                                       \
    (((a) / 3 + PAUSE_PANEL_TEXT_BASE) | (((a) / 3 + PAUSE_PANEL_TEXT_BASE) << 8) |                \
     ((PAUSE_PANEL_TEXT_RED_BASE - (a) * 2 / 3) << 16) | 0xff000000U)
#define PAUSE_PANEL_RECT(left, top, right, bottom)                                                 \
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,                                           \
                        (left) << G_TEXTURE_IMAGE_FRAC,                                            \
                        (top) << G_TEXTURE_IMAGE_FRAC,                                             \
                        (right) << G_TEXTURE_IMAGE_FRAC,                                           \
                        (bottom) << G_TEXTURE_IMAGE_FRAC,                                          \
                        G_TX_RENDERTILE,                                                           \
                        0,                                                                         \
                        0,                                                                         \
                        0,                                                                         \
                        0)
#endif
