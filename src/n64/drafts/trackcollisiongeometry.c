#include "trackcollisiongeometry.h"

void TraverseTrackCollisionGeometry(TrackCollisionContextCandidate *context,
                                    TrackCollisionNodeCandidate *node) {
    f32 intersection[3];
    f32 position[3];
    f32 previous[3];
    TrackCollisionNodeCandidate child;
    s32 translationX, translationY, translationZ;
    u32 compactVertices;
    u16 *stream;
    s32 remaining;
    u32 cachedVertexBase = 0;
    s16 *compactBase = 0;
    TrackCollisionTriangleCandidate *triangle;
    LevelVertexBatchCandidate *group;
    s16 *first, *second, *third;
    f32 *normal;
    f32 startDistance, endDistance;
    f32 firstU, secondU, thirdU;
    f32 firstV, secondV, thirdV;
    f32 slope, side;
    f32 denominator;
    s32 inside;
    s32 kind;

    remaining = node->wordCount;
    stream = node->stream;
    while (remaining > 0) {
        if (*stream & TRACK_COLLISION_SPLIT) {
            switch ((*stream & TRACK_COLLISION_AXIS_MASK) >> TRACK_COLLISION_AXIS_SHIFT) {
            case TRACK_COLLISION_SPLIT_X:
                child.bounds.origin = node->bounds.origin;
                child.bounds.extent = node->bounds.extent;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                TraverseTrackCollisionGeometry(context, &child);
                child.bounds.extent.values[0] =
                    node->bounds.extent.values[0] * TRACK_COLLISION_SPLIT_SCALE;
                stream += child.wordCount;
                --remaining;
                remaining -= child.wordCount;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                --remaining;
                if (context->minimum[0] <=
                        child.bounds.extent.values[0] + child.bounds.origin.values[0] &&
                    child.bounds.origin.values[0] <= context->maximum[0]) {
                    TraverseTrackCollisionGeometry(context, &child);
                } else {
                    g_nTrackCollisionCulledWords += child.wordCount;
                }
                child.bounds.origin.values[0] += child.bounds.extent.values[0];
                stream += child.wordCount;
                remaining -= child.wordCount;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                --remaining;
                if (context->minimum[0] <=
                        child.bounds.extent.values[0] + child.bounds.origin.values[0] &&
                    child.bounds.origin.values[0] <= context->maximum[0]) {
                    TraverseTrackCollisionGeometry(context, &child);
                } else {
                    g_nTrackCollisionCulledWords += child.wordCount;
                }
                stream += child.wordCount;
                remaining -= child.wordCount;
                break;
            case TRACK_COLLISION_SPLIT_Y:
                child.bounds.origin = node->bounds.origin;
                child.bounds.extent = node->bounds.extent;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                TraverseTrackCollisionGeometry(context, &child);
                child.bounds.extent.values[1] =
                    node->bounds.extent.values[1] * TRACK_COLLISION_SPLIT_SCALE;
                stream += child.wordCount;
                --remaining;
                remaining -= child.wordCount;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                --remaining;
                if (context->minimum[1] <=
                        child.bounds.extent.values[1] + child.bounds.origin.values[1] &&
                    child.bounds.origin.values[1] <= context->maximum[1]) {
                    TraverseTrackCollisionGeometry(context, &child);
                } else {
                    g_nTrackCollisionCulledWords += child.wordCount;
                }
                child.bounds.origin.values[1] += child.bounds.extent.values[1];
                stream += child.wordCount;
                remaining -= child.wordCount;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                --remaining;
                if (context->minimum[1] <=
                        child.bounds.extent.values[1] + child.bounds.origin.values[1] &&
                    child.bounds.origin.values[1] <= context->maximum[1]) {
                    TraverseTrackCollisionGeometry(context, &child);
                } else {
                    g_nTrackCollisionCulledWords += child.wordCount;
                }
                stream += child.wordCount;
                remaining -= child.wordCount;
                break;
            case TRACK_COLLISION_SPLIT_Z:
                child.bounds.origin = node->bounds.origin;
                child.bounds.extent = node->bounds.extent;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                TraverseTrackCollisionGeometry(context, &child);
                child.bounds.extent.values[2] =
                    node->bounds.extent.values[2] * TRACK_COLLISION_SPLIT_SCALE;
                stream += child.wordCount;
                --remaining;
                remaining -= child.wordCount;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                --remaining;
                if (context->minimum[2] <=
                        child.bounds.extent.values[2] + child.bounds.origin.values[2] &&
                    child.bounds.origin.values[2] <= context->maximum[2]) {
                    TraverseTrackCollisionGeometry(context, &child);
                } else {
                    g_nTrackCollisionCulledWords += child.wordCount;
                }
                child.bounds.origin.values[2] += child.bounds.extent.values[2];
                stream += child.wordCount;
                remaining -= child.wordCount;
                child.wordCount = *stream++ & TRACK_COLLISION_WORD_COUNT_MASK;
                child.stream = stream;
                --remaining;
                if (context->minimum[2] <=
                        child.bounds.extent.values[2] + child.bounds.origin.values[2] &&
                    child.bounds.origin.values[2] <= context->maximum[2]) {
                    TraverseTrackCollisionGeometry(context, &child);
                } else {
                    g_nTrackCollisionCulledWords += child.wordCount;
                }
                stream += child.wordCount;
                remaining -= child.wordCount;
                break;
            }
        } else {
            triangle = &g_pTrackCollisionTriangles[*stream];
            group = &g_pTrackCollisionVertexBatches[triangle->groupIndex];
            /* Zero encoded addresses bypass the original cache initialisation. */
            if (cachedVertexBase != group->vertexAddressAndFlags) {
                translationX = group->origin[0];
                translationY = group->origin[1];
                translationZ = group->origin[2];
                position[0] = context->position[0] - translationX;
                position[1] = context->position[1] - translationY;
                position[2] = context->position[2] - translationZ;
                previous[0] = context->previous[0] - translationX;
                previous[1] = context->previous[1] - translationY;
                previous[2] = context->previous[2] - translationZ;
                cachedVertexBase = group->vertexAddressAndFlags;
                compactVertices = cachedVertexBase & TRACK_COLLISION_COMPACT_VERTICES;
                cachedVertexBase |= TRACK_COLLISION_COMPACT_VERTICES;
                compactBase = (s16 *)(unsigned long)cachedVertexBase;
            }
            if (compactVertices) {
                first =
                    compactBase + (triangle->vertexIndices & TRACK_COLLISION_VERTEX_INDEX_MASK) * 3;
                second =
                    compactBase + ((triangle->vertexIndices & TRACK_COLLISION_SECOND_VERTEX_MASK) >>
                                   TRACK_COLLISION_VERTEX_INDEX_BITS) *
                                      3;
                third =
                    compactBase + ((triangle->vertexIndices & TRACK_COLLISION_THIRD_VERTEX_MASK) >>
                                   (2 * TRACK_COLLISION_VERTEX_INDEX_BITS)) *
                                      3;
            } else {
                first = (s16 *)((u8 *)(unsigned long)cachedVertexBase +
                                (triangle->vertexIndices & TRACK_COLLISION_VERTEX_INDEX_MASK) *
                                    TRACK_COLLISION_VERTEX_BYTES);
                second = (s16 *)((u8 *)(unsigned long)cachedVertexBase +
                                 ((triangle->vertexIndices & TRACK_COLLISION_SECOND_VERTEX_MASK) >>
                                  TRACK_COLLISION_VERTEX_INDEX_BITS) *
                                     TRACK_COLLISION_VERTEX_BYTES);
                third = (s16 *)((u8 *)(unsigned long)cachedVertexBase +
                                ((triangle->vertexIndices & TRACK_COLLISION_THIRD_VERTEX_MASK) >>
                                 (2 * TRACK_COLLISION_VERTEX_INDEX_BITS)) *
                                    TRACK_COLLISION_VERTEX_BYTES);
            }
            normal = g_pTrackCollisionNormals[triangle->normalIndex];
            startDistance = (position[0] - first[0]) * normal[0] +
                            (position[1] - first[1]) * normal[1] +
                            (position[2] - first[2]) * normal[2];
            if (startDistance < context->radius) {
                endDistance = (previous[0] - first[0]) * normal[0] +
                              (previous[1] - first[1]) * normal[1] +
                              (previous[2] - first[2]) * normal[2];
                if (endDistance > 0.0f) {
                    if (startDistance < 0.0f) {
                        denominator = normal[0] * g_aflTrackCollisionDisplacement[0] +
                                      normal[1] * g_aflTrackCollisionDisplacement[1] +
                                      normal[2] * g_aflTrackCollisionDisplacement[2];
                        intersection[0] = position[0] - g_aflTrackCollisionDisplacement[0] *
                                                            startDistance / denominator;
                        intersection[2] = position[2] - g_aflTrackCollisionDisplacement[2] *
                                                            startDistance / denominator;
                        intersection[1] = position[1] - g_aflTrackCollisionDisplacement[1] *
                                                            startDistance / denominator;
                    } else {
                        intersection[0] = position[0] - normal[0] * startDistance;
                        intersection[1] = position[1] - normal[1] * startDistance;
                        intersection[2] = position[2] - normal[2] * startDistance;
                    }
                    ++g_nTrackCollisionProjectedTriangles;
                    if (triangle->projectionAndKind & TRACK_COLLISION_PROJECT_FIRST_Y) {
                        firstU = first[1] - intersection[1];
                        secondU = second[1] - intersection[1];
                        thirdU = third[1] - intersection[1];
                    } else {
                        firstU = first[0] - intersection[0];
                        secondU = second[0] - intersection[0];
                        thirdU = third[0] - intersection[0];
                    }
                    if (triangle->projectionAndKind & TRACK_COLLISION_PROJECT_SECOND_Y) {
                        firstV = first[1] - intersection[1];
                        secondV = second[1] - intersection[1];
                        thirdV = third[1] - intersection[1];
                    } else {
                        firstV = first[2] - intersection[2];
                        secondV = second[2] - intersection[2];
                        thirdV = third[2] - intersection[2];
                    }
                    inside = 0;
                    if (((firstU > 0.0f) & (secondU > 0.0f)) && thirdU > 0.0f) {
                    } else if (((firstU < 0.0f) & (secondU < 0.0f)) && thirdU < 0.0f) {
                    } else if (((firstV > 0.0f) & (secondV > 0.0f)) && thirdV > 0.0f) {
                    } else if (((firstV < 0.0f) & (secondV < 0.0f)) && thirdV < 0.0f) {
                    } else {
                        side = firstV * thirdV;
                        if (firstV != secondV) {
                            slope = (secondU - firstU) / (secondV - firstV);
                            side = (firstU + -firstV * slope) * (thirdU + -thirdV * slope);
                        }
                        if (!(side > 0.0f)) {
                            side = secondV * firstV;
                            if (secondV != thirdV) {
                                slope = (thirdU - secondU) / (thirdV - secondV);
                                side = (secondU + -secondV * slope) * (firstU + -firstV * slope);
                            }
                            if (!(side > 0.0f)) {
                                side = thirdV * secondV;
                                if (thirdV != firstV) {
                                    slope = (firstU - thirdU) / (firstV - thirdV);
                                    side =
                                        (thirdU + -thirdV * slope) * (secondU + -secondV * slope);
                                }
                                if (!(side > 0.0f)) {
                                    inside = 1;
                                }
                            }
                        }
                    }
                    if (inside) {
                        kind = triangle->projectionAndKind & TRACK_COLLISION_KIND_MASK;
                        if (kind != TRACK_COLLISION_FLAGS_ONLY) {
                            if (kind == TRACK_COLLISION_VELOCITY_CONTACT) {
                                if (((context->radius < endDistance) |
                                     (endDistance < startDistance))) {
                                    context->contact->velocityCorrection[0] +=
                                        normal[0] * (context->radius - startDistance);
                                    context->contact->velocityCorrection[1] +=
                                        normal[1] * (context->radius - startDistance);
                                    context->contact->velocityCorrection[2] +=
                                        normal[2] * (context->radius - startDistance);
                                } else {
                                    context->contact->velocityCorrection[0] +=
                                        normal[0] * (endDistance - startDistance);
                                    context->contact->velocityCorrection[1] +=
                                        normal[1] * (endDistance - startDistance);
                                    context->contact->velocityCorrection[2] +=
                                        normal[2] * (endDistance - startDistance);
                                }
                            } else if (startDistance < endDistance) {
                                if (context->radius < endDistance) {
                                    context->contact->surfaceCorrection[0] +=
                                        normal[0] * (context->radius - startDistance);
                                    context->contact->surfaceCorrection[1] +=
                                        normal[1] * (context->radius - startDistance);
                                    context->contact->surfaceCorrection[2] +=
                                        normal[2] * (context->radius - startDistance);
                                } else {
                                    context->contact->surfaceCorrection[0] +=
                                        normal[0] * (endDistance - startDistance);
                                    context->contact->surfaceCorrection[1] +=
                                        normal[1] * (endDistance - startDistance);
                                    context->contact->surfaceCorrection[2] +=
                                        normal[2] * (endDistance - startDistance);
                                }
                            }
                            position[0] = intersection[0] + context->radius * normal[0];
                            position[1] = intersection[1] + context->radius * normal[1];
                            position[2] = intersection[2] + context->radius * normal[2];
                            g_aflTrackCollisionDisplacement[0] = position[0] - previous[0];
                            g_aflTrackCollisionDisplacement[1] = position[1] - previous[1];
                            g_aflTrackCollisionDisplacement[2] = position[2] - previous[2];
                        }
                        context->contact->contactKindMask |=
                            1u << (kind & TRACK_COLLISION_CONTACT_BIT_MASK);
                        if (context->contact->kind < kind) {
                            context->contact->kind = kind;
                        }
                    }
                }
            }
            context->position[0] = position[0] + translationX;
            context->position[1] = position[1] + translationY;
            context->position[2] = position[2] + translationZ;
            ++stream;
        }
        --remaining;
    }
    ++g_nTrackCollisionTraversalCalls;
    node->stream = stream;
}
