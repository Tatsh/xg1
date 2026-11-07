#include "scorepickup.h"

void RenderStaticScoreCollectible(const RacerCameraState *camera,
                                  StaticScoreCollectible *object,
                                  s32 bufferIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(camera->eyePosition, &object->pickup, object->position, bufferIndex);
}

void RenderDroppedRacerScorePickup(const RacerCameraState *camera,
                                   DroppedScoreCollectible *object,
                                   s32 bufferIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(camera->eyePosition, &object->pickup, object->position, bufferIndex);
}

void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous) {
    UpdateScorePickupState(&object->pickup, object->position);
}

void ResetSharedScorePickupArtwork(void) {
    g_pSharedScorePickupArtwork = 0;
}
