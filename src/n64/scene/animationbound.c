#include "n64/scene/animationbound.h"

#include "common/memfill.h"
#include "n64/scene/scene.h"
#include "n64/scene/sceneobjectload.h"

void CreateSceneAnimationBoundObject(s32 kind, SceneAnimationSlot *slot, s32 allocate) {
    SceneAnimationBoundPlacement placement;
    RaceMarkerSceneRecordCandidate billboard;
    s32 index;

    if (!allocate) {
        return;
    }
    if (kind == ANIMATION_BOUND_BILLBOARD || kind == ANIMATION_BOUND_RESOURCE_BILLBOARD ||
        kind == ANIMATION_BOUND_ALTERNATE_BILLBOARD) {
        FillMemoryWithByte_8005DC2C((u8 *)&billboard, 0, sizeof(billboard));
        billboard.kind = RACE_SESSION_MARKER_SCENE_KIND;
        billboard.subtype = 0;
        billboard.extent = g_adAnimationBillboardInitialExtents[0];
        billboard.position = g_adAnimationBillboardInitialPositions[0];
        billboard.sizeFixed16 = 0;
        billboard.texture = slot->kindParameter.artworkVariant + ANIMATION_BOUND_TEXTURE_BASE;
        billboard.color[0] = 0;
        billboard.color[1] = 0;
        billboard.color[2] = 0;
        g_nSceneObjectDetachedAllocation = 1;
        placement.billboard = billboard;
        LoadCameraFacingSceneBillboard(&placement.billboard);
    } else if (kind == ANIMATION_BOUND_EMITTER) {
        placement = g_adAnimationEmitterPlacement[0];
        g_nSceneObjectDetachedAllocation = 1;
        LoadSceneParticleEmitter(&placement.emitter);
        slot->boundObject = g_pLastAllocatedSceneObject;
        slot->lastUpdateTick = g_nSimulationTick - ANIMATION_BOUND_EMITTER_LEAD_TICKS;
        for (index = 0; index < ANIMATION_BOUND_EMITTER_WARMUP; index++) {
            ((SceneObject *)slot->boundObject)->update(slot->boundObject, 0);
        }
        g_nSceneObjectDetachedAllocation = 0;
        return;
    } else if (kind == ANIMATION_BOUND_DIRECTIONAL_QUAD) {
        placement = g_adAnimationDirectionalPlacement[0];
        g_nSceneObjectDetachedAllocation = 1;
        LoadProceduralTextureBillboard(&placement.billboard);
    } else if (kind == ANIMATION_BOUND_FLARE) {
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        register ReusableLensFlarePoolPrefix *pool __asm__("$6") = 0;
        register const void *record __asm__("$4");
        register s32 mode __asm__("$5");
#else
        ReusableLensFlarePoolPrefix *pool = 0;
        const void *record;
        s32 mode;
#endif
        placement = g_adAnimationFlarePlacement[0];
        record = &placement;
        mode = LENS_FLARE_GHOSTS_ONLY;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
        /* Prepare the flare arguments before the detached allocation store. */
        __asm__ volatile("" : : "r"(record), "r"(mode), "r"(pool));
#endif
        g_nSceneObjectDetachedAllocation = 1;
        LoadSceneLensFlareSource(record, mode, pool, 0);
    } else {
        return;
    }
    g_nSceneObjectDetachedAllocation = 0;
    slot->boundObject = g_pLastAllocatedSceneObject;
    slot->lastUpdateTick = g_nSimulationTick;
}
