#include "n64/drafts/levelrelocate.h"

#include "common/memory.h"
#include "common/trianglenormal.h"

enum { LEVEL_RELOCATION_OFFSET_MASK = 0x00ffffff, LEVEL_RELOCATION_FIELD_EXTRA_RECORDS = 2 };
#define LEVEL_RELOCATION_ADDRESS_BIT 0x80000000U
#define LEVEL_RELOCATED_ADDRESS(base, pointer)                                                     \
    ((void *)(((u32)(pointer) & LEVEL_RELOCATION_OFFSET_MASK) + (u32)(base)))

void RelocateLevelPointers(LevelRelocationRootPrefix *dataRoot, void *assetBase) {
    s32 i, j, cellCount, maximumNormalIndex;
    s32 groupIndex, normalIndex;
    LevelSpatialCellCandidate **cells;
    LevelSpatialCellCandidate *cell;
    LevelPointLightPrefixCandidate **lights;
    TrackCollisionTriangleCandidate *triangles;
    TrackCollisionTriangleCandidate *triangle;
    TrackCollisionNormalCandidate *normal;
    LevelVertexBatchCandidate *batches;
    s16(*positions)[3];
    Vtx *vertices;
    const s16 *firstVertex, *secondVertex, *thirdVertex;
    u32 address, vertexFormat;
    s32 first, second, third, generated;

    if (dataRoot->collision.level.ambientColorPlanes) {
        dataRoot->collision.level.ambientColorPlanes =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.level.ambientColorPlanes);
    }
    if (dataRoot->collision.level.fogPlanes) {
        dataRoot->collision.level.fogPlanes =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.level.fogPlanes);
    }
    if (dataRoot->collision.level.vectorFields) {
        dataRoot->collision.level.vectorFields =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.level.vectorFields);
        for (i = 0; i < dataRoot->collision.level.vectorFieldLastIndex +
                            LEVEL_RELOCATION_FIELD_EXTRA_RECORDS;
             i++) {
            if (dataRoot->collision.level.vectorFields[i].boundary) {
                dataRoot->collision.level.vectorFields[i].boundary = LEVEL_RELOCATED_ADDRESS(
                    assetBase, dataRoot->collision.level.vectorFields[i].boundary);
            }
        }
    }
    if (dataRoot->collision.normals) {
        dataRoot->collision.normals =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.normals);
    }
    dataRoot->collision.level.spatialCells =
        LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.level.spatialCells);
    if (dataRoot->collision.level.pathNodes) {
        dataRoot->collision.level.pathNodes =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.level.pathNodes);
    }
    if (dataRoot->collision.level.sceneObjectStream) {
        dataRoot->collision.level.sceneObjectStream =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.level.sceneObjectStream);
    }
    if (dataRoot->collision.triangles) {
        dataRoot->collision.triangles =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->collision.triangles);
    }
    if (dataRoot->pathAttributeWeights) {
        dataRoot->pathAttributeWeights =
            LEVEL_RELOCATED_ADDRESS(assetBase, dataRoot->pathAttributeWeights);
    }
    cellCount = dataRoot->collision.level.spatialCellsX * dataRoot->collision.level.spatialCellsZ;
    cells = dataRoot->collision.level.spatialCells;
    for (i = 0; i < cellCount; i++) {
        if (cells[i]) {
            cells[i] = LEVEL_RELOCATED_ADDRESS(assetBase, cells[i]);
            for (cell = cells[i]; cell->payload.data; cell++) {
                if ((u32)cell->payload.data & LEVEL_RELOCATION_ADDRESS_BIT) {
                    break;
                }
                cell->payload.data = LEVEL_RELOCATED_ADDRESS(assetBase, cell->payload.data);
                if (cell->countAndFlags & LEVEL_CELL_POINT_LIGHTS) {
                    lights = cell->payload.pointLights;
                    for (j = cell->countAndFlags & LEVEL_CELL_COUNT_MASK; j > 0; j--, lights++) {
                        if (!((u32)*lights & LEVEL_RELOCATION_ADDRESS_BIT)) {
                            *lights = LEVEL_RELOCATED_ADDRESS(assetBase, *lights);
                        }
                    }
                }
            }
        }
    }
    maximumNormalIndex = 0;
    groupIndex = 0;
    normalIndex = 0;
    triangles = dataRoot->collision.triangles;
    for (i = 0; i < dataRoot->triangleCount; i++) {
        normalIndex = (u16)(normalIndex + triangles[i].normalIndex);
        triangles[i].normalIndex = normalIndex;
        groupIndex = (u16)(groupIndex + triangles[i].groupIndex);
        triangles[i].groupIndex = groupIndex;
        if (maximumNormalIndex < triangles[i].normalIndex) {
            maximumNormalIndex = triangles[i].normalIndex;
        }
    }
    dataRoot->collision.normals =
        AllocateMainResourceArena((maximumNormalIndex + 1) * sizeof(*normal));
    triangles = dataRoot->collision.triangles;
    batches = dataRoot->collision.level.vertexBatches;
    normal = dataRoot->collision.normals;
    generated = 0;
    for (i = 0, triangle = triangles; i < dataRoot->triangleCount; i++, triangle++) {
        if (triangles[i].normalIndex == generated) {
            address = batches[triangles[i].groupIndex].vertexAddressAndFlags;
            vertexFormat = address & LEVEL_POSITION_BATCH_FLAG;
            address |= LEVEL_RELOCATION_ADDRESS_BIT;
            first = triangle->vertexIndices & LEVEL_TRIANGLE_VERTEX_MASK;
            second = (triangle->vertexIndices >> LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT) &
                     LEVEL_TRIANGLE_VERTEX_MASK;
            third = (triangle->vertexIndices >> LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT) &
                    LEVEL_TRIANGLE_VERTEX_MASK;
            if (vertexFormat) {
                positions = (s16(*)[3])address;
                firstVertex = positions[first];
                secondVertex = positions[second];
                thirdVertex = positions[third];
            } else {
                vertices = (Vtx *)address;
                firstVertex = vertices[first].v.ob;
                secondVertex = vertices[second].v.ob;
                thirdVertex = vertices[third].v.ob;
            }
            ComputeShortTriangleUnitNormal(firstVertex, secondVertex, thirdVertex, *normal);
            normal++;
            generated++;
        }
    }
}
