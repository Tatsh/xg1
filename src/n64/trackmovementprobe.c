#include "n64/drafts/levelresources.h"
#include "n64/drafts/racerphysics.h"
#include "n64/drafts/trackcollisiongeometry.h"

void RunActiveTrackMovementProbe(f32 *previous,
                                 f32 *position,
                                 s32 radius,
                                 RacerMovementContactCandidate *contact) {
    QuerySweptTrackCollision(g_pLevelRuntime->dataRoot, previous, position, radius, contact);
}
