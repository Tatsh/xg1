#include "n64/hud/racehud.h"

#include "n64/hud/fullracehud.h"

enum { HUD_WIDTH = 320, HUD_HEIGHT = 240 };

static __inline__ void DrawHudDivider(s32 left, s32 top, s32 right, s32 bottom) {
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++, HUD_DIVIDER_BLACK_RGBA16);
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++, left, top, right, bottom);
}

static __inline__ void FinishGridHud(void) {
    g_pSceneMatrixBuffer = g_pSceneMatrixBufferBase;
    g_nSceneMatrixCount = g_nSavedSceneMatrixCount;
    DrawRaceStartCountdown(HUD_WIDTH / 2, HUD_HEIGHT / 2);
}

void RenderRaceHudForViewportLayout(void) {
    s32 racerIndex;

    g_dwRaceHudRenderFrameCounter++;
    for (racerIndex = 0; racerIndex < g_nCollisionRacerLimit; racerIndex++) {
        RacerPhysicsStateCandidate *racer = &g_adRacerPhysicsStates[racerIndex];
        f32 *position = racer->chassisEndpoints[1];
        InterpolateTrackAmbientColorAtPosition(
            &racer->lighting, position[0], position[1], position[2], racer);
        SelectStrongestLocalPointLights(&racer->lighting, position[0], position[1], position[2]);
    }
    switch (g_nSplitScreenLayout) {
    case RACE_VIEWPORT_SINGLE:
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 1.0f, 0, 60.0f, 0);
        } else {
            RenderRaceSceneViewport(0, 1.0f, 0, 40.0f, 0);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        RenderFullViewportRaceHud(&g_adRacerPhysicsStates[0],
                                  &g_adRaceViewportRectangles[0],
                                  &g_adRaceViewportCameras[0],
                                  1.0f);
        DrawRaceStartCountdown(HUD_WIDTH / 2, HUD_HEIGHT / 2);
        break;
    case RACE_VIEWPORT_TWO_HORIZONTAL: {
        f32 wideScale;
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudWideUpperSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 1.0f, 0, 60.0f, 1);
        } else {
            RenderRaceSceneViewport(0, 1.0f, 0, 40.0f, 1);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        wideScale = g_flHudWideSplitScale;
        RenderWideSplitRaceHud(&g_adRacerPhysicsStates[0],
                               &g_adRaceViewportRectangles[0],
                               &g_adRaceViewportCameras[0],
                               wideScale,
                               -2);
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudWideLowerSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(1, wideScale, 1, 60.0f, 1);
        } else {
            RenderRaceSceneViewport(1, wideScale, 1, 40.0f, 1);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        RenderWideSplitRaceHud(&g_adRacerPhysicsStates[1],
                               &g_adRaceViewportRectangles[1],
                               &g_adRaceViewportCameras[1],
                               1.0f,
                               -12);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        DrawHudDivider(0, HUD_HEIGHT / 2 - 1, HUD_WIDTH, HUD_HEIGHT / 2);
        DrawRaceStartCountdown(HUD_WIDTH / 2, HUD_HEIGHT / 2);
        break;
    }
    case RACE_VIEWPORT_TWO_VERTICAL: {
        f32 tallScale;
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudTallLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 1.0f, 0, 60.0f, 2);
        } else {
            RenderRaceSceneViewport(0, 1.0f, 0, 40.0f, 2);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        tallScale = g_flHudTallSplitScale;
        RenderTallSplitRaceHud(&g_adRacerPhysicsStates[0],
                               &g_adRaceViewportRectangles[0],
                               &g_adRaceViewportCameras[0],
                               tallScale,
                               -10);
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudTallRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(1, tallScale, 1, 60.0f, 2);
        } else {
            RenderRaceSceneViewport(1, tallScale, 1, 40.0f, 2);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            RenderTallSplitRaceHud(&g_adRacerPhysicsStates[1],
                                   &g_adRaceViewportRectangles[1],
                                   &g_adRaceViewportCameras[1],
                                   1.0f,
                                   -26);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        DrawHudDivider(HUD_WIDTH / 2 - 1, 0, HUD_WIDTH / 2, HUD_HEIGHT);
        DrawRaceStartCountdown(HUD_WIDTH / 2, HUD_HEIGHT / 2);
        break;
    }
    case RACE_VIEWPORT_FOUR:
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudUpperLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 0.6f, 0, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(0, 0.6f, 0, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[0],
                                       &g_adRaceViewportRectangles[0],
                                       &g_adRaceViewportCameras[0],
                                       0.5f,
                                       0,
                                       0);
        }
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudUpperRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(1, 0.6f, 1, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(1, 0.6f, 1, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[1],
                                       &g_adRaceViewportRectangles[1],
                                       &g_adRaceViewportCameras[1],
                                       0.5f,
                                       -20,
                                       0);
        }
        g_pSceneMatrixBuffer = g_pExtraViewportMatrixBuffer;
        g_nSavedSceneMatrixCount = g_nSceneMatrixCount;
        g_nSceneMatrixCount = 0;
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudLowerLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(2, 0.6f, 2, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(2, 0.6f, 2, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[2],
                                       &g_adRaceViewportRectangles[2],
                                       &g_adRaceViewportCameras[2],
                                       0.5f,
                                       0,
                                       -12);
        }
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudLowerRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(3, 0.6f, 3, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(3, 0.6f, 3, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[3],
                                       &g_adRaceViewportRectangles[3],
                                       &g_adRaceViewportCameras[3],
                                       0.5f,
                                       -20,
                                       -12);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        DrawFourViewportDividers();
        FinishGridHud();
        break;
    case RACE_VIEWPORT_THREE_QUADRANTS:
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudUpperLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 0.6f, 0, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(0, 0.6f, 0, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[0],
                                       &g_adRaceViewportRectangles[0],
                                       &g_adRaceViewportCameras[0],
                                       0.5f,
                                       0,
                                       0);
        }
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudUpperRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(1, 0.6f, 1, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(1, 0.6f, 1, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[1],
                                       &g_adRaceViewportRectangles[1],
                                       &g_adRaceViewportCameras[1],
                                       0.5f,
                                       -20,
                                       0);
        }
        g_pSceneMatrixBuffer = g_pExtraViewportMatrixBuffer;
        g_nSavedSceneMatrixCount = g_nSceneMatrixCount;
        g_nSceneMatrixCount = 0;
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudLowerLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(2, 0.6f, 2, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(2, 0.6f, 2, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[2],
                                       &g_adRaceViewportRectangles[2],
                                       &g_adRaceViewportCameras[2],
                                       0.5f,
                                       0,
                                       -12);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        MaskUnusedLowerRightViewport();
        FinishGridHud();
        break;
    case RACE_VIEWPORT_THREE_TOP_WIDE:
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudWideUpperSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 1.0f, 0, 60.0f, 1);
        } else {
            RenderRaceSceneViewport(0, 1.0f, 0, 40.0f, 1);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            RenderWideSplitRaceHud(&g_adRacerPhysicsStates[0],
                                   &g_adRaceViewportRectangles[0],
                                   &g_adRaceViewportCameras[0],
                                   1.0f,
                                   -2);
        }
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudLowerLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(1, 0.6f, 1, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(1, 0.6f, 1, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[1],
                                       &g_adRaceViewportRectangles[1],
                                       &g_adRaceViewportCameras[1],
                                       0.5f,
                                       0,
                                       -12);
        }
        g_pSceneMatrixBuffer = g_pExtraViewportMatrixBuffer;
        g_nSavedSceneMatrixCount = g_nSceneMatrixCount;
        g_nSceneMatrixCount = 0;
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudLowerRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(2, 0.6f, 2, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(2, 0.6f, 2, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[2],
                                       &g_adRaceViewportRectangles[2],
                                       &g_adRaceViewportCameras[2],
                                       0.5f,
                                       -20,
                                       -12);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        DrawHorizontalSplitAndLowerDivider();
        FinishGridHud();
        break;
    case RACE_VIEWPORT_THREE_LEFT_TALL:
        g_nHudViewportIndex = 0;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudTallLeftSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(0, 1.0f, 0, 60.0f, 2);
        } else {
            RenderRaceSceneViewport(0, 1.0f, 0, 40.0f, 2);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        RenderTallSplitRaceHud(&g_adRacerPhysicsStates[0],
                               &g_adRaceViewportRectangles[0],
                               &g_adRaceViewportCameras[0],
                               1.0f,
                               -10);
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudUpperRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(1, 0.6f, 1, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(1, 0.6f, 1, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[1],
                                       &g_adRaceViewportRectangles[1],
                                       &g_adRaceViewportCameras[1],
                                       0.5f,
                                       -20,
                                       0);
        }
        g_pSceneMatrixBuffer = g_pExtraViewportMatrixBuffer;
        g_nSavedSceneMatrixCount = g_nSceneMatrixCount;
        g_nSceneMatrixCount = 0;
        g_nHudViewportIndex++;
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudLowerRightSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        if (!g_nFinishDetectionDisabled) {
            RenderRaceSceneViewport(2, 0.6f, 2, 55.0f, 3);
        } else {
            RenderRaceSceneViewport(2, 0.6f, 2, 40.0f, 3);
        }
        gSPViewport(g_pGraphicsCommandWriteCursor++, &g_sRaceHudFullViewport);
        if (g_sPhysicsRaceConfiguration.mode != 12) {
            DrawTextRaceHudAndOverlays(&g_adRacerPhysicsStates[2],
                                       &g_adRaceViewportRectangles[2],
                                       &g_adRaceViewportCameras[2],
                                       0.5f,
                                       -20,
                                       -12);
        }
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adHudFullViewportSetup);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        DrawVerticalSplitAndRightDivider();
        FinishGridHud();
        break;
    }
    if (g_nPauseTransitionOpacity > 0) {
        DrawFadingRaceStatusPanel(160, 120, 1, g_sPhysicsRaceConfiguration.mode == 1);
    }
    for (racerIndex = 0; racerIndex < 4; racerIndex++) {
        g_adRacerPhysicsStates[racerIndex].lighting.frameParity ^= 1;
    }
}
