#include "n64/drafts/diagonalbarwipe.h"
#include "n64/drafts/hingedstripwipe.h"
#include "n64/drafts/menufade.h"
#include "n64/drafts/scatterwipe.h"
#include "n64/menutransition.h"
#include "n64/transitionpattern.h"

void RenderMenuScreenFadeOverlay(void) {
    u32 packedColor = g_dwFrontendTransitionColor;
    s32 progress;
    s32 style;
    u32 green = packedColor >> 8;
    u32 blue = packedColor >> 16;
    u32 red = packedColor;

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
        case TRANSITION_TOP_TO_BOTTOM:
            DrawDiagonalRotatingBarWipe(progress,
                                        red & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        0,
                                        0);
            break;
        case TRANSITION_BOTTOM_TO_TOP:
            DrawDiagonalRotatingBarWipe(progress,
                                        red & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        0,
                                        1);
            break;
        case TRANSITION_RIGHT_TO_LEFT:
            DrawDiagonalRotatingBarWipe(progress,
                                        red & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        1,
                                        0);
            break;
        case TRANSITION_VERTICAL_STRIPS:
            DrawDiagonalRotatingBarWipe(progress,
                                        red & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK,
                                        1,
                                        1);
            break;
        case TRANSITION_DISSOLVE:
            DrawAlternatingHingedStripWipe(progress,
                                           red & MENU_FADE_COLOR_CHANNEL_MASK,
                                           green & MENU_FADE_COLOR_CHANNEL_MASK,
                                           blue & MENU_FADE_COLOR_CHANNEL_MASK);
            break;
        case TRANSITION_DIAGONAL_CORNERS:
            DrawScatteredTileScreenWipe(progress,
                                        red & MENU_FADE_COLOR_CHANNEL_MASK,
                                        green & MENU_FADE_COLOR_CHANNEL_MASK,
                                        blue & MENU_FADE_COLOR_CHANNEL_MASK);
            break;
        case TRANSITION_LEFT_TO_RIGHT:
        default:
            DrawFullScreenColorOverlay(progress,
                                       red & MENU_FADE_COLOR_CHANNEL_MASK,
                                       green & MENU_FADE_COLOR_CHANNEL_MASK,
                                       blue & MENU_FADE_COLOR_CHANNEL_MASK);
            break;
        }
    } else if (g_nFrontendTransitionPhase == MENU_FADE_LOAD) {
        DrawFullScreenColorOverlay(MENU_FADE_OPAQUE,
                                   red & MENU_FADE_COLOR_CHANNEL_MASK,
                                   green & MENU_FADE_COLOR_CHANNEL_MASK,
                                   blue & MENU_FADE_COLOR_CHANNEL_MASK);
    }
}
