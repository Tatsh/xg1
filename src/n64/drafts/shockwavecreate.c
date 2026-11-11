#include "n64/drafts/areaexplosioncreate.h"
#include "n64/drafts/beamemitter.h"
#include "n64/drafts/shockwaveburst.h"
#include "n64/recoveryportal.h"
#include "n64/sound.h"

enum {
    SHOCKWAVE_CREATE_POOL_KIND = 57,
    SHOCKWAVE_CREATE_RENDER_FLAGS = 1,
    SHOCKWAVE_CREATE_INITIAL_IMPACT_PENDING = 1,
    SHOCKWAVE_CREATE_INITIAL_PULSE_OPACITY = 255,
    SHOCKWAVE_CREATE_PULSE_DELAY_STEP = 6,
    SHOCKWAVE_CREATE_SOUND_SAMPLE = 37,
    SHOCKWAVE_CREATE_SOUND_ALL_LISTENERS = -1,
    SHOCKWAVE_CREATE_SOUND_VOLUME = 0xe000
};

s32 CreateStaggeredShockwaveBurst(
    f32 position[3], f32 up[4], f32 forward[3], u32 unusedTriggeringRacerMask, s32 storedOption) {
    StaggeredShockwaveBurstPrefixCandidate *object;
    s32 i;
    s32 delay;

    object = AllocateCombatEffectSlot(SHOCKWAVE_CREATE_POOL_KIND);
    if (object == 0) {
        return 0;
    }
    object->update = UpdateStaggeredShockwaveBurst;
    object->render = RenderStaggeredShockwaveBurst;
    object->renderFlags = SHOCKWAVE_CREATE_RENDER_FLAGS;
    object->position[0] = position[0];
    object->position[1] = position[1];
    object->position[2] = position[2];
    object->upVector[0] = up[1];
    object->upVector[1] = up[2];
    object->upVector[2] = up[3];
    object->forwardDirection[0] = forward[0];
    object->forwardDirection[1] = forward[1];
    object->forwardDirection[2] = forward[2];
    delay = 0;
    for (i = 0; i < SHOCKWAVE_PULSE_COUNT; i++) {
        object->pulseTextureSetups[i] = g_adAreaExplosionBeamMaterial;
        object->pulsePhases[i] = SHOCKWAVE_PULSE_WAITING;
        object->pulseScales[i] = g_flShockwaveInitialPulseScale;
        object->pulseOpacities[i] = SHOCKWAVE_CREATE_INITIAL_PULSE_OPACITY;
        object->pulseWeights[i] = 0;
        object->pulseDelays[i] = (f32)delay;
        object->pulseMaximumScales[i] = g_flShockwaveInitialMaximumPulseScale;
        delay += SHOCKWAVE_CREATE_PULSE_DELAY_STEP;
    }
    object->pulseMaximumScales[SHOCKWAVE_PULSE_COUNT - 1] = g_flShockwaveFinalMaximumPulseScale;
    object->pulsePhases[SHOCKWAVE_PULSE_COUNT - 1] = SHOCKWAVE_PULSE_OSCILLATING;
    object->pulseTextureSetups[SHOCKWAVE_PULSE_COUNT - 1] = g_adShockwavePulseMaterial;
    object->impactPending = SHOCKWAVE_CREATE_INITIAL_IMPACT_PENDING;
    object->storedOption = storedOption;
    object->minimumDamage = g_flShockwaveMinimumDamage;
    object->maximumDamage = g_flShockwaveMaximumDamage;
    PlaySpatialSoundWithParameters(position[0],
                                   position[1],
                                   position[2],
                                   0,
                                   0,
                                   0,
                                   SHOCKWAVE_CREATE_SOUND_SAMPLE,
                                   SHOCKWAVE_CREATE_SOUND_ALL_LISTENERS,
                                   SHOCKWAVE_CREATE_SOUND_VOLUME);
    (void)unusedTriggeringRacerMask;
    return 1;
}
