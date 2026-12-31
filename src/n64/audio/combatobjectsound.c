#include "n64/audio/sound.h"
#include "n64/audio/spatialsound.h"
#include "n64/audio/spatialsoundlifecycle.h"
#include "n64/weapon/weaponprojectile.h"

enum { COMBAT_OBJECT_SOUND_KEEP_WHEN_SILENT = 0 };

s32 HandleCombatObjectSpatialSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2) {
    RacerWeaponProjectileCandidate *object;

    object = (RacerWeaponProjectileCandidate *)userData1;
    if (object != 0) {
        return HandleSpatialSoundLifecycle(event,
                                           slot,
                                           object->position.values,
                                           object->velocity.values,
                                           SPATIAL_SOUND_NEAREST_LISTENER,
                                           COMBAT_OBJECT_SOUND_KEEP_WHEN_SILENT,
                                           &object->soundHandle);
    }
    return HandleSpatialSoundLifecycle(
        event, slot, 0, 0, SPATIAL_SOUND_NEAREST_LISTENER, COMBAT_OBJECT_SOUND_KEEP_WHEN_SILENT, 0);
}
