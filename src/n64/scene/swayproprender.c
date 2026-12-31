#include "n64/scene/swayproprender.h"

#include "common/libultra/include/math.h"

void RenderSwayingTrackProp(const RacerCameraState *camera,
                            SwayingTrackPropCandidate *object,
                            s32 bufferIndex) {
    f32 transform[4][4];
    f32 rotation[4][4];
    Mtx *packed = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex];
    u32 command = (u32)G_DL << 24;
    Gfx **displayList = &g_pGraphicsCommandWriteCursor;
    Gfx *matrix;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register f32(*orientation)[4] __asm__("$16");
#else
    f32(*orientation)[4];
#endif
    f32 x;
    f32 y;
    f32 z;
    f32 sway;

    {
        Gfx *packet = (*displayList)++;
        packet->words.w0 = command;
        packet->words.w1 = (u32)(unsigned long)g_adLitTrackPropSetup;
    }
    gSPNumLights((*displayList)++, 1);
    gSPLight((*displayList)++, &object->lighting.l[0], 1);
    gSPLight((*displayList)++, &object->lighting.a, 2);
    gSPTexture((*displayList)++,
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
        orientation = rotation;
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
        orientation = rotation;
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
    matrix = (*displayList)++;
    gSPMatrix(matrix, packed, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    {
        Gfx *packet = matrix + 1;
        *displayList = matrix + 2;
        packet->words.w0 = command;
        packet->words.w1 = (u32)(unsigned long)g_pSwayingTrackPropDisplayList;
    }
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    /* Finish both commands before reloading the cursor for the pipe sync. */
    __asm__ volatile("" ::: "memory");
#endif
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
