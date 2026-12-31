#include "n64/effect/racerimpactrender.h"

void RenderRacerImpactAndAreaField(RacerCameraState *camera,
                                   RacerImpactEffectCandidate *effect,
                                   s32 bufferIndex) {
    f32 orientation[4][4];
    f32 transform[4][4];
    f32 world[4][4];
    Mtx reflectionMatrix;
    RacerPhysicsStateCandidate *racer;
    u8 *color;
    u8 red;
    /* Empty constraints preserve SN64 load order and the reflection origin in F2. */
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register u8 green __asm__("$6");
#else
    u8 green;
#endif
    u8 blue;
    s32 colorOffset;

#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register RacerImpactEffectCandidate *argument __asm__("$5") = effect;
    Gfx *cursor = g_pAlternateDisplayListCursor;
    __asm__("" : "=r"(argument) : "0"(argument), "r"(cursor));
    effect = argument;
#else
    Gfx *cursor = g_pAlternateDisplayListCursor;
#endif
    racer = effect->racer;
    effect->renderable.displayListStart = cursor;
    if (effect->phase == RACER_IMPACT_IDLE) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }

    {
        s32 previous = effect->lastRenderFrame;
        u32 frame;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        __asm__("" : : "r"(previous) : "memory");
#endif
        frame = g_dwRaceHudRenderFrameCounter;
        if (previous != frame) {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
            register f64 origin __asm__("$f2") = 0.0;
            __asm__("" : "=r"(frame) : "0"(frame), "f"(origin) : "memory");
#endif
            effect->lastRenderFrame = frame;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
            __asm__("" : : "r"(frame) : "memory");
#endif
            if (effect->facingDirection.values[0] == effect->upVector.values[0] &&
                effect->facingDirection.values[1] == effect->upVector.values[1] &&
                effect->facingDirection.values[2] == effect->upVector.values[2]) {
                effect->facingDirection.values[0] += RACER_IMPACT_REFLECTION_INSET;
                effect->facingDirection.values[1] += RACER_IMPACT_REFLECTION_INSET;
                effect->facingDirection.values[2] += RACER_IMPACT_REFLECTION_INSET;
            }
            guLookAtReflect(&reflectionMatrix,
                            &effect->reflections[bufferIndex],
                            effect->facingDirection.values[0],
                            effect->facingDirection.values[1],
                            effect->facingDirection.values[2],
                            0,
                            0,
                            0,
                            effect->upVector.values[0],
                            effect->upVector.values[1],
                            effect->upVector.values[2]);
            BuildTranslationMatrixF(transform,
                                    effect->modelTranslation[0],
                                    effect->modelTranslation[1],
                                    effect->modelTranslation[2]);
            if (effect->phase == RACER_FIELD_PULSE) {
                BuildDirectionUpOrientationMatrixF(orientation,
                                                   racer->weaponAimDirection[0],
                                                   racer->weaponAimDirection[1],
                                                   racer->weaponAimDirection[2],
                                                   -racer->gravity.acceleration[0],
                                                   -racer->gravity.acceleration[1],
                                                   -racer->gravity.acceleration[2]);
            } else {
                BuildDirectionUpOrientationMatrixF(orientation,
                                                   racer->weaponAimDirection[0],
                                                   racer->weaponAimDirection[1],
                                                   racer->weaponAimDirection[2],
                                                   racer->upVector[0],
                                                   racer->upVector[1],
                                                   racer->upVector[2]);
            }
            MultiplyMatrices4x4AliasSafe(transform, orientation, effect->orientation);
            BuildScaleMatrix4x4(
                transform, effect->baseScale[0], effect->baseScale[1], effect->baseScale[2]);
            MultiplyMatrices4x4AliasSafe(transform, effect->orientation, effect->scaledOrientation);
        }
        CopyMatrixWithAddedTranslation(effect->scaledOrientation,
                                       world,
                                       effect->renderable.position[0] - camera->eyePosition[0],
                                       effect->renderable.position[1] - camera->eyePosition[1],
                                       effect->renderable.position[2] - camera->eyePosition[2]);
        PackFloatMatrixToRspFixed(world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerImpactTransformSetup);
        gSPLookAt(g_pAlternateDisplayListCursor++, &effect->reflections[bufferIndex]);
        if (effect->phase > RACER_IMPACT_IDLE) {
            if (effect->phase < RACER_FIELD_GROW) {
                gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerImpactFlashSetup);
                gDPLoadTextureBlock_4b(g_pAlternateDisplayListCursor++,
                                       g_abRacerImpactFlashTexture,
                                       G_IM_FMT_I,
                                       RACER_IMPACT_TEXTURE_SIZE,
                                       RACER_IMPACT_TEXTURE_SIZE,
                                       0,
                                       G_TX_WRAP,
                                       G_TX_WRAP,
                                       RACER_IMPACT_TEXTURE_MASK,
                                       RACER_IMPACT_TEXTURE_MASK,
                                       0,
                                       0);
                colorOffset = (s32)racer->health * sizeof(g_aabRacerImpactHealthColors[0]);
                color = (u8 *)g_aabRacerImpactHealthColors + colorOffset;
                red = color[0];
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
                __asm__("" : "=r"(color) : "0"(color), "r"(red));
#endif
                green = color[1];
                blue = color[2];
                gDPSetTileSize(g_pAlternateDisplayListCursor++,
                               G_TX_RENDERTILE,
                               0,
                               effect->textureOffsetS,
                               (RACER_IMPACT_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC,
                               (RACER_IMPACT_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC);
                gDPSetTileSize(g_pAlternateDisplayListCursor++,
                               RACER_IMPACT_DETAIL_TILE,
                               effect->textureOffsetT,
                               0,
                               (RACER_IMPACT_DETAIL_WIDTH - 1) << G_TEXTURE_IMAGE_FRAC,
                               (RACER_IMPACT_DETAIL_HEIGHT - 1) << G_TEXTURE_IMAGE_FRAC);
                gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                                0,
                                0,
                                red,
                                green,
                                blue,
                                effect->primitiveOpacity);
                gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerImpactFieldMesh);
            } else if (effect->phase <= RACER_FIELD_PULSE) {
                gSPDisplayList(g_pAlternateDisplayListCursor++, effect->fieldSetup);
                gDPSetTileSize(g_pAlternateDisplayListCursor++,
                               G_TX_RENDERTILE,
                               effect->textureOffsetS,
                               0,
                               (RACER_IMPACT_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC,
                               (RACER_IMPACT_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC);
                gDPSetTileSize(g_pAlternateDisplayListCursor++,
                               RACER_IMPACT_DETAIL_TILE,
                               0,
                               effect->textureOffsetT,
                               (RACER_IMPACT_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC,
                               (RACER_IMPACT_TEXTURE_SIZE - 1) << G_TEXTURE_IMAGE_FRAC);
                gDPSetPrimColor(
                    g_pAlternateDisplayListCursor++, 0, 0, 0, 0, 0, effect->environmentOpacity);
                gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerImpactFieldMesh);
                if (effect->phase == RACER_FIELD_PULSE) {
                    BuildScaleMatrix4x4(transform,
                                        effect->baseScale[0] * effect->animatedScale[0],
                                        effect->baseScale[1] * effect->animatedScale[1],
                                        effect->baseScale[2] * effect->animatedScale[2]);
                    MultiplyMatrices4x4AliasSafe(transform, effect->orientation, transform);
                    CopyMatrixWithAddedTranslation(
                        transform,
                        world,
                        effect->renderable.position[0] - camera->eyePosition[0],
                        effect->renderable.position[1] - camera->eyePosition[1],
                        effect->renderable.position[2] - camera->eyePosition[2]);
                    PackFloatMatrixToRspFixed(
                        world, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
                    gSPMatrix(g_pAlternateDisplayListCursor++,
                              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
                    gDPSetPrimColor(
                        g_pAlternateDisplayListCursor++, 0, 0, 0, 0, 0, effect->primitiveOpacity);
                    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerImpactFieldMesh);
                }
            }
        }
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
