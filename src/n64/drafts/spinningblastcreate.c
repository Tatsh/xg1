#include "n64/combateffect.h"
#include "n64/drafts/areaexplosionupdate.h"
#include "n64/drafts/spinningblast.h"
#include "n64/drafts/spinningblastupdate.h"
#include "n64/recoveryportal.h"
#include "n64/sound.h"

s32 CreateSpinningAreaBlast(f32 position[3], f32 direction[4], s32 unusedOpacity, s32 kind) {
    AreaExplosion *object;

    object = AllocateCombatEffectSlot(SPINNING_BLAST_POOL_KIND);
    if (object == 0) {
        return 0;
    }
    object->update = UpdateSpinningAreaBlast;
    object->render = RenderSpinningAreaBlast;
    object->renderFlags = SPINNING_BLAST_RENDER_FLAGS;
    object->position[0] = position[0];
    object->position[1] = position[1];
    object->position[2] = position[2];
    object->debrisAcceleration[0] = direction[1];
    object->debrisAcceleration[1] = direction[2];
    object->debrisAcceleration[2] = direction[3];
    object->shellOpacity = AREA_EXPLOSION_ALPHA_MAX;
    object->shellModel = g_adAreaExplosionProjectileMaterial;
    object->radius = g_flSpinningBlastInitialRadius;
    object->expansionWeight = 0;
    object->shellPhase = AREA_UPDATE_INITIAL_SHELL;
    object->maximumRadius = g_flSpinningBlastMaximumRadius;
    object->minimumDamage = g_flSpinningBlastMinimumDamage;
    object->maximumDamage = g_flSpinningBlastMaximumDamage;
    object->kind = kind;
    object->expansionProgress = 0;
    PlaySpatialSoundWithParameters(position[0],
                                   position[1],
                                   position[2],
                                   0,
                                   0,
                                   0,
                                   SPINNING_BLAST_SOUND_SAMPLE,
                                   SPINNING_BLAST_SOUND_ALL_LISTENERS,
                                   SPINNING_BLAST_SOUND_VOLUME);
    (void)unusedOpacity;
    return 1;
}
