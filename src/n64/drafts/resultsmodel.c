#include "resultsmodel.h"

#include "postraceresults.h"

const char g_szResultsColorFormat[] = "C";

/**
 * @stub
 * @ghidraAddress USA: 0x800eb970
 */
void RenderRotatingResultsModelPreview(void) {
    Mtx view;
    Mtx projection;
    Mtx center;
    Mtx rotation;
    Mtx placement;
    Mtx reflection;
    u16 perspectiveNormalization;
    MenuGraphicsFrame *pool;
    Mtx *modelTransform;
    Mtx *viewProjection;
    Mtx *frontOrigin;
    Mtx *rearOrigin;
    LookAt *lookAt;

    pool = g_pMenuGraphicsFrame;
    modelTransform = &pool->matrices[pool->matrixCount++];
    viewProjection = &pool->matrices[pool->matrixCount++];
    frontOrigin = &pool->matrices[pool->matrixCount++];
    rearOrigin = &pool->matrices[pool->matrixCount++];
    lookAt = &g_adViewportReflections[g_nViewportReflectionCount++][g_nViewportMatrixBank];
    guPerspective((u32 *)&projection,
                  &perspectiveNormalization,
                  PREVIEW_FIELD_OF_VIEW,
                  PREVIEW_ASPECT,
                  RESULTS_MODEL_NEAR_PLANE,
                  RESULTS_MODEL_FAR_PLANE,
                  PREVIEW_PROJECTION_SCALE);
    guLookAt((u32 *)&view,
             PREVIEW_SCREEN_CENTER_X,
             PREVIEW_SCREEN_CENTER_Y,
             PREVIEW_EYE_Z,
             PREVIEW_SCREEN_CENTER_X,
             PREVIEW_SCREEN_CENTER_Y,
             0,
             0,
             PREVIEW_UP_Y,
             0);
    guMtxCatL((u32 *)&view, (u32 *)&projection, (u32 *)viewProjection);
    guTranslate(&center,
                -(g_pPostRaceResultsModel->chassisOrigins[0][0] +
                  g_pPostRaceResultsModel->chassisOrigins[1][0]) *
                    PREVIEW_MIDPOINT_SCALE,
                -(g_pPostRaceResultsModel->chassisOrigins[0][1] +
                  g_pPostRaceResultsModel->chassisOrigins[1][1]) *
                    PREVIEW_MIDPOINT_SCALE,
                -(g_pPostRaceResultsModel->chassisOrigins[0][2] +
                  g_pPostRaceResultsModel->chassisOrigins[1][2]) *
                    PREVIEW_MIDPOINT_SCALE);
    guRotateRPY((u32 *)&rotation,
                PREVIEW_HALF_TURN,
                (f32)((f32)(g_nPostRaceResultsTick % RESULTS_MODEL_ROTATION_PERIOD) *
                      RESULTS_MODEL_ROTATION_STEP),
                0);
    guPosition((u32 *)&placement,
               0,
               0,
               0,
               RESULTS_MODEL_INITIAL_SCALE - g_nPostRaceResultCount * RESULTS_MODEL_SCALE_PER_RACER,
               PREVIEW_SCREEN_CENTER_X + (g_pPostRaceResultsModel->chassisOrigins[0][0] +
                                          g_pPostRaceResultsModel->chassisOrigins[1][0]) *
                                             PREVIEW_MIDPOINT_SCALE,
               (f32)(g_nPostRaceResultCount * RESULTS_MODEL_ROW_OFFSET + RESULTS_MODEL_CENTER_Y) +
                   (g_pPostRaceResultsModel->chassisOrigins[0][1] +
                    g_pPostRaceResultsModel->chassisOrigins[1][1]) *
                       PREVIEW_MIDPOINT_SCALE,
               0);
    guMtxCatL((u32 *)&center, (u32 *)&rotation, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&placement, (u32 *)modelTransform);
    guTranslate(frontOrigin,
                g_pPostRaceResultsModel->chassisOrigins[0][0],
                g_pPostRaceResultsModel->chassisOrigins[0][1],
                g_pPostRaceResultsModel->chassisOrigins[0][2]);
    guTranslate(rearOrigin,
                g_pPostRaceResultsModel->chassisOrigins[1][0],
                g_pPostRaceResultsModel->chassisOrigins[1][1],
                g_pPostRaceResultsModel->chassisOrigins[1][2]);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              viewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPPerspNormalize(g_pGraphicsCommandWriteCursor++, perspectiveNormalization);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_SCALE,
               PREVIEW_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, RESULTS_MODEL_OPAQUE_RENDER_MODE, 0);
    gDPSetCombineMode(
        g_pGraphicsCommandWriteCursor++, RESULTS_MODEL_CC_TEXTURE, VIEWPORT_CC_COLOR_PASS);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_BASE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_SHADE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              modelTransform,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPNumLights(g_pGraphicsCommandWriteCursor++, 1);
    gSPLight(g_pGraphicsCommandWriteCursor++, &g_sResultsModelLights.l[0], 1);
    gSPLight(g_pGraphicsCommandWriteCursor++, &g_sResultsModelLights.a, 2);
    if (g_dwSavedRuntimeFeatureFlags & RESULTS_MODEL_ROLLER_CHEAT) {
        Mtx *rollerTransform;

        pool = g_pMenuGraphicsFrame;
        rollerTransform = &pool->matrices[pool->matrixCount++];
        guPosition(
            (u32 *)rollerTransform,
            (f32)((f32)(g_nPostRaceResultsTick % RESULTS_ROLLER_ROLL_PERIOD) *
                  RESULTS_ROLLER_ROLL_STEP),
            (f32)((f32)(g_nPostRaceResultsTick % RESULTS_ROLLER_PITCH_PERIOD) *
                  RESULTS_ROLLER_PITCH_STEP),
            (f32)((f32)(g_nPostRaceResultsTick % RESULTS_ROLLER_YAW_PERIOD) *
                  RESULTS_ROLLER_YAW_STEP),
            (RESULTS_MODEL_INITIAL_SCALE - g_nPostRaceResultCount * RESULTS_MODEL_SCALE_PER_RACER) *
                RESULTS_ROLLER_SCALE,
            PREVIEW_SCREEN_CENTER_X,
            (f32)(g_nPostRaceResultCount * RESULTS_MODEL_ROW_OFFSET + RESULTS_ROLLER_CENTER_Y),
            0);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  rollerTransform,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, RESULTS_MODEL_ROLLER_RENDER_MODE, 0);
        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adViewportRotatingModel);
    } else {
        guLookAtReflect(
            &reflection,
            lookAt,
            PREVIEW_SCREEN_CENTER_X,
            PREVIEW_SCREEN_CENTER_Y,
            PREVIEW_EYE_Z,
            PREVIEW_SCREEN_CENTER_X,
            (f32)(g_nPostRaceResultCount * RESULTS_MODEL_ROW_OFFSET + RESULTS_MODEL_CENTER_Y),
            0,
            0,
            PREVIEW_UP_Y,
            0);
        gSPLookAt(g_pGraphicsCommandWriteCursor++, lookAt);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, RESULTS_MODEL_DEPTH_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, VIEWPORT_CC_DEPTH_PASS, VIEWPORT_CC_COLOR_PASS);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       g_pPostRaceResultsModel->secondaryChassisDisplayList);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       g_pPostRaceResultsModel->frontChassisDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       g_pPostRaceResultsModel->rearHighDetailDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_CLOAK_COLOR_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, VIEWPORT_CC_CLOAK_COLOR, VIEWPORT_CC_COLOR_PASS);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        g_nPostRaceResultsTick <= RESULTS_MODEL_MAXIMUM_ALPHA ?
                            g_nPostRaceResultsTick :
                            RESULTS_MODEL_MAXIMUM_ALPHA);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       g_pPostRaceResultsModel->secondaryChassisDisplayList);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       g_pPostRaceResultsModel->frontChassisDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++,
                       g_pPostRaceResultsModel->rearHighDetailDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PREVIEW_FULL_TEXTURE_SCALE,
               PREVIEW_FULL_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK | G_FOG | G_LIGHTING);
}
