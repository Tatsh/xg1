#include "n64/frontend/choicewidget.h"

s32 HandleMenuCyclingChoiceEvent(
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
    u32 fadeOrFlags;
    s32 opacity;
    u32 color;
    const s32 *fontHeight;
    const u32 *choice;
    u16 *result;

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
        choice = &entries[index].content.choiceTextIds[entries[index].value.index];
        result = ResolveLocalizedMenuText(*choice);
        fadeOrFlags = entries[index].fade.choiceFade;
        {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
            register s32 maximum __asm__("$3") = CHOICE_WIDGET_OPACITY_MAX;
#else
            s32 maximum = CHOICE_WIDGET_OPACITY_MAX;
#endif
            text = result;
            opacity = maximum - fadeOrFlags;
        }
        x = entries[index].x;
        y = entries[index].y;
        width = entries[index].width;
        fadeOrFlags = entries[index].flags;
        height = entries[index].height;
        if (fadeOrFlags & MENU_ENTRY_DISABLED) {
            opacity /= CHOICE_WIDGET_DISABLED_DIVISOR;
        }
        color = fadeOrFlags & MENU_ENTRY_SELECTED ? g_dwMenuWidgetSecondaryTextColorRgb :
                                                    g_dwMenuWidgetDefaultTextColorRgb;
        fontHeight = &g_nMenuWidgetFontPixelHeight;
        quarterHeight = g_nMenuWidgetFontPixelHeight / CHOICE_WIDGET_HEIGHT_DIVISOR;
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            g_szMenuCyclingChoiceTextFormat,
            *fontHeight,
            *fontHeight + quarterHeight,
            fadeOrFlags & CHOICE_WIDGET_LEFT_ALIGNED ? FONT_ALIGN_LEFT : FONT_ALIGN_CENTER,
            color,
            g_nMenuWidgetTextOpacity * opacity / CHOICE_WIDGET_OPACITY_DIVISOR,
            x,
            y + height * CHOICE_WIDGET_BASELINE_NUMERATOR / CHOICE_WIDGET_BASELINE_DIVISOR,
            width,
            height,
            text);
        if (entries[index].fade.choiceFade) {
            choice = &entries[index].content.choiceTextIds[entries[index].transition.pendingChoice];
            result = ResolveLocalizedMenuText(*choice);
            opacity = entries[index].fade.choiceFade;
            text = result;
            x = entries[index].x;
            y = entries[index].y;
            width = entries[index].width;
            height = entries[index].height;
            fadeOrFlags = entries[index].flags;
            if (fadeOrFlags & MENU_ENTRY_DISABLED) {
                opacity /= CHOICE_WIDGET_DISABLED_DIVISOR;
            }
            color = fadeOrFlags & MENU_ENTRY_SELECTED ? g_dwMenuWidgetSecondaryTextColorRgb :
                                                        g_dwMenuWidgetDefaultTextColorRgb;
            fontHeight = &g_nMenuWidgetFontPixelHeight;
            quarterHeight = g_nMenuWidgetFontPixelHeight / CHOICE_WIDGET_HEIGHT_DIVISOR;
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szMenuCyclingChoiceTextFormat,
                *fontHeight,
                *fontHeight + quarterHeight,
                fadeOrFlags & CHOICE_WIDGET_LEFT_ALIGNED ? FONT_ALIGN_LEFT : FONT_ALIGN_CENTER,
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
