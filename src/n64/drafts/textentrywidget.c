#include "textentrywidget.h"

s32 HandleTextEntryFieldWidget(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    u16 text[TEXT_FIELD_BUFFER_CAPACITY];
    u8 *string;
    u16 saved;
    s32 amount;
    s32 opacity;
    s32 lowerOpacity;

    string = entries[index].value.textBuffer;
    for (amount = 0; string[amount]; amount++) {
        text[amount] = string[amount];
    }
    text[amount] = 0;
    switch (event) {
    case TEXT_FIELD_EVENT_INITIALIZE:
        entries[index].display.cursorBlinkFrame = 0;
        SetFontFamily(TEXT_FIELD_FONT_FAMILY);
        SetFontPixelHeight(TEXT_FIELD_FONT_HEIGHT);
        g_nTextEntryTextWidth = CalculateFontTextWidth(text);
        if (g_nTextEntryTextWidth >= entries[index].width - TEXT_FIELD_WIDTH_MARGIN) {
            amount =
                g_nTextEntryTextWidth - (entries[index].width / 2 - TEXT_FIELD_SIDE_FADE_WIDTH);
            if (amount > 0) {
                entries[index].transition.textScrollOffset =
                    entries[index].fade.targetTextScrollOffset =
                        amount << TEXT_FIELD_SCROLL_FRACTION_BITS;
            } else {
                entries[index].transition.textScrollOffset =
                    entries[index].fade.targetTextScrollOffset = 0;
            }
        } else {
            entries[index].transition.textScrollOffset =
                entries[index].fade.targetTextScrollOffset = 0;
        }
        break;
    case TEXT_FIELD_EVENT_UPDATE:
        if (entries[index].option.textCursor != entries[index].content.previousTextCursor) {
            entries[index].display.cursorBlinkFrame = 0;
            entries[index].content.previousTextCursor = entries[index].option.textCursor;
        } else {
            entries[index].display.cursorBlinkFrame++;
        }
        amount = (entries[index].fade.targetTextScrollOffset -
                  entries[index].transition.textScrollOffset) /
                 TEXT_FIELD_SCROLL_SMOOTH_DIVISOR;
        if (amount) {
            if (amount < 0) {
                amount -= TEXT_FIELD_SCROLL_PIXEL_STEP;
            } else {
                amount += TEXT_FIELD_SCROLL_PIXEL_STEP;
            }
            entries[index].transition.textScrollOffset += amount;
        } else {
            entries[index].transition.textScrollOffset = entries[index].fade.targetTextScrollOffset;
        }
        break;
    case TEXT_FIELD_EVENT_BACKGROUND:
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        opacity = g_nTextEntryOpacity;
        lowerOpacity = opacity;
        if (g_nTextEntryFullScreenLayout) {
            opacity /= 2;
            lowerOpacity /= 3;
        }
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)entries[index].x,
                                (s16)entries[index].y,
                                (s16)entries[index].width,
                                (s16)entries[index].height,
                                0,
                                0,
                                0,
                                ((u32)opacity << 24) | TEXT_FIELD_GRADIENT_TOP,
                                ((u32)lowerOpacity << 24) | TEXT_FIELD_GRADIENT_TOP,
                                ((u32)opacity << 24) | TEXT_FIELD_GRADIENT_BOTTOM,
                                ((u32)lowerOpacity << 24) | TEXT_FIELD_GRADIENT_BOTTOM);
        if (g_nTextEntryFullScreenLayout) {
            QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                    (s16)(entries[index].x + entries[index].width),
                                    (s16)(entries[index].y + TEXT_FIELD_BORDER_SIZE),
                                    TEXT_FIELD_BORDER_SIZE,
                                    (s16)entries[index].height,
                                    0,
                                    0,
                                    0,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24);
            QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                    (s16)(entries[index].x + TEXT_FIELD_BORDER_SIZE),
                                    (s16)(entries[index].y + entries[index].height),
                                    (s16)entries[index].width,
                                    TEXT_FIELD_BORDER_SIZE,
                                    0,
                                    0,
                                    0,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24,
                                    ((u32)g_nTextEntryOpacity >> 1) << 24);
        }
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        break;
    case TEXT_FIELD_EVENT_TEXT:
        FlushFontGlyphBatch(&g_pGraphicsCommandWriteCursor);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      entries[index].x + TEXT_FIELD_CLIP_LEFT_INSET,
                      0,
                      entries[index].x + entries[index].width - TEXT_FIELD_CLIP_RIGHT_INSET,
                      TEXT_FIELD_SCREEN_HEIGHT);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szTextEntryFieldFormat,
                                  entries[index].x - TEXT_FIELD_SCROLL_PIXELS(entries[index]),
                                  entries[index].y + TEXT_FIELD_TEXT_BASELINE,
                                  1,
                                  1,
                                  TEXT_FIELD_FONT_HEIGHT,
                                  FONT_ALIGN_LEFT,
                                  g_nTextEntryFullScreenLayout ? TEXT_FIELD_FULLSCREEN_COLOR :
                                                                 TEXT_FIELD_WINDOW_COLOR,
                                  g_nTextEntryOpacity,
                                  string);
        saved = text[entries[index].option.textCursor];
        text[entries[index].option.textCursor] = 0;
        g_nTextEntryCursorWidth = CalculateFontTextWidth(text);
        text[entries[index].option.textCursor] = saved;
        if (g_nTextEntryCursorWidth < TEXT_FIELD_MIN_CURSOR_WIDTH) {
            g_nTextEntryCursorWidth = TEXT_FIELD_MIN_CURSOR_WIDTH;
        }
        g_nTextEntryTextWidth = CalculateFontTextWidth(text);
        saved = text[entries[index].option.textCursor + 1];
        text[entries[index].option.textCursor + 1] = 0;
        g_nTextEntryCharacterWidth =
            CalculateFontTextWidth(&text[entries[index].option.textCursor]);
        text[entries[index].option.textCursor + 1] = saved;
        if (g_nTextEntryCharacterWidth <= 0) {
            g_nTextEntryCharacterWidth = TEXT_FIELD_EMPTY_CHARACTER_WIDTH;
        }
        if (g_nTextEntryTextWidth >= entries[index].width - TEXT_FIELD_WIDTH_MARGIN) {
            amount =
                g_nTextEntryCursorWidth - (entries[index].width / 2 - TEXT_FIELD_SIDE_FADE_WIDTH);
            if (amount > 0) {
                if (((entries[index].transition.textScrollOffset >>
                      TEXT_FIELD_SCROLL_FRACTION_BITS) >= amount ?
                         (entries[index].transition.textScrollOffset >>
                          TEXT_FIELD_SCROLL_FRACTION_BITS) -
                             amount :
                         amount - (entries[index].transition.textScrollOffset >>
                                   TEXT_FIELD_SCROLL_FRACTION_BITS)) <
                    TEXT_FIELD_SCROLL_HYSTERESIS) {
                    entries[index].fade.targetTextScrollOffset =
                        entries[index].transition.textScrollOffset;
                } else {
                    entries[index].fade.targetTextScrollOffset = amount
                                                                 << TEXT_FIELD_SCROLL_FRACTION_BITS;
                }
            } else {
                entries[index].fade.targetTextScrollOffset = 0;
            }
        } else {
            entries[index].fade.targetTextScrollOffset = 0;
        }
        FlushFontGlyphBatch(&g_pGraphicsCommandWriteCursor);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      0,
                      0,
                      TEXT_FIELD_SCREEN_WIDTH,
                      TEXT_FIELD_SCREEN_HEIGHT);
        break;
    case TEXT_FIELD_EVENT_CARET:
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
        if ((entries[index].display.cursorBlinkFrame & TEXT_FIELD_BLINK_MASK) <
            TEXT_FIELD_BLINK_VISIBLE_FRAMES) {
            QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                    (s16)(entries[index].x -
                                          TEXT_FIELD_SCROLL_PIXELS(entries[index]) +
                                          g_nTextEntryCursorWidth - TEXT_FIELD_CARET_BORDER),
                                    (s16)(entries[index].y + TEXT_FIELD_CARET_BASELINE),
                                    (s16)(g_nTextEntryCharacterWidth - TEXT_FIELD_CARET_BORDER),
                                    TEXT_FIELD_CARET_HEIGHT,
                                    0,
                                    0,
                                    0,
                                    TEXT_FIELD_CARET_COLOR,
                                    TEXT_FIELD_CARET_COLOR,
                                    TEXT_FIELD_CARET_COLOR,
                                    TEXT_FIELD_CARET_COLOR);
        }
        QueueMenuTexturedQuadXY(&g_pGraphicsCommandWriteCursor,
                                (s16)entries[index].x,
                                (s16)entries[index].y,
                                TEXT_FIELD_SIDE_FADE_WIDTH,
                                (s16)entries[index].height,
                                0,
                                0,
                                0,
                                ((u32)g_nTextEntryOpacity << 24) | TEXT_FIELD_GRADIENT_TOP,
                                TEXT_FIELD_GRADIENT_TOP,
                                TEXT_FIELD_GRADIENT_BOTTOM,
                                ((u32)g_nTextEntryOpacity << 24) | TEXT_FIELD_GRADIENT_BOTTOM);
        QueueMenuTexturedQuadXY(
            &g_pGraphicsCommandWriteCursor,
            (s16)(entries[index].x + entries[index].width - TEXT_FIELD_SIDE_FADE_WIDTH),
            (s16)entries[index].y,
            TEXT_FIELD_SIDE_FADE_WIDTH,
            (s16)entries[index].height,
            0,
            0,
            0,
            TEXT_FIELD_GRADIENT_TOP,
            ((u32)g_nTextEntryOpacity << 24) | TEXT_FIELD_GRADIENT_TOP,
            ((u32)g_nTextEntryOpacity << 24) | TEXT_FIELD_GRADIENT_BOTTOM,
            TEXT_FIELD_GRADIENT_BOTTOM);
        FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        break;
    }
    return 0;
}
