#include "n64/combateffect.h"
#include "n64/scorepickup.h"

void UpdateStaticScoreCollectible(StaticScoreCollectible *object, void *previous) {
    UpdateScorePickupState(&object->pickup, object->position);
}

void RenderStaticScoreCollectible(const RacerCameraState *camera,
                                  StaticScoreCollectible *object,
                                  s32 bufferIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    RenderScorePickupArtwork(camera->eyePosition, &object->pickup, object->position, bufferIndex);
}
