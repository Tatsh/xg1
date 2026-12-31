#include "n64/track/portal.h"

void UpdateTrackPortalEndpoint(TrackPortalEndpoint *object, void *previous) {
    UpdatePortalTransitState(&object->transit, object->transit.paired, object->position);
}
