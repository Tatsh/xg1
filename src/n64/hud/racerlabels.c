#include "n64/hud/racerlabels.h"

#include "n64/graphics/raceviewportcamera.h"
#include "n64/race/raceconfiguration.h"
#include "n64/text/font.h"

void RenderProjectedRacerLabels(s32 cameraIndex) {
    f32 matrix[4][4];
    f32 point[3];
    f32 forward[3];
    f32 toEye[3];
    RaceViewportCameraCandidate *camera = &g_adRaceViewportCameras[cameraIndex];
    RacerPhysicsStateCandidate *racer;
    s32 index;
    s32 opacity;

    if (g_sLiveGameSave.selectedRaceMode == RACE_CONFIGURATION_SOLO_SCORE) {
        return;
    }
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    UnpackRspFixedMatrixToFloat((const u32 *)&camera->projectedView[g_nViewportMatrixBank], matrix);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    SetFontBatchingEnabled(0);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szProjectedLabelSetupFormat,
                              FONT_ALIGN_CENTER,
                              PROJECTED_LABEL_FONT_HEIGHT,
                              PROJECTED_LABEL_COLOR);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++,
                     PROJECTED_LABEL_RENDER_MODE(1),
                     PROJECTED_LABEL_RENDER_MODE(2));
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
    for (index = 0; index < g_nCollisionRacerLimit; index++) {
        racer = &g_adRacerPhysicsStates[index];
        if (racer->finishState || index == camera->racer->soundRacerIndex) {
            continue;
        }
        point[0] =
            (f32)((f64)racer->position[0] + (f64)racer->upVector[0] * PROJECTED_LABEL_HEIGHT -
                  (f64)camera->view.eyePosition[0]);
        point[1] =
            (f32)((f64)racer->position[1] + (f64)racer->upVector[1] * PROJECTED_LABEL_HEIGHT -
                  (f64)camera->view.eyePosition[1]);
        point[2] =
            (f32)((f64)racer->position[2] + (f64)racer->upVector[2] * PROJECTED_LABEL_HEIGHT -
                  (f64)camera->view.eyePosition[2]);
        toEye[0] = -point[0];
        toEye[1] = -point[1];
        toEye[2] = -point[2];
        if ((f64)DotProduct3(toEye, forward) >= 0.0) {
            camera->racerLabelInView[index] = 0;
            camera->racerLabelNear[index] = 0;
            continue;
        }
        ProjectPointWithGuardedHomogeneousDivide(matrix, point, point);
        if (point[0] <= PROJECTED_LABEL_CLIP_MINIMUM || point[0] >= PROJECTED_LABEL_CLIP_MAXIMUM ||
            point[1] <= PROJECTED_LABEL_CLIP_MINIMUM || point[1] >= PROJECTED_LABEL_CLIP_MAXIMUM ||
            point[2] <= 0.0f || point[2] >= PROJECTED_LABEL_CLIP_MAXIMUM) {
            goto hideLabel;
        }
        if (g_nFinishDetectionDisabled) {
            camera->racerLabelInView[index] = (f64)point[2] < PROJECTED_LABEL_UNRESTRICTED_DEPTH;
            camera->racerLabelNear[index] = (f64)point[2] < PROJECTED_LABEL_UNRESTRICTED_DEPTH;
        } else {
            camera->racerLabelInView[index] = (f64)point[2] < PROJECTED_LABEL_VISIBLE_DEPTH;
            if (g_sLiveGameSave.projectedRacerLabelMode) {
                camera->racerLabelNear[index] = (f64)point[2] < PROJECTED_LABEL_NEAR_DEPTH;
            } else {
                camera->racerLabelNear[index] = 0;
            }
        }
        point[0] = g_adRaceViewportRectangles[cameraIndex].projectionOffset[0] +
                   point[0] * g_adRaceViewportRectangles[cameraIndex].projectionScale[0];
        point[1] = g_adRaceViewportRectangles[cameraIndex].projectionOffset[1] -
                   point[1] * g_adRaceViewportRectangles[cameraIndex].projectionScale[1];
        if (!(point[0] >= g_adRaceViewportRectangles[cameraIndex].left -
                              PROJECTED_LABEL_HORIZONTAL_MARGIN &&
              point[0] < g_adRaceViewportRectangles[cameraIndex].left +
                             g_adRaceViewportRectangles[cameraIndex].width +
                             PROJECTED_LABEL_HORIZONTAL_MARGIN &&
              point[1] >=
                  g_adRaceViewportRectangles[cameraIndex].top - PROJECTED_LABEL_VERTICAL_MARGIN &&
              point[1] < g_adRaceViewportRectangles[cameraIndex].top +
                             g_adRaceViewportRectangles[cameraIndex].height +
                             PROJECTED_LABEL_VERTICAL_MARGIN)) {
            goto hideLabel;
        }
        if (camera->racerLabelOpacity[index] == 0) {
            continue;
        }
        opacity = camera->racerLabelOpacity[index] *
                  (PROJECTED_LABEL_MAXIMUM_OPACITY - racer->transparency) /
                  PROJECTED_LABEL_MAXIMUM_OPACITY;
        if (opacity > 0) {
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimDepth(
                g_pGraphicsCommandWriteCursor++,
                (u32)(PROJECTED_LABEL_MAX(
                          PROJECTED_LABEL_MIN(point[2], PROJECTED_LABEL_CLIP_MAXIMUM), 0.0f) *
                      PROJECTED_LABEL_DEPTH_SCALE),
                0);
            if (g_sLiveGameSave.projectedRacerLabelMode == PROJECTED_LABEL_POSITION_MODE) {
                RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                          g_szProjectedLabelPositionFormat,
                                          opacity,
                                          (s32)point[0],
                                          (s32)point[1],
                                          PROJECTED_LABEL_TEXT_REGION_SIZE,
                                          PROJECTED_LABEL_TEXT_REGION_SIZE,
                                          racer->trackProbe.racePosition);
            } else {
                RenderFormattedStyledText(
                    &g_pGraphicsCommandWriteCursor,
                    g_szProjectedLabelNameFormat,
                    opacity,
                    (s32)point[0],
                    (s32)point[1],
                    PROJECTED_LABEL_TEXT_REGION_SIZE,
                    PROJECTED_LABEL_TEXT_REGION_SIZE,
                    g_sLiveGameSave.activeEntrantProfiles[index]->identity.name);
            }
        }
        continue;
    hideLabel:
        camera->racerLabelInView[index] = 0;
        camera->racerLabelNear[index] = 0;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
