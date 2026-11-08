#include "n64/drafts/swayproprender.h"

#include "common/libultra/include/math.h"

void RenderSwayingTrackProp(const RacerCameraState *camera,
                            SwayingTrackPropCandidate *object,
                            s32 bufferIndex) {
    f32 transform[4][4];
    f32 orientation[4][4];
    Mtx *packed = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex];
    f32 x;
    f32 y;
    f32 z;
    f32 sway;

    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adLitTrackPropSetup);
    gSPNumLights(g_pGraphicsCommandWriteCursor++, 1);
    gSPLight(g_pGraphicsCommandWriteCursor++, &object->lighting.l[0], 1);
    gSPLight(g_pGraphicsCommandWriteCursor++, &object->lighting.a, 2);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               SWAY_PROP_TEXTURE_SCALE,
               SWAY_PROP_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    if (object->swayEnabled) {
        sway = sinf((f32)g_nSimulationTick * SWAY_PROP_PHASE_RATE + object->phase) *
               SWAY_PROP_SWAY_AMPLITUDE;
        x = object->renderable.position[0] + object->axis[0] * object->axialOffset +
            object->direction[0] * sway;
        y = object->renderable.position[1] + object->axis[1] * object->axialOffset +
            object->direction[1] * sway;
        z = object->renderable.position[2] + object->axis[2] * object->axialOffset +
            object->direction[2] * sway;
        BuildScaleMatrix4x4(
            transform, SWAY_PROP_SWAY_SCALE, SWAY_PROP_SWAY_SCALE, SWAY_PROP_SWAY_SCALE);
        BuildDirectionUpOrientationMatrixF(
            orientation,
            object->direction[0] + object->axis[0] * sway * SWAY_PROP_BEND_FACTOR,
            object->direction[1] + object->axis[1] * sway * SWAY_PROP_BEND_FACTOR,
            object->direction[2] + object->axis[2] * sway * SWAY_PROP_BEND_FACTOR,
            object->axis[0],
            object->axis[1],
            object->axis[2]);
    } else {
        x = object->renderable.position[0] + object->axis[0] * object->axialOffset +
            object->deflection[0];
        y = object->renderable.position[1] + object->axis[1] * object->axialOffset +
            object->deflection[1];
        z = object->renderable.position[2] + object->axis[2] * object->axialOffset +
            object->deflection[2];
        BuildScaleMatrix4x4(transform,
                            SWAY_PROP_ROTATING_SCALE,
                            SWAY_PROP_ROTATING_SCALE,
                            SWAY_PROP_ROTATING_SCALE);
        BuildYRotationMatrixDegrees(orientation,
                                    g_nSimulationTick * SWAY_PROP_ROTATION_PER_TICK +
                                        object->phase * SWAY_PROP_ROTATION_PER_PHASE);
        MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
        BuildDirectionUpOrientationMatrixF(orientation,
                                           object->direction[0],
                                           object->direction[1],
                                           object->direction[2],
                                           object->axis[0],
                                           object->axis[1],
                                           object->axis[2]);
    }
    MultiplyMatrices4x4AliasSafe(transform, orientation, transform);
    CopyMatrixWithAddedTranslation(transform,
                                   orientation,
                                   x - camera->eyePosition[0],
                                   y - camera->eyePosition[1],
                                   z - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(orientation, packed);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, packed, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_pSwayingTrackPropDisplayList);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
