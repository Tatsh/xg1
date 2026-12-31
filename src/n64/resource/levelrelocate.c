#include "n64/resource/levelrelocate.h"

#include "common/memory.h"
#include "common/trianglenormal.h"

enum { LEVEL_RELOCATION_OFFSET_MASK = 0x00ffffff, LEVEL_RELOCATION_FIELD_EXTRA_RECORDS = 2 };
#define LEVEL_RELOCATION_ADDRESS_BIT 0x80000000U
#define LEVEL_RELOCATED_ADDRESS(base, pointer)                                                     \
    ((void *)(((u32)(pointer) & LEVEL_RELOCATION_OFFSET_MASK) + (u32)(base)))

void RelocateLevelPointers(LevelRelocationRootPrefix *dataRoot, void *assetBase) {
    void *payload;
    s32 i, nextNormal, cellCount, index;
    s32 groupIndex, normalIndex;
    TrackVectorFieldRecord *field;
    LevelSpatialCellCandidate **cells;
    LevelSpatialCellCandidate *cell;
    LevelPointLightPrefixCandidate **lights;
    TrackCollisionTriangleCandidate *triangles;
    TrackCollisionTriangleCandidate *triangle;
    TrackCollisionNormalCandidate *normal;
    LevelVertexBatchCandidate *batches;
    s16(*positions)[3];
    Vtx *vertices;
    u32 address, vertexFormat;
    s32 first, second, third;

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
        field = dataRoot->collision.level.vectorFields;
        for (i = 0; i < dataRoot->collision.level.vectorFieldLastIndex +
                            LEVEL_RELOCATION_FIELD_EXTRA_RECORDS;
             i++, field++) {
            if (field->boundary) {
                field->boundary = LEVEL_RELOCATED_ADDRESS(assetBase, field->boundary);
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
        if (*cells) {
            *cells = LEVEL_RELOCATED_ADDRESS(assetBase, *cells);
            for (cell = *cells; cell->payload.data; cell++) {
                if ((u32)cell->payload.data & LEVEL_RELOCATION_ADDRESS_BIT) {
                    break;
                }
                payload = cell->payload.data =
                    LEVEL_RELOCATED_ADDRESS(assetBase, cell->payload.data);
                if (cell->countAndFlags & LEVEL_CELL_POINT_LIGHTS) {
                    lights = payload;
                    for (index = cell->countAndFlags & LEVEL_CELL_COUNT_MASK; index > 0;
                         index--, lights++) {
                        if (!((u32)*lights & LEVEL_RELOCATION_ADDRESS_BIT)) {
                            *lights = LEVEL_RELOCATED_ADDRESS(assetBase, *lights);
                        }
                    }
                }
            }
        }
        cells++;
    }
    index = 0;
    normalIndex = 0;
    groupIndex = 0;
    payload = dataRoot->collision.triangles;
    triangle = payload;
    for (i = 0; i < dataRoot->triangleCount; i++, triangle++) {
        normalIndex = triangle->normalIndex += normalIndex;
        groupIndex = triangle->groupIndex += groupIndex;
        if (index < triangle->normalIndex) {
            index = triangle->normalIndex;
        }
    }
    dataRoot->collision.normals = AllocateMainResourceArena((index + 1) * sizeof(*normal));
    payload = dataRoot->collision.triangles;
    triangles = payload;
    batches = dataRoot->collision.level.vertexBatches;
    normal = dataRoot->collision.normals;
    nextNormal = 0;
    /* The original loop advances separate cursors for the indices and the batch metadata. */
    for (i = 0; i < dataRoot->triangleCount;
         triangles++, i++, payload = (TrackCollisionTriangleCandidate *)payload + 1) {
        index = triangles->normalIndex;
        if (index == nextNormal) {
            triangle = payload;
            address = batches[triangles->groupIndex].vertexAddressAndFlags;
            vertexFormat = address & LEVEL_POSITION_BATCH_FLAG;
            address |= LEVEL_RELOCATION_ADDRESS_BIT;
            first = triangle->vertexIndices & LEVEL_TRIANGLE_VERTEX_MASK;
            second = (triangle->vertexIndices >> LEVEL_TRIANGLE_MIDDLE_VERTEX_SHIFT) &
                     LEVEL_TRIANGLE_VERTEX_MASK;
            third = (triangle->vertexIndices >> LEVEL_TRIANGLE_FIRST_VERTEX_SHIFT) &
                    LEVEL_TRIANGLE_VERTEX_MASK;
            if (vertexFormat) {
                positions = (s16(*)[3])address;
                ComputeShortTriangleUnitNormal(
                    positions[first], positions[second], positions[third], normal[nextNormal]);
            } else {
                vertices = (Vtx *)address;
                ComputeShortTriangleUnitNormal(vertices[first].v.ob,
                                               vertices[second].v.ob,
                                               vertices[third].v.ob,
                                               normal[nextNormal]);
            }
            nextNormal++;
        }
    }
}
