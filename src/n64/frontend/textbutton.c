#include "n64/frontend/textbutton.h"

#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

s32 HandleMenuTextButtonEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    u16 *text;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register s32 quarterHeight __asm__("$3");
#else
    s32 quarterHeight;
#endif
    u32 flags;
    s32 opacity;
    u32 color;
    s32 *fontHeight;

    (void)context;
    switch (event) {
    case MENU_ENTRY_EVENT_RECTANGLE_TEXT:
        text = ResolveLocalizedMenuText(entries[index].content.textId);
        x = entries[index].x;
        y = entries[index].y;
        width = entries[index].width;
        height = entries[index].height;
        flags = entries[index].flags;
        opacity = ((flags & MENU_ENTRY_DISABLED) ? 0 : CHOICE_WIDGET_OPACITY_MAX) |
                  MENU_TEXT_BUTTON_DIM_ALPHA;
        color = flags & MENU_ENTRY_SELECTED ? g_dwMenuWidgetSecondaryTextColorRgb :
                                              g_dwMenuWidgetDefaultTextColorRgb;
        fontHeight = &g_nMenuWidgetFontPixelHeight;
        quarterHeight = g_nMenuWidgetFontPixelHeight / CHOICE_WIDGET_HEIGHT_DIVISOR;
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            g_szMenuCyclingChoiceTextFormat,
            *fontHeight,
            *fontHeight + quarterHeight,
            flags & CHOICE_WIDGET_LEFT_ALIGNED ? FONT_ALIGN_LEFT : FONT_ALIGN_CENTER,
            color,
            g_nMenuWidgetTextOpacity * opacity / CHOICE_WIDGET_OPACITY_DIVISOR,
            x,
            y + height * CHOICE_WIDGET_BASELINE_NUMERATOR / CHOICE_WIDGET_BASELINE_DIVISOR,
            width,
            height,
            text);
        break;
    case MENU_ENTRY_EVENT_INPUT:
        if (buttons & (CONT_A | CONT_START)) {
            return 1;
        }
        break;
    }
    return 0;
}
