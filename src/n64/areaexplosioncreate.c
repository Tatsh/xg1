#include "n64/areaexplosioncreate.h"

#include "common/libultra/include/memory.h"
#include "common/random.h"
#include "n64/drafts/areaexplosionupdate.h"
#include "n64/drafts/weaponprojectile.h"
#include "n64/recoveryportal.h"
#include "n64/sound.h"

s32 CreateAreaExplosionWithDebris(f32 position[3], f32 direction[4], s32 excludedMask, s32 kind) {
    AreaExplosion *slot = AllocateCombatEffectSlot(AREA_CREATE_POOL_KIND);
    AreaExplosion *object;
    f32 scale;
    f32 speed;
    s32 i;

    if (!slot) {
        return 0;
    }
    slot->update = UpdateAreaExplosionWithDebris;
    slot->render = RenderAreaExplosionWithDebris;
    slot->renderFlags = AREA_CREATE_RENDER_FLAGS;
    slot->position[0] = position[0];
    slot->position[1] = position[1];
    slot->position[2] = position[2];
    object = slot;
    object->debrisAcceleration[0] = direction[1];
    object->debrisAcceleration[1] = direction[2];
    object->debrisAcceleration[2] = direction[3];
    object->radius = AREA_EXPLOSION_INITIAL_RADIUS;
    object->shellPhase = AREA_UPDATE_INITIAL_SHELL;
    object->shellOpacity = AREA_EXPLOSION_ALPHA_MAX;
    switch (kind) {
    case AREA_CREATE_BEAM_KIND:
    case PROJECTILE_HOMING_FIRST:
    case PROJECTILE_HOMING_FIRST + 1:
    case PROJECTILE_HOMING_FIRST + 2:
    case PROJECTILE_HOMING_FIRST + 3:
    case PROJECTILE_HOMING_LAST:
        object->shellModel = g_adAreaExplosionBeamMaterial;
        object->maximumRadius = AREA_EXPLOSION_BEAM_RADIUS;
        break;
    case PROJECTILE_TRACK_IMPACT_FIRST:
    case PROJECTILE_TRACK_IMPACT_FIRST + 1:
    case PROJECTILE_TRACK_IMPACT_FIRST + 2:
    case PROJECTILE_TRACK_IMPACT_FIRST + 3:
    case PROJECTILE_TRACK_IMPACT_LAST:
    case PROJECTILE_FORMATION_FIRST:
    case PROJECTILE_FORMATION_FIRST + 1:
    case PROJECTILE_FORMATION_FIRST + 2:
    case PROJECTILE_FORMATION_FIRST + 3:
    case PROJECTILE_FORMATION_LAST:
        object->shellModel = g_adAreaExplosionProjectileMaterial;
        object->maximumRadius = AREA_EXPLOSION_TRACK_IMPACT_RADIUS;
        break;
    case PROJECTILE_STRAIGHT_FIRST:
    case PROJECTILE_STRAIGHT_LAST:
        object->shellModel = g_adAreaExplosionProjectileMaterial;
        object->maximumRadius = AREA_EXPLOSION_STRAIGHT_RADIUS;
        break;
    case AREA_EXPLOSION_TRIPLE_SHELL_FIRST:
    case AREA_EXPLOSION_TRIPLE_SHELL_FIRST + 1:
    case AREA_EXPLOSION_TRIPLE_SHELL_FIRST + 2:
    case AREA_EXPLOSION_TRIPLE_SHELL_LAST:
    case AREA_CREATE_TRACK_DEFEAT_KIND:
        object->shellModel = g_adAreaExplosionProjectileMaterial;
        object->maximumRadius = AREA_EXPLOSION_SEQUENTIAL_RADIUS;
        break;
    }
    switch (kind) {
    case AREA_CREATE_BEAM_KIND:
        object->minimumDamage = AREA_EXPLOSION_BEAM_MINIMUM_DAMAGE;
        object->maximumDamage = AREA_EXPLOSION_BEAM_MAXIMUM_DAMAGE;
        break;
    case PROJECTILE_HOMING_FIRST:
    case PROJECTILE_HOMING_FIRST + 1:
    case PROJECTILE_HOMING_FIRST + 2:
    case PROJECTILE_HOMING_FIRST + 3:
    case PROJECTILE_HOMING_LAST:
        object->minimumDamage = 0;
        object->maximumDamage = AREA_EXPLOSION_HOMING_MAXIMUM_DAMAGE;
        break;
    case PROJECTILE_TRACK_IMPACT_FIRST:
    case PROJECTILE_TRACK_IMPACT_FIRST + 1:
    case PROJECTILE_TRACK_IMPACT_FIRST + 2:
    case PROJECTILE_TRACK_IMPACT_FIRST + 3:
    case PROJECTILE_TRACK_IMPACT_LAST:
        object->minimumDamage = 0;
        object->maximumDamage = AREA_EXPLOSION_TRACK_IMPACT_MAXIMUM_DAMAGE;
        break;
    case PROJECTILE_FORMATION_FIRST:
    case PROJECTILE_FORMATION_FIRST + 1:
    case PROJECTILE_FORMATION_FIRST + 2:
    case PROJECTILE_FORMATION_FIRST + 3:
    case PROJECTILE_FORMATION_LAST:
        object->minimumDamage = AREA_EXPLOSION_FORMATION_MINIMUM_DAMAGE;
        object->maximumDamage = AREA_EXPLOSION_FORMATION_MAXIMUM_DAMAGE;
        break;
    case PROJECTILE_STRAIGHT_FIRST:
    case PROJECTILE_STRAIGHT_LAST:
        object->minimumDamage = 0;
        object->maximumDamage = AREA_EXPLOSION_STRAIGHT_MAXIMUM_DAMAGE;
        break;
    case AREA_EXPLOSION_TRIPLE_SHELL_FIRST:
    case AREA_EXPLOSION_TRIPLE_SHELL_FIRST + 1:
    case AREA_EXPLOSION_TRIPLE_SHELL_FIRST + 2:
    case AREA_EXPLOSION_TRIPLE_SHELL_LAST:
        object->minimumDamage = 0;
        object->maximumDamage = AREA_EXPLOSION_SEQUENTIAL_MAXIMUM_DAMAGE;
        break;
    case AREA_CREATE_TRACK_DEFEAT_KIND:
        object->minimumDamage = 0;
        object->maximumDamage = 0;
        break;
    }
    scale = (f64)object->maximumRadius * AREA_EXPLOSION_RADIUS_TO_DEBRIS_SCALE;
    object->expansionWeight = 0;
    speed = scale * AREA_EXPLOSION_DEBRIS_SPEED_SCALE;
    for (i = 0; i < AREA_EXPLOSION_DEBRIS_COUNT; i++) {
        object->debrisVelocities[i][0] = g_adAreaExplosionDebrisLaunchDirections[i][0] * speed;
        object->debrisVelocities[i][1] = g_adAreaExplosionDebrisLaunchDirections[i][1] * speed;
        object->debrisVelocities[i][2] = g_adAreaExplosionDebrisLaunchDirections[i][2] * speed;
        memcpy(object->debrisPositions[i], slot->position, sizeof(slot->position));
        object->debrisAngles[i][0] = 0;
        object->debrisAngles[i][1] = 0;
        object->debrisAngles[i][2] = 0;
        object->debrisModels[i] = g_apAreaExplosionDebrisModels[i];
    }
    object->remainingDebrisFrames = AREA_CREATE_DEBRIS_FRAMES;
    object->debrisPhase = AREA_UPDATE_EXPANDING_DEBRIS;
    object->includedRacerMask = 0;
    for (i = 0; i < g_nCollisionRacerLimit; i++) {
        if (!((excludedMask >> i) & 1)) {
            object->includedRacerMask |= 1U << i;
        }
    }
    object->kind = kind;
    object->expansionProgress = 0;
    object->texturePhase = GenerateBoundedGameRandom(AREA_EXPLOSION_RANDOM_ANGLE_BOUND);
    object->debrisOpacity = AREA_EXPLOSION_ALPHA_MAX;
    PlaySpatialSoundWithParameters(position[0],
                                   position[1],
                                   position[2],
                                   0,
                                   0,
                                   0,
                                   AREA_CREATE_SOUND_SAMPLE,
                                   AREA_CREATE_SOUND_ALL_LISTENERS,
                                   AREA_CREATE_SOUND_VOLUME);
    return 1;
}
