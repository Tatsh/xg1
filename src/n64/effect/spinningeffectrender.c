#include "n64/effect/spinningeffectrender.h"

#include "common/vector.h"
#include "n64/graphics/matrix.h"
#include "n64/results/presentation.h"
#include "n64/scene/scenebillboard.h"

void RenderOrientedSpinningTrackEffect(const RacerCameraState *camera,
                                       RenderableSceneObjectCandidate *renderable,
                                       s32 bufferIndex) {
    SpinningTrackEffect *object = (SpinningTrackEffect *)renderable;
    f32 transform[4][4];
    f32 orientation[4][4];
    f32 relative[3];
    f32 *eye;
    f32 distance;
    s32 opacity;

    eye = camera->eyePosition;
    relative[0] = object->position[0] - eye[0];
    relative[1] = object->position[1] - eye[1];
    relative[2] = object->position[2] - eye[2];
    distance = DotProduct3(object->direction, relative);
    if (distance < 0.0f) {
        distance = -distance;
    }
    if (distance < SPINNING_EFFECT_NEAR_DISTANCE) {
        opacity = 0;
    } else if (distance < SPINNING_EFFECT_FAR_DISTANCE) {
        opacity = (s32)((distance - SPINNING_EFFECT_NEAR_DISTANCE) * SPINNING_EFFECT_OPACITY_SCALE);
    } else {
        opacity = SPINNING_EFFECT_OPACITY_MAXIMUM;
    }

    renderable->displayListStart = g_pAlternateDisplayListCursor;
    if (object->cachedRenderFrame != g_dwRaceHudRenderFrameCounter) {
        object->cachedRenderFrame = g_dwRaceHudRenderFrameCounter;
        BuildScaleMatrix4x4(transform, object->scale[0], object->scale[1], object->scale[2]);
        BuildZRotationMatrixDegrees(orientation, object->angle);
        MultiplyMatrices4x4AliasSafe(transform, orientation, orientation);
        BuildDirectionUpOrientationMatrixF(transform,
                                           object->direction[0],
                                           object->direction[1],
                                           object->direction[2],
                                           object->upVector[0],
                                           object->upVector[1],
                                           object->upVector[2]);
        MultiplyMatrices4x4AliasSafe(orientation, transform, object->transform);
    }
    CopyMatrixWithAddedTranslation(object->transform,
                                   transform,
                                   object->position[0] - camera->eyePosition[0],
                                   object->position[1] - camera->eyePosition[1],
                                   object->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(transform, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adSpinningTrackEffectSetup);
    gDPSetTileSize(g_pAlternateDisplayListCursor++,
                   G_TX_RENDERTILE,
                   object->texturePhase,
                   object->textureT,
                   0,
                   0);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    object->color[0],
                    object->color[1],
                    object->color[2],
                    opacity);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adCameraBillboardGeometry);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
