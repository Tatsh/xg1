#include "n64/drafts/textentrycharacter.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) <= (b) ? (b) : (a))

static __inline__ void OffsetTextEntryKeyPosition(s32 *x, s32 *y, s32 index) {
    f32 amount;

    if (g_nTextEntryFullScreenLayout && !g_nTextEntryDialogState) {
        amount =
            MAX(MIN(TEXT_ENTRY_OPEN_AMOUNT - g_dTextEntryOpenAmount, TEXT_ENTRY_OPEN_AMOUNT), 0);
        amount = amount * amount * TEXT_CHARACTER_OPEN_DISTANCE;
        if (index & TEXT_CHARACTER_AXIS_X_MASK) {
            if (index & TEXT_CHARACTER_REVERSE_MASK) {
                *x += amount;
            } else {
                *x -= amount;
            }
        } else {
            if (index & TEXT_CHARACTER_REVERSE_MASK) {
                *y -= amount;
            } else {
                *y += amount;
            }
        }
    }
}

s32 HandleTextEntryCharacterKey(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    s32 x, y, i, character;

    x = entries[index].x;
    y = entries[index].y;
    switch ((u32)event) {
    case TEXT_CHARACTER_INITIALIZE:
        return 0;
    case TEXT_CHARACTER_RELEASE:
        return 0;
    case TEXT_CHARACTER_UPDATE:
        return 0;
    case TEXT_CHARACTER_BACKGROUND:
        if (!g_nTextEntryFullScreenLayout) {
            return 0;
        }
        OffsetTextEntryKeyPosition(&x, &y, index);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)(x + TEXT_CHARACTER_X_INSET),
                                (s16)(y + TEXT_CHARACTER_BACKGROUND_Y_INSET),
                                (s16)entries[index].width,
                                (s16)entries[index].height,
                                0,
                                0,
                                0,
                                TEXT_CHARACTER_BACKGROUND_TOP_LEFT,
                                TEXT_CHARACTER_BACKGROUND_EDGE,
                                TEXT_CHARACTER_BACKGROUND_BOTTOM_RIGHT,
                                TEXT_CHARACTER_BACKGROUND_EDGE);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        return 0;
    case TEXT_CHARACTER_GLYPH:
        OffsetTextEntryKeyPosition(&x, &y, index);
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            g_szTextEntryCharacterFormat,
            x + TEXT_CHARACTER_X_INSET,
            y + entries[index].height * TEXT_CHARACTER_BASELINE_NUMERATOR /
                    TEXT_CHARACTER_BASELINE_DENOMINATOR,
            entries[index].width,
            TEXT_CHARACTER_TEXT_REGION_HEIGHT,
            entries[index].flags & MENU_ENTRY_SELECTED ? TEXT_CHARACTER_SELECTED_FONT_HEIGHT :
                                                         TEXT_CHARACTER_FONT_HEIGHT,
            FONT_ALIGN_CENTER,
            entries[index].flags & MENU_ENTRY_SELECTED ? TEXT_CHARACTER_SELECTED_COLOR :
                                                         TEXT_CHARACTER_NORMAL_COLOR,
            g_nTextEntryOpacity,
            entries[index].value.index);
        return 0;
    case TEXT_CHARACTER_REPEAT_INPUT:
        if (buttons == CONT_A) {
            character = entries[index].value.index;
            if ((u32)g_nTextEntryLength < g_dwTextEntryMaximumLength) {
                for (i = g_nTextEntryLength; i >= TEXT_ENTRY_CURSOR; i--) {
                    g_szTextEntryBuffer[i + 1] = g_szTextEntryBuffer[i];
                }
                g_szTextEntryBuffer[TEXT_ENTRY_CURSOR] = character;
                g_nTextEntryLength++;
                TEXT_ENTRY_CURSOR++;
            }
            return TEXT_CHARACTER_HANDLED;
        }
        return 0;
    }
    return 0;
}
