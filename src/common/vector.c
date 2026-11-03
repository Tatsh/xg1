#include "vector.h"

f32 DotProduct3(const f32 first[3], const f32 second[3]) {
    return first[0] * second[0] + first[1] * second[1] + first[2] * second[2];
}

f32 DotTrackCollisionVectors(const f32 first[3], const f32 second[3]) {
    return first[0] * second[0] + first[1] * second[1] + first[2] * second[2];
}
