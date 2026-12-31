#include "n64/scene/scrollingtrackeffect.h"

#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"

void RenderScrollingTrackEffect(const RacerCameraState *camera,
                                TrackEffectScroll *object,
                                s32 matrixBank) {
    RacerCameraState *cameraData = (RacerCameraState *)camera;
    f32 translation[4][4];
    Gfx **displayList = &g_pAlternateDisplayListCursor;

    object->renderable.displayListStart = *displayList;
    BuildTranslationMatrixF(translation,
                            object->renderable.position[0] - cameraData->eyePosition[0],
                            object->renderable.position[1] - cameraData->eyePosition[1],
                            object->renderable.position[2] - cameraData->eyePosition[2]);
    PackFloatMatrixToRspFixed(translation, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][matrixBank]);
    gSPMatrix((*displayList)++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][matrixBank],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList((*displayList)++, g_adScrollingTrackEffectSetup);
    gDPSetTileSize((*displayList)++, G_TX_RENDERTILE, 0, object->firstPhase, 0, 0);
    gDPSetTileSize((*displayList)++,
                   G_TX_RENDERTILE + 1,
                   SCROLLING_TRACK_SECOND_TILE_S << G_TEXTURE_IMAGE_FRAC,
                   object->secondPhase,
                   0,
                   0);
    gDPSetPrimColor((*displayList)++,
                    0,
                    0,
                    object->primitiveColor[0],
                    object->primitiveColor[1],
                    object->primitiveColor[2],
                    SCROLLING_TRACK_ALPHA);
    gDPSetEnvColor((*displayList)++,
                   object->environmentColor[0],
                   object->environmentColor[1],
                   object->environmentColor[2],
                   SCROLLING_TRACK_ALPHA);
    gSPDisplayList((*displayList)++, object->geometry);
    gSPEndDisplayList((*displayList)++);
}
