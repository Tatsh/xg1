#include "n64/track/portalnormals.h"

#include <stddef.h>

#include "common/vector.h"
#include "n64/results/presentation.h"
#include "n64/track/recoveryportal.h"

/* The original converts each component through an unsigned word before storing its low byte.
 * The upper half of the range needs a separate signed conversion on the R4300. */
#define STORE_NORMAL_COMPONENT(vertices, index, axis)                                              \
    {                                                                                              \
        Vtx *vertex = (Vtx *)(index * sizeof(Vtx) + (size_t)(vertices));                           \
        u8 *output = &vertex->v.cn[axis];                                                          \
        u32 packed;                                                                                \
        if (!(normal[axis] >= unsignedLimit)) {                                                    \
            packed = (s32)normal[axis];                                                            \
        } else {                                                                                   \
            packed = (s32)(normal[axis] - unsignedLimit);                                          \
            packed |= highBit;                                                                     \
        }                                                                                          \
        *output = (u8)packed;                                                                      \
    }

void UpdatePortalMembraneVertexNormals(const RacerCameraState *camera,
                                       PortalMembraneSimulation *simulation,
                                       s32 bank) {
    f32 *normalDirection;
    const u8 *edge;
    f32 columnTangent[3];
    f32 rowTangent[3];
    f32 normal[3];
    f32 currentHeight;
    Vtx *trackVertices = g_apTrackPortalMembraneVertices[bank];
    Vtx *recoveryVertices = g_apRecoveryPortalMembraneVertices[bank];
    s32 lastColumn = PORTAL_WAVE_SIDE - 1;
    f32 scale;
    s32 row;
    u32 highBit;
    f32 unsignedLimit;
    s32 rowStart;
    s32 index;
    s32 edgeOffset;
    const size_t previousHeight = offsetof(PortalMembraneSimulation, height) - sizeof(f32);

    if (simulation->lastNormalFrame != g_dwRaceHudRenderFrameCounter) {
        simulation->lastNormalFrame = g_dwRaceHudRenderFrameCounter;
        row = 0;
        normalDirection = normal;
        scale = PORTAL_NORMAL_COMPONENT_SCALE;
        unsignedLimit = (f32)0x80000000U;
        highBit = 0x80000000U;
        columnTangent[0] = PORTAL_NORMAL_COLUMN_SPACING;
        columnTangent[1] = 0.0f;
        columnTangent[2] = 0.0f;
        rowTangent[0] = 0.0f;
        rowTangent[1] = PORTAL_NORMAL_ROW_SPACING;
        rowTangent[2] = 0.0f;
        for (edgeOffset = lastColumn * sizeof(f32), rowStart = 0; row < PORTAL_WAVE_SIDE;
             edgeOffset += PORTAL_WAVE_SIDE * sizeof(f32), row++, rowStart += PORTAL_WAVE_SIDE) {
            edge = (const u8 *)simulation + edgeOffset;
            index = rowStart;
            do {
                currentHeight = simulation->height[index];
                if (index != lastColumn + rowStart) {
                    columnTangent[2] = currentHeight - simulation->height[index + 1];
                } else {
                    columnTangent[2] = *(const f32 *)(edge + previousHeight) - currentHeight;
                }
                if (row != lastColumn) {
                    rowTangent[2] = currentHeight - simulation->height[index + PORTAL_WAVE_SIDE];
                } else {
                    rowTangent[2] = simulation->height[index - PORTAL_WAVE_SIDE] - currentHeight;
                }
                CrossProductWithXAxisFallback(columnTangent, rowTangent, normalDirection);
                NormalizeVectorComponentsUnchecked(&normalDirection[0], &normal[1], &normal[2]);
                normal[0] *= scale;
                normal[1] *= scale;
                normal[2] *= scale;
                STORE_NORMAL_COMPONENT(trackVertices, index, 0);
                STORE_NORMAL_COMPONENT(trackVertices, index, 1);
                STORE_NORMAL_COMPONENT(trackVertices, index, 2);
                STORE_NORMAL_COMPONENT(recoveryVertices, index, 0);
                STORE_NORMAL_COMPONENT(recoveryVertices, index, 1);
                STORE_NORMAL_COMPONENT(recoveryVertices, index, 2);
                index++;
            } while (index < rowStart + PORTAL_WAVE_SIDE);
        }
    }
}
