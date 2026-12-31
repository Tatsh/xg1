#include "n64/effect/beamemitter.h"
#include "n64/effect/beamemitterrender.h"
#include "n64/effect/combateffect.h"
#include "n64/graphics/lighting.h"
#include "n64/track/recoveryportal.h"

enum {
    BEAM_EMITTER_POOL_ACTIVE = 1,
    BEAM_EMITTER_SHORT_LIFETIME = 0x708,
    BEAM_EMITTER_LONG_LIFETIME = 0x1c20,
    BEAM_EMITTER_INITIAL_COLOR_CONTROL = 0x80
};

#define BEAM_EMITTER_LAUNCH_HEIGHT 3.0
#define BEAM_EMITTER_INITIAL_VALUE 0.1f
#define BEAM_EMITTER_INITIAL_SCALE 0.5f
#define BEAM_EMITTER_INITIAL_HEALTH 40.0f

static __inline__ DeployableBeamEmitterPrefixCandidate *AllocateBeamEmitterSlot(void) {
    DeployableBeamEmitterPrefixCandidate *object = g_pFreeCombatEffects;
    void *next;
    void *active;
    s32 freeCount;

    if (!object) {
        return 0;
    }
    next = object->next;
    active = g_pActiveCombatEffects;
    freeCount = g_nFreeCombatEffectSlots;
    g_pActiveCombatEffects = object;
    object->flags = 0;
    object->poolKind = 0;
    object->displayListStart = 0;
    g_pFreeCombatEffects = next;
    object->next = active;
    g_nFreeCombatEffectSlots = freeCount - 1;
    return object;
}

void CreateDeployableBeamEmitter(RacerPhysicsStateCandidate *racer, f32 position[3]) {
    DeployableBeamEmitterPrefixCandidate *slot = AllocateBeamEmitterSlot();
    DeployableBeamEmitterPrefixCandidate *object;

    if (!slot) {
        return;
    }
    slot->flags = BEAM_EMITTER_POOL_ACTIVE;
    slot->update = UpdateDeployableBeamEmitter;
    slot->render = RenderDeployableBeamEmitter;

    object = slot;
    __builtin_memcpy(
        object->forwardDirection, racer->weaponAimDirection, sizeof(object->forwardDirection));
    object->velocity[0] = racer->gravity.acceleration[0];
    object->velocity[1] = racer->gravity.acceleration[1];
    object->velocity[2] = racer->gravity.acceleration[2];
    object->position[0] = position[0];
    object->position[1] = (f64)position[1] + BEAM_EMITTER_LAUNCH_HEIGHT;
    object->position[2] = position[2];
    object->modelOffset[0] = 0;
    object->modelOffset[1] = 0;
    object->modelOffset[2] = 0;
    object->unrecoveredTravelValue = 0;
    object->unrecoveredInitialValue = BEAM_EMITTER_INITIAL_VALUE;
    if (g_nFinishDetectionDisabled) {
        object->remainingActiveTicks = BEAM_EMITTER_SHORT_LIFETIME;
    } else {
        object->remainingActiveTicks = BEAM_EMITTER_LONG_LIFETIME;
    }
    object->phase = BEAM_EMITTER_TRAVELLING;
    object->radius = 0;
    object->modelScale = BEAM_EMITTER_INITIAL_SCALE;
    object->path = racer->trackProbe.path;
    object->rotationDegrees = 0;
    object->triggeringRacerMask = 0;
    InitializePairedLightSets(&object->lighting);
    object->color[0] = BEAM_EMITTER_INITIAL_RED;
    object->color[1] = BEAM_EMITTER_INITIAL_GREEN;
    object->pulseAngle = 0;
    object->color[2] = 0;
    object->unrecoveredColorControl = BEAM_EMITTER_INITIAL_COLOR_CONTROL;
    object->health = BEAM_EMITTER_INITIAL_HEALTH;
}
