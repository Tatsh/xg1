#include "common/sceneanimation.h"
#include "n64/resource/resource.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"
#include "n64/scene/sceneemitter.h"

enum { STANDALONE_ANIMATION_UPDATES_PER_TICK = 2 };

void StopStandaloneSceneAnimationPlayback(void) {
    ReleaseSceneAnimationSlotKinds(
        GetResourceHandlePointer(g_wStandaloneSceneAnimationStateHandle));
    FreeMovableResourceHandle(g_wStandaloneSceneAnimationStateHandle);
    FreeMovableResourceHandle(g_wStandaloneSceneAnimationDataHandle);
}

void UpdateStandaloneSceneAnimationPlayback(void) {
    SceneAnimationState *state;

    state = GetResourceHandlePointer(g_wStandaloneSceneAnimationStateHandle);
    AdvanceSceneAnimationState(state, 1.0f);
    if (state->frame >= state->frameCount - 1) {
        SeekSceneAnimationFrame(state, 0, SCENE_ANIMATION_REBUILD_SLOTS);
    }
    g_nStandaloneAnimationTickDivider = (s32)((u32)g_nStandaloneAnimationTickDivider + 1);
    if (g_nStandaloneAnimationTickDivider >= STANDALONE_ANIMATION_UPDATES_PER_TICK) {
        g_nStandaloneAnimationTickDivider = 0;
        g_nSimulationTick = (s32)((u32)g_nSimulationTick + 1);
    }
}

void RenderStandaloneSceneAnimationPlayback(void) {
    SceneAnimationState *state = GetResourceHandlePointer(g_wStandaloneSceneAnimationStateHandle);

    g_nSceneEmitterDepthComparison = 0;
    UpdateAndDrawSceneAnimationSlots(state);
    g_nSceneEmitterDepthComparison = 1;

    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_FOG | G_LIGHTING);
    gSPTexture(g_pGraphicsCommandWriteCursor++, 0xffff, 0xffff, 0, G_TX_RENDERTILE, G_ON);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
    gDPSetColorDither(g_pGraphicsCommandWriteCursor++, G_CD_MAGICSQ);
    gDPSetAlphaDither(g_pGraphicsCommandWriteCursor++, G_AD_NOISE);

    g_dwRaceHudRenderFrameCounter++;
}
