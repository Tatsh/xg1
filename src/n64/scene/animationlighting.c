#include "n64/scene/animationlighting.h"

#include "n64/graphics/raceviewport.h"
#include "n64/runtime/graphicsmemory.h"

void ApplySceneAnimationLighting(void) {
    s32 i;

    g_pSceneAnimationLightSets[g_nViewportMatrixBank].a.l.col[0] =
        g_pSceneAnimationLightSets[g_nViewportMatrixBank].a.l.colc[0] =
            g_adSceneAnimationRenderLights[0].color[0];
    g_pSceneAnimationLightSets[g_nViewportMatrixBank].a.l.col[1] =
        g_pSceneAnimationLightSets[g_nViewportMatrixBank].a.l.colc[1] =
            g_adSceneAnimationRenderLights[0].color[1];
    g_pSceneAnimationLightSets[g_nViewportMatrixBank].a.l.col[2] =
        g_pSceneAnimationLightSets[g_nViewportMatrixBank].a.l.colc[2] =
            g_adSceneAnimationRenderLights[0].color[2];
    for (i = 0; i < NUMLIGHTS_7; i++) {
        g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.col[0] =
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.colc[0] =
                g_adSceneAnimationRenderLights[i + 1].color[0];
        g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.col[1] =
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.colc[1] =
                g_adSceneAnimationRenderLights[i + 1].color[1];
        g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.col[2] =
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.colc[2] =
                g_adSceneAnimationRenderLights[i + 1].color[2];
        if (g_nSceneAnimationWorldCoordinatesEnabled) {
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.dir[0] =
                g_adSceneAnimationRenderLights[i + 1].direction[0];
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.dir[1] =
                g_adSceneAnimationRenderLights[i + 1].direction[2];
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.dir[2] =
                g_adSceneAnimationRenderLights[i + 1].direction[1];
        } else {
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.dir[0] =
                g_adSceneAnimationRenderLights[i + 1].direction[0];
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.dir[1] =
                g_adSceneAnimationRenderLights[i + 1].direction[1];
            g_pSceneAnimationLightSets[g_nViewportMatrixBank].l[i].l.dir[2] =
                g_adSceneAnimationRenderLights[i + 1].direction[2];
        }
    }
    g_nSceneAnimationLightingApplied = 1;
    gSPSetLights7(g_pGraphicsCommandWriteCursor++,
                  g_pSceneAnimationLightSets[g_nViewportMatrixBank]);
}
