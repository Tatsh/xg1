#include "n64/drafts/diagonalbarwipe.h"
#include "n64/drafts/hingedstripwipe.h"
#include "n64/drafts/menufade.h"
#include "n64/drafts/scatterwipe.h"
#include "n64/drafts/transitionpattern.h"
#include "n64/menutransition.h"

void RenderMenuScreenFadeOverlay(void) {
    u32 color = g_dwFrontendTransitionColor;
    s32 progress;
    s32 style;
    s32 green = color >> 8;
    s32 blue = color >> 16;

    if ((g_nFrontendTransitionPhase == MENU_FADE_OUT && g_nFrontendTransitionOpeningStep) ||
        (g_nFrontendTransitionPhase == MENU_FADE_IN && g_nFrontendTransitionClosingStep)) {
        progress = g_nFrontendTransitionOpacity;
        if (progress < 0) {
            progress = 0;
        } else if (progress > MENU_FADE_OPAQUE) {
            progress = MENU_FADE_OPAQUE;
        }
        style = g_nFrontendTransitionPhase ? g_nFrontendTransitionClosingStyle :
                                             g_nFrontendTransitionOpeningStyle;
        switch (style) {
        case TRANSITION_RIGHT_TO_LEFT:
            DrawDiagonalRotatingBarWipe(progress,
                                        color & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        1,
                                        0);
            break;
        case TRANSITION_TOP_TO_BOTTOM:
            DrawDiagonalRotatingBarWipe(progress,
                                        color & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        0,
                                        0);
            break;
        case TRANSITION_BOTTOM_TO_TOP:
            DrawDiagonalRotatingBarWipe(progress,
                                        color & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        0,
                                        1);
            break;
        case TRANSITION_VERTICAL_STRIPS:
            DrawDiagonalRotatingBarWipe(progress,
                                        color & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        1,
                                        1);
            break;
        case TRANSITION_DISSOLVE:
            DrawAlternatingHingedStripWipe(progress,
                                           color & MENU_FADE_COLOR_CHANNEL_MASK,
                                           green & MENU_FADE_COLOR_CHANNEL_MASK,
                                           blue & MENU_FADE_COLOR_CHANNEL_MASK);
            break;
        case TRANSITION_DIAGONAL_CORNERS:
            DrawScatteredTileScreenWipe(progress,
                                        color & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK);
            break;
        case TRANSITION_LEFT_TO_RIGHT:
        default:
            DrawFullScreenColorOverlay(progress,
                                       color & MENU_FADE_COLOR_CHANNEL_MASK,
                                       green & MENU_FADE_COLOR_CHANNEL_MASK,
                                       blue & MENU_FADE_COLOR_CHANNEL_MASK);
            break;
        }
    } else if (g_nFrontendTransitionPhase == MENU_FADE_LOAD) {
        DrawFullScreenColorOverlay(MENU_FADE_OPAQUE,
                                   color & MENU_FADE_COLOR_CHANNEL_MASK,
                                   green & MENU_FADE_COLOR_CHANNEL_MASK,
                                   blue & MENU_FADE_COLOR_CHANNEL_MASK);
    }
}
