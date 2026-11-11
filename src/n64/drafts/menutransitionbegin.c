#include "n64/drafts/menufade.h"
#include "n64/drafts/transitionpattern.h"

void BeginFrontendScreenTransition(MenuScreenDescriptor *descriptor) {
    s32 index, selected, executing, currentOrFirst;
    u32 count;
    MenuScreenDescriptor *screen;
    MenuScreenLayer *layers;
    s32 openingStyle, openingStep, closingStyle, closingStep;
    u32 color;

    count = g_nMenuScreenCount;
    layers = g_adFrontendScreenLayers;
    executing = g_nExecutingFrontendScreenLayerIndex;
    currentOrFirst = executing >= 0 ? executing : 0;
    openingStyle = g_nNextFrontendTransitionOpeningStyle;
    openingStep = g_nNextFrontendTransitionOpeningStep;
    closingStyle = g_nNextFrontendTransitionClosingStyle;
    closingStep = g_nNextFrontendTransitionClosingStep;
    color = g_dwNextFrontendTransitionColor;

    g_nNextFrontendTransitionOpeningStyle = TRANSITION_DIAGONAL_CORNERS;
    g_nNextFrontendTransitionOpeningStep = MENU_FADE_DEFAULT_STEP;
    g_nNextFrontendTransitionClosingStyle = TRANSITION_TOP_TO_BOTTOM;
    g_nNextFrontendTransitionClosingStep = MENU_FADE_DEFAULT_STEP;
    g_dwNextFrontendTransitionColor = MENU_FADE_DEFAULT_COLOR;

    g_nFrontendTransitionOpeningStyle = openingStyle;
    g_nFrontendTransitionOpeningStep = openingStep;
    g_nFrontendTransitionClosingStyle = closingStyle;
    g_nFrontendTransitionClosingStep = closingStep;
    g_dwFrontendTransitionColor = color;

    for (index = 0;; index++) {
        if ((u32)index >= count) {
            break;
        }
        if (index == MENU_FADE_FIRST) {
            selected = 0;
        } else if (index == MENU_FADE_CURRENT) {
            selected = currentOrFirst;
        } else if (index == MENU_FADE_AFTER_CURRENT) {
            selected = executing >= 0 ? executing + 1 : count;
        } else if (index == MENU_FADE_END) {
            selected = count;
        } else {
            selected = index;
        }
        if (selected < 0) {
            if ((u32)selected >= count) {
                screen = 0;
            } else {
                screen = layers[selected].descriptor;
            }
        } else {
            screen = layers[selected].descriptor;
        }
        if (screen == descriptor) {
            break;
        }
    }
    InsertMenuScreen(
        (MenuScreenDescriptor *)g_apfnFrontendTransitionCallbacks, index, MENU_FADE_FOCUS);
}
