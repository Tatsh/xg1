#include "n64/frontend/textentryrender.h"

#include "common/widestring.h"
#include "n64/frontend/menuquad.h"
#include "n64/frontend/textentry.h"
#include "n64/resource/localization.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    TEXT_DIALOG_NUMBER_CAPACITY = 8,
    TEXT_DIALOG_SCREEN_WIDTH = 320,
    TEXT_DIALOG_SCREEN_HEIGHT = 240,
    TEXT_DIALOG_FULL_PROMPT_Y = 32,
    TEXT_DIALOG_FONT_HEIGHT = 16,
    TEXT_DIALOG_FULL_SEPARATOR_Y = 68,
    TEXT_DIALOG_SEPARATOR_HEIGHT = 2,
    TEXT_DIALOG_KEYBOARD_LEFT = 70,
    TEXT_DIALOG_KEYBOARD_TOP = 85,
    TEXT_DIALOG_KEYBOARD_WIDTH = 180,
    TEXT_DIALOG_KEYBOARD_HEIGHT = 100,
    TEXT_DIALOG_BORDER = 1,
    TEXT_DIALOG_SHADOW_OFFSET = 2,
    TEXT_DIALOG_WINDOW_LEFT = 48,
    TEXT_DIALOG_WINDOW_TOP = 48,
    TEXT_DIALOG_WINDOW_WIDTH = 224,
    TEXT_DIALOG_WINDOW_HEIGHT = 160,
    TEXT_DIALOG_WINDOW_PROMPT_Y = 62
};

#define TEXT_DIALOG_WHITE 0x00ffffffU
#define TEXT_DIALOG_SEPARATOR_GRAY 0x00404040U
#define TEXT_DIALOG_FILL_COLOR (((u32)g_nTextEntryOpacity << 24) | TEXT_DIALOG_WHITE)
#define TEXT_DIALOG_BORDER_COLOR ((((u32)g_nTextEntryOpacity >> 1) << 24) | TEXT_DIALOG_WHITE)
#define TEXT_DIALOG_SHADOW_COLOR ((((u32)g_nTextEntryOpacity * 2) / 3) << 24)
#define TEXT_DIALOG_PANEL_TOP_LEFT 0x00a0a0a0U
#define TEXT_DIALOG_PANEL_TOP_RIGHT 0x00555550U
#define TEXT_DIALOG_PANEL_BOTTOM_LEFT 0x00353530U

