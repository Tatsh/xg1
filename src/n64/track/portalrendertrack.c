#include "n64/runtime/graphicsmemory.h"
#include "n64/track/portalmembrane.h"
#include "n64/track/recoveryportal.h"
#include "n64/track/trackportalload.h"

void RenderTrackPortalEndpoint(const RacerCameraState *camera,
                               TrackPortalEndpoint *object,
                               s32 bufferIndex) {
    object->displayListStart = g_pAlternateDisplayListCursor;
    if (object->transit.phase == PORTAL_DORMANT) {
        gSPEndDisplayList(g_pAlternateDisplayListCursor++);
    } else {
        RenderPortalMembrane(camera, &object->transit, bufferIndex);
    }
}
