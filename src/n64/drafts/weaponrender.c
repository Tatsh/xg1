#include "weaponrender.h"

#include "camera.h"
#include "graphicsmemory.h"
#include "lighting.h"
#include "matrix.h"
#include "racer.h"
#include "random.h"
#include "scene.h"
#include "vector.h"
#include "weaponcontroller.h"
#include "weaponmount.h"

/*
 * @ghidraAddress USA: 0x800c93a4
 * @stub
 * Instruction matching, controller layouts, and phase constants remain incomplete.
 * This draft is excluded from exact-match totals.
 */
void RenderRacerWeaponController(WeaponRenderCameraCandidate *camera,
                                 RenderableSceneObjectCandidate *object,
                                 s32 bufferIndex) {
    RacerWeaponControllerCandidate *controller = (RacerWeaponControllerCandidate *)object;
    RacerState *racer = controller->racer;
    Gfx *cursor;
    Gfx *effectCursor;
    WeaponMountConfiguration *configuration;
    f32 rotation[4][4];
    f32 orientation[4][4];
    f32 localMatrix[4][4];
    f32 worldMatrix[4][4];
    Mtx reflectionMatrix;
    f32 delta[3];
    f32 referenceOrigin[3];
    f32 origin[3];
    f32 transformed[3];
    f32 sideSigns[5] = {0, -1, -1, 1, 1};
    f32 glowPositions[5][3];
    f32 localGlowOffsets[5][3] = {
        {0, 0, 10}, {-8.5f, 0, 10}, {-22, 0, 10}, {8.5f, 0, 10}, {22, 0, 10}};
    Gfx *burstModels[5] = {g_adWeaponBurstFirstModel,
                           g_adWeaponBurstSecondModel,
                           g_adWeaponBurstThirdModel,
                           g_adWeaponBurstFourthModel,
                           g_adWeaponBurstFifthModel};
    u8 burstColors[4][4] = {{255, 0, 155, 0}, {232, 0, 255, 0}, {0, 120, 255, 0}, {107, 0, 255, 0}};
    f32 direction[3];
    f32 glowScale;
    f32 cullDistance;
    f32 lateralOffset;
    f32 positiveOffset;
    f32 negativeOffset;
    f32 rowAngle;
    f32 slotAngle;
    f32 basePivotX;
    f32 basePivotY;
    f32 basePivotZ;
    f32 tipPivotY;
    f32 tipPivotZ;
    s32 culled;
    s32 alpha;
    s32 i;
    s32 green;
    s32 blue;
    s32 drawFlare;
    s32 drawReflection;
    s32 colorIndex;
    s32 textureFrame;
    s32 glowPointIndex;

    object->displayListStart = g_pAlternateDisplayListCursor;
    cullDistance = camera->farClipDistance + 500;
    delta[0] = camera->view.eyePosition[0] - racer->chassisEndpoints[1][0];
    delta[1] = camera->view.eyePosition[1] - racer->chassisEndpoints[1][1];
    delta[2] = camera->view.eyePosition[2] - racer->chassisEndpoints[1][2];
    culled = 0;
    if (delta[0] > cullDistance || delta[0] < -cullDistance) {
        culled = 1;
    }
    if (delta[1] > cullDistance || delta[1] < -cullDistance) {
        culled = 1;
    }
    if (delta[2] > cullDistance || delta[2] < -cullDistance) {
        culled = 1;
    }
    if (!culled && controller->phase != 0) {
        s32 weaponType;
        f32 aimX;
        f32 aimY;
        f32 aimZ;

        InterpolateTrackAmbientColorAtPosition(&controller->lighting,
                                               controller->renderable.position[0],
                                               controller->renderable.position[1],
                                               controller->renderable.position[2],
                                               0);
        SelectStrongestLocalPointLights(&controller->lighting,
                                        controller->renderable.position[0],
                                        controller->renderable.position[1],
                                        controller->renderable.position[2]);
        cursor = CalculateWeaponAttachmentDisplacement(&controller->renderable.scene);
        aimX = racer->chassisEndpoints[0][0] - racer->chassisEndpoints[1][0];
        aimY = racer->chassisEndpoints[0][1] - racer->chassisEndpoints[1][1];
        aimZ = racer->chassisEndpoints[0][2] - racer->chassisEndpoints[1][2];
        gSPSetLights7(cursor++, controller->lighting.lightSets[bufferIndex]);
        weaponType = controller->weaponType;
        direction[0] = aimX;
        direction[1] = aimY;
        direction[2] = aimZ;
        configuration = controller->mountConfiguration;
        switch (weaponType) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(orientation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                orientation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | CVG_X_ALPHA | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponArticulatedBody);
            if (controller->phase != 3 || controller->updateHingeMatrices != 0) {
                BuildZRotationMatrixDegrees(rotation, controller->baseHingeAngle);
                basePivotX = g_flWeaponNegativeBasePivotX;
                basePivotY = g_flWeaponBasePivotY;
                basePivotZ = g_flWeaponBasePivotZ;
                CopyMatrixWithAddedTranslation(
                    rotation, controller->matrices[1], basePivotX, basePivotY, basePivotZ);
                BuildZRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
                tipPivotY = g_flWeaponTipPivotY;
                tipPivotZ = g_flWeaponTipPivotZ;
                CopyMatrixWithAddedTranslation(
                    localMatrix, orientation, -18.692623138427734f, tipPivotY, tipPivotZ);
                MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                CopyMatrixWithAddedTranslation(
                    orientation, controller->matrices[2], basePivotX, basePivotY, basePivotZ);
                BuildZRotationMatrixDegrees(rotation, -controller->baseHingeAngle);
                basePivotX = g_flWeaponPositiveBasePivotX;
                CopyMatrixWithAddedTranslation(
                    rotation, controller->matrices[3], basePivotX, basePivotY, basePivotZ);
                BuildZRotationMatrixDegrees(localMatrix, -controller->tipHingeAngle);
                CopyMatrixWithAddedTranslation(
                    localMatrix, orientation, 18.158544540405273f, tipPivotY, tipPivotZ);
                MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                CopyMatrixWithAddedTranslation(
                    orientation, controller->matrices[4], basePivotX, basePivotY, basePivotZ);
                if ((f64)controller->tipHingeAngle >= g_dWeaponHingeCacheAngle) {
                    controller->updateHingeMatrices = 0;
                }
            }
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponNegativeBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponNegativeTip);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponPositiveBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponPositiveTip);
            origin[0] = 0;
            origin[1] = 0;
            origin[2] = 0;
            TransformPointByAffineMatrix(controller->matrices[0], origin, referenceOrigin);
            BuildYRotationMatrixDegrees(orientation, configuration->yawDegrees);
            for (i = 0; i < 5; ++i) {
                if ((controller->activeMountMask >> i) & 1) {
                    CopyMatrixWithAddedTranslation(orientation,
                                                   localMatrix,
                                                   configuration->position[0] * sideSigns[i],
                                                   configuration->position[1],
                                                   configuration->position[2]);
                    if (i != 0) {
                        MultiplyMatrices4x4AliasSafe(
                            localMatrix, controller->matrices[i], localMatrix);
                    }
                    MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], worldMatrix);
                    TransformPointByAffineMatrix(worldMatrix, origin, transformed);
                    racer->weaponMountPositions[i][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    racer->weaponMountPositions[i][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    racer->weaponMountPositions[i][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(cursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(cursor++, configuration->displayList);
                }
                if ((i & 1) == 0) {
                    delta[0] = localGlowOffsets[i][0];
                    delta[1] = localGlowOffsets[i][1];
                    delta[2] = localGlowOffsets[i][2];
                    if (i != 0) {
                        MultiplyMatrices4x4AliasSafe(
                            controller->matrices[i], controller->matrices[0], rotation);
                        TransformPointByAffineMatrix(rotation, delta, transformed);
                    } else {
                        TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    }
                    glowPositions[i][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[i][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[i][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                }
            }
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            glowScale = (f32)((f64)(f32)(s16)GenerateBoundedGameRandom(3) * g_dWeaponGlowScaleStep);
            glowScale = (f32)((f64)glowScale + g_dWeaponGlowBaseScale);
            BuildScaleMatrix4x4(orientation, glowScale, glowScale, 0);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                glowPositions[0][0] - camera->view.eyePosition[0],
                glowPositions[0][1] - camera->view.eyePosition[1],
                glowPositions[0][2] - camera->view.eyePosition[2]);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            CopyMatrixWithAddedTranslation(rotation,
                                           worldMatrix,
                                           glowPositions[0][0] - camera->view.eyePosition[0],
                                           glowPositions[0][1] - camera->view.eyePosition[1],
                                           glowPositions[0][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(
                effectCursor++, 0, 0, 0, (s16)GenerateBoundedGameRandom(128) + 128, 0, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            CopyMatrixWithAddedTranslation(rotation,
                                           worldMatrix,
                                           glowPositions[2][0] - camera->view.eyePosition[0],
                                           glowPositions[2][1] - camera->view.eyePosition[1],
                                           glowPositions[2][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++,
                            0,
                            0,
                            0,
                            (s16)GenerateBoundedGameRandom(64) + 64,
                            (s16)GenerateBoundedGameRandom(128) + 128,
                            255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            CopyMatrixWithAddedTranslation(rotation,
                                           worldMatrix,
                                           glowPositions[4][0] - camera->view.eyePosition[0],
                                           glowPositions[4][1] - camera->view.eyePosition[1],
                                           glowPositions[4][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++,
                            0,
                            0,
                            0,
                            (s16)GenerateBoundedGameRandom(64) + 64,
                            (s16)GenerateBoundedGameRandom(128) + 128,
                            255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 0:
        case 30:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildScaleMatrix4x4(
                rotation, g_flWeaponRadialScale, g_flWeaponRadialScale, g_flWeaponRadialScale);
            CopyMatrixWithAddedTranslation(
                rotation,
                localMatrix,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            BuildDirectionUpOrientationMatrixF(rotation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, localMatrix, controller->matrices[0]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3) {
                alpha = 255;
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponRadialBody);
            BuildYRotationMatrixDegrees(controller->matrices[1], controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialBase);
            BuildXRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(
                localMatrix,
                orientation,
                -0.000011f,
                (f32)((f64)controller->attachmentVerticalOffset + g_dWeaponRadialPivotY),
                g_flWeaponRadialPivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[1], controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], worldMatrix);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialArm);
            BuildYRotationMatrixDegrees(worldMatrix, 120);
            MultiplyMatrices4x4AliasSafe(orientation, worldMatrix, localMatrix);
            MultiplyMatrices4x4AliasSafe(
                localMatrix, controller->matrices[1], controller->matrices[3]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[0], worldMatrix);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialArm);
            BuildYRotationMatrixDegrees(worldMatrix, 240);
            MultiplyMatrices4x4AliasSafe(orientation, worldMatrix, localMatrix);
            MultiplyMatrices4x4AliasSafe(
                localMatrix, controller->matrices[1], controller->matrices[4]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], controller->matrices[0], worldMatrix);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRadialArm);
            origin[0] = 0;
            origin[1] = 0;
            origin[2] = 0;
            TransformPointByAffineMatrix(controller->matrices[0], origin, referenceOrigin);
            drawReflection = 0;
            if (controller->phase != 4 && controller->phase != 5) {
                BuildTranslationMatrixF(orientation,
                                        configuration->position[0],
                                        configuration->position[1],
                                        configuration->position[2]);
                MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[1], orientation);
                MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], worldMatrix);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                switch (controller->weaponType) {
                case 0:
                    gSPDisplayList(cursor++, g_adWeaponDefaultAttachment);
                    gSPDisplayList(cursor++, g_adWeaponDefaultAttachmentDetail);
                    break;
                case 30:
                    delta[0] = 0;
                    delta[1] = g_flWeaponReflectionGlowY;
                    delta[2] = 0;
                    TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    glowPositions[1][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[1][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[1][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    gSPDisplayList(cursor++, g_adWeaponReflectionSetup);
                    drawReflection = 1;
                    gDPSetTileSize(
                        cursor++, G_TX_RENDERTILE, 0, (u32)controller->baseHingeAngle, 0, 0);
                    guLookAtReflect(&reflectionMatrix,
                                    &controller->reflections[bufferIndex],
                                    racer->weaponAimDirection[0],
                                    racer->weaponAimDirection[1],
                                    racer->weaponAimDirection[2],
                                    0,
                                    0,
                                    0,
                                    racer->upVector[0],
                                    racer->upVector[1],
                                    racer->upVector[2]);
                    gSPLookAt(cursor++, &controller->reflections[bufferIndex]);
                    gSPDisplayList(cursor++, g_adWeaponReflectiveAttachment);
                    gSPClearGeometryMode(cursor++, G_TEXTURE_GEN);
                    break;
                }
            }
            delta[0] = 0;
            delta[1] = g_flWeaponRadialGlowY;
            delta[2] = g_flWeaponRadialGlowZ;
            TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
            glowPositions[0][0] =
                transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
            glowPositions[0][1] =
                transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
            glowPositions[0][2] =
                transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            glowScale = (s16)GenerateBoundedGameRandom(3);
            glowScale = (f32)((f64)glowScale * g_dWeaponRadialGlowScaleStep);
            glowScale = (f32)((f64)glowScale + g_dWeaponRadialGlowBaseScale);
            BuildScaleMatrix4x4(orientation, glowScale, glowScale, 0);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                glowPositions[0][0] - camera->view.eyePosition[0],
                glowPositions[0][1] - camera->view.eyePosition[1],
                glowPositions[0][2] - camera->view.eyePosition[2]);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            CopyMatrixWithAddedTranslation(orientation,
                                           worldMatrix,
                                           glowPositions[0][0] - camera->view.eyePosition[0],
                                           glowPositions[0][1] - camera->view.eyePosition[1],
                                           glowPositions[0][2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(
                effectCursor++, 0, 0, 0, (s16)GenerateBoundedGameRandom(128) + 128, 0, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            if (controller->weaponType == 30 && drawReflection) {
                gDPSetCombineLERP(effectCursor++,
                                  0,
                                  0,
                                  0,
                                  PRIMITIVE,
                                  PRIMITIVE,
                                  0,
                                  TEXEL0,
                                  0,
                                  0,
                                  0,
                                  0,
                                  COMBINED,
                                  0,
                                  0,
                                  0,
                                  COMBINED);
                gDPLoadTextureTile_4b(effectCursor++,
                                      g_abWeaponFlareTexture,
                                      G_IM_FMT_I,
                                      64,
                                      64,
                                      0,
                                      0,
                                      63,
                                      63,
                                      0,
                                      G_TX_CLAMP,
                                      G_TX_CLAMP,
                                      6,
                                      6,
                                      0,
                                      0);
                glowPositions[1][0] -= racer->upVector[0] * g_flWeaponFlareUpOffset;
                glowPositions[1][1] -= racer->upVector[1] * g_flWeaponFlareUpOffset;
                glowPositions[1][2] -= racer->upVector[2] * g_flWeaponFlareUpOffset;
                direction[0] = glowPositions[1][0] - camera->view.eyePosition[0];
                direction[1] = glowPositions[1][1] - camera->view.eyePosition[1];
                direction[2] = glowPositions[1][2] - camera->view.eyePosition[2];
                NormalizeVectorComponentsOrZero(&direction[0], &direction[1], &direction[2]);
                direction[0] *= g_flWeaponFlareViewOffset;
                direction[1] *= g_flWeaponFlareViewOffset;
                direction[2] *= g_flWeaponFlareViewOffset;
                BuildScaleMatrix4x4(orientation, g_flWeaponFlareScale, g_flWeaponFlareScale, 1);
                BuildZRotationMatrixDegrees(localMatrix, (s16)GenerateBoundedGameRandom(45));
                MultiplyMatrices4x4AliasSafe(orientation, localMatrix, orientation);
                MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                CopyMatrixWithAddedTranslation(
                    orientation,
                    worldMatrix,
                    glowPositions[1][0] - camera->view.eyePosition[0] + direction[0],
                    glowPositions[1][1] - camera->view.eyePosition[1] + direction[1],
                    glowPositions[1][2] - camera->view.eyePosition[2] + direction[2]);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, 255);
                gSPDisplayList(effectCursor++, g_adWeaponFlareQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 4:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            delta[0] = racer->gravity.acceleration[0];
            delta[1] = racer->gravity.acceleration[1];
            delta[2] = racer->gravity.acceleration[2];
            NormalizeVectorComponentsUnchecked(&delta[0], &delta[1], &delta[2]);
            lateralOffset = (f32)((f64)DotProduct3(delta, racer->lateralDirection) *
                                  g_dWeaponTwinLateralResponse);
            BuildScaleMatrix4x4(
                rotation, g_flWeaponTwinScale, g_flWeaponTwinScale, g_flWeaponTwinScale);
            BuildClockwiseEulerZYXRotationMatrix(
                orientation, controller->baseHingeAngle, 0, controller->tipHingeAngle);
            BuildZRotationMatrixDegrees(worldMatrix, controller->tipHingeAngle);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, orientation);
            MultiplyMatrices4x4AliasSafe(rotation, worldMatrix, worldMatrix);
            positiveOffset = (f32)((f64)lateralOffset + g_dWeaponTwinPivotX);
            CopyMatrixWithAddedTranslation(orientation, rotation, positiveOffset, 0, 0);
            CopyMatrixWithAddedTranslation(
                worldMatrix, controller->matrices[3], positiveOffset, 0, 0);
            negativeOffset = (f32)(g_dWeaponTwinPivotX - (f64)lateralOffset);
            CopyMatrixWithAddedTranslation(orientation, localMatrix, negativeOffset, 0, 0);
            CopyMatrixWithAddedTranslation(
                worldMatrix, controller->matrices[4], negativeOffset, 0, 0);
            BuildYRotationMatrixDegrees(worldMatrix, 180);
            MultiplyMatrices4x4AliasSafe(localMatrix, worldMatrix, localMatrix);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], worldMatrix, controller->matrices[4]);
            BuildDirectionUpOrientationMatrixF(controller->matrices[2],
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               -racer->gravity.acceleration[0],
                                               -racer->gravity.acceleration[1],
                                               -racer->gravity.acceleration[2]);
            MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[2], localMatrix);
            MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[2], orientation);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[2], controller->matrices[3]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[4], controller->matrices[2], controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                orientation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            CopyMatrixWithAddedTranslation(
                localMatrix,
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                controller->matrices[3],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                controller->matrices[4],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                alpha = 255;
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponTwinBody);
            drawFlare = 1;
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponTwinBody);
            switch (controller->phase) {
            case 2:
                drawFlare = GenerateBoundedGameRandom(2) & 1;
                /* Fall through. */
            case 3:
                if (controller->phase != 2) {
                    drawFlare = (s16)GenerateBoundedGameRandom(8) ? drawFlare : 0;
                }
                if (!drawFlare) {
                    break;
                }
                effectCursor = controller->phase != 1 && controller->phase != 5 ?
                                   g_pAlternateDisplayListCursor :
                                   cursor;
                gSPDisplayList(effectCursor++, g_adWeaponTwinBeamSetup);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, 255);
                gDPSetTileSize(
                    effectCursor++, G_TX_RENDERTILE, 0, GenerateBoundedGameRandom(256), 0, 0);
                PackFloatMatrixToRspFixed(controller->matrices[0],
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponTwinBeam);
                PackFloatMatrixToRspFixed(controller->matrices[1],
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponTwinBeam);
                if (controller->phase == 3) {
                    gDPLoadTextureTile_4b(effectCursor++,
                                          g_abWeaponFlareTexture,
                                          G_IM_FMT_I,
                                          64,
                                          64,
                                          0,
                                          0,
                                          63,
                                          63,
                                          0,
                                          G_TX_CLAMP,
                                          G_TX_CLAMP,
                                          6,
                                          6,
                                          0,
                                          0);
                    gDPSetCombineLERP(effectCursor++,
                                      0,
                                      0,
                                      0,
                                      PRIMITIVE,
                                      PRIMITIVE,
                                      0,
                                      TEXEL0,
                                      0,
                                      0,
                                      0,
                                      0,
                                      COMBINED,
                                      0,
                                      0,
                                      0,
                                      COMBINED);
                    origin[0] = 0;
                    origin[1] = 0;
                    origin[2] = 0;
                    TransformPointByAffineMatrix(controller->matrices[0], origin, referenceOrigin);
                    delta[1] = 0;
                    delta[2] = 0;
                    delta[0] = (f32)((f64)lateralOffset + g_dWeaponTwinNegativeGlowX);
                    TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    glowPositions[0][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[0][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[0][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    delta[1] = 0;
                    delta[2] = 0;
                    delta[0] = (f32)((f64)lateralOffset + g_dWeaponTwinPositiveGlowX);
                    TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                    glowPositions[1][0] =
                        transformed[0] - referenceOrigin[0] + controller->renderable.position[0];
                    glowPositions[1][1] =
                        transformed[1] - referenceOrigin[1] + controller->renderable.position[1];
                    glowPositions[1][2] =
                        transformed[2] - referenceOrigin[2] + controller->renderable.position[2];
                    BuildDirectionUpOrientationMatrixF(
                        rotation,
                        camera->view.eyePosition[0] - camera->view.targetPosition[0],
                        camera->view.eyePosition[1] - camera->view.targetPosition[1],
                        camera->view.eyePosition[2] - camera->view.targetPosition[2],
                        camera->view.upVector[0],
                        camera->view.upVector[1],
                        camera->view.upVector[2]);
                    glowScale = controller->baseHingeAngle;
                    if ((f64)glowScale >= g_dWeaponTwinHalfTurn) {
                        glowScale = (f32)((f64)glowScale - g_dWeaponTwinHalfTurn);
                    }
                    if ((f64)glowScale >= g_dWeaponTwinQuarterTurn) {
                        glowScale = (f32)(g_dWeaponTwinHalfTurn - (f64)glowScale);
                    }
                    glowScale = (f32)((f64)glowScale * g_dWeaponTwinGlowAngleScale);
                    glowScale = (f32)(g_dWeaponTwinGlowBaseScale - (f64)glowScale);
                    glowScale = (f32)((f64)glowScale + g_dWeaponTwinGlowAddedScale);
                    BuildScaleMatrix4x4(
                        orientation, 0.5f, (f32)((f64)glowScale * g_dWeaponTwinGlowHalfScale), 1);
                    MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
                    gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, 80);
                    CopyMatrixWithAddedTranslation(
                        orientation,
                        worldMatrix,
                        glowPositions[0][0] - camera->view.eyePosition[0],
                        glowPositions[0][1] - camera->view.eyePosition[1],
                        glowPositions[0][2] - camera->view.eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(effectCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(effectCursor++, g_adWeaponFlareQuad);
                    CopyMatrixWithAddedTranslation(
                        orientation,
                        worldMatrix,
                        glowPositions[1][0] - camera->view.eyePosition[0],
                        glowPositions[1][1] - camera->view.eyePosition[1],
                        glowPositions[1][2] - camera->view.eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(effectCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(effectCursor++, g_adWeaponFlareQuad);
                }
                if (controller->phase != 1 && controller->phase != 5) {
                    g_pAlternateDisplayListCursor = effectCursor;
                } else {
                    cursor = effectCursor;
                }
                break;
            case 6:
                gDPSetCombineLERP(g_pAlternateDisplayListCursor++,
                                  ENVIRONMENT,
                                  PRIMITIVE,
                                  TEXEL1,
                                  PRIMITIVE,
                                  0,
                                  0,
                                  0,
                                  TEXEL0,
                                  0,
                                  0,
                                  0,
                                  COMBINED,
                                  0,
                                  0,
                                  0,
                                  COMBINED);
                gDPSetEnvColor(g_pAlternateDisplayListCursor++, 255, 255, 255, 255);
                gSPTexture(
                    g_pAlternateDisplayListCursor++, 0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON);
                gDPSetRenderMode(g_pAlternateDisplayListCursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU |
                                     FORCE_BL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
                gDPSetTextureLUT(g_pAlternateDisplayListCursor++, G_TT_NONE);
                gSPClearGeometryMode(g_pAlternateDisplayListCursor++, G_LIGHTING | G_CULL_BACK);
                BuildScaleMatrix4x4(rotation,
                                    controller->effect.beam.lengthScale[0],
                                    g_flWeaponBurstRadialScale,
                                    g_flWeaponBurstRadialScale);
                BuildScaleMatrix4x4(orientation,
                                    controller->effect.beam.lengthScale[1],
                                    g_flWeaponBurstRadialScale,
                                    g_flWeaponBurstRadialScale);
                for (i = 0; i < 5; ++i) {
                    colorIndex = (s16)GenerateBoundedGameRandom(4);
                    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                                    0,
                                    0,
                                    burstColors[colorIndex][0],
                                    burstColors[colorIndex][1],
                                    burstColors[colorIndex][2],
                                    (s16)GenerateBoundedGameRandom(4) * 64 + 64);
                    BuildXRotationMatrixDegrees(localMatrix, (s16)GenerateBoundedGameRandom(360));
                    MultiplyMatrices4x4AliasSafe(rotation, localMatrix, worldMatrix);
                    MultiplyMatrices4x4AliasSafe(orientation, localMatrix, localMatrix);
                    MultiplyMatrices4x4AliasSafe(worldMatrix, controller->matrices[3], worldMatrix);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pAlternateDisplayListCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(g_pAlternateDisplayListCursor++, burstModels[i]);
                    MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[4], worldMatrix);
                    PackFloatMatrixToRspFixed(
                        worldMatrix, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pAlternateDisplayListCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(g_pAlternateDisplayListCursor++, burstModels[i]);
                }
                if ((f64)controller->effect.beam.impactFlashState[0] ==
                        g_dWeaponImpactFlashActive ||
                    (f64)controller->effect.beam.impactFlashState[1] ==
                        g_dWeaponImpactFlashActive) {
                    s32 impactFrame;

                    impactFrame = (s16)GenerateBoundedGameRandom(5);
                    gDPLoadTextureBlock(g_pAlternateDisplayListCursor++,
                                        g_abWeaponImpactColorFrames[impactFrame],
                                        G_IM_FMT_RGBA,
                                        G_IM_SIZ_16b,
                                        32,
                                        32,
                                        0,
                                        G_TX_WRAP,
                                        G_TX_WRAP,
                                        5,
                                        5,
                                        0,
                                        0);
                    gDPSetTextureImage(g_pAlternateDisplayListCursor++,
                                       G_IM_FMT_I,
                                       G_IM_SIZ_16b,
                                       1,
                                       g_abWeaponImpactAlphaFrames[impactFrame]);
                    gDPSetTile(g_pAlternateDisplayListCursor++,
                               G_IM_FMT_I,
                               G_IM_SIZ_16b,
                               0,
                               256,
                               G_TX_LOADTILE,
                               0,
                               G_TX_WRAP,
                               5,
                               0,
                               G_TX_WRAP,
                               5,
                               0);
                    gDPLoadSync(g_pAlternateDisplayListCursor++);
                    gDPLoadBlock(g_pAlternateDisplayListCursor++,
                                 G_TX_LOADTILE,
                                 0,
                                 0,
                                 32 * 32 / 4 - 1,
                                 (1U << G_TX_DXT_FRAC) / (32 / 16));
                    gDPPipeSync(g_pAlternateDisplayListCursor++);
                    gDPSetTile(g_pAlternateDisplayListCursor++,
                               G_IM_FMT_I,
                               G_IM_SIZ_4b,
                               32 / 2 / 8,
                               256,
                               1,
                               0,
                               G_TX_WRAP,
                               5,
                               0,
                               G_TX_WRAP,
                               5,
                               0);
                    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                                   1,
                                   0,
                                   0,
                                   31 << G_TEXTURE_IMAGE_FRAC,
                                   31 << G_TEXTURE_IMAGE_FRAC);
                    gDPSetCombineLERP(g_pAlternateDisplayListCursor++,
                                      0,
                                      0,
                                      0,
                                      TEXEL0,
                                      0,
                                      0,
                                      0,
                                      TEXEL1,
                                      0,
                                      0,
                                      0,
                                      COMBINED,
                                      0,
                                      0,
                                      0,
                                      COMBINED);
                    gDPSetTextureLUT(g_pAlternateDisplayListCursor++, G_TT_NONE);
                    gSPTexture(
                        g_pAlternateDisplayListCursor++, 0x4000, 0x4000, 0, G_TX_RENDERTILE, G_ON);
                    BuildZRotationMatrixDegrees(localMatrix, (s16)GenerateBoundedGameRandom(360));
                    BuildDirectionUpOrientationMatrixF(
                        orientation,
                        camera->view.eyePosition[0] - camera->view.targetPosition[0],
                        camera->view.eyePosition[1] - camera->view.targetPosition[1],
                        camera->view.eyePosition[2] - camera->view.targetPosition[2],
                        camera->view.upVector[0],
                        camera->view.upVector[1],
                        camera->view.upVector[2]);
                    MultiplyMatrices4x4AliasSafe(localMatrix, orientation, localMatrix);
                    if ((f64)controller->effect.beam.impactFlashState[0] ==
                        g_dWeaponImpactFlashActive) {
                        CopyMatrixWithAddedTranslation(localMatrix,
                                                       worldMatrix,
                                                       controller->effect.beam.endPositions[0][0] -
                                                           camera->view.eyePosition[0],
                                                       controller->effect.beam.endPositions[0][1] -
                                                           camera->view.eyePosition[1],
                                                       controller->effect.beam.endPositions[0][2] -
                                                           camera->view.eyePosition[2]);
                        PackFloatMatrixToRspFixed(
                            worldMatrix, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                        gSPMatrix(
                            g_pAlternateDisplayListCursor++,
                            &((Mtx(*)[2])g_pSceneMatrixBuffer)[g_nSceneMatrixCount++][bufferIndex],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adWeaponImpactQuad);
                    }
                    if ((f64)controller->effect.beam.impactFlashState[1] ==
                        g_dWeaponImpactFlashActive) {
                        CopyMatrixWithAddedTranslation(localMatrix,
                                                       worldMatrix,
                                                       controller->effect.beam.endPositions[1][0] -
                                                           camera->view.eyePosition[0],
                                                       controller->effect.beam.endPositions[1][1] -
                                                           camera->view.eyePosition[1],
                                                       controller->effect.beam.endPositions[1][2] -
                                                           camera->view.eyePosition[2]);
                        PackFloatMatrixToRspFixed(
                            worldMatrix, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                        gSPMatrix(
                            g_pAlternateDisplayListCursor++,
                            &((Mtx(*)[2])g_pSceneMatrixBuffer)[g_nSceneMatrixCount++][bufferIndex],
                            G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adWeaponImpactQuad);
                    }
                }
                break;
            }
            break;
        case 22:
        case 23:
        case 24:
        case 25:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildDirectionUpOrientationMatrixF(rotation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               -racer->gravity.acceleration[0],
                                               -racer->gravity.acceleration[1],
                                               -racer->gravity.acceleration[2]);
            CopyMatrixWithAddedTranslation(
                rotation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | CVG_X_ALPHA | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            BuildTranslationMatrixF(orientation, 0, controller->effect.launcher.coverOffsets[0], 0);
            BuildXRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, worldMatrix);
            CopyMatrixWithAddedTranslation(worldMatrix,
                                           localMatrix,
                                           -29.906414031982422f,
                                           -2.423224925994873f,
                                           g_flWeaponLauncherLeftCoverPivotZ);
            MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherLeftCover);
            BuildTranslationMatrixF(orientation, 0, controller->effect.launcher.coverOffsets[1], 0);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, worldMatrix);
            CopyMatrixWithAddedTranslation(worldMatrix,
                                           localMatrix,
                                           29.521347045898438f,
                                           -2.4983439445495605f,
                                           g_flWeaponLauncherRightCoverPivotZ);
            MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherRightCover);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherBase);
            rowAngle = 0;
            for (i = 0; i < 8; ++i) {
                if (controller->effect.launcher.slotStates[i] < 3) {
                    if (controller->effect.launcher.slotStates[i] == 2) {
                        if (i & 1) {
                            BuildTranslationMatrixF(
                                rotation, 0, 0, controller->effect.launcher.retractionOffsets[1]);
                            slotAngle = 20;
                        } else {
                            BuildTranslationMatrixF(
                                rotation, 0, 0, controller->effect.launcher.retractionOffsets[0]);
                            slotAngle = -20;
                        }
                    } else {
                        BuildTranslationMatrixF(rotation, 0, 0, 20);
                        slotAngle = (i & 1) ? controller->secondaryTipHingeAngle - rowAngle :
                                              controller->tipHingeAngle + rowAngle;
                    }
                    BuildYRotationMatrixDegrees(orientation, slotAngle);
                    MultiplyMatrices4x4AliasSafe(rotation, orientation, orientation);
                    if (i & 1) {
                        CopyMatrixWithAddedTranslation(orientation,
                                                       localMatrix,
                                                       29.747344970703125f,
                                                       -2.4235079288482666f,
                                                       g_flWeaponLauncherOddSlotPivotZ);
                    } else {
                        CopyMatrixWithAddedTranslation(orientation,
                                                       localMatrix,
                                                       -30.272239685058594f,
                                                       -2.423506021499634f,
                                                       g_flWeaponLauncherEvenSlotPivotZ);
                    }
                    MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], orientation);
                    PackFloatMatrixToRspFixed(
                        orientation, &(g_pSceneMatrixBuffer)[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(cursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gSPDisplayList(cursor++, g_adWeaponLauncherSlot);
                }
                if (i & 1) {
                    rowAngle = (f32)((f64)rowAngle + g_dWeaponLauncherRowAngleStep);
                }
            }
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponLauncherHousing);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            direction[0] = racer->weaponAimDirection[0] * g_flWeaponLauncherGlowAimOffset -
                           racer->gravity.acceleration[0] * g_flWeaponLauncherGlowGravityOffset;
            direction[1] = racer->weaponAimDirection[1] * g_flWeaponLauncherGlowAimOffset -
                           racer->gravity.acceleration[1] * g_flWeaponLauncherGlowGravityOffset;
            direction[2] = racer->weaponAimDirection[2] * g_flWeaponLauncherGlowAimOffset -
                           racer->gravity.acceleration[2] * g_flWeaponLauncherGlowGravityOffset;
            BuildScaleMatrix4x4(
                rotation, g_flWeaponLauncherGlowScale, g_flWeaponLauncherGlowScale, 1);
            BuildDirectionUpOrientationMatrixF(
                orientation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, orientation);
            CopyMatrixWithAddedTranslation(
                orientation,
                worldMatrix,
                controller->renderable.position[0] - camera->view.eyePosition[0] + direction[0],
                controller->renderable.position[1] - camera->view.eyePosition[1] + direction[1],
                controller->renderable.position[2] - camera->view.eyePosition[2] + direction[2]);
            PackFloatMatrixToRspFixed(worldMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            BuildXRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            BuildYRotationMatrixDegrees(orientation, GenerateBoundedGameRandom(360));
            gDPLoadTextureTile_4b(effectCursor++,
                                  g_abWeaponLauncherCoverTexture,
                                  G_IM_FMT_I,
                                  32,
                                  32,
                                  0,
                                  0,
                                  32,
                                  32,
                                  0,
                                  G_TX_WRAP,
                                  G_TX_WRAP,
                                  5,
                                  5,
                                  0,
                                  0);
            if ((f64)controller->effect.launcher.coverOffsets[0] != 0) {
                gDPSetPrimColor(effectCursor++,
                                0,
                                0,
                                255,
                                255,
                                255,
                                (u32)(controller->effect.launcher.coverOffsets[0] *
                                      g_flWeaponLauncherLeftCoverAlphaScale));
                BuildScaleMatrix4x4(worldMatrix,
                                    g_flWeaponLauncherLeftCoverWidthScale,
                                    (f32)((f64)controller->effect.launcher.coverOffsets[0] *
                                          g_dWeaponLauncherLeftCoverHeightScale),
                                    g_flWeaponLauncherLeftCoverWidthScale);
                MultiplyMatrices4x4AliasSafe(worldMatrix, orientation, worldMatrix);
                CopyMatrixWithAddedTranslation(
                    worldMatrix,
                    localMatrix,
                    -30.051387786865234f,
                    (f32)((f64)controller->effect.launcher.coverOffsets[0] +
                          g_dWeaponLauncherLeftCoverEffectY),
                    g_flWeaponLauncherLeftCoverEffectZ);
                MultiplyMatrices4x4AliasSafe(localMatrix, rotation, localMatrix);
                MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], worldMatrix);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverEffect);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverDetail);
            }
            if ((f64)controller->effect.launcher.coverOffsets[1] != 0) {
                gDPSetPrimColor(effectCursor++,
                                0,
                                0,
                                255,
                                255,
                                255,
                                (u32)(controller->effect.launcher.coverOffsets[1] *
                                      g_flWeaponLauncherRightCoverAlphaScale));
                BuildScaleMatrix4x4(worldMatrix,
                                    g_flWeaponLauncherRightCoverWidthScale,
                                    (f32)((f64)controller->effect.launcher.coverOffsets[1] *
                                          g_dWeaponLauncherRightCoverHeightScale),
                                    g_flWeaponLauncherRightCoverWidthScale);
                MultiplyMatrices4x4AliasSafe(worldMatrix, orientation, worldMatrix);
                CopyMatrixWithAddedTranslation(
                    worldMatrix,
                    localMatrix,
                    29.924842834472656f,
                    (f32)((f64)controller->effect.launcher.coverOffsets[1] +
                          g_dWeaponLauncherRightCoverEffectY),
                    g_flWeaponLauncherRightCoverEffectZ);
                MultiplyMatrices4x4AliasSafe(localMatrix, rotation, localMatrix);
                MultiplyMatrices4x4AliasSafe(localMatrix, controller->matrices[0], worldMatrix);
                PackFloatMatrixToRspFixed(worldMatrix,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverEffect);
                gSPDisplayList(effectCursor++, g_adWeaponLauncherCoverDetail);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 31:
        case 32:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3 || controller->phase == 4) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponRotatingBody);
            if (controller->phase != 4 && controller->phase != 5) {
                gSPDisplayList(cursor++, g_adWeaponRotatingReflectionSetup);
                guLookAtReflect(&reflectionMatrix,
                                &controller->reflections[bufferIndex],
                                racer->weaponAimDirection[0],
                                racer->weaponAimDirection[1],
                                racer->weaponAimDirection[2],
                                0,
                                0,
                                0,
                                racer->upVector[0],
                                racer->upVector[1],
                                racer->upVector[2]);
                gSPLookAt(cursor++, &controller->reflections[bufferIndex]);
                gDPSetTileSize(cursor++,
                               1,
                               (u32)(controller->baseHingeAngle + controller->baseHingeAngle),
                               0,
                               0,
                               0);
                BuildClockwiseEulerZYXRotationMatrix(
                    rotation, controller->secondaryTipHingeAngle, 0, controller->tipHingeAngle);
                MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[1], orientation);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponRotatingSurface);
                if (controller->weaponType == 31) {
                    gSPDisplayList(cursor++, g_adWeaponRotatingDetail);
                }
                gSPClearGeometryMode(cursor++, G_TEXTURE_GEN);
            }
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponRotatingGlowScale,
                                g_flWeaponRotatingGlowScale,
                                g_flWeaponRotatingGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            delta[2] = g_flWeaponRotatingGlowZ;
            referenceOrigin[2] = g_flWeaponRotatingGlowZ;
            if (controller->weaponType == 31) {
                delta[0] = g_flWeaponRotatingNegativeGlowX;
                delta[1] = g_flWeaponRotatingPairGlowY;
                referenceOrigin[0] = g_flWeaponRotatingPositiveGlowX;
                referenceOrigin[1] = g_flWeaponRotatingPairGlowY;
                TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                TransformPointByAffineMatrix(controller->matrices[0], referenceOrigin, transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                glowScale = g_flWeaponRotatingLowIndicatorY;
                green = 0;
                blue = 255;
            } else {
                glowScale = g_flWeaponRotatingHighIndicatorY;
                green = 255;
                blue = 0;
            }
            if (((s32)controller->baseHingeAngle & 63) >= 32) {
                delta[0] = g_flWeaponRotatingNegativeIndicatorX;
            } else {
                delta[0] = g_flWeaponRotatingPositiveIndicatorX;
            }
            delta[1] = glowScale;
            TransformPointByAffineMatrix(controller->matrices[0], delta, transformed);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0] + transformed[0],
                controller->renderable.position[1] - camera->view.eyePosition[1] + transformed[1],
                controller->renderable.position[2] - camera->view.eyePosition[2] + transformed[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gDPSetPrimColor(effectCursor++, 0, 0, 255, green, blue, 255);
            gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 1:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildScaleMatrix4x4(rotation,
                                g_flWeaponHingedRootScale,
                                g_flWeaponHingedRootScale,
                                g_flWeaponHingedRootScale);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3 || controller->phase == 4) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponHingedBody);
            BuildYRotationMatrixDegrees(controller->matrices[3], controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedYawMount);
            BuildZRotationMatrixDegrees(rotation, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(rotation,
                                           controller->matrices[1],
                                           15.713871002197266f,
                                           -7.668492794036865f,
                                           g_flWeaponHingedBasePivotZ);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], localMatrix);
            PackFloatMatrixToRspFixed(localMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedBase);
            BuildYRotationMatrixDegrees(worldMatrix, 180);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], worldMatrix, controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], rotation);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedBase);
            BuildZRotationMatrixDegrees(rotation, controller->secondaryTipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 14.690261840820312f, -0.09239199757575989f, 0);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[1], orientation);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], localMatrix);
            PackFloatMatrixToRspFixed(localMatrix,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedTip);
            MultiplyMatrices4x4AliasSafe(orientation, worldMatrix, orientation);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], rotation);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponHingedTip);
            if (controller->phase != 4 && controller->phase != 5) {
                BuildScaleMatrix4x4(localMatrix,
                                    g_flWeaponHingedAttachmentScale,
                                    g_flWeaponHingedAttachmentScale,
                                    g_flWeaponHingedAttachmentScale);
                CopyMatrixWithAddedTranslation(localMatrix,
                                               rotation,
                                               -0.10035400092601776f,
                                               -39.640769958496094f,
                                               g_flWeaponHingedAttachmentPivotZ);
                MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[0], orientation);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponHingedAttachment);
                gSPDisplayList(cursor++, g_adWeaponHingedAttachmentDetail);
            }
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponHingedGlowScale,
                                g_flWeaponHingedGlowScale,
                                g_flWeaponHingedGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[3], controller->matrices[4], controller->matrices[3]);
            for (i = 0; i < WEAPON_HINGED_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponHingedGlowPoints[i].matrixIndex],
                    g_adWeaponHingedGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 26:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponMovingGlowBody);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponMovingGlowScale,
                                g_flWeaponMovingGlowScale,
                                g_flWeaponMovingGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            glowPointIndex = 0;
            for (i = 0; i < 3; ++i) {
                if (i == 2) {
                    glowPointIndex =
                        (s32)((f32)glowPointIndex + controller->secondaryTipHingeAngle);
                }
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponMovingGlowPoints[glowPointIndex].matrixIndex],
                    g_adWeaponMovingGlowPoints[glowPointIndex].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                if (i == 2) {
                    gDPSetPrimColor(effectCursor++,
                                    0,
                                    0,
                                    GenerateBoundedGameRandom(128) + 128,
                                    GenerateBoundedGameRandom(128) + 128,
                                    0,
                                    255);
                } else {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                }
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                ++glowPointIndex;
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 27:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildZRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, controller->matrices[0]);
            BuildZRotationMatrixDegrees(rotation, -controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, controller->matrices[1]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponCounterRotatingFirstBody);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponCounterRotatingSecondBody);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponCounterRotatingGlowScale,
                                g_flWeaponCounterRotatingGlowScale,
                                g_flWeaponCounterRotatingGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            glowPointIndex = 0;
            for (i = 0; i < 4; ++i) {
                if (i == 2) {
                    glowPointIndex =
                        (s32)((f32)glowPointIndex + (controller->secondaryTipHingeAngle +
                                                     controller->secondaryTipHingeAngle));
                }
                TransformPointByAffineMatrix(
                    controller
                        ->matrices[g_adWeaponCounterRotatingGlowPoints[glowPointIndex].matrixIndex],
                    g_adWeaponCounterRotatingGlowPoints[glowPointIndex].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                if (i < 2) {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                } else {
                    gDPSetPrimColor(effectCursor++,
                                    0,
                                    0,
                                    GenerateBoundedGameRandom(128) + 128,
                                    GenerateBoundedGameRandom(128) + 128,
                                    0,
                                    255);
                }
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
                ++glowPointIndex;
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 2:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildDirectionUpOrientationMatrixF(rotation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                rotation,
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase == 2 || controller->phase == 3 || controller->phase == 10) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponSpinningBody);
            BuildZRotationMatrixDegrees(orientation, controller->baseHingeAngle);
            CopyMatrixWithAddedTranslation(
                orientation, localMatrix, 0, 0, g_flWeaponSpinningPivotZ);
            MultiplyMatrices4x4AliasSafe(localMatrix, rotation, rotation);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponSpinningRotor);
            if (controller->phase == 3) {
                textureFrame = GenerateBoundedGameRandom(5);
                gDPSetTextureImage(cursor++,
                                   G_IM_FMT_RGBA,
                                   G_IM_SIZ_16b,
                                   1,
                                   g_abWeaponSpinningColorFrames[textureFrame]);
                gDPSetTile(cursor++,
                           G_IM_FMT_RGBA,
                           G_IM_SIZ_16b,
                           0,
                           0,
                           G_TX_LOADTILE,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPLoadSync(cursor++);
                gDPLoadBlock(cursor++,
                             G_TX_LOADTILE,
                             0,
                             0,
                             32 * 32 - 1,
                             (1U << G_TX_DXT_FRAC) / (32 * 2 / 8));
                gDPPipeSync(cursor++);
                gDPSetTile(cursor++,
                           G_IM_FMT_RGBA,
                           G_IM_SIZ_16b,
                           32 * 2 / 8,
                           0,
                           G_TX_RENDERTILE,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPSetTileSize(cursor++,
                               G_TX_RENDERTILE,
                               0,
                               0,
                               31 << G_TEXTURE_IMAGE_FRAC,
                               31 << G_TEXTURE_IMAGE_FRAC);
                gDPSetTextureImage(cursor++,
                                   G_IM_FMT_I,
                                   G_IM_SIZ_16b,
                                   1,
                                   g_abWeaponImpactAlphaFrames[textureFrame]);
                gDPSetTile(cursor++,
                           G_IM_FMT_I,
                           G_IM_SIZ_16b,
                           0,
                           256,
                           G_TX_LOADTILE,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPLoadSync(cursor++);
                gDPLoadBlock(cursor++,
                             G_TX_LOADTILE,
                             0,
                             0,
                             32 * 32 / 4 - 1,
                             (1U << G_TX_DXT_FRAC) / (32 / 16));
                gDPPipeSync(cursor++);
                gDPSetTile(cursor++,
                           G_IM_FMT_I,
                           G_IM_SIZ_4b,
                           32 / 2 / 8,
                           256,
                           1,
                           0,
                           G_TX_WRAP,
                           5,
                           0,
                           G_TX_WRAP,
                           5,
                           0);
                gDPSetTileSize(
                    cursor++, 1, 0, 0, 31 << G_TEXTURE_IMAGE_FRAC, 31 << G_TEXTURE_IMAGE_FRAC);
                gDPSetCombineLERP(cursor++,
                                  0,
                                  0,
                                  0,
                                  TEXEL0,
                                  0,
                                  0,
                                  0,
                                  TEXEL1,
                                  0,
                                  0,
                                  0,
                                  COMBINED,
                                  0,
                                  0,
                                  0,
                                  COMBINED);
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | ZMODE_XLU |
                                     FORCE_BL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA));
                gDPSetTextureLUT(cursor++, G_TT_NONE);
                gSPTexture(cursor++, 0x4000, 0x4000, 0, G_TX_RENDERTILE, G_ON);
                BuildZRotationMatrixDegrees(rotation, GenerateBoundedGameRandom(360));
                BuildDirectionUpOrientationMatrixF(
                    orientation,
                    camera->view.eyePosition[0] - camera->view.targetPosition[0],
                    camera->view.eyePosition[1] - camera->view.targetPosition[1],
                    camera->view.eyePosition[2] - camera->view.targetPosition[2],
                    camera->view.upVector[0],
                    camera->view.upVector[1],
                    camera->view.upVector[2]);
                MultiplyMatrices4x4AliasSafe(rotation, orientation, rotation);
                CopyMatrixWithAddedTranslation(
                    rotation,
                    orientation,
                    controller->renderable.position[0] - camera->view.eyePosition[0],
                    controller->renderable.position[1] - camera->view.eyePosition[1],
                    controller->renderable.position[2] - camera->view.eyePosition[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponSpinningFlashQuad);
            }
            break;
        case 33:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[1],
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            switch (controller->phase) {
            case 2:
            case 3:
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
                break;
            case 11:
                alpha = 255 - racer->transparency;
                break;
            default:
                alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
                break;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponFadingBody);
            BuildYRotationMatrixDegrees(orientation, controller->baseHingeAngle);
            MultiplyMatrices4x4AliasSafe(orientation, controller->matrices[0], rotation);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponFadingRotor);
            gSPDisplayList(cursor++, g_adWeaponFadingRotorDetail);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponFadingGlowScale,
                                g_flWeaponFadingGlowScale,
                                g_flWeaponFadingGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            delta[0] = g_flWeaponFadingGlowX;
            delta[1] = g_flWeaponFadingGlowY;
            delta[2] = g_flWeaponFadingGlowZ;
            TransformPointByAffineMatrix(controller->matrices[1], delta, transformed);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0] + transformed[0],
                controller->renderable.position[1] - camera->view.eyePosition[1] + transformed[1],
                controller->renderable.position[2] - camera->view.eyePosition[2] + transformed[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(effectCursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            alpha = controller->phase == 11 ? 255 - racer->transparency : 255;
            gDPSetPrimColor(
                effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, alpha);
            gDPPipeSync(effectCursor++);
            gSPVertex(effectCursor++, g_avWeaponFadingGlowVertices, 8, 0);
            gSP2Triangles(effectCursor++, 0, 1, 2, 0, 0, 2, 3, 0);
            alpha = controller->phase == 11 ? 255 - racer->transparency : 255;
            gDPSetPrimColor(effectCursor++, 0, 0, 255, 255, 255, alpha);
            gSP2Triangles(effectCursor++, 4, 5, 6, 0, 4, 6, 7, 0);
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 3:
            controller->renderable.position[0] += racer->chassisEndpoints[1][0];
            controller->renderable.position[1] += racer->chassisEndpoints[1][1];
            controller->renderable.position[2] += racer->chassisEndpoints[1][2];
            BuildYRotationMatrixDegrees(rotation, controller->secondaryTipHingeAngle);
            BuildDirectionUpOrientationMatrixF(orientation,
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(rotation, orientation, controller->matrices[3]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                controller->matrices[0],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[0],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            gDPSetCombineLERP(cursor++,
                              SHADE,
                              0,
                              TEXEL0,
                              0,
                              TEXEL0,
                              0,
                              PRIMITIVE,
                              0,
                              0,
                              0,
                              0,
                              COMBINED,
                              0,
                              0,
                              0,
                              COMBINED);
            alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
            if (controller->phase != 1 && controller->phase != 5) {
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | CVG_X_ALPHA | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBody);
            if (controller->phase != 5 && (f64)controller->effect.rotatingBeam.elapsedFrames == 0) {
                BuildTranslationMatrixF(rotation, 0, controller->attachmentVerticalOffset, 0);
                MultiplyMatrices4x4AliasSafe(rotation, controller->matrices[0], rotation);
                PackFloatMatrixToRspFixed(rotation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(cursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gSPDisplayList(cursor++, g_adWeaponRotatingBeamCenter);
            }
            basePivotY = g_flWeaponRotatingBeamBaseY;
            BuildXRotationMatrixDegrees(rotation, controller->baseHingeAngle);
            basePivotX = 0;
            basePivotZ = g_flWeaponRotatingBeamBaseZ;
            CopyMatrixWithAddedTranslation(
                rotation, controller->matrices[1], basePivotX, basePivotY, basePivotZ);
            BuildXRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(localMatrix,
                                           orientation,
                                           0.11115600168704987f,
                                           6.672368049621582f,
                                           g_flWeaponRotatingBeamTipZ);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
            CopyMatrixWithAddedTranslation(
                orientation, controller->matrices[2], basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBase);
            BuildYRotationMatrixDegrees(rotation, 120);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], rotation, controller->matrices[1]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], rotation, controller->matrices[1]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[1], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamBase);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamTip);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], rotation, controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamTip);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], rotation, controller->matrices[2]);
            MultiplyMatrices4x4AliasSafe(
                controller->matrices[2], controller->matrices[0], orientation);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRotatingBeamTip);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponRotatingBeamGlowScale,
                                g_flWeaponRotatingBeamGlowScale,
                                g_flWeaponRotatingBeamGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, orientation);
            for (i = 0; i < WEAPON_ROTATING_BEAM_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponRotatingBeamGlowPoints[i].matrixIndex],
                    g_adWeaponRotatingBeamGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(orientation,
                                               rotation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(rotation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 5 && (f64)controller->effect.rotatingBeam.elapsedFrames == 0) {
                delta[0] = 0;
                delta[1] = (f32)((f64)controller->attachmentVerticalOffset +
                                 g_dWeaponRotatingBeamCenterGlowY);
                delta[2] = 0;
                TransformPointByAffineMatrix(controller->matrices[3], delta, transformed);
                CopyMatrixWithAddedTranslation(orientation,
                                               rotation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(rotation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 28:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            switch (controller->phase) {
            case 2:
            case 3:
            case 12:
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
                break;
            default:
                alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
                break;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponAimedFixedBody);
            BuildDirectionUpOrientationMatrixF(rotation,
                                               controller->effect.aimed.direction[0],
                                               controller->effect.aimed.direction[1],
                                               controller->effect.aimed.direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            CopyMatrixWithAddedTranslation(
                rotation,
                orientation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(orientation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedBody);
            BuildZRotationMatrixDegrees(localMatrix, controller->tipHingeAngle);
            basePivotX = g_flWeaponAimedPositivePivotX;
            basePivotY = g_flWeaponAimedPositivePivotY;
            basePivotZ = g_flWeaponAimedPositivePivotZ;
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[1]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedPositiveBase);
            BuildZRotationMatrixDegrees(rotation, controller->secondaryTipHingeAngle);
            tipPivotY = g_flWeaponAimedTipPivotY;
            tipPivotZ = g_flWeaponAimedTipPivotZ;
            CopyMatrixWithAddedTranslation(
                rotation, orientation, 21.965171813964844f, tipPivotY, tipPivotZ);
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[2],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedPositiveTip);
            BuildZRotationMatrixDegrees(localMatrix, -controller->tipHingeAngle);
            basePivotX = g_flWeaponAimedNegativePivotX;
            basePivotY = g_flWeaponAimedNegativePivotY;
            basePivotZ = g_flWeaponAimedNegativePivotZ;
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[3]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedNegativeBase);
            BuildZRotationMatrixDegrees(rotation, -controller->secondaryTipHingeAngle);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, -22.48809814453125f, tipPivotY, tipPivotZ);
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponAimedNegativeTip);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            BuildScaleMatrix4x4(orientation,
                                g_flWeaponAimedGlowScale,
                                g_flWeaponAimedGlowScale,
                                g_flWeaponAimedGlowScale);
            MultiplyMatrices4x4AliasSafe(orientation, rotation, rotation);
            for (i = 0; i < WEAPON_AIMED_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponAimedGlowPoints[i].matrixIndex],
                    g_adWeaponAimedGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                if (i >= WEAPON_AIMED_GLOW_POINT_COUNT) {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 255);
                } else {
                    gDPSetPrimColor(
                        effectCursor++, 0, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 255);
                }
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        case 29:
            controller->renderable.position[0] += racer->position[0];
            controller->renderable.position[1] += racer->position[1];
            controller->renderable.position[2] += racer->position[2];
            BuildScaleMatrix4x4(rotation,
                                g_flWeaponScaledArticulatedScale,
                                g_flWeaponScaledArticulatedScale,
                                g_flWeaponScaledArticulatedScale);
            BuildDirectionUpOrientationMatrixF(controller->matrices[0],
                                               direction[0],
                                               direction[1],
                                               direction[2],
                                               controller->upVector[0],
                                               controller->upVector[1],
                                               controller->upVector[2]);
            MultiplyMatrices4x4AliasSafe(
                rotation, controller->matrices[0], controller->matrices[0]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[0],
                controller->matrices[1],
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(controller->matrices[1],
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponRenderSetup);
            switch (controller->phase) {
            case 2:
            case 3:
                gDPSetRenderMode(cursor++,
                                 GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA),
                                 AA_EN | Z_CMP | Z_UPD | IM_RD | ALPHA_CVG_SEL |
                                     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_A_MEM));
                alpha = 255;
                break;
            default:
                alpha = InterpolateIntegersFixed12(0, 255, controller->transitionWeight >> 3);
                break;
            }
            gDPSetPrimColor(cursor++, 0, 0, 255, 255, 255, alpha);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedBody);
            BuildZRotationMatrixDegrees(localMatrix, controller->baseHingeAngle);
            basePivotX = g_flWeaponScaledArticulatedPositivePivotX;
            basePivotY = g_flWeaponScaledArticulatedPositivePivotY;
            basePivotZ = g_flWeaponScaledArticulatedPositivePivotZ;
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[1]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[1],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedPositiveBase);
            BuildZRotationMatrixDegrees(rotation, controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(rotation,
                                           orientation,
                                           50.09956359863281f,
                                           -0.4971829950809479f,
                                           g_flWeaponScaledArticulatedPositiveTipZ);
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[2]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[2],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedPositiveTip);
            BuildZRotationMatrixDegrees(localMatrix, -controller->baseHingeAngle);
            basePivotX = g_flWeaponScaledArticulatedNegativePivotX;
            basePivotY = g_flWeaponScaledArticulatedNegativePivotY;
            CopyMatrixWithAddedTranslation(
                localMatrix, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[3]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[3],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedNegativeBase);
            BuildZRotationMatrixDegrees(rotation, -controller->tipHingeAngle);
            CopyMatrixWithAddedTranslation(rotation,
                                           orientation,
                                           -50.23935317993164f,
                                           -1.0549349784851074f,
                                           g_flWeaponScaledArticulatedNegativeTipZ);
            MultiplyMatrices4x4AliasSafe(orientation, localMatrix, rotation);
            CopyMatrixWithAddedTranslation(
                rotation, orientation, basePivotX, basePivotY, basePivotZ);
            MultiplyMatrices4x4AliasSafe(
                orientation, controller->matrices[0], controller->matrices[4]);
            CopyMatrixWithAddedTranslation(
                controller->matrices[4],
                rotation,
                controller->renderable.position[0] - camera->view.eyePosition[0],
                controller->renderable.position[1] - camera->view.eyePosition[1],
                controller->renderable.position[2] - camera->view.eyePosition[2]);
            PackFloatMatrixToRspFixed(rotation,
                                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
            gSPMatrix(cursor++,
                      &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPDisplayList(cursor++, g_adWeaponScaledArticulatedNegativeTip);
            effectCursor = controller->phase != 1 && controller->phase != 5 ?
                               g_pAlternateDisplayListCursor :
                               cursor;
            gSPDisplayList(effectCursor++, g_adWeaponGlowSetup);
            BuildDirectionUpOrientationMatrixF(
                rotation,
                camera->view.eyePosition[0] - camera->view.targetPosition[0],
                camera->view.eyePosition[1] - camera->view.targetPosition[1],
                camera->view.eyePosition[2] - camera->view.targetPosition[2],
                camera->view.upVector[0],
                camera->view.upVector[1],
                camera->view.upVector[2]);
            for (i = 0; i < WEAPON_SCALED_ARTICULATED_GLOW_POINT_COUNT; ++i) {
                TransformPointByAffineMatrix(
                    controller->matrices[g_adWeaponScaledArticulatedGlowPoints[i].matrixIndex],
                    g_adWeaponScaledArticulatedGlowPoints[i].position,
                    transformed);
                CopyMatrixWithAddedTranslation(rotation,
                                               orientation,
                                               controller->renderable.position[0] -
                                                   camera->view.eyePosition[0] + transformed[0],
                                               controller->renderable.position[1] -
                                                   camera->view.eyePosition[1] + transformed[1],
                                               controller->renderable.position[2] -
                                                   camera->view.eyePosition[2] + transformed[2]);
                PackFloatMatrixToRspFixed(orientation,
                                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                gSPMatrix(effectCursor++,
                          &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                          G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                gDPSetPrimColor(
                    effectCursor++, 0, 0, GenerateBoundedGameRandom(128) + 128, 0, 0, 255);
                gSPDisplayList(effectCursor++, g_adWeaponGlowQuad);
            }
            if (controller->phase != 1 && controller->phase != 5) {
                g_pAlternateDisplayListCursor = effectCursor;
            } else {
                cursor = effectCursor;
            }
            break;
        default:
            break;
        }
        switch (controller->phase) {
        case WEAPON_CONTROLLER_DEPLOYING:
        case WEAPON_CONTROLLER_DETACHED:
            g_pAlternateDisplayListCursor = cursor;
            break;
        default:
            g_pGraphicsCommandWriteCursor = cursor;
            break;
        }
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
