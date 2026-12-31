#include "n64/track/twosidedcollision.h"

#include "gbi.h"

static __inline__ s32 ProjectedCompactTrackTriangleContainsPoint(s16 (*vertices)[3],
                                                                 s32 firstIndex,
                                                                 s32 secondIndex,
                                                                 s32 thirdIndex,
                                                                 u32 projection,
                                                                 f32 point[3]) {
    s16 *first, *second, *third;
    f32 firstU, secondU, thirdU;
    f32 firstV, secondV, thirdV;
    f32 slope, side;
    f32 startSide, endSide;

    ++g_nTrackCollisionProjectedTriangles;
    do {
        first = (s16 *)((u32)firstIndex * sizeof(*vertices) + (u32)vertices);
        second = (s16 *)((u32)secondIndex * sizeof(*vertices) + (u32)vertices);
        third = (s16 *)((u32)thirdIndex * sizeof(*vertices) + (u32)vertices);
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
            break;
        }
        if (((firstU < 0.0f) & (secondU < 0.0f)) && thirdU < 0.0f) {
            break;
        }
        if (((firstV > 0.0f) & (secondV > 0.0f)) && thirdV > 0.0f) {
            break;
        }
        if (((firstV < 0.0f) & (secondV < 0.0f)) && thirdV < 0.0f) {
            break;
        }
        if (firstV != secondV) {
            slope = (secondU - firstU) / (secondV - firstV);
            startSide = firstU + -firstV * slope;
            endSide = thirdU + -thirdV * slope;
            side = startSide * endSide;
        } else {
            side = firstV * thirdV;
        }
        if (side > 0.0f) {
            break;
        }
        if (secondV != thirdV) {
            slope = (thirdU - secondU) / (thirdV - secondV);
            startSide = secondU + -secondV * slope;
            endSide = firstU + -firstV * slope;
            side = startSide * endSide;
        } else {
            side = secondV * firstV;
        }
        if (side > 0.0f) {
            break;
        }
        if (thirdV != firstV) {
            slope = (firstU - thirdU) / (firstV - thirdV);
            startSide = thirdU + -thirdV * slope;
            endSide = secondU + -secondV * slope;
            side = startSide * endSide;
        } else {
            side = thirdV * secondV;
        }
        if (side > 0.0f) {
            break;
        }
        return 1;
    } while (0);
    return 0;
}

static __inline__ s32 ProjectedTrackVertexTriangleContainsPoint(
    Vtx *vertices, s32 firstIndex, s32 secondIndex, s32 thirdIndex, u32 projection, f32 point[3]) {
    Vtx *first, *second, *third;
    f32 firstU, secondU, thirdU;
    f32 firstV, secondV, thirdV;
    f32 slope, side;
    f32 startSide, endSide;

    ++g_nTrackCollisionProjectedTriangles;
    do {
        first = (Vtx *)((u32)firstIndex * sizeof(*vertices) + (u32)vertices);
        second = (Vtx *)((u32)secondIndex * sizeof(*vertices) + (u32)vertices);
        third = (Vtx *)((u32)thirdIndex * sizeof(*vertices) + (u32)vertices);
        if (projection & TRACK_COLLISION_PROJECT_FIRST_Y) {
            firstU = first->v.ob[1] - point[1];
            secondU = second->v.ob[1] - point[1];
            thirdU = third->v.ob[1] - point[1];
        } else {
            firstU = first->v.ob[0] - point[0];
            secondU = second->v.ob[0] - point[0];
            thirdU = third->v.ob[0] - point[0];
        }
        if (projection & TRACK_COLLISION_PROJECT_SECOND_Y) {
            firstV = first->v.ob[1] - point[1];
            secondV = second->v.ob[1] - point[1];
            thirdV = third->v.ob[1] - point[1];
        } else {
            firstV = first->v.ob[2] - point[2];
            secondV = second->v.ob[2] - point[2];
            thirdV = third->v.ob[2] - point[2];
        }
        if (((firstU > 0.0f) & (secondU > 0.0f)) && thirdU > 0.0f) {
            break;
        }
        if (((firstU < 0.0f) & (secondU < 0.0f)) && thirdU < 0.0f) {
            break;
        }
        if (((firstV > 0.0f) & (secondV > 0.0f)) && thirdV > 0.0f) {
            break;
        }
        if (((firstV < 0.0f) & (secondV < 0.0f)) && thirdV < 0.0f) {
            break;
        }
        if (firstV != secondV) {
            slope = (secondU - firstU) / (secondV - firstV);
            startSide = firstU + -firstV * slope;
            endSide = thirdU + -thirdV * slope;
            side = startSide * endSide;
        } else {
            side = firstV * thirdV;
        }
        if (side > 0.0f) {
            break;
        }
        if (secondV != thirdV) {
            slope = (thirdU - secondU) / (thirdV - secondV);
            startSide = secondU + -secondV * slope;
            endSide = firstU + -firstV * slope;
            side = startSide * endSide;
        } else {
            side = secondV * firstV;
        }
        if (side > 0.0f) {
            break;
        }
        if (thirdV != firstV) {
            slope = (firstU - thirdU) / (firstV - thirdV);
            startSide = thirdU + -thirdV * slope;
            endSide = secondU + -secondV * slope;
            side = startSide * endSide;
        } else {
            side = thirdV * secondV;
        }
        if (!(side > 0.0f)) {
            return 1;
        }
        return 0;
    } while (0);
    return 0;
}

