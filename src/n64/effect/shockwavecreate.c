#include "n64/audio/sound.h"
#include "n64/effect/areaexplosioncreate.h"
#include "n64/effect/beamemitter.h"
#include "n64/effect/shockwaveburst.h"
#include "n64/effect/shockwaveupdate.h"
#include "n64/track/recoveryportal.h"
#include "n64/weapon/weaponupdate.h"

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
    StaggeredShockwaveBurstPrefixCandidate *slot;
    StaggeredShockwaveBurstPrefixCandidate *burst;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register f32 maximumScale __asm__("$f2");
    register f32 minimumDamage __asm__("$f4");
    register f32 maximumDamage __asm__("$f6");
#else
    f32 maximumScale;
    f32 minimumDamage;
    f32 maximumDamage;
#endif
    s32 i;

    slot = AllocateCombatEffectSlot(SHOCKWAVE_CREATE_POOL_KIND);
    if (slot == 0) {
        return 0;
    }
    slot->update = UpdateStaggeredShockwaveBurst;
    slot->render = RenderStaggeredShockwaveBurst;
    slot->renderFlags = SHOCKWAVE_CREATE_RENDER_FLAGS;
    slot->position[0] = position[0];
    slot->position[1] = position[1];
    slot->position[2] = position[2];
    burst = slot;
    burst->upVector[0] = up[1];
    burst->upVector[1] = up[2];
    burst->upVector[2] = up[3];
    burst->forwardDirection[0] = forward[0];
    burst->forwardDirection[1] = forward[1];
    burst->forwardDirection[2] = forward[2];
    for (i = 0; i < SHOCKWAVE_PULSE_COUNT; i++) {
        slot->pulseTextureSetups[i] = g_adAreaExplosionBeamMaterial;
        slot->pulsePhases[i] = SHOCKWAVE_PULSE_WAITING;
        slot->pulseScales[i] = SHOCKWAVE_INITIAL_PULSE_SCALE;
        slot->pulseOpacities[i] = SHOCKWAVE_CREATE_INITIAL_PULSE_OPACITY;
        slot->pulseWeights[i] = 0;
        slot->pulseDelays[i] = (f32)(i * SHOCKWAVE_CREATE_PULSE_DELAY_STEP);
        slot->pulseMaximumScales[i] = SHOCKWAVE_INITIAL_MAXIMUM_PULSE_SCALE;
    }
    maximumScale = SHOCKWAVE_FINAL_MAXIMUM_PULSE_SCALE;
    minimumDamage = SHOCKWAVE_MINIMUM_DAMAGE;
    maximumDamage = SHOCKWAVE_MAXIMUM_DAMAGE;
    burst->pulseMaximumScales[SHOCKWAVE_PULSE_COUNT - 1] = maximumScale;
    burst->pulsePhases[SHOCKWAVE_PULSE_COUNT - 1] = SHOCKWAVE_PULSE_OSCILLATING;
    burst->pulseTextureSetups[SHOCKWAVE_PULSE_COUNT - 1] = g_adShockwavePulseMaterial;
    burst->impactPending = SHOCKWAVE_CREATE_INITIAL_IMPACT_PENDING;
    burst->storedOption = storedOption;
    burst->minimumDamage = minimumDamage;
    burst->maximumDamage = maximumDamage;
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
