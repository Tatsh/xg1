#include "n64/drafts/portalmembrane.h"
#include "n64/drafts/trackportalload.h"
#include "n64/graphicsmemory.h"
#include "n64/recoveryportal.h"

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
