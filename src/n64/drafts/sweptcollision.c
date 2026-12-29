#include "n64/drafts/sweptcollision.h"

void QuerySweptTrackCollision(LevelDataRootPrefixCandidate *dataRoot,
                              TrackCollisionVectorCandidate *previous,
                              TrackCollisionVectorCandidate *position,
                              s32 radius,
                              RacerMovementContactCandidate *contact) {
    TrackCollisionNodeCandidate node;
    LevelSpatialCellCandidate **cells;
    LevelSpatialCellCandidate *cell;
    s32 minimumX, minimumY, minimumZ, maximumX, maximumY, maximumZ;
    s32 firstX, firstY, firstZ, lastX, lastY, lastZ;
    s32 size, countX, countZ, originX, originY, originZ;
    s32 x, z, temporary;
    s32 startX, startY, startZ, endX, endY, endZ;
    s32 flags;
    u16 *stream;

    g_aflTrackCollisionDisplacement[0] = position->values[0] - previous->values[0];
    g_aflTrackCollisionDisplacement[1] = position->values[1] - previous->values[1];
    g_aflTrackCollisionDisplacement[2] = position->values[2] - previous->values[2];
    g_pTrackCollisionVertexBatches = g_pLevelRuntime->dataRoot->vertexBatches;
    g_pTrackCollisionTriangles =
        ((TrackCollisionResourceRootPrefix *)g_pLevelRuntime->dataRoot)->triangles;
    g_pTrackCollisionNormals =
        ((TrackCollisionResourceRootPrefix *)g_pLevelRuntime->dataRoot)->normals;
    contact->velocityCorrection[0] = 0;
    contact->velocityCorrection[1] = 0;
    contact->velocityCorrection[2] = 0;
    contact->surfaceCorrection[0] = 0;
    contact->surfaceCorrection[1] = 0;
    contact->surfaceCorrection[2] = 0;
    contact->kind = TRACK_COLLISION_NO_CONTACT;
    contact->contactKindMask = 0;
    startX = (s32)position->values[0];
    startY = (s32)position->values[1];
    startZ = (s32)position->values[2];
    endX = (s32)previous->values[0];
    endY = (s32)previous->values[1];
    endZ = (s32)previous->values[2];
    originX = dataRoot->spatialOrigin[0];
    originY = dataRoot->spatialOrigin[1];
    originZ = dataRoot->spatialOrigin[2];
    cells = dataRoot->spatialCells;
    size = dataRoot->spatialCellSize;
    countX = dataRoot->spatialCellsX;
    countZ = dataRoot->spatialCellsZ;
    if (endX < startX) {
        temporary = startX;
        startX = endX;
        endX = temporary;
    }
    if (endY < startY) {
        temporary = startY;
        startY = endY;
        endY = temporary;
    }
    if (endZ < startZ) {
        temporary = startZ;
        startZ = endZ;
        endZ = temporary;
    }
    minimumX = startX - radius;
    firstX = (minimumX - originX) / size;
    minimumZ = startZ - radius;
    firstZ = (minimumZ - originZ) / size;
    maximumX = endX + radius;
    lastX = (maximumX - originX) / size;
    maximumZ = endZ + radius;
    lastZ = (maximumZ - originZ) / size;
    minimumY = startY - radius;
    firstY = (minimumY - originY) / size;
    g_sTrackCollisionContext.position = position->values;
    g_sTrackCollisionContext.previous = previous->values;
    g_sTrackCollisionContext.radius = radius;
    g_sTrackCollisionContext.contact = contact;
    g_sTrackCollisionContext.minimum[0] = minimumX;
    g_sTrackCollisionContext.minimum[1] = minimumY;
    g_sTrackCollisionContext.minimum[2] = minimumZ;
    g_sTrackCollisionContext.maximum[0] = maximumX;
    maximumY = endY + radius;
    g_sTrackCollisionContext.maximum[1] = maximumY;
    g_sTrackCollisionContext.maximum[2] = maximumZ;
    lastY = (maximumY - originY) / size;
    if (firstX < 0) {
        firstX = 0;
    }
    if (firstZ < 0) {
        firstZ = 0;
    }
    if (lastX >= countX) {
        lastX = countX - 1;
    }
    if (lastZ >= countZ) {
        lastZ = countZ - 1;
    }
    for (x = firstX; x <= lastX; x++) {
        for (z = firstZ; z <= lastZ; z++) {
            if (*(cells + x + z * countX)) {
                node.bounds.origin.values[0] = x * size + originX;
                node.bounds.origin.values[2] = z * size + originZ;
                node.bounds.extent.values[0] = size;
                node.bounds.extent.values[2] = size;
                for (cell = *(cells + x + z * countX); cell->payload.data; cell++) {
                    if (cell->minimumY + 1 < firstY || lastY < cell->minimumY ||
                        !cell->countAndFlags) {
                        continue;
                    }
                    node.bounds.origin.values[1] = cell->minimumY * size + originY;
                    node.bounds.extent.values[1] = size;
                    flags = cell->countAndFlags;
                    stream = cell->payload.data;
                    if (!(flags & LEVEL_CELL_POINT_LIGHTS)) {
                        node.wordCount = flags;
                        node.stream = stream;
                        TraverseTrackCollisionGeometry(&g_sTrackCollisionContext, &node);
                    }
                }
            }
        }
    }
    contact->velocityCorrection[0] += contact->surfaceCorrection[0];
    contact->velocityCorrection[1] += contact->surfaceCorrection[1];
    contact->velocityCorrection[2] += contact->surfaceCorrection[2];
}
