#include "segmentcollision.h"

static __inline__ s32 ProjectedTrackTriangleContainsPoint(
    s16 *first, s16 *second, s16 *third, u32 projection, f32 point[3]) {
    f32 firstU, secondU, thirdU;
    f32 firstV, secondV, thirdV;
    f32 slope, side;

    ++g_nTrackCollisionProjectedTriangles;
    if (projection & TRACK_COLLISION_PROJECT_FIRST_Y) {
        firstU = first[1] - point[1];
        secondU = second[1] - point[1];
        thirdU = third[1] - point[1];
    } else {
        firstU = first[0] - point[0];
        secondU = second[0] - point[0];
        thirdU = third[0] - point[0];
    }
    if (projection & TRACK_COLLISION_PROJECT_SECOND_Y) {
        firstV = first[1] - point[1];
        secondV = second[1] - point[1];
        thirdV = third[1] - point[1];
    } else {
        firstV = first[2] - point[2];
        secondV = second[2] - point[2];
        thirdV = third[2] - point[2];
    }
    if (((firstU > 0.0f) & (secondU > 0.0f)) && thirdU > 0.0f) {
        return 0;
    }
    if (((firstU < 0.0f) & (secondU < 0.0f)) && thirdU < 0.0f) {
        return 0;
    }
    if (((firstV > 0.0f) & (secondV > 0.0f)) && thirdV > 0.0f) {
        return 0;
    }
    if (((firstV < 0.0f) & (secondV < 0.0f)) && thirdV < 0.0f) {
        return 0;
    }
    side = firstV * thirdV;
    if (firstV != secondV) {
        slope = (secondU - firstU) / (secondV - firstV);
        side = (firstU + -firstV * slope) * (thirdU + -thirdV * slope);
    }
    if (side > 0.0f) {
        return 0;
    }
    side = secondV * firstV;
    if (secondV != thirdV) {
        slope = (thirdU - secondU) / (thirdV - secondV);
        side = (secondU + -secondV * slope) * (firstU + -firstV * slope);
    }
    if (side > 0.0f) {
        return 0;
    }
    side = thirdV * secondV;
    if (thirdV != firstV) {
        slope = (firstU - thirdU) / (firstV - thirdV);
        side = (thirdU + -thirdV * slope) * (secondU + -secondV * slope);
    }
    return !(side > 0.0f);
}

/* @stub Exact instruction matching remains unfinished. */
s32 ResolveSegmentAgainstTrackTriangleList(
    u16 *stream, f32 position[3], f32 end[3], s32 wordCount, f32 normalSum[3]) {
    f32 intersection[3];
    f32 localPosition[3];
    f32 localEnd[3];
    f32 direction[3];
    TrackCollisionTriangleCandidate *triangle;
    LevelVertexBatchCandidate *group;
    s32 translationX, translationY, translationZ;
    u32 compact;
    u32 vertexAddress;
    s16 *vertices;
    s16 *first;
    s16 *second;
    s16 *third;
    f32 *normal;
    s32 firstIndex, secondIndex, thirdIndex;
    s32 inside;
    f32 startDistance, endDistance, denominator;
    s32 hit;

    direction[0] = end[0] - position[0];
    direction[1] = end[1] - position[1];
    direction[2] = end[2] - position[2];
    hit = 0;
    if (direction[0] == 0.0f && direction[1] == 0.0f && direction[2] == 0.0f) {
        return 0;
    }
    NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
    while (wordCount > 0) {
        if (*stream & TRACK_COLLISION_SPLIT) {
            do {
                ++stream;
                --wordCount;
            } while (*stream & TRACK_COLLISION_SPLIT);
        }
        triangle = &g_pTrackCollisionTriangles[*stream];
        group = &g_pTrackCollisionVertexBatches[triangle->groupIndex];
        translationX = group->origin[0];
        translationY = group->origin[1];
        translationZ = group->origin[2];
        localPosition[0] = position[0] - translationX;
        localPosition[1] = position[1] - translationY;
        localPosition[2] = position[2] - translationZ;
        localEnd[0] = end[0] - translationX;
        localEnd[1] = end[1] - translationY;
        localEnd[2] = end[2] - translationZ;
        compact = group->vertexAddressAndFlags & TRACK_COLLISION_COMPACT_VERTICES;
        vertexAddress = group->vertexAddressAndFlags | TRACK_COLLISION_COMPACT_VERTICES;
        vertices = (s16 *)(unsigned long)vertexAddress;
        firstIndex = triangle->vertexIndices & TRACK_COLLISION_VERTEX_INDEX_MASK;
        secondIndex = (triangle->vertexIndices >> TRACK_COLLISION_VERTEX_INDEX_BITS) &
                      TRACK_COLLISION_VERTEX_INDEX_MASK;
        thirdIndex = (triangle->vertexIndices >> (2 * TRACK_COLLISION_VERTEX_INDEX_BITS)) &
                     TRACK_COLLISION_VERTEX_INDEX_MASK;
        normal = g_pTrackCollisionNormals[triangle->normalIndex];
        if (compact) {
            first = vertices + firstIndex * 3;
        } else {
            first = (s16 *)((u8 *)vertices + firstIndex * TRACK_COLLISION_VERTEX_BYTES);
        }
        intersection[0] = localEnd[0] - first[0];
        intersection[1] = localEnd[1] - first[1];
        intersection[2] = localEnd[2] - first[2];
        endDistance =
            intersection[0] * normal[0] + intersection[1] * normal[1] + intersection[2] * normal[2];
        intersection[0] = localPosition[0] - first[0];
        intersection[1] = localPosition[1] - first[1];
        intersection[2] = localPosition[2] - first[2];
        startDistance =
            intersection[0] * normal[0] + intersection[1] * normal[1] + intersection[2] * normal[2];
        if ((startDistance <= 0.0f) & (endDistance > 0.0f)) {
            denominator =
                normal[0] * direction[0] + normal[1] * direction[1] + normal[2] * direction[2];
            intersection[0] = localPosition[0] - direction[0] * startDistance / denominator;
            intersection[1] = localPosition[1] - direction[1] * startDistance / denominator;
            intersection[2] = localPosition[2] - direction[2] * startDistance / denominator;
            if (compact) {
                first = vertices + firstIndex * 3;
                second = vertices + secondIndex * 3;
                third = vertices + thirdIndex * 3;
                inside = ProjectedTrackTriangleContainsPoint(
                    first, second, third, triangle->projectionAndKind, intersection);
            } else {
                first = (s16 *)((u8 *)vertices + firstIndex * TRACK_COLLISION_VERTEX_BYTES);
                second = (s16 *)((u8 *)vertices + secondIndex * TRACK_COLLISION_VERTEX_BYTES);
                third = (s16 *)((u8 *)vertices + thirdIndex * TRACK_COLLISION_VERTEX_BYTES);
                inside = ProjectedTrackTriangleContainsPoint(
                    first, second, third, triangle->projectionAndKind, intersection);
            }
            if (inside) {
                normalSum[0] += normal[0];
                normalSum[1] += normal[1];
                normalSum[2] += normal[2];
                hit = 1;
                localPosition[0] = intersection[0];
                localPosition[1] = intersection[1];
                localPosition[2] = intersection[2];
            }
        }
        position[0] = localPosition[0] + translationX;
        position[1] = localPosition[1] + translationY;
        position[2] = localPosition[2] + translationZ;
        ++stream;
        --wordCount;
    }
    ++g_nTrackSegmentTriangleListCalls;
    return hit;
}
