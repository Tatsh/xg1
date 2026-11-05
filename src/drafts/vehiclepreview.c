#include "vehiclepreview.h"

#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/*
 * @ghidraAddress USA: 0x800e3b48
 * @stub
 * Exact instruction matching and shared frame layout remain unfinished.
 */
void RenderVehicleSelectionModelPreview(RacerPhysicsModelCandidate *model,
                                        Lights7 *lights,
                                        s32 opacity,
                                        s32 ticks,
                                        f32 roll,
                                        f32 pitch,
                                        f32 yaw,
                                        f32 x,
                                        f32 y,
                                        f32 z,
                                        f32 scale,
                                        s32 left,
                                        s32 right,
                                        s32 top,
                                        s32 bottom,
                                        s32 scanMode) {
    Mtx reflection;
    Mtx view;
    Mtx projection;
    Mtx center;
    Mtx rollMatrix;
    Mtx pitchMatrix;
    Mtx yawMatrix;
    Mtx placement;
    u16 perspectiveNormalization;
    VehiclePreviewMatrixPoolPrefix *pool;
    Mtx *modelTransform;
    Mtx *viewProjection;
    Mtx *frontOrigin;
    Mtx *rearOrigin;
    Mtx *mirrorTransform;
    s32 i;
    s32 materialRed;
    s32 materialGreen;
    s32 materialBlue;

    x = (x * PREVIEW_SCREEN_SCALE + PREVIEW_SCREEN_CENTER_X) * PREVIEW_SCREEN_DIVISOR;
    y = (y * PREVIEW_SCREEN_SCALE + PREVIEW_SCREEN_CENTER_Y) * PREVIEW_SCREEN_DIVISOR;
    pool = g_pMenuMatrixPool;
    modelTransform = &pool->matrices[pool->matrixCount++];
    viewProjection = &pool->matrices[pool->matrixCount++];
    frontOrigin = &pool->matrices[pool->matrixCount++];
    rearOrigin = &pool->matrices[pool->matrixCount++];
    mirrorTransform = &pool->matrices[pool->matrixCount++];
    guPerspective((u32 *)&projection,
                  &perspectiveNormalization,
                  PREVIEW_FIELD_OF_VIEW,
                  PREVIEW_ASPECT,
                  PREVIEW_NEAR_PLANE,
                  PREVIEW_FAR_PLANE,
                  PREVIEW_PROJECTION_SCALE);
    guLookAt((u32 *)&view,
             PREVIEW_SCREEN_CENTER_X,
             PREVIEW_EYE_Y,
             PREVIEW_EYE_Z,
             PREVIEW_SCREEN_CENTER_X,
             PREVIEW_SCREEN_CENTER_Y,
             0,
             0,
             PREVIEW_UP_Y,
             0);
    guMtxCatL((u32 *)&view, (u32 *)&projection, (u32 *)viewProjection);
    guTranslate(
        &center,
        -(model->chassisOrigins[0][0] + model->chassisOrigins[1][0]) * PREVIEW_MIDPOINT_SCALE,
        -(model->chassisOrigins[0][1] + model->chassisOrigins[1][1]) * PREVIEW_MIDPOINT_SCALE,
        -(model->chassisOrigins[0][2] + model->chassisOrigins[1][2]) * PREVIEW_MIDPOINT_SCALE);
    guRotateRPY((u32 *)&rollMatrix, roll, 0, 0);
    guRotateRPY((u32 *)&pitchMatrix, 0, pitch, 0);
    guRotateRPY((u32 *)&yawMatrix, 0, 0, yaw + PREVIEW_HALF_TURN);
    guPosition(
        (u32 *)&placement,
        0,
        0,
        0,
        scale,
        x + (model->chassisOrigins[0][0] + model->chassisOrigins[1][0]) * PREVIEW_MIDPOINT_SCALE,
        y + (model->chassisOrigins[0][1] + model->chassisOrigins[1][1]) * PREVIEW_MIDPOINT_SCALE -
            PREVIEW_VERTICAL_OFFSET,
        z + (model->chassisOrigins[0][2] + model->chassisOrigins[1][2]) * PREVIEW_MIDPOINT_SCALE);
    guMtxCatL((u32 *)&center, (u32 *)&yawMatrix, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&pitchMatrix, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&rollMatrix, (u32 *)modelTransform);
    guMtxCatL((u32 *)modelTransform, (u32 *)&placement, (u32 *)modelTransform);
    guTranslate(frontOrigin,
                model->chassisOrigins[0][0],
                model->chassisOrigins[0][1],
                model->chassisOrigins[0][2]);
    guTranslate(rearOrigin,
                model->chassisOrigins[1][0],
                model->chassisOrigins[1][1],
                model->chassisOrigins[1][2]);
    guMtxCatL((u32 *)&center, (u32 *)&yawMatrix, (u32 *)mirrorTransform);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&pitchMatrix, (u32 *)mirrorTransform);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&rollMatrix, (u32 *)mirrorTransform);
    guScale((u32 *)&pitchMatrix, 1, PREVIEW_UP_Y, 1);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&pitchMatrix, (u32 *)mirrorTransform);
    guTranslate(&center, 0, PREVIEW_MIRROR_TRANSLATION, 0);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&center, (u32 *)mirrorTransform);
    guMtxCatL((u32 *)mirrorTransform, (u32 *)&placement, (u32 *)mirrorTransform);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              viewProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    lights->a.l.col[0] = lights->a.l.colc[0] = 0;
    lights->a.l.col[1] = lights->a.l.colc[1] = 0;
    lights->a.l.col[2] = lights->a.l.colc[2] = 0;
    lights->l[0].l.col[0] = lights->l[0].l.colc[0] = PREVIEW_WHITE_LIGHT_COLOR;
    lights->l[0].l.col[1] = lights->l[0].l.colc[1] = PREVIEW_WHITE_LIGHT_COLOR;
    lights->l[0].l.col[2] = lights->l[0].l.colc[2] = PREVIEW_WHITE_LIGHT_COLOR;
    lights->l[0].l.dir[0] = PREVIEW_FIRST_LIGHT_X;
    lights->l[0].l.dir[1] = PREVIEW_FIRST_LIGHT_Y;
    lights->l[0].l.dir[2] = PREVIEW_FIRST_LIGHT_Z;
    lights->l[1].l.col[0] = lights->l[1].l.colc[0] =
        (s32)((f64)sinf((f32)((f32)ticks * g_dVehiclePreviewLightRedPhaseStep)) *
                  g_dVehiclePreviewLightColorRange +
              g_dVehiclePreviewLightColorRange);
    lights->l[1].l.col[1] = lights->l[1].l.colc[1] =
        (s32)((f64)sinf((f32)((f32)ticks * g_dVehiclePreviewLightGreenPhaseStep)) *
                  g_dVehiclePreviewLightColorRange +
              g_dVehiclePreviewLightColorRange);
    lights->l[1].l.col[2] = lights->l[1].l.colc[2] =
        (s32)((f64)sinf((f32)((f32)ticks * g_dVehiclePreviewLightBluePhaseStep)) *
                  g_dVehiclePreviewLightColorRange +
              g_dVehiclePreviewLightColorRange);
    lights->l[1].l.dir[0] = PREVIEW_SECOND_LIGHT_X;
    lights->l[1].l.dir[1] = PREVIEW_SECOND_LIGHT_Y;
    lights->l[1].l.dir[2] = PREVIEW_SECOND_LIGHT_Z;
    lights->l[2].l.col[0] = lights->l[2].l.colc[0] = PREVIEW_DIM_LIGHT_COLOR;
    lights->l[2].l.col[1] = lights->l[2].l.colc[1] = PREVIEW_DIM_LIGHT_COLOR;
    lights->l[2].l.col[2] = lights->l[2].l.colc[2] = PREVIEW_DIM_LIGHT_COLOR;
    lights->l[2].l.dir[0] = PREVIEW_THIRD_LIGHT_X;
    lights->l[2].l.dir[1] = PREVIEW_THIRD_LIGHT_Y;
    lights->l[2].l.dir[2] = PREVIEW_THIRD_LIGHT_Z;
    for (i = PREVIEW_ACTIVE_LIGHT_COUNT; i < NUMLIGHTS_7; ++i) {
        lights->l[i].l.col[0] = lights->l[i].l.colc[0] = 0;
        lights->l[i].l.col[1] = lights->l[i].l.colc[1] = 0;
        lights->l[i].l.col[2] = lights->l[i].l.colc[2] = 0;
        lights->l[i].l.dir[0] = 0;
        lights->l[i].l.dir[1] = 0;
        lights->l[i].l.dir[2] = 0;
    }
    gSPSetLights7(g_pGraphicsCommandWriteCursor++, *lights);
    materialRed = (s32)((f64)sinf((f32)((f32)ticks * g_dVehiclePreviewMaterialRedPhaseStep)) *
                            g_dVehiclePreviewMaterialColorRange +
                        g_dVehiclePreviewMaterialColorCenter);
    materialGreen = (s32)((f64)sinf((f32)((f32)ticks * g_dVehiclePreviewMaterialGreenPhaseStep)) *
                              g_dVehiclePreviewMaterialColorRange +
                          g_dVehiclePreviewMaterialColorCenter);
    materialBlue = (s32)((f64)sinf((f32)((f32)ticks * g_dVehiclePreviewMaterialBluePhaseStep)) *
                             g_dVehiclePreviewMaterialColorRange +
                         g_dVehiclePreviewMaterialColorCenter);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_SCALE,
               PREVIEW_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_REFLECTION_RENDER_MODE, 0);
    gDPSetCombineMode(
        g_pGraphicsCommandWriteCursor++, PREVIEW_CC_TEXTURE_ALPHA, PREVIEW_CC_ENVIRONMENT_BLEND);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    0,
                    0,
                    0,
                    opacity / PREVIEW_REFLECTION_OPACITY_DIVISOR);
    gDPSetEnvColor(g_pGraphicsCommandWriteCursor++,
                   materialRed,
                   materialGreen,
                   materialBlue,
                   PREVIEW_ENVIRONMENT_ALPHA);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_NOISE);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOISE);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PRIM);
    gDPSetPrimDepth(g_pGraphicsCommandWriteCursor++, PREVIEW_REFLECTION_DEPTH, 0);
    gSPFogPosition(g_pGraphicsCommandWriteCursor++,
                   PREVIEW_FOG_NEAR - opacity / PREVIEW_FOG_OPACITY_DIVISOR,
                   PREVIEW_FOG_FAR);
    gDPSetFogColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, PREVIEW_WHITE_LIGHT_COLOR);
    guLookAtReflect(&reflection,
                    &g_adViewportReflections[0][0],
                    PREVIEW_SCREEN_CENTER_X,
                    PREVIEW_EYE_Y,
                    PREVIEW_EYE_Z,
                    x,
                    y,
                    z,
                    0,
                    PREVIEW_UP_Y,
                    0);
    gSPLookAt(g_pGraphicsCommandWriteCursor++, &g_adViewportReflections[0][0]);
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
              mirrorTransform,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOISE);
    gDPSetDepthSource(g_pGraphicsCommandWriteCursor++, G_ZS_PIXEL);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              modelTransform,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (opacity < PREVIEW_WHITE_LIGHT_COLOR) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_CLOAK_DEPTH_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, VIEWPORT_CC_DEPTH_PASS, VIEWPORT_CC_COLOR_PASS);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    }
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_TEXTURE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    if (model->palette != 0) {
        gDPLoadTLUT_pal16(
            g_pAlternateDisplayListCursor++, VIEWPORT_ANIMATED_TEXTURE_PALETTE, model->palette);
        gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                           G_IM_FMT_RGBA,
                           G_IM_SIZ_16b,
                           1,
                           model->animatedTexture);
        gDPSetTile(g_pAlternateDisplayListCursor++,
                   G_IM_FMT_RGBA,
                   G_IM_SIZ_16b,
                   0,
                   VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD,
                   G_TX_LOADTILE,
                   0,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_T,
                   0,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_S,
                   VIEWPORT_SLOW_TEXTURE_SHIFT);
        gDPLoadSync(g_pAlternateDisplayListCursor++);
        gDPLoadBlock(g_pAlternateDisplayListCursor++,
                     G_TX_LOADTILE,
                     0,
                     0,
                     VIEWPORT_ANIMATED_TEXTURE_WIDTH * VIEWPORT_ANIMATED_TEXTURE_HEIGHT / 4 - 1,
                     CALC_DXT_4b(VIEWPORT_ANIMATED_TEXTURE_WIDTH));
        gDPPipeSync(g_pAlternateDisplayListCursor++);
        gDPSetTile(g_pAlternateDisplayListCursor++,
                   G_IM_FMT_RGBA,
                   G_IM_SIZ_4b,
                   TXL2WORDS_4b(VIEWPORT_ANIMATED_TEXTURE_WIDTH),
                   VIEWPORT_ANIMATED_TEXTURE_TMEM_WORD,
                   VIEWPORT_ANIMATED_TEXTURE_TILE,
                   VIEWPORT_ANIMATED_TEXTURE_PALETTE,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_T,
                   0,
                   G_TX_WRAP,
                   VIEWPORT_ANIMATED_TEXTURE_MASK_S,
                   VIEWPORT_SLOW_TEXTURE_SHIFT);
        gDPSetTileSize(g_pAlternateDisplayListCursor++,
                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                       0,
                       0,
                       (VIEWPORT_ANIMATED_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (VIEWPORT_ANIMATED_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetCombineMode(
            g_pAlternateDisplayListCursor++, PREVIEW_CC_TEXTURE_REFLECTION, PREVIEW_CC_SHADE);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gSPSegment(g_pGraphicsCommandWriteCursor++,
               PREVIEW_SHADE_MATERIAL_SEGMENT,
               g_pAlternateDisplayListCursor);
    gDPSetCombineMode(g_pAlternateDisplayListCursor++, PREVIEW_CC_TEXTURE, PREVIEW_CC_SHADE);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    if (opacity < PREVIEW_WHITE_LIGHT_COLOR) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, VIEWPORT_CLOAK_COLOR_RENDER_MODE, 0);
    } else {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_OPAQUE_RENDER_MODE, 0);
    }
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, PREVIEW_CC_TEXTURE, PREVIEW_CC_SHADE);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 0, 0, 0, opacity);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->secondaryChassisDisplayList);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, frontOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->frontChassisDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gSPMatrix(
        g_pGraphicsCommandWriteCursor++, rearOrigin, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, model->rearHighDetailDisplayList);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               PREVIEW_FULL_TEXTURE_SCALE,
               PREVIEW_FULL_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_LIGHTING | G_FOG | G_CULL_BACK);
    if (scanMode != PREVIEW_SCAN_NONE) {
        Mtx scanRotation;
        Mtx scanTranslation;
        Mtx *scanMatrix;
        s32 scanAlpha;
        s32 scanColor;
        s32 transitionAlpha;
        s32 firstScanPosition;
        s32 secondScanPosition;
        s32 firstTextureAlpha;
        s32 secondTextureAlpha;
        u8 *scanTexture;

        pool = g_pMenuMatrixPool;
        scanMatrix = &pool->matrices[pool->matrixCount++];
        guPosition((u32 *)scanMatrix, 0, 0, 0, scale, x, y, z);
        gSPMatrix(g_pGraphicsCommandWriteCursor++,
                  scanMatrix,
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_SCAN_RENDER_MODE, 0);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, PREVIEW_CC_SCAN_SHADE, PREVIEW_CC_SCAN_SHADE);
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      MAX(left + PREVIEW_SCAN_INSET, 0),
                      MAX(top + PREVIEW_SCAN_INSET, 0),
                      MIN(right - 1, PREVIEW_SCREEN_WIDTH),
                      MIN(bottom - 1, PREVIEW_SCREEN_HEIGHT));
        scanAlpha =
            MAX(MIN((f32)((PREVIEW_WHITE_LIGHT_COLOR - opacity) / PREVIEW_SCAN_FADE_DIVISOR +
                          PREVIEW_SCAN_MINIMUM_ALPHA) /
                        scale,
                    PREVIEW_SCAN_ALPHA_MAXIMUM),
                0);
        scanColor = (PREVIEW_WHITE_LIGHT_COLOR - opacity) * PREVIEW_SCAN_COLOR_SCALE /
                    PREVIEW_SCAN_COLOR_DIVISOR;
        transitionAlpha =
            MAX(MIN(PREVIEW_SCAN_TRANSITION_ALPHA_SCALE / scale, PREVIEW_SCAN_ALPHA_MAXIMUM), 0);
        firstScanPosition = (ticks % PREVIEW_SCAN_FIRST_PERIOD) * PREVIEW_SCAN_TRAVEL_STEP -
                            PREVIEW_SCAN_FIRST_OFFSET;
        secondScanPosition = (ticks % PREVIEW_SCAN_SECOND_PERIOD) * PREVIEW_SCAN_TRAVEL_STEP -
                             PREVIEW_SCAN_SECOND_OFFSET;
        switch (scanMode) {
        case PREVIEW_SCAN_REPEATING:
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation,
                        0,
                        0,
                        (ticks % PREVIEW_SCAN_THIRD_PERIOD) * PREVIEW_SCAN_THIRD_STEP -
                            PREVIEW_SCAN_THIRD_OFFSET);
            guRotateRPY((u32 *)&scanRotation, 0, 0, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_SCAN_REPEAT_RED,
                            PREVIEW_SCAN_REPEAT_GREEN,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            transitionAlpha * 2 / 3);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, firstScanPosition);
            guRotateRPY((u32 *)&scanRotation, -PREVIEW_SCAN_QUARTER_TURN, 0, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_SCAN_REPEAT_LIGHT,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_SCAN_REPEAT_LIGHT,
                            transitionAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, secondScanPosition);
            guRotateRPY((u32 *)&scanRotation, 0, PREVIEW_SCAN_QUARTER_TURN, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_SCAN_REPEAT_LIGHT,
                            transitionAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            break;
        case PREVIEW_SCAN_NEGATIVE_ROTATION:
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, -opacity / 3);
            guRotateRPY((u32 *)&scanRotation, 0, 0, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, opacity / 2);
            guRotateRPY((u32 *)&scanRotation, 0, -PREVIEW_SCAN_QUARTER_TURN, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha / 2);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, opacity / 2);
            guRotateRPY((u32 *)&scanRotation, -PREVIEW_SCAN_QUARTER_TURN, 0, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha / 2);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            break;
        case PREVIEW_SCAN_POSITIVE_ROTATION:
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, -opacity / 3);
            guRotateRPY((u32 *)&scanRotation, 0, 0, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanAlpha);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, opacity / 2);
            guRotateRPY((u32 *)&scanRotation, 0, PREVIEW_SCAN_QUARTER_TURN, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            scanColor,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha / 2);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            pool = g_pMenuMatrixPool;
            scanMatrix = &pool->matrices[pool->matrixCount++];
            guTranslate(&scanTranslation, 0, 0, opacity / 2);
            guRotateRPY((u32 *)&scanRotation, PREVIEW_SCAN_QUARTER_TURN, 0, 0);
            guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      scanMatrix,
                      G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
            gDPPipeSync(g_pGraphicsCommandWriteCursor++);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            PREVIEW_WHITE_LIGHT_COLOR,
                            scanColor,
                            scanAlpha / 2);
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewScanPlanes);
            gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
            break;
        }
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_NONE);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, PREVIEW_SCAN_TEXTURE_RENDER_MODE, 0);
        gDPSetCombineMode(g_pGraphicsCommandWriteCursor++,
                          PREVIEW_CC_SCAN_TEXTURE,
                          PREVIEW_CC_SCAN_TEXTURE_ALPHA);
        scanTexture = GetResourceHandlePointer(g_wVehicleSelectionTextureHandle);
        firstTextureAlpha = firstScanPosition * PREVIEW_SCAN_TEXTURE_ALPHA_STEP;
        if (firstTextureAlpha < 0) {
            firstTextureAlpha = -firstTextureAlpha;
        }
        firstTextureAlpha = MAX(PREVIEW_WHITE_LIGHT_COLOR - firstTextureAlpha, 0);
        secondTextureAlpha = secondScanPosition * PREVIEW_SCAN_TEXTURE_ALPHA_STEP;
        if (secondTextureAlpha < 0) {
            secondTextureAlpha = -secondTextureAlpha;
        }
        secondTextureAlpha = MAX(PREVIEW_WHITE_LIGHT_COLOR - secondTextureAlpha, 0);
        gDPSetTextureImage(
            g_pGraphicsCommandWriteCursor++, G_IM_FMT_I, G_IM_SIZ_16b, 1, scanTexture);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_16b,
                   0,
                   0,
                   G_TX_LOADTILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPLoadSync(g_pGraphicsCommandWriteCursor++);
        gDPLoadBlock(g_pGraphicsCommandWriteCursor++,
                     G_TX_LOADTILE,
                     0,
                     0,
                     PREVIEW_SCAN_TEXTURE_WIDTH * PREVIEW_SCAN_TEXTURE_HEIGHT / 4 - 1,
                     CALC_DXT_4b(PREVIEW_SCAN_TEXTURE_WIDTH));
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_4b,
                   TXL2WORDS_4b(PREVIEW_SCAN_TEXTURE_WIDTH),
                   0,
                   G_TX_RENDERTILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                       G_TX_RENDERTILE,
                       0,
                       0,
                       (PREVIEW_SCAN_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (PREVIEW_SCAN_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetTextureImage(g_pGraphicsCommandWriteCursor++,
                           G_IM_FMT_I,
                           G_IM_SIZ_16b,
                           1,
                           scanTexture + PREVIEW_SCAN_TEXTURE_BYTES);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_16b,
                   0,
                   PREVIEW_SCAN_SECOND_TEXTURE_TMEM,
                   G_TX_LOADTILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPLoadSync(g_pGraphicsCommandWriteCursor++);
        gDPLoadBlock(g_pGraphicsCommandWriteCursor++,
                     G_TX_LOADTILE,
                     0,
                     0,
                     PREVIEW_SCAN_TEXTURE_WIDTH * PREVIEW_SCAN_TEXTURE_HEIGHT / 4 - 1,
                     CALC_DXT_4b(PREVIEW_SCAN_TEXTURE_WIDTH));
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetTile(g_pGraphicsCommandWriteCursor++,
                   G_IM_FMT_I,
                   G_IM_SIZ_4b,
                   TXL2WORDS_4b(PREVIEW_SCAN_TEXTURE_WIDTH),
                   PREVIEW_SCAN_SECOND_TEXTURE_TMEM,
                   VIEWPORT_ANIMATED_TEXTURE_TILE,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0,
                   G_TX_WRAP,
                   PREVIEW_SCAN_TEXTURE_MASK,
                   0);
        gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                       0,
                       0,
                       (PREVIEW_SCAN_TEXTURE_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                       (PREVIEW_SCAN_TEXTURE_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
        gDPSetTileSize(g_pGraphicsCommandWriteCursor++,
                       VIEWPORT_ANIMATED_TEXTURE_TILE,
                       ticks,
                       ticks * PREVIEW_SCAN_SCROLL_RATE,
                       0,
                       0);
        firstTextureAlpha = firstTextureAlpha * opacity / PREVIEW_WHITE_LIGHT_COLOR;
        secondTextureAlpha = secondTextureAlpha * opacity / PREVIEW_WHITE_LIGHT_COLOR;
        pool = g_pMenuMatrixPool;
        scanMatrix = &pool->matrices[pool->matrixCount++];
        guTranslate(&scanTranslation, 0, 0, firstScanPosition);
        guRotateRPY((u32 *)&scanRotation, -PREVIEW_SCAN_QUARTER_TURN, 0, 0);
        guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, scanMatrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        0,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        0,
                        firstTextureAlpha);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewTexturedScanPlane);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        pool = g_pMenuMatrixPool;
        scanMatrix = &pool->matrices[pool->matrixCount++];
        guTranslate(&scanTranslation, 0, 0, secondScanPosition);
        guRotateRPY((u32 *)&scanRotation, 0, PREVIEW_SCAN_QUARTER_TURN, 0);
        guMtxCatL((u32 *)&scanTranslation, (u32 *)&scanRotation, (u32 *)scanMatrix);
        gSPMatrix(
            g_pGraphicsCommandWriteCursor++, scanMatrix, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_PUSH);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        0,
                        PREVIEW_WHITE_LIGHT_COLOR,
                        0,
                        secondTextureAlpha);
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adVehiclePreviewTexturedScanPlane);
        gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_MODELVIEW);
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
        gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
        gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_BACK);
        gDPSetScissor(g_pGraphicsCommandWriteCursor++,
                      G_SC_NON_INTERLACE,
                      MAX(left + PREVIEW_PANEL_INSET, 0),
                      MAX(top + PREVIEW_PANEL_INSET, 0),
                      MIN(right, PREVIEW_SCREEN_WIDTH),
                      MIN(bottom, PREVIEW_SCREEN_HEIGHT));
    }
}
