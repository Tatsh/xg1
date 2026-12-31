#include "n64/track/segmentgrid.h"

#include "n64/track/segmentcollision.h"

s32 ResolveSegmentThroughTrackCollisionGrid(LevelDataRootPrefixCandidate *dataRoot,
                                            f32 *end,
                                            f32 *position,
                                            f32 *normalSum) {
    const volatile LevelRuntimeCandidate *runtime = g_pLevelRuntime;
    s32 originY = dataRoot->spatialOrigin[1];
    s32 originZ = dataRoot->spatialOrigin[2];
    LevelSpatialCellCandidate **cells = dataRoot->spatialCells;
    s32 countX = dataRoot->spatialCellsX;
    s32 countZ = dataRoot->spatialCellsZ;
    LevelVertexBatchCandidate *vertexBatches = runtime->dataRoot->vertexBatches;
    TrackCollisionTriangleCandidate *triangles =
        ((TrackCollisionResourceRootPrefix *)runtime->dataRoot)->triangles;
    TrackCollisionNormalCandidate *normals =
        ((TrackCollisionResourceRootPrefix *)runtime->dataRoot)->normals;
    s32 originX = dataRoot->spatialOrigin[0];
    s32 size = dataRoot->spatialCellSize;
    s32 firstX, firstY, firstZ, lastX, lastY, lastZ;
    s32 x, z, temporary;
    s32 hit;
    LevelSpatialCellCandidate *firstCell;
    LevelSpatialCellCandidate *cell;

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
        for (z = firstZ; z <= lastZ; z++) {
            firstCell = (cells + x)[z * countX];
            if (firstCell == 0) {
                continue;
            }
            for (cell = firstCell; cell->payload.data != 0; cell++) {
                s32 countAndFlags;
                s32 pointLights;
                u16 *stream;

                if (cell->minimumY + 1 < firstY || lastY < cell->minimumY) {
                    continue;
                }
                countAndFlags = cell->countAndFlags;
                pointLights = countAndFlags & LEVEL_CELL_POINT_LIGHTS;
                if (countAndFlags == 0) {
                    continue;
                }
                stream = cell->payload.data;
                if (!pointLights) {
                    hit |= ResolveSegmentAgainstTrackTriangleList(
                        stream, position, end, countAndFlags, normalSum);
                }
            }
        }
    }
    return hit;
}
