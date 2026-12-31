#include "n64/track/trackplane.h"

#include "common/vector.h"

s32 IsPointOnNonnegativeSideOfTrackPlane(const TrackPlane *plane, f32 x, f32 y, f32 z) {
    f32 offset[3];
    f32 normal[3];

    if (!plane) {
        return 0;
    }
    offset[0] = x - plane->origin[0];
    offset[1] = y - plane->origin[1];
    offset[2] = z - plane->origin[2];
    normal[0] = plane->normal[0];
    normal[1] = plane->normal[1];
    normal[2] = plane->normal[2];
    if (DotProduct3(offset, normal) < 0.0f) {
        return 0;
    }
    return 1;
}
