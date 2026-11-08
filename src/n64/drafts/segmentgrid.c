#include "n64/drafts/segmentgrid.h"

#include "n64/drafts/segmentcollision.h"

s32 ResolveSegmentThroughTrackCollisionGrid(LevelDataRootPrefixCandidate *dataRoot,
                                            f32 *end,
                                            f32 *position,
                                            f32 *normalSum) {
    s32 originY = dataRoot->spatialOrigin[1];
    s32 originZ = dataRoot->spatialOrigin[2];
    LevelSpatialCellCandidate **cells = dataRoot->spatialCells;
    s32 countX = dataRoot->spatialCellsX;
    s32 countZ = dataRoot->spatialCellsZ;
    LevelVertexBatchCandidate *vertexBatches = g_pLevelRuntime->dataRoot->vertexBatches;
    TrackCollisionTriangleCandidate *triangles =
        ((TrackCollisionResourceRootPrefix *)g_pLevelRuntime->dataRoot)->triangles;
    TrackCollisionNormalCandidate *normals =
        ((TrackCollisionResourceRootPrefix *)g_pLevelRuntime->dataRoot)->normals;
    s32 originX = dataRoot->spatialOrigin[0];
    s32 size = dataRoot->spatialCellSize;
    s32 firstX, firstY, firstZ, lastX, lastY, lastZ;
    s32 x, z, temporary;
    s32 hit;
    LevelSpatialCellCandidate *cell;
    LevelSpatialCellCandidate **column;

    normalSum[0] = 0;
    normalSum[1] = 0;
    normalSum[2] = 0;
    firstX = ((s32)position[0] - originX) / size;
    firstY = ((s32)position[1] - originY) / size;
    lastX = ((s32)end[0] - originX) / size;
    lastY = ((s32)end[1] - originY) / size;
    lastZ = ((s32)end[2] - originZ) / size;
    hit = 0;
    g_pTrackCollisionVertexBatches = vertexBatches;
    g_pTrackCollisionTriangles = triangles;
    g_pTrackCollisionNormals = normals;
    firstZ = ((s32)position[2] - originZ) / size;
    if (lastX < firstX) {
        temporary = lastX;
        lastX = firstX;
        firstX = temporary;
    }
    if (lastZ < firstZ) {
        temporary = lastZ;
        lastZ = firstZ;
        firstZ = temporary;
    }
    if (lastY < firstY) {
        temporary = lastY;
        lastY = firstY;
        firstY = temporary;
    }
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
        column = &cells[x];
        for (z = firstZ; z <= lastZ; z++) {
            cell = column[z * countX];
            if (cell != 0) {
                for (; cell->payload.data != 0; cell++) {
                    if (cell->minimumY + 1 < firstY || lastY < cell->minimumY) {
                        continue;
                    }
                    if (cell->countAndFlags != 0) {
                        u16 *stream = cell->payload.data;

                        if (!(cell->countAndFlags & LEVEL_CELL_POINT_LIGHTS)) {
                            hit |= ResolveSegmentAgainstTrackTriangleList(
                                stream, position, end, cell->countAndFlags, normalSum);
                        }
                    }
                }
            }
        }
    }
    return hit;
}
