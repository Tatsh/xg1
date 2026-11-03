#include "scorepickup.h"

void RenderStaticScoreCollectible(const f32 cameraPosition[3],
                                  StaticScoreCollectible *object,
                                  s32 viewIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(cameraPosition, &object->pickup, object->position, viewIndex);
}

void RenderDroppedRacerScorePickup(const f32 cameraPosition[3],
                                   DroppedScoreCollectible *object,
                                   s32 viewIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(cameraPosition, &object->pickup, object->position, viewIndex);
}

void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous) {
    UpdateScorePickupState(&object->pickup, object->position);
}

void ResetSharedScorePickupArtwork(void) {
    g_pSharedScorePickupArtwork = 0;
}
