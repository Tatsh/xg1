#include "n64/track/savedpathframe.h"

void RefreshTrackProbeFrameAtSavedFraction(TrackPathProbeCandidate *probe,
                                           TrackPathNodeCandidate *first,
                                           TrackPathNodeCandidate *second,
                                           TrackPathNodeCandidate *third,
                                           s32 sample) {
    f32 firstSide[3], secondSide[3], firstForward[3], secondForward[3], up[3], displacement[3];
    f32 fraction, negativeWidth, positiveWidth;
    f32 upX, upY, upZ;

    upX = first->upVector[0];
    upY = first->upVector[1];
    upZ = first->upVector[2];
    upX *= SAVED_PATH_FRAME_UP_SCALE;
    upY *= SAVED_PATH_FRAME_UP_SCALE;
    upZ *= SAVED_PATH_FRAME_UP_SCALE;
    up[0] = upX;
    up[1] = upY;
    up[2] = upZ;
    displacement[0] = second->position[0] - first->position[0];
    displacement[1] = second->position[1] - first->position[1];
    displacement[2] = second->position[2] - first->position[2];
    CrossProductWithXAxisFallback(up, displacement, firstSide);
    CrossProductWithXAxisFallback(firstSide, up, firstForward);
    NormalizeVectorComponentsUnchecked(&firstForward[0], &firstForward[1], &firstForward[2]);
    upX = second->upVector[0];
    upY = second->upVector[1];
    upZ = second->upVector[2];
    upX *= SAVED_PATH_FRAME_UP_SCALE;
    upY *= SAVED_PATH_FRAME_UP_SCALE;
    upZ *= SAVED_PATH_FRAME_UP_SCALE;
    up[0] = upX;
    up[1] = upY;
    up[2] = upZ;
    displacement[0] = third->position[0] - second->position[0];
    displacement[1] = third->position[1] - second->position[1];
    displacement[2] = third->position[2] - second->position[2];
    CrossProductWithXAxisFallback(up, displacement, secondSide);
    CrossProductWithXAxisFallback(secondSide, up, secondForward);
    NormalizeVectorComponentsUnchecked(&secondForward[0], &secondForward[1], &secondForward[2]);
    fraction = probe->sampleSegmentFractions[sample];
    up[0] = second->position[0] - first->position[0];
    up[1] = second->position[1] - first->position[1];
    up[2] = second->position[2] - first->position[2];
    probe->samplePositions[sample][0] = first->position[0] + up[0] * fraction;
    probe->samplePositions[sample][1] = first->position[1] + up[1] * fraction;
    probe->samplePositions[sample][2] = first->position[2] + up[2] * fraction;
    negativeWidth = (first->negativeSideWidth +
                     (second->negativeSideWidth - first->negativeSideWidth) * fraction) *
                    SAVED_PATH_FRAME_WIDTH_SCALE;
    positiveWidth = (first->positiveSideWidth +
                     (second->positiveSideWidth - first->positiveSideWidth) * fraction) *
                    SAVED_PATH_FRAME_WIDTH_SCALE;
    if (negativeWidth < probe->sideWidths[1]) {
        probe->sideWidths[1] = negativeWidth;
    }
    if (positiveWidth < probe->sideWidths[0]) {
        probe->sideWidths[0] = positiveWidth;
    }
    probe->sampleLateralDirections[sample][0] =
        firstSide[0] + (secondSide[0] - firstSide[0]) * fraction;
    probe->sampleLateralDirections[sample][1] =
        firstSide[1] + (secondSide[1] - firstSide[1]) * fraction;
    probe->sampleLateralDirections[sample][2] =
        firstSide[2] + (secondSide[2] - firstSide[2]) * fraction;
    probe->sampleDirections[sample][0] =
        firstForward[0] + (secondForward[0] - firstForward[0]) * fraction;
    probe->sampleDirections[sample][1] =
        firstForward[1] + (secondForward[1] - firstForward[1]) * fraction;
    probe->sampleDirections[sample][2] =
        firstForward[2] + (secondForward[2] - firstForward[2]) * fraction;
    NormalizeVectorComponentsUnchecked(&probe->sampleDirections[sample][0],
                                       &probe->sampleDirections[sample][1],
                                       &probe->sampleDirections[sample][2]);
}