s32 TestTwoSidedTrackTriangleCrossings(
    u16 *stream, f32 position[3], f32 end[3], s32 wordCount, f32 normalSum[3]) {
    f32 intersection[3];
    f32 localPosition[3];
    f32 localEnd[3];
    f32 direction[3];
    TrackCollisionTriangleCandidate *triangle;
    s32 translationX, translationY, translationZ;
    u32 compact;
    u32 vertexAddress;
    f32 *normal;
    s32 kind;
    s32 firstIndex, secondIndex, thirdIndex;
    s16 *vertices;
    s32 remaining;
    s32 inside;
    f32 endDistance, startDistance, denominator;
    f32 startX, startY, startZ, endX, endY, endZ;
    s32 hit;

    direction[0] = end[0] - position[0];
    direction[1] = end[1] - position[1];
    direction[2] = end[2] - position[2];
    hit = 0;
    if (direction[0] == 0.0f && direction[1] == 0.0f && direction[2] == 0.0f) {
        return 0;
    }
    NormalizeVectorComponentsUnchecked(&direction[0], &direction[1], &direction[2]);
    remaining = wordCount;
    while (remaining > 0) {
        if (*stream & TRACK_COLLISION_SPLIT) {
            do {
                ++stream;
                --remaining;
            } while (*stream & TRACK_COLLISION_SPLIT);
        }
        triangle = &g_pTrackCollisionTriangles[*stream];
        vertexAddress = g_pTrackCollisionVertexBatches[triangle->groupIndex].vertexAddressAndFlags;
        translationX = g_pTrackCollisionVertexBatches[triangle->groupIndex].origin[0];
        translationY = g_pTrackCollisionVertexBatches[triangle->groupIndex].origin[1];
        translationZ = g_pTrackCollisionVertexBatches[triangle->groupIndex].origin[2];
        localPosition[0] = startX = position[0] - translationX;
        localPosition[1] = startY = position[1] - translationY;
        localPosition[2] = startZ = position[2] - translationZ;
        localEnd[0] = endX = end[0] - translationX;
        localEnd[1] = endY = end[1] - translationY;
        localEnd[2] = endZ = end[2] - translationZ;
        compact = vertexAddress & TRACK_COLLISION_COMPACT_VERTICES;
        vertexAddress |= TRACK_COLLISION_COMPACT_VERTICES;
        vertices = (s16 *)(unsigned long)vertexAddress;
        firstIndex = triangle->vertexIndices & TRACK_COLLISION_VERTEX_INDEX_MASK;
        secondIndex = (triangle->vertexIndices >> TRACK_COLLISION_VERTEX_INDEX_BITS) &
                      TRACK_COLLISION_VERTEX_INDEX_MASK;
        thirdIndex = (triangle->vertexIndices >> (2 * TRACK_COLLISION_VERTEX_INDEX_BITS)) &
                     TRACK_COLLISION_VERTEX_INDEX_MASK;
        kind = triangle->projectionAndKind & TRACK_COLLISION_KIND_MASK;
        normal = g_pTrackCollisionNormals[triangle->normalIndex];
        if (compact) {
            s16 *first;

            first = (s16 *)(unsigned long)(firstIndex * 3 * sizeof(s16) + vertexAddress);
            intersection[0] = endX - first[0];
            intersection[1] = endY - first[1];
            intersection[2] = endZ - first[2];
            endDistance = intersection[0] * normal[0] + intersection[1] * normal[1] +
                          intersection[2] * normal[2];
            intersection[0] = startX - first[0];
            intersection[1] = startY - first[1];
            intersection[2] = startZ - first[2];
            startDistance = intersection[0] * normal[0] + intersection[1] * normal[1] +
                            intersection[2] * normal[2];
        } else {
            s16 *first;

            first =
                (s16 *)(unsigned long)(firstIndex * TRACK_COLLISION_VERTEX_BYTES + vertexAddress);
            intersection[0] = endX - first[0];
            intersection[1] = endY - first[1];
            intersection[2] = endZ - first[2];
            endDistance = intersection[0] * normal[0] + intersection[1] * normal[1] +
                          intersection[2] * normal[2];
            intersection[0] = startX - first[0];
            intersection[1] = startY - first[1];
            intersection[2] = startZ - first[2];
            startDistance = intersection[0] * normal[0] + intersection[1] * normal[1] +
                            intersection[2] * normal[2];
        }
        if (startDistance * endDistance < 0.0f) {
            denominator =
                normal[0] * direction[0] + normal[1] * direction[1] + normal[2] * direction[2];
            intersection[0] = localPosition[0] - direction[0] * startDistance / denominator;
            intersection[1] = localPosition[1] - direction[1] * startDistance / denominator;
            intersection[2] = localPosition[2] - direction[2] * startDistance / denominator;
            if (compact) {
                inside = ProjectedCompactTrackTriangleContainsPoint((s16(*)[3])vertices,
                                                                    firstIndex,
                                                                    secondIndex,
                                                                    thirdIndex,
                                                                    triangle->projectionAndKind,
                                                                    intersection);
            } else {
                inside =
                    ProjectedTrackVertexTriangleContainsPoint((Vtx *)(unsigned long)vertexAddress,
                                                              firstIndex,
                                                              secondIndex,
                                                              thirdIndex,
                                                              triangle->projectionAndKind,
                                                              intersection);
            }
            if (inside) {
                hit = 1;
                switch (kind) {
                case TRACK_COLLISION_NORMAL_RANGE_MIN:
                case TRACK_COLLISION_NORMAL_RANGE_MAX:
                case TRACK_COLLISION_VELOCITY_CONTACT:
                    normalSum[0] += normal[0];
                    normalSum[1] += normal[1];
                    normalSum[2] += normal[2];
                    break;
                }
            }
        }
        ++stream;
        --remaining;
    }
    ++g_nTrackTwoSidedTriangleListCalls;
    return hit;
}
