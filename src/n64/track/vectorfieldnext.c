#include "common/vector.h"
#include "n64/resource/levelresources.h"
#include "n64/track/spatialfield.h"

s32 FindNextTrackVectorFieldBoundary(f32 x, f32 y, f32 z, s32 currentIndex) {
    f32 delta[3];
    f32 normal[3];
    TrackVectorFieldPlane *boundary;
    s32 index = currentIndex;
    s32 skip;

    do {
        index++;
        if (index == g_pLevelRuntime->dataRoot->vectorFieldLastIndex + 1) {
            index = TRACK_VECTOR_FIELD_FIRST_INDEX;
        }
        boundary = g_pLevelRuntime->dataRoot->vectorFields[index].boundary;
        if (boundary == 0) {
            skip = 0;
        } else {
            delta[0] = x - boundary->origin[0];
            delta[1] = y - boundary->origin[1];
            delta[2] = z - boundary->origin[2];
            normal[0] = boundary->normal[0];
            normal[1] = boundary->normal[1];
            normal[2] = boundary->normal[2];
            if (DotProduct3(delta, normal) < 0.0f) {
                skip = 0;
            } else {
                skip = 1;
            }
        }
    } while (skip);
    return index;
}
