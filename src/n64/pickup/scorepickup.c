#include "n64/pickup/scorepickup.h"

#include "n64/effect/combateffect.h"

void UpdateDroppedRacerScorePickup(DroppedScoreCollectible *object, void *previous) {
    UpdateScorePickupState(&object->pickup, object->position);
    if (object->pickup.phase == SCORE_PICKUP_AVAILABLE &&
        object->pickup.phaseProgress > DROPPED_SCORE_LIFETIME_TICKS) {
        object->pickup.phase = SCORE_PICKUP_EXPIRING;
        object->pickup.phaseProgress = SCORE_PICKUP_FULL_PROGRESS;
        return;
    }
    if (object->pickup.phase == SCORE_PICKUP_HIDDEN) {
        g_nCombatEffectRemovalRequested = COMBAT_EFFECT_REMOVAL_REQUESTED;
    }
}

void RenderDroppedRacerScorePickup(const RacerCameraState *camera,
                                   DroppedScoreCollectible *object,
                                   s32 bufferIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(camera->eyePosition, &object->pickup, object->position, bufferIndex);
}
