#include "n64/drafts/sweptcollision.h"

void QuerySweptTrackCollision(LevelDataRootPrefixCandidate *dataRoot,
                              f32 *previous,
                              f32 *position,
                              s32 radius,
                              RacerMovementContactCandidate *contact) {
    TrackCollisionNodeCandidate node;
    LevelDataRootPrefixCandidate *root = dataRoot;
    LevelVertexBatchCandidate *vertexBatches;
    TrackCollisionTriangleCandidate *triangles;
    TrackCollisionNormalCandidate *normals;
    LevelSpatialCellCandidate **cells;
    LevelSpatialCellCandidate *cell;
    s32 minimumX, minimumY, minimumZ, maximumX, maximumY, maximumZ;
    s32 firstX, firstY, firstZ, lastX, lastY;
    s32 size, countX, countZ, originX, originY, originZ;
    s32 x, z, temporary;

    g_aflTrackCollisionDisplacement[0] = position[0] - previous[0];
    g_aflTrackCollisionDisplacement[1] = position[1] - previous[1];
    g_aflTrackCollisionDisplacement[2] = position[2] - previous[2];
    vertexBatches = g_pLevelRuntime->dataRoot->vertexBatches;
    triangles = ((TrackCollisionResourceRootPrefix *)g_pLevelRuntime->dataRoot)->triangles;
    normals = ((TrackCollisionResourceRootPrefix *)g_pLevelRuntime->dataRoot)->normals;
    contact->velocityCorrection[0] = 0;
    contact->velocityCorrection[1] = 0;
    contact->velocityCorrection[2] = 0;
    contact->surfaceCorrection[0] = 0;
    contact->surfaceCorrection[1] = 0;
    contact->surfaceCorrection[2] = 0;
    contact->kind = TRACK_COLLISION_NO_CONTACT;
    contact->contactKindMask = 0;
    minimumX = (s32)position[0];
    minimumY = (s32)position[1];
    minimumZ = (s32)position[2];
    maximumX = (s32)previous[0];
    maximumY = (s32)previous[1];
    maximumZ = (s32)previous[2];
    originX = root->spatialOrigin[0];
    originY = root->spatialOrigin[1];
    originZ = root->spatialOrigin[2];
    g_pTrackCollisionVertexBatches = vertexBatches;
    g_pTrackCollisionTriangles = triangles;
    g_pTrackCollisionNormals = normals;
    cells = root->spatialCells;
    size = root->spatialCellSize;
    countX = root->spatialCellsX;
    countZ = root->spatialCellsZ;
    if (maximumX < minimumX) {
        temporary = minimumX;
        minimumX = maximumX;
        maximumX = temporary;
    }
    if (maximumY < minimumY) {
        temporary = minimumY;
        minimumY = maximumY;
        maximumY = temporary;
    }
    if (maximumZ < minimumZ) {
        temporary = minimumZ;
        minimumZ = maximumZ;
        maximumZ = temporary;
    }
    minimumX -= radius;
    firstX = (minimumX - originX) / size;
    minimumZ -= radius;
    firstZ = (minimumZ - originZ) / size;
    maximumX += radius;
    lastX = (maximumX - originX) / size;
    maximumZ += radius;
    temporary = (maximumZ - originZ) / size;
    minimumY -= radius;
    firstY = (minimumY - originY) / size;
    g_sTrackCollisionContext.minimum[0] = minimumX;
    g_sTrackCollisionContext.minimum[1] = minimumY;
    g_sTrackCollisionContext.minimum[2] = minimumZ;
    g_sTrackCollisionContext.maximum[0] = maximumX;
    g_sTrackCollisionContext.position = position;
    g_sTrackCollisionContext.previous = previous;
    g_sTrackCollisionContext.radius = radius;
    g_sTrackCollisionContext.contact = contact;
    maximumY += radius;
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
    if (temporary >= countZ) {
        temporary = countZ - 1;
    }
    for (x = firstX; x <= lastX; x++) {
        for (z = firstZ; z <= temporary; z++) {
            if (cells[z * countX + x]) {
                node.bounds.origin.values[0] = x * size + originX;
                node.bounds.origin.values[2] = z * size + originZ;
                node.bounds.extent.values[0] = size;
                node.bounds.extent.values[2] = size;
                cell = cells[z * countX + x];
                for (; cell->payload.data; cell++) {
                    if (cell->minimumY + 1 < firstY || lastY < cell->minimumY ||
                        !cell->countAndFlags) {
                        continue;
                    }
                    node.bounds.origin.values[1] = cell->minimumY * size + originY;
                    node.bounds.extent.values[1] = size;
                    if (!(cell->countAndFlags & LEVEL_CELL_POINT_LIGHTS)) {
                        node.stream = cell->payload.data;
                        node.wordCount = cell->countAndFlags;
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
