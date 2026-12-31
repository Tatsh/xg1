#include "n64/scene/orderedanimation.h"

void RenderOrderedSceneAnimationSlots(SceneAnimationRenderState *state,
                                      SceneAnimationSlot **slots,
                                      s32 count) {
    s32 i, j;

    g_pDeferredSceneAnimationModel = 0;
    g_pSceneAnimationLightSets = state->lightSets;
    g_nSceneAnimationRenderFrame = state->animation.state.frame;
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPTexture(g_pGraphicsCommandWriteCursor++,
               ORDERED_ANIMATION_TEXTURE_SCALE,
               ORDERED_ANIMATION_TEXTURE_SCALE,
               0,
               G_TX_RENDERTILE,
               G_ON);
    gDPSetTextureLUT(g_pGraphicsCommandWriteCursor++, G_TT_RGBA16);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_2CYCLE);
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++,
                         G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_FRONT | G_CULL_BACK |
                             G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD);
    gSPSetGeometryMode(g_pGraphicsCommandWriteCursor++,
                       G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH | G_CULL_BACK | G_FOG);
    for (j = 0; j < ORDERED_ANIMATION_LIGHT_COUNT; j++) {
        g_adSceneAnimationRenderLights[j].direction[0] = 0;
        g_adSceneAnimationRenderLights[j].direction[1] = 0;
        g_adSceneAnimationRenderLights[j].direction[2] = 0;
        g_adSceneAnimationRenderLights[j].color[0] = j == 0 ? ORDERED_ANIMATION_COLOR_MAXIMUM : 0;
        g_adSceneAnimationRenderLights[j].color[1] = j == 0 ? ORDERED_ANIMATION_COLOR_MAXIMUM : 0;
        g_adSceneAnimationRenderLights[j].color[2] = j == 0 ? ORDERED_ANIMATION_COLOR_MAXIMUM : 0;
    }
    g_nSceneAnimationLightingApplied = 0;
    i = 0;
    while (i < count && slots[i]->kind == ORDERED_ANIMATION_SKIP_KIND) {
        i++;
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_CAMERA_KIND; i++) {
        ApplySceneAnimationCamera(slots[i]);
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_TARGET_KIND; i++) {
    }
    for (; i < count && (u32)((u16)slots[i]->kind - ORDERED_ANIMATION_FIRST_LIGHT) <
                            ORDERED_ANIMATION_LIGHT_COUNT;
         i++) {
        UpdateSceneAnimationLight(slots[i]);
    }
    for (; i < count && (u32)((u16)slots[i]->kind - ORDERED_ANIMATION_FIRST_MULTIPART) <
                            ORDERED_ANIMATION_MULTIPART_COUNT;
         i++) {
        RenderSceneAnimationMultipartModel(slots[i]);
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_SPINNING_KIND; i++) {
        RenderSceneAnimationSpinningMesh(slots[i]);
    }
    for (; i < count && (u32)((u16)slots[i]->kind - ORDERED_ANIMATION_FIRST_RESOURCE) <
                            ORDERED_ANIMATION_RESOURCE_COUNT;
         i++) {
        RenderSceneAnimationResourceModel(slots[i]);
    }
    if (g_pDeferredSceneAnimationModel) {
        for (j = i; j < count; j++) {
            if (slots[j]->kind == ORDERED_ANIMATION_EMITTER_KIND &&
                slots[j]->color[1] < ORDERED_ANIMATION_COLOR_MAXIMUM) {
                RenderAnimatedEightParticleEmitter(slots[j]);
            }
        }
        if (g_nSceneAnimationSelectedModel == ORDERED_ANIMATION_LAYERED_SELECTION) {
            RenderSceneAnimationLayeredImage(g_pDeferredSceneAnimationModel);
        } else if (g_nSceneAnimationSelectedModel == ORDERED_ANIMATION_CHEAT_SELECTION) {
            RenderAnimatedCheatCodeLabel(g_pDeferredSceneAnimationModel);
        }
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_SCROLLING_KIND; i++) {
        RenderSceneAnimationScrollingTextureMesh(slots[i]);
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_BILLBOARD_KIND; i++) {
        RenderAnimatedCameraFacingBillboard(slots[i]);
    }
    while (i < count && slots[i]->kind == ORDERED_ANIMATION_EMITTER_KIND) {
        if (g_pDeferredSceneAnimationModel &&
            slots[i]->color[1] < ORDERED_ANIMATION_COLOR_MAXIMUM) {
            i++;
            continue;
        }
        RenderAnimatedEightParticleEmitter(slots[i]);
        i++;
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_DIRECTIONAL_KIND; i++) {
        RenderAnimatedDirectionalTexturedQuad(slots[i]);
    }
    for (; i < count && slots[i]->kind == ORDERED_ANIMATION_FLARE_KIND; i++) {
        RenderAnimatedLensFlareSource(slots[i]);
    }
}
