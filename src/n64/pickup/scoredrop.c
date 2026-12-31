#include "n64/effect/combateffect.h"
#include "n64/pickup/scorepickup.h"
#include "n64/pickup/scorepickupinit.h"
#include "n64/race/racerphysics.h"
#include "n64/scene/scene.h"
#include "n64/track/recoveryportal.h"

void DropRacerScoreItemOnDamage(RacerPhysicsStateCandidate *racer) {
    DroppedScoreCollectible *object;
    f32 blastDirection[4];

    if (racer->score <= 0 ||
        racer->lastScoreDropTick >= g_nSimulationTick - DROPPED_SCORE_MINIMUM_GAP_TICKS) {
        return;
    }
    racer->score--;
    object = AllocateCombatEffectSlot(DROPPED_SCORE_POOL_KIND);
    if (object == 0) {
        return;
    }
    object->update = UpdateDroppedRacerScorePickup;
    object->render = RenderDroppedRacerScorePickup;
    object->renderFlags = DROPPED_SCORE_RENDER_FLAGS;
    object->position[0] = racer->position[0];
    object->position[1] = racer->position[1];
    object->position[2] = racer->position[2];
    InitializeScorePickupPlacement(
        &object->pickup, object->position, 0, 0, 0, g_pSharedScorePickupArtwork);
    object->pickup.phase = SCORE_PICKUP_GROWING;
    object->pickup.phaseProgress = 0;
    object->pickup.excludedRacer = racer;
    object->pickup.exclusionFrames = DROPPED_SCORE_OWNER_EXCLUSION_TICKS;
    blastDirection[1] = -object->pickup.upVector[0];
    blastDirection[2] = -object->pickup.upVector[1];
    blastDirection[3] = -object->pickup.upVector[2];
    CreateSpinningAreaBlast(
        object->position, blastDirection, DROPPED_SCORE_BLAST_OPACITY, DROPPED_SCORE_BLAST_KIND);
    racer->lastScoreDropTick = g_nSimulationTick;
}
