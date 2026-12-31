#include "n64/audio/spatialsound.h"
#include "n64/scene/scene.h"
#include "n64/weapon/weaponprojectile.h"

/** Listener distance used for starting a projectile sound, in world units. */
#define PROJECTILE_ENGINE_SOUND_RANGE 28672.0f

void UpdateObjectEngineSfx(RacerWeaponProjectileCandidate *object) {
    if (object->soundHandle < 0 && g_nSimulationTick % PROJECTILE_ENGINE_SOUND_REFRESH_TICKS == 0 &&
        IsPointWithinAudioListenerRange(object->position.values, PROJECTILE_ENGINE_SOUND_RANGE)) {
        object->soundHandle = QueueCallbackSoundEffect(
            PROJECTILE_ENGINE_SOUND_SAMPLE, HandleCombatObjectSpatialSound, (u32)object, 0);
    }
}
