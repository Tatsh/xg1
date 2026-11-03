#include "scorepickup.h"

void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous) {
    UpdateScorePickupState(&object->pickup, object->position);
}

void ResetSharedScorePickupArtwork(void) {
    g_pSharedScorePickupArtwork = 0;
}
