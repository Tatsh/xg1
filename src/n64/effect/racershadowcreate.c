#include "n64/effect/racershadow.h"
#include "n64/scene/sceneallocation.h"

s32 CreateRacerProjectedShadow(RacerPhysicsStateCandidate *racer) {
    RacerProjectedShadow *shadow;
    u8 *texture;
    u32 frame;

    shadow = AllocateSceneObject(sizeof(*shadow));
    if (shadow == 0) {
        return -1;
    }
    shadow->scene.update = (SceneObjectUpdate *)UpdateRacerShadowTracking;
    shadow->forwardDirection.values[0] = 0.0f;
    shadow->forwardDirection.values[1] = 0.0f;
    shadow->normal.values[0] = 0.0f;
    shadow->normal.values[2] = 0.0f;
    shadow->scene.render = (SceneObjectRender *)RenderRacerProjectedShadow;
    shadow->forwardDirection.values[2] = 1.0f;
    shadow->normal.values[1] = 0.7f;
    shadow->flags |= RACER_SHADOW_SCENE_ENABLED;
    shadow->position = *(RacerShadowVector *)racer->chassisEndpoints[1];
    shadow->racer = racer;
    shadow->forwardDirection = *(RacerShadowVector *)racer->weaponAimDirection;
    shadow->remainingDelayTicks = RACER_SHADOW_STABLE_CONTACT_FRAMES;
    shadow->enabled = 0;
    shadow->color[0] = 0;
    shadow->color[1] = 0;
    shadow->color[2] = 0;
    shadow->color[3] = RACER_SHADOW_INITIAL_OPACITY;
    texture = g_apRacerShadowTextures[racer->vehicleParameters->vehicleIndex];
    frame = g_dwRaceHudRenderFrameCounter;
    shadow->cachedRenderFrame = frame - 1;
    shadow->texture = texture;
    return 0;
}
