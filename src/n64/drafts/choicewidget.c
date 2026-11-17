#include "n64/drafts/choicewidget.h"

s32 HandleMenuCyclingChoiceEvent(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context) {
    u16 *text;
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 opacity;
    s32 quarterHeight;
    u32 color;
    u32 flags;

    (void)context;
    switch ((u32)event) {
    case CHOICE_WIDGET_INITIALIZE:
        entries[index].fade.choiceFade = 0;
        entries[index].transition.pendingChoice = entries[index].value.index;
        break;
    case CHOICE_WIDGET_UPDATE:
        if (entries[index].fade.choiceFade ||
            entries[index].value.index != entries[index].transition.pendingChoice) {
            entries[index].fade.choiceFade += CHOICE_WIDGET_FADE_STEP;
            if (entries[index].fade.choiceFade >= CHOICE_WIDGET_FADE_END) {
                entries[index].fade.choiceFade = 0;
                entries[index].value.index = entries[index].transition.pendingChoice;
            }
        }
        break;
    case CHOICE_WIDGET_TEXT:
        text = ResolveLocalizedMenuText(
            entries[index].content.choiceTextIds[entries[index].value.index]);
        opacity = CHOICE_WIDGET_OPACITY_MAX - entries[index].fade.choiceFade;
        x = entries[index].x;
        y = entries[index].y;
        width = entries[index].width;
        flags = entries[index].flags;
        height = entries[index].height;
        if (flags & MENU_ENTRY_DISABLED) {
            opacity /= CHOICE_WIDGET_DISABLED_DIVISOR;
        }
        color = flags & MENU_ENTRY_SELECTED ? g_dwMenuWidgetSecondaryTextColorRgb :
                                              g_dwMenuWidgetDefaultTextColorRgb;
        quarterHeight = g_nMenuWidgetFontPixelHeight / CHOICE_WIDGET_HEIGHT_DIVISOR;
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            g_szMenuCyclingChoiceTextFormat,
            g_nMenuWidgetFontPixelHeight,
            g_nMenuWidgetFontPixelHeight + quarterHeight,
            flags & CHOICE_WIDGET_LEFT_ALIGNED ? FONT_ALIGN_LEFT : FONT_ALIGN_CENTER,
            color,
            g_nMenuWidgetTextOpacity * opacity / CHOICE_WIDGET_OPACITY_DIVISOR,
            x,
            y + height * CHOICE_WIDGET_BASELINE_NUMERATOR / CHOICE_WIDGET_BASELINE_DIVISOR,
            width,
            height,
            text);
        if (entries[index].fade.choiceFade) {
            text = ResolveLocalizedMenuText(
                entries[index].content.choiceTextIds[entries[index].transition.pendingChoice]);
            opacity = entries[index].fade.choiceFade;
            x = entries[index].x;
            y = entries[index].y;
            width = entries[index].width;
            height = entries[index].height;
            flags = entries[index].flags;
            if (flags & MENU_ENTRY_DISABLED) {
                opacity /= CHOICE_WIDGET_DISABLED_DIVISOR;
            }
            color = flags & MENU_ENTRY_SELECTED ? g_dwMenuWidgetSecondaryTextColorRgb :
                                                  g_dwMenuWidgetDefaultTextColorRgb;
            quarterHeight = g_nMenuWidgetFontPixelHeight / CHOICE_WIDGET_HEIGHT_DIVISOR;
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szMenuCyclingChoiceTextFormat,
                g_nMenuWidgetFontPixelHeight,
                g_nMenuWidgetFontPixelHeight + quarterHeight,
                flags & CHOICE_WIDGET_LEFT_ALIGNED ? FONT_ALIGN_LEFT : FONT_ALIGN_CENTER,
                color,
                g_nMenuWidgetTextOpacity * opacity / CHOICE_WIDGET_OPACITY_DIVISOR,
                x,
                y + height * CHOICE_WIDGET_BASELINE_NUMERATOR / CHOICE_WIDGET_BASELINE_DIVISOR,
                width,
                height,
                text);
        }
        break;
    case CHOICE_WIDGET_INPUT:
        if (buttons & (MENU_STICK_RIGHT | CONT_A | CONT_RIGHT)) {
            if (entries[index].flags & CHOICE_WIDGET_BOUNDED &&
                entries[index].transition.pendingChoice >= entries[index].option.choiceCount - 1 &&
                !(buttons & CONT_A)) {
                break;
            }
            if (entries[index].transition.pendingChoice != (u16)entries[index].value.index ||
                entries[index].fade.choiceFade) {
                return CHOICE_WIDGET_BUSY;
            }
            entries[index].transition.pendingChoice++;
            if (entries[index].transition.pendingChoice >= entries[index].option.choiceCount) {
                entries[index].transition.pendingChoice = 0;
            }
            return CHOICE_WIDGET_CHANGED;
        } else if (buttons & (MENU_STICK_LEFT | CONT_A | CONT_LEFT)) {
            if (entries[index].flags & CHOICE_WIDGET_BOUNDED &&
                !entries[index].transition.pendingChoice) {
                break;
            }
            if (entries[index].transition.pendingChoice != (u16)entries[index].value.index ||
                entries[index].fade.choiceFade) {
                return CHOICE_WIDGET_BUSY;
            }
            entries[index].transition.pendingChoice--;
            if ((s16)entries[index].transition.pendingChoice < 0) {
                entries[index].transition.pendingChoice = entries[index].option.choiceCount - 1;
            }
            return CHOICE_WIDGET_CHANGED;
        }
        break;
    }
    return CHOICE_WIDGET_IDLE;
}
