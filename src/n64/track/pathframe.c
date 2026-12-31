#include "n64/track/pathframe.h"

void InterpolateTrackPathProbeFrame(TrackPathProbeCandidate *probe,
                                    f32 position[3],
                                    TrackPathNodeCandidate *first,
                                    TrackPathNodeCandidate *second,
                                    TrackPathNodeCandidate *third,
                                    s32 sample) {
    f32 firstSide[3], secondSide[3];
    f32 firstForward[3], secondForward[3];
    f32 firstDown[3], secondDown[3];
    f32 relative[3], direction[3], side[3];
    f32 firstUpX, firstUpY, firstUpZ;
    f32 secondUpX, secondUpY, secondUpZ;
    f32 value, nextValue;
    f32 fraction;

    firstUpX = first->upVector[0] * g_flTrackPathUpVectorScale;
    firstUpY = first->upVector[1] * g_flTrackPathUpVectorScale;
    firstUpZ = first->upVector[2] * g_flTrackPathUpVectorScale;
    relative[0] = firstUpX;
    relative[1] = firstUpY;
    relative[2] = firstUpZ;
    direction[0] = second->position[0] - first->position[0];
    direction[1] = second->position[1] - first->position[1];
    direction[2] = second->position[2] - first->position[2];
    CrossProductWithXAxisFallback(relative, direction, firstSide);
    CrossProductWithXAxisFallback(firstSide, relative, firstForward);
    CrossProductWithXAxisFallback(firstSide, firstForward, firstDown);
    NormalizeVectorComponentsUnchecked(&firstSide[0], &firstSide[1], &firstSide[2]);
    NormalizeVectorComponentsUnchecked(&firstForward[0], &firstForward[1], &firstForward[2]);
    NormalizeVectorComponentsUnchecked(&firstDown[0], &firstDown[1], &firstDown[2]);

    secondUpX = second->upVector[0] * g_flTrackPathUpVectorScale;
    secondUpY = second->upVector[1] * g_flTrackPathUpVectorScale;
    secondUpZ = second->upVector[2] * g_flTrackPathUpVectorScale;
    relative[0] = secondUpX;
    relative[1] = secondUpY;
    relative[2] = secondUpZ;
    direction[0] = third->position[0] - second->position[0];
    direction[1] = third->position[1] - second->position[1];
    direction[2] = third->position[2] - second->position[2];
    CrossProductWithXAxisFallback(relative, direction, secondSide);
    CrossProductWithXAxisFallback(secondSide, relative, secondForward);
    CrossProductWithXAxisFallback(secondSide, secondForward, secondDown);
    NormalizeVectorComponentsUnchecked(&secondSide[0], &secondSide[1], &secondSide[2]);
    NormalizeVectorComponentsUnchecked(&secondForward[0], &secondForward[1], &secondForward[2]);
    NormalizeVectorComponentsUnchecked(&secondDown[0], &secondDown[1], &secondDown[2]);

    relative[0] = position[0] - first->position[0];
    relative[1] = position[1] - first->position[1];
    relative[2] = position[2] - first->position[2];
    value = DotProduct3(relative, firstForward);
    relative[0] = position[0] - second->position[0];
    relative[1] = position[1] - second->position[1];
    relative[2] = position[2] - second->position[2];
    nextValue = DotProduct3(relative, secondForward);
    direction[0] = (firstSide[0] + secondSide[0]) * g_flTrackPathSideAverageScale;
    direction[1] = (firstSide[1] + secondSide[1]) * g_flTrackPathSideAverageScale;
    direction[2] = (firstSide[2] + secondSide[2]) * g_flTrackPathSideAverageScale;
    relative[0] = position[0] - first->position[0];
    relative[1] = position[1] - first->position[1];
    relative[2] = position[2] - first->position[2];
    fraction = -value / (nextValue - value);
    value = DotProduct3(relative, direction);
    if (value < 0) {
        value = -value;
    }
    probe->sampleAbsoluteSideDistances[sample] = value;
    probe->sampleSegmentFractions[sample] = fraction;

    relative[0] = second->position[0] - first->position[0];
    relative[1] = second->position[1] - first->position[1];
    relative[2] = second->position[2] - first->position[2];
    probe->samplePositions[sample][0] = first->position[0] + relative[0] * fraction;
    probe->samplePositions[sample][1] = first->position[1] + relative[1] * fraction;
    probe->samplePositions[sample][2] = first->position[2] + relative[2] * fraction;
    direction[0] = firstDown[0] + (secondDown[0] - firstDown[0]) * fraction;
    direction[1] = firstDown[1] + (secondDown[1] - firstDown[1]) * fraction;
    direction[2] = firstDown[2] + (secondDown[2] - firstDown[2]) * fraction;
    CrossProductWithXAxisFallback(relative, direction, side);
    NormalizeVectorComponentsUnchecked(&side[0], &side[1], &side[2]);
    relative[0] = position[0] - first->position[0];
    relative[1] = position[1] - first->position[1];
    relative[2] = position[2] - first->position[2];
    probe->sampleSideOffsets[sample] = DotProduct3(relative, side);
    probe->sampleUpVectors[sample][0] = firstUpX + (secondUpX - firstUpX) * fraction;
    probe->sampleUpVectors[sample][1] = firstUpY + (secondUpY - firstUpY) * fraction;
    probe->sampleUpVectors[sample][2] = firstUpZ + (secondUpZ - firstUpZ) * fraction;
    probe->sideWidths[1] = (first->negativeSideWidth +
                            (second->negativeSideWidth - first->negativeSideWidth) * fraction) *
                           g_flTrackPathSideWidthScale;
    probe->sideWidths[0] = (first->positiveSideWidth +
                            (second->positiveSideWidth - first->positiveSideWidth) * fraction) *
                           g_flTrackPathSideWidthScale;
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
    value = first->progress;
    if (!second->progress) {
        nextValue = g_flTrackPathTerminalProgress - value;
    } else {
        nextValue = (f32)second->progress - value;
    }
    probe->progress =
        (s32)(value + nextValue * fraction) | ((u32)probe->progress & TRACK_PATH_PROGRESS_LAP_MASK);
    probe->branchAttributes[sample] = first->branchAttributes >> TRACK_PATH_BRANCH_ATTRIBUTE_SHIFT;
}
