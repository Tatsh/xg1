#include "n64/pak/pakdialogframe.h"

#include "n64/frontend/menuquad.h"
#include "n64/pak/controllerpak.h"
#include "n64/runtime/graphicsmemory.h"

enum {
    PAK_FRAME_SECOND_BUTTON = 1,
    PAK_FRAME_THIRD_BUTTON = 2,
    PAK_FRAME_LEFT = 53,
    PAK_FRAME_TOP = 50,
    PAK_FRAME_WIDTH = 213,
    PAK_FRAME_COMPACT_HEIGHT = 112,
    PAK_FRAME_STANDARD_HEIGHT = 142,
    PAK_FRAME_EXPANDED_HEIGHT = 157,
    PAK_FRAME_INNER_BORDER = 1,
    PAK_FRAME_OUTER_BORDER = 2,
    PAK_FRAME_ALPHA_SHIFT = 24,
    PAK_FRAME_ALPHA_DIVISOR = 2,
    PAK_FRAME_TOP_LEFT_RGB = 0x101010,
    PAK_FRAME_TOP_RIGHT_RGB = 0x505050,
    PAK_FRAME_BOTTOM_RIGHT_RGB = 0x909090,
    PAK_FRAME_BOTTOM_LEFT_RGB = 0x606060,
    PAK_FRAME_WHITE_RGB = 0xffffff
};

#define PAK_FRAME_HEIGHT                                                                           \
    ((g_adPakDialogButtonDescriptors[PAK_FRAME_THIRD_BUTTON].flags & MENU_ENTRY_HIDDEN) ?          \
         ((g_adPakDialogButtonDescriptors[PAK_FRAME_SECOND_BUTTON].flags & MENU_ENTRY_HIDDEN) ?    \
              PAK_FRAME_COMPACT_HEIGHT :                                                           \
              PAK_FRAME_STANDARD_HEIGHT) :                                                         \
         PAK_FRAME_EXPANDED_HEIGHT)
#define PAK_FRAME_COLOR(alpha, rgb) (((u32)(alpha) << PAK_FRAME_ALPHA_SHIFT) | (rgb))
#define PAK_FRAME_OUTER_BOTTOM                                                                     \
    ((g_adPakDialogButtonDescriptors[PAK_FRAME_THIRD_BUTTON].flags & MENU_ENTRY_HIDDEN) ?          \
         ((g_adPakDialogButtonDescriptors[PAK_FRAME_SECOND_BUTTON].flags & MENU_ENTRY_HIDDEN) ==   \
                  0 ?                                                                              \
              PAK_FRAME_TOP + PAK_FRAME_STANDARD_HEIGHT :                                          \
              PAK_FRAME_TOP + PAK_FRAME_COMPACT_HEIGHT) :                                          \
         PAK_FRAME_TOP + PAK_FRAME_EXPANDED_HEIGHT)

void DrawControllerPakDialogFrame(s32 alpha) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT,
                            PAK_FRAME_TOP,
                            PAK_FRAME_WIDTH,
                            PAK_FRAME_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_TOP_LEFT_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_TOP_RIGHT_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_BOTTOM_RIGHT_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_BOTTOM_LEFT_RGB));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT,
                            PAK_FRAME_TOP,
                            PAK_FRAME_WIDTH,
                            PAK_FRAME_INNER_BORDER,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT,
                            PAK_FRAME_TOP + PAK_FRAME_HEIGHT - PAK_FRAME_INNER_BORDER,
                            PAK_FRAME_WIDTH,
                            PAK_FRAME_INNER_BORDER,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT,
                            PAK_FRAME_TOP + PAK_FRAME_INNER_BORDER,
                            PAK_FRAME_INNER_BORDER,
                            PAK_FRAME_HEIGHT - PAK_FRAME_OUTER_BORDER,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT + PAK_FRAME_WIDTH - PAK_FRAME_INNER_BORDER,
                            PAK_FRAME_TOP + PAK_FRAME_INNER_BORDER,
                            PAK_FRAME_INNER_BORDER,
                            PAK_FRAME_HEIGHT - PAK_FRAME_OUTER_BORDER,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB),
                            PAK_FRAME_COLOR(alpha, PAK_FRAME_WHITE_RGB));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT - PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_TOP - PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_WIDTH + 2 * PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_OUTER_BORDER,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT - PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_OUTER_BOTTOM,
                            PAK_FRAME_WIDTH + 2 * PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_OUTER_BORDER,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT - PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_TOP,
                            PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0));
    QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                            PAK_FRAME_LEFT + PAK_FRAME_WIDTH,
                            PAK_FRAME_TOP,
                            PAK_FRAME_OUTER_BORDER,
                            PAK_FRAME_HEIGHT,
                            0,
                            0,
                            0,
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0),
                            PAK_FRAME_COLOR(alpha / PAK_FRAME_ALPHA_DIVISOR, 0));
    FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
}
