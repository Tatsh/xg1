#include "n64/effect/contacteffect.h"

#include "common/random.h"

void RenderRacerContactEffect(const RacerCameraState *camera,
                              RacerContactEffectCandidate *object,
                              s32 bufferIndex) {
    f32 transform[4][4];

    object->renderable.displayListStart = g_pAlternateDisplayListCursor;
    if (!object->phase || (object->direction[0] == 0.0 && object->direction[1] == 0.0 &&
                           object->direction[2] == 0.0)) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
        return;
    }
    if (object->cachedRenderFrame != g_dwRaceHudRenderFrameCounter) {
        object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter;
        BuildZRotationMatrixDegrees(transform,
                                    GenerateBoundedGameRandom(CONTACT_EFFECT_TURN_DEGREES));
        BuildDirectionUpOrientationMatrixF(object->orientation,
                                           object->direction[0],
                                           object->direction[1],
                                           object->direction[2],
                                           object->up[0],
                                           object->up[1],
                                           object->up[2]);
        MultiplyMatrices4x4AliasSafe(transform, object->orientation, object->orientation);
    }
    CopyMatrixWithAddedTranslation(object->orientation,
                                   transform,
                                   object->renderable.position[0] - camera->eyePosition[0],
                                   object->renderable.position[1] - camera->eyePosition[1],
                                   object->renderable.position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerContactEffectSetup);
    switch (GenerateBoundedGameRandom(CONTACT_EFFECT_PALETTE_COUNT)) {
    case CONTACT_EFFECT_RED_WHITE:
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        CONTACT_EFFECT_CHANNEL_MAXIMUM,
                        0,
                        0,
                        object->opacity.bytes[3]);
        gDPSetEnvColor(g_pAlternateDisplayListCursor++,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM);
        break;
    case CONTACT_EFFECT_RED_YELLOW:
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        CONTACT_EFFECT_CHANNEL_MAXIMUM,
                        0,
                        0,
                        object->opacity.bytes[3]);
        gDPSetEnvColor(g_pAlternateDisplayListCursor++,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       0,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM);
        break;
    case CONTACT_EFFECT_YELLOW_WHITE:
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        CONTACT_EFFECT_CHANNEL_MAXIMUM,
                        CONTACT_EFFECT_CHANNEL_MAXIMUM,
                        0,
                        object->opacity.bytes[3]);
        gDPSetEnvColor(g_pAlternateDisplayListCursor++,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM);
        break;
    case CONTACT_EFFECT_RED_CYAN:
        gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                        0,
                        0,
                        CONTACT_EFFECT_CHANNEL_MAXIMUM,
                        0,
                        0,
                        object->opacity.bytes[3]);
        gDPSetEnvColor(g_pAlternateDisplayListCursor++,
                       0,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM,
                       CONTACT_EFFECT_CHANNEL_MAXIMUM);
        break;
    }
    gSPTexture(g_pAlternateDisplayListCursor++,
               CONTACT_EFFECT_TEXTURE_SCALE,
               CONTACT_EFFECT_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adRacerContactEffectGeometry);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
