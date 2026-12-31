#include "n64/effect/expandingflash.h"

#include "n64/graphics/matrix.h"
#include "n64/weapon/weaponupdate.h"

void RenderExpandingRacerFlashEffect(RacerCameraState *camera,
                                     ExpandingRacerFlashPrefix *effect,
                                     s32 bufferIndex) {
    f32 scale[4][4];
    f32 translated[4][4];
    s32 alpha;

    effect->displayListStart = g_pAlternateDisplayListCursor;
    BuildScaleMatrix4x4(scale, effect->scale, effect->scale, effect->scale);
    CopyMatrixWithAddedTranslation(scale,
                                   translated,
                                   effect->position[0] - camera->eyePosition[0],
                                   effect->position[1] - camera->eyePosition[1],
                                   effect->position[2] - camera->eyePosition[2]);
    PackFloatMatrixToRspFixed(translated, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
    gSPMatrix(g_pAlternateDisplayListCursor++,
              &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adExpandingRacerFlashMaterial);
    alpha = InterpolateIntegersFixed12(EXPANDING_FLASH_COLOR_MAXIMUM, 0, (s32)effect->fadeWeight);
    gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                    0,
                    0,
                    EXPANDING_FLASH_COLOR_MAXIMUM,
                    EXPANDING_FLASH_COLOR_MAXIMUM,
                    EXPANDING_FLASH_COLOR_MAXIMUM,
                    (u8)alpha);
    gSPDisplayList(g_pAlternateDisplayListCursor++, g_adExpandingRacerFlashGeometry);
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
