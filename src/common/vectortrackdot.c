#include "common/vector.h"

#ifndef XG1_TRACK_COLLISION_DOT_DEFINITION
#define XG1_TRACK_COLLISION_DOT_DEFINITION
#endif

XG1_TRACK_COLLISION_DOT_DEFINITION f32 DotTrackCollisionVectors(const f32 first[3],
                                                                const f32 second[3]) {
    return first[0] * second[0] + first[1] * second[1] + first[2] * second[2];
}
