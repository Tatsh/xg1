#include "n64/race/racerphysics.h"
#include "n64/resource/levelresources.h"
#include "n64/track/segmentgrid.h"
#include "n64/track/trackcollisiongeometry.h"
#include "n64/track/twosidedgrid.h"
#include "n64/weapon/weaponupdate.h"

void RunActiveTrackMovementProbe(f32 *previous,
                                 f32 *position,
                                 s32 radius,
                                 RacerMovementContactCandidate *contact) {
    QuerySweptTrackCollision(g_pLevelRuntime->dataRoot,
                             (TrackCollisionVectorCandidate *)previous,
                             (TrackCollisionVectorCandidate *)position,
                             radius,
                             contact);
}

s32 ResolveCurrentTrackSegmentCollision(f32 start[3], f32 end[3], f32 normal[3]) {
    return ResolveSegmentThroughTrackCollisionGrid(g_pLevelRuntime->dataRoot, start, end, normal);
}

void QueryCurrentTrackTwoSidedCrossings(f32 *front, f32 *rear, f32 *correction) {
    QueryTwoSidedCrossingsInTrackGrid(g_pLevelRuntime->dataRoot, front, rear, correction);
}
