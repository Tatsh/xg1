#include "n64/track/pathclassify.h"

#include "common/vector.h"

#define TRACK_SEGMENT_UP_SCALE (1.0f / 4096.0f)

s32 ClassifyPointAlongTrackSegment(f32 *position,
                                   TrackPathNodeCandidate *first,
                                   TrackPathNodeCandidate *second,
                                   TrackPathNodeCandidate *third) {
    f32 firstSide[3], secondSide[3];
    f32 firstForward[3], secondForward[3];
    f32 relative[3], direction[3];
    f32 upX, upY, upZ;

    upX = first->upVector[0] * TRACK_SEGMENT_UP_SCALE;
    upY = first->upVector[1] * TRACK_SEGMENT_UP_SCALE;
    upZ = first->upVector[2] * TRACK_SEGMENT_UP_SCALE;
    relative[0] = upX;
    relative[1] = upY;
    relative[2] = upZ;
    direction[0] = second->position[0] - first->position[0];
    direction[1] = second->position[1] - first->position[1];
    direction[2] = second->position[2] - first->position[2];
    CrossProductWithXAxisFallback(relative, direction, firstSide);
    CrossProductWithXAxisFallback(firstSide, relative, firstForward);
    relative[0] = position[0] - first->position[0];
    relative[1] = position[1] - first->position[1];
    relative[2] = position[2] - first->position[2];
    if (DotProduct3(relative, firstForward) < 0) {
        return -1;
    }

    upX = second->upVector[0] * TRACK_SEGMENT_UP_SCALE;
    upY = second->upVector[1] * TRACK_SEGMENT_UP_SCALE;
    upZ = second->upVector[2] * TRACK_SEGMENT_UP_SCALE;
    relative[0] = upX;
    relative[1] = upY;
    relative[2] = upZ;
    direction[0] = third->position[0] - second->position[0];
    direction[1] = third->position[1] - second->position[1];
    direction[2] = third->position[2] - second->position[2];
    CrossProductWithXAxisFallback(relative, direction, secondSide);
    CrossProductWithXAxisFallback(secondSide, relative, secondForward);
    relative[0] = position[0] - second->position[0];
    relative[1] = position[1] - second->position[1];
    relative[2] = position[2] - second->position[2];
    if (DotProduct3(relative, secondForward) > 0) {
        return 1;
    }
    return 0;
}