void RenderTextEntryDialog(void *context) {
    u16 number[TEXT_DIALOG_NUMBER_CAPACITY];
    const u16 *prompt;

    FormatWideSignedInteger(number, g_bTextEntryControllerPort + 1);
    if (g_pTextEntryPromptArgument) {
        prompt =
            SubstituteTwoWideStringArguments(ResolveLocalizedMenuText(g_dwTextEntryPromptTextId),
                                             number,
                                             g_pTextEntryPromptArgument);
    } else {
        prompt = SubstituteOneWideStringArgument(
            ResolveLocalizedMenuText(g_dwTextEntryPromptTextId), number);
    }
    if (g_nTextEntryFullScreenLayout) {
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szTextEntryFullScreenPromptFormat,
                                  FONT_ALIGN_CENTER,
                                  0,
                                  TEXT_DIALOG_FULL_PROMPT_Y,
                                  TEXT_DIALOG_SCREEN_WIDTH,
                                  TEXT_DIALOG_SCREEN_HEIGHT,
                                  TEXT_DIALOG_FONT_HEIGHT,
                                  TEXT_DIALOG_WHITE,
                                  g_nTextEntryOpacity,
                                  prompt);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        QueueMenuTexturedQuadXY(
            &g_pGraphicsCommandWriteCursor,
            0,
            TEXT_DIALOG_FULL_SEPARATOR_Y,
            TEXT_DIALOG_SCREEN_WIDTH,
            TEXT_DIALOG_SEPARATOR_HEIGHT,
            0,
            0,
            0,
            (((u32)g_nTextEntryOpacity >> 3) << 24) | TEXT_DIALOG_SEPARATOR_GRAY,
            TEXT_DIALOG_FILL_COLOR,
            TEXT_DIALOG_FILL_COLOR,
            (((u32)g_nTextEntryOpacity >> 3) << 24) | TEXT_DIALOG_SEPARATOR_GRAY);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_KEYBOARD_LEFT,
                                TEXT_DIALOG_KEYBOARD_TOP,
                                TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_KEYBOARD_HEIGHT + TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_BORDER_COLOR,
                                TEXT_DIALOG_BORDER_COLOR,
                                TEXT_DIALOG_BORDER_COLOR,
                                TEXT_DIALOG_BORDER_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_KEYBOARD_LEFT + TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_KEYBOARD_TOP,
                                TEXT_DIALOG_KEYBOARD_WIDTH,
                                TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_BORDER_COLOR,
                                TEXT_DIALOG_BORDER_COLOR,
                                TEXT_DIALOG_BORDER_COLOR,
                                TEXT_DIALOG_BORDER_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_KEYBOARD_LEFT + TEXT_DIALOG_KEYBOARD_WIDTH +
                                    TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_KEYBOARD_TOP + TEXT_DIALOG_SHADOW_OFFSET,
                                TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_KEYBOARD_HEIGHT,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_SHADOW_COLOR,
                                TEXT_DIALOG_SHADOW_COLOR,
                                TEXT_DIALOG_SHADOW_COLOR,
                                TEXT_DIALOG_SHADOW_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_KEYBOARD_LEFT + TEXT_DIALOG_SHADOW_OFFSET,
                                TEXT_DIALOG_KEYBOARD_TOP + TEXT_DIALOG_KEYBOARD_HEIGHT +
                                    TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_KEYBOARD_WIDTH,
                                TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_SHADOW_COLOR,
                                TEXT_DIALOG_SHADOW_COLOR,
                                TEXT_DIALOG_SHADOW_COLOR,
                                TEXT_DIALOG_SHADOW_COLOR);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
    } else {
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT,
                                TEXT_DIALOG_WINDOW_TOP,
                                TEXT_DIALOG_WINDOW_WIDTH,
                                TEXT_DIALOG_WINDOW_HEIGHT,
                                0,
                                0,
                                0,
                                ((u32)g_nTextEntryOpacity << 24) | TEXT_DIALOG_PANEL_TOP_LEFT,
                                ((u32)g_nTextEntryOpacity << 24) | TEXT_DIALOG_PANEL_TOP_RIGHT,
                                (u32)g_nTextEntryOpacity << 24,
                                ((u32)g_nTextEntryOpacity << 24) | TEXT_DIALOG_PANEL_BOTTOM_LEFT);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT,
                                TEXT_DIALOG_WINDOW_TOP,
                                TEXT_DIALOG_WINDOW_WIDTH,
                                TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT,
                                TEXT_DIALOG_WINDOW_TOP + TEXT_DIALOG_WINDOW_HEIGHT -
                                    TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_WIDTH,
                                TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT,
                                TEXT_DIALOG_WINDOW_TOP + TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_HEIGHT - 2 * TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT + TEXT_DIALOG_WINDOW_WIDTH -
                                    TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_TOP + TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_HEIGHT - 2 * TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR,
                                TEXT_DIALOG_FILL_COLOR);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT,
                                TEXT_DIALOG_WINDOW_TOP - TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_WIDTH,
                                TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT,
                                TEXT_DIALOG_WINDOW_TOP + TEXT_DIALOG_WINDOW_HEIGHT,
                                TEXT_DIALOG_WINDOW_WIDTH,
                                TEXT_DIALOG_BORDER,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT - TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_TOP,
                                TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_HEIGHT,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                TEXT_DIALOG_WINDOW_LEFT + TEXT_DIALOG_WINDOW_WIDTH,
                                TEXT_DIALOG_WINDOW_TOP,
                                TEXT_DIALOG_BORDER,
                                TEXT_DIALOG_WINDOW_HEIGHT,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0,
                                0);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szTextEntryWindowPromptFormat,
                                  TEXT_DIALOG_WINDOW_LEFT,
                                  TEXT_DIALOG_WINDOW_PROMPT_Y,
                                  TEXT_DIALOG_WINDOW_WIDTH,
                                  TEXT_DIALOG_WINDOW_HEIGHT,
                                  TEXT_DIALOG_FONT_HEIGHT,
                                  FONT_ALIGN_CENTER,
                                  TEXT_DIALOG_WHITE,
                                  g_nTextEntryOpacity,
                                  prompt);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    }
    RenderMenuEntryLayers(g_adTextEntryKeyboardEntries, context);
}
