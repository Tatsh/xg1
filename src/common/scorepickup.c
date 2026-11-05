#include "scorepickup.h"

void RenderStaticScoreCollectible(const RacerCameraState *camera,
                                  StaticScoreCollectible *object,
                                  s32 viewIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(camera->eyePosition, &object->pickup, object->position, viewIndex);
}

void RenderDroppedRacerScorePickup(const RacerCameraState *camera,
                                   DroppedScoreCollectible *object,
                                   s32 viewIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(camera->eyePosition, &object->pickup, object->position, viewIndex);
}

void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous) {
    UpdateScorePickupState(&object->pickup, object->position);
}

void ResetSharedScorePickupArtwork(void) {
    g_pSharedScorePickupArtwork = 0;
}
