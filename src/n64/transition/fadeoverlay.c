#include "n64/frontend/menu.h"
#include "n64/frontend/menufade.h"
#include "n64/libultra/include/gbi.h"
#include "n64/transition/diagonalbarwipe.h"
#include "n64/transition/hingedstripwipe.h"
#include "n64/transition/menutransition.h"
#include "n64/transition/scatterwipe.h"
#include "n64/transition/transitionpattern.h"

#define XG1_MENU_SCREEN_PRESENT_DEFINITION extern __inline__
#include "n64/frontend/menuscreenpresent.c"
#undef XG1_MENU_SCREEN_PRESENT_DEFINITION

#define XG1_MENU_SCREEN_CLOSE_DEFINITION extern __inline__
#include "n64/frontend/menuscreenclose.c"
#undef XG1_MENU_SCREEN_CLOSE_DEFINITION

enum {
    FULL_SCREEN_OVERLAY_WIDTH = 320,
    FULL_SCREEN_OVERLAY_HEIGHT = 240,
    FULL_SCREEN_OVERLAY_COORD_SHIFT = 2
};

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

void BeginFrontendScreenTransition(MenuScreenDescriptor *descriptor) {
    s32 index, selected, executing, currentOrFirst;
    u32 count;
    MenuScreenDescriptor *screen;
    s32 openingStyle, openingStep, closingStyle, closingStep;
    u32 color;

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

    executing = g_nExecutingFrontendScreenLayerIndex;
    currentOrFirst = executing < 0 ? 0 : executing;
    count = g_nMenuScreenCount;

    g_nFrontendTransitionOpeningStyle = openingStyle;
    g_nFrontendTransitionOpeningStep = openingStep;
    g_nFrontendTransitionClosingStyle = closingStyle;
    g_nFrontendTransitionClosingStep = closingStep;
    g_dwFrontendTransitionColor = color;

    index = 0;
    while (1) {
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
                goto compare;
            }
        }
        screen = g_adFrontendScreenLayers[selected].descriptor;
    compare:
        if (screen == descriptor) {
            break;
        }
        index++;
    }
    InsertMenuScreen(
        (MenuScreenDescriptor *)g_apfnFrontendTransitionCallbacks, index, MENU_FADE_FOCUS);
}

void RequestMenuScreenTransition(MenuScreenDescriptor *targetScreen,
                                 MenuScreenDescriptor *insertionScreen) {
    if (IsMenuScreenPresent(g_apfnFrontendTransitionCallbacks)) {
        RequestMenuScreenClose(g_apfnFrontendTransitionCallbacks);
    }

    g_pFrontendTransitionTargetScreen = targetScreen;
    g_pFrontendTransitionScreenFactory = 0;
    BeginFrontendScreenTransition(insertionScreen);
}

void TransitionUsingFrontendScreenFactory(FrontendTransitionScreenFactory factory,
                                          MenuScreenDescriptor *insertionScreen) {
    if (IsMenuScreenPresent(g_apfnFrontendTransitionCallbacks)) {
        RequestMenuScreenClose(g_apfnFrontendTransitionCallbacks);
    }

    g_pFrontendTransitionScreenFactory = factory;
    g_pFrontendTransitionTargetScreen = 0;
    BeginFrontendScreenTransition(insertionScreen);
}

void SetMenuTransitionParameters(
    s32 openingStyle, s32 openingStep, s32 closingStyle, s32 closingStep, u32 color) {
    g_nNextFrontendTransitionOpeningStyle = openingStyle;
    g_nNextFrontendTransitionOpeningStep = openingStep;
    g_nNextFrontendTransitionClosingStyle = closingStyle;
    g_nNextFrontendTransitionClosingStep = closingStep;
    g_dwNextFrontendTransitionColor = color;
}

void DrawFullScreenColorOverlay(s32 alpha, s32 red, s32 green, s32 blue) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (alpha < MENU_TRANSITION_COMPONENT_MAX) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    } else {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    }
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, red, green, blue, alpha);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_NONE);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_DISABLE);
    gSPTextureRectangle(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        (FULL_SCREEN_OVERLAY_WIDTH - 1) << FULL_SCREEN_OVERLAY_COORD_SHIFT,
                        (FULL_SCREEN_OVERLAY_HEIGHT - 1) << FULL_SCREEN_OVERLAY_COORD_SHIFT,
                        0,
                        0,
                        0,
                        0,
                        0);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetTexturePersp(g_pGraphicsCommandWriteCursor++, G_TP_PERSP);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
}

