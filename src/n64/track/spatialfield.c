#include "n64/track/spatialfield.h"

#include "common/vector.h"
#include "n64/resource/levelresources.h"

void SampleTrackSpatialVectorField(TrackVectorFieldSample *sample, f32 x, f32 y, f32 z) {
    f32 firstVector[3], secondVector[3], boundaryDelta[3], boundaryNormal[3];
    f32 firstDistance, secondDistance, difference, fraction;
    TrackVectorFieldRecord *first, *second;
    TrackVectorFieldPlane *boundary;
    s32 index, skip;

    first = &g_pLevelRuntime->dataRoot->vectorFields[sample->index];
    firstVector[0] = x - first->plane.origin[0];
    firstVector[1] = y - first->plane.origin[1];
    firstVector[2] = z - first->plane.origin[2];
    secondVector[0] = first->plane.normal[0];
    secondVector[1] = first->plane.normal[1];
    secondVector[2] = first->plane.normal[2];
    firstDistance = DotProduct3(firstVector, secondVector);
    if (firstDistance >= 0.0f) {
        index = sample->index;
        secondDistance = firstDistance;
        second = first;
        while (secondDistance >= 0.0f) {
            sample->index = index;
            firstDistance = secondDistance;
            first = second;
            do {
                index++;
                if (index == g_pLevelRuntime->dataRoot->vectorFieldLastIndex + 1) {
                    index = TRACK_VECTOR_FIELD_FIRST_INDEX;
                }
                boundary = g_pLevelRuntime->dataRoot->vectorFields[index].boundary;
                if (boundary == 0) {
                    skip = 0;
                } else {
                    boundaryDelta[0] = x - boundary->origin[0];
                    boundaryDelta[1] = y - boundary->origin[1];
                    boundaryDelta[2] = z - boundary->origin[2];
                    boundaryNormal[0] = boundary->normal[0];
                    boundaryNormal[1] = boundary->normal[1];
                    boundaryNormal[2] = boundary->normal[2];
                    if (DotProduct3(boundaryDelta, boundaryNormal) < 0.0f) {
                        skip = 0;
                    } else {
                        skip = 1;
                    }
                }
            } while (skip);
            second = &g_pLevelRuntime->dataRoot->vectorFields[index];
            firstVector[0] = x - second->plane.origin[0];
            firstVector[1] = y - second->plane.origin[1];
            firstVector[2] = z - second->plane.origin[2];
            secondVector[0] = second->plane.normal[0];
            secondVector[1] = second->plane.normal[1];
            secondVector[2] = second->plane.normal[2];
            secondDistance = DotProduct3(firstVector, secondVector);
        }
    } else {
        index = sample->index;
        while (firstDistance < 0.0f) {
            secondDistance = firstDistance;
            second = first;
            do {
                index--;
                if (!index) {
                    index = g_pLevelRuntime->dataRoot->vectorFieldLastIndex;
                }
                boundary = g_pLevelRuntime->dataRoot->vectorFields[index].boundary;
                if (boundary == 0) {
                    skip = 0;
                } else {
                    boundaryDelta[0] = x - boundary->origin[0];
                    boundaryDelta[1] = y - boundary->origin[1];
                    boundaryDelta[2] = z - boundary->origin[2];
                    boundaryNormal[0] = boundary->normal[0];
                    boundaryNormal[1] = boundary->normal[1];
                    boundaryNormal[2] = boundary->normal[2];
                    if (DotProduct3(boundaryDelta, boundaryNormal) < 0.0f) {
                        skip = 0;
                    } else {
                        skip = 1;
                    }
                }
            } while (skip);
            sample->index = index;
            first = &g_pLevelRuntime->dataRoot->vectorFields[index];
            firstVector[0] = x - first->plane.origin[0];
            firstVector[1] = y - first->plane.origin[1];
            firstVector[2] = z - first->plane.origin[2];
            secondVector[0] = first->plane.normal[0];
            secondVector[1] = first->plane.normal[1];
            secondVector[2] = first->plane.normal[2];
            firstDistance = DotProduct3(firstVector, secondVector);
        }
    }
    difference = firstDistance - secondDistance;
    if (difference != 0.0f) {
        fraction = firstDistance / difference;
    } else {
        fraction = 0.0f;
    }
    if (first->magnitude == 0.0f) {
        firstVector[0] = first->vector[0];
        firstVector[1] = first->vector[1];
        firstVector[2] = first->vector[2];
    } else {
        firstVector[0] = first->vector[0] - x;
        firstVector[1] = first->vector[1] - y;
        firstVector[2] = first->vector[2] - z;
        NormalizeVectorComponentsUnchecked(&firstVector[0], &firstVector[1], &firstVector[2]);
        firstVector[0] *= first->magnitude;
        firstVector[1] *= first->magnitude;
        firstVector[2] *= first->magnitude;
    }
    if (second->magnitude == 0.0f) {
        secondVector[0] = second->vector[0];
        secondVector[1] = second->vector[1];
        secondVector[2] = second->vector[2];
    } else {
        secondVector[0] = second->vector[0] - x;
        secondVector[1] = second->vector[1] - y;
        secondVector[2] = second->vector[2] - z;
        NormalizeVectorComponentsUnchecked(&secondVector[0], &secondVector[1], &secondVector[2]);
        secondVector[0] *= second->magnitude;
        secondVector[1] *= second->magnitude;
        secondVector[2] *= second->magnitude;
    }
    sample->vector[0] = (secondVector[0] - firstVector[0]) * fraction + firstVector[0];
    sample->vector[1] = (secondVector[1] - firstVector[1]) * fraction + firstVector[1];
    sample->vector[2] = (secondVector[2] - firstVector[2]) * fraction + firstVector[2];
}
