#include "n64/runtime/graphicsmemory.h"
#include "n64/track/portalmembrane.h"
#include "n64/track/recoveryportal.h"

void RenderRacerPortalEndpoint(RacerCameraState *camera,
                               RacerPortalEndpointPrefix *endpoint,
                               s32 bufferIndex) {
    endpoint->displayListStart = g_pAlternateDisplayListCursor;
    if (endpoint->transit.phase == PORTAL_DORMANT) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    } else {
        RenderPortalMembrane(camera, &endpoint->transit, bufferIndex);
    }
}