void DrawDiagonalRotatingBarWipe(
    s32 progress, s32 red, s32 green, s32 blue, s32 positiveYaw, s32 reverse) {
    Mtx rotation;
    Mtx diagonal;
    Mtx offset;
    Mtx center;
    Mtx *transform;
    s32 strip;
    f32 phase;
    f32 pitch;
    f32 length;
    f32 position;
    u32 leftColor;
    u32 rightColor;
    u32 blendedColor;
    u32 redChannel;

    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    length = __builtin_sqrtf(BAR_WIPE_DIAGONAL_SQUARED);
    for (strip = 0; strip < BAR_WIPE_STRIP_COUNT; strip++) {
        phase = BAR_WIPE_MAX(
            BAR_WIPE_MIN(BAR_WIPE_PHASE(progress, strip, reverse), BAR_WIPE_PHASE_FULL), 0.0f);
        pitch = (BAR_WIPE_PHASE_FULL - phase) * BAR_WIPE_DEGREES_PER_PHASE;
        if (phase > 0.0f) {
            leftColor = red | (green << 8) | (blue << 16) | ((u32)phase << 24);
            redChannel = BAR_WIPE_COLOR(red * phase * BAR_WIPE_COLOR_RECIPROCAL +
                                        (BAR_WIPE_COLOR_MAX - red) * (BAR_WIPE_PHASE_FULL - phase) *
                                            BAR_WIPE_COLOR_RECIPROCAL);
            blendedColor = redChannel | (BAR_WIPE_COLOR(green * phase * BAR_WIPE_COLOR_RECIPROCAL +
                                                        (BAR_WIPE_COLOR_MAX - green) *
                                                            (BAR_WIPE_PHASE_FULL - phase) *
                                                            BAR_WIPE_COLOR_RECIPROCAL)
                                         << 8);
            rightColor =
                blendedColor |
                (BAR_WIPE_COLOR(blue * phase * BAR_WIPE_COLOR_RECIPROCAL +
                                (BAR_WIPE_COLOR_MAX - blue) * (BAR_WIPE_PHASE_FULL - phase) *
                                    BAR_WIPE_COLOR_RECIPROCAL)
                 << 16) |
                ((u32)phase << 24);
            transform = &g_pMenuGraphicsFrame->matrices[g_pMenuGraphicsFrame->matrixCount++];
            guRotateRPY((u32 *)&rotation, 0.0f, pitch, 0.0f);
            position = strip * BAR_WIPE_STRIP_FRACTION;
            guTranslate(&offset, position * length - length * BAR_WIPE_HALF_EXTENT, 0.0f, 0.0f);
            guRotateRPY((u32 *)&diagonal,
                        0.0f,
                        0.0f,
                        positiveYaw ? BAR_WIPE_POSITIVE_YAW : BAR_WIPE_NEGATIVE_YAW);
            guTranslate(&center, BAR_WIPE_CENTER_X, BAR_WIPE_CENTER_Y, 0.0f);
            guMtxCatL((u32 *)&rotation, (u32 *)&offset, (u32 *)transform);
            guMtxCatL((u32 *)transform, (u32 *)&diagonal, (u32 *)transform);
            guMtxCatL((u32 *)transform, (u32 *)&center, (u32 *)transform);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      transform,
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            QueueMenuTexturedQuadXY(
                &g_pGraphicsCommandWriteCursor,
                (s16)(-(length * BAR_WIPE_STRIP_FRACTION) * BAR_WIPE_HALF_EXTENT),
                (s16)(-length * BAR_WIPE_HALF_EXTENT),
                (s16)(length * BAR_WIPE_STRIP_FRACTION),
                (s16)length,
                0,
                0,
                0,
                leftColor,
                rightColor,
                rightColor,
                leftColor);
            FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
        }
    }
}
