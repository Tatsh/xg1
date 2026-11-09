#include "n64/drafts/portalnormals.h"

#include "common/vector.h"
#include "n64/presentation.h"
#include "n64/recoveryportal.h"

void UpdatePortalMembraneVertexNormals(const RacerCameraState *camera,
                                       PortalMembraneSimulation *simulation,
                                       s32 bank) {
    f32 columnTangent[3];
    f32 rowTangent[3];
    f32 normal[3];
    f32 currentHeight;
    Vtx *trackVertices = g_apTrackPortalMembraneVertices[bank];
    Vtx *recoveryVertices = g_apRecoveryPortalMembraneVertices[bank];
    s32 row;
    s32 rowStart;
    s32 index;

    if (simulation->lastNormalFrame != g_dwRaceHudRenderFrameCounter) {
        simulation->lastNormalFrame = g_dwRaceHudRenderFrameCounter;
        columnTangent[0] = PORTAL_NORMAL_COLUMN_SPACING;
        columnTangent[1] = 0.0f;
        columnTangent[2] = 0.0f;
        rowTangent[0] = 0.0f;
        rowTangent[1] = PORTAL_NORMAL_ROW_SPACING;
        rowTangent[2] = 0.0f;
        for (row = 0, rowStart = 0; row < PORTAL_WAVE_SIDE; row++, rowStart += PORTAL_WAVE_SIDE) {
            index = rowStart;
            do {
                currentHeight = simulation->height[index];
                if (index != rowStart + PORTAL_WAVE_SIDE - 1) {
                    columnTangent[2] = currentHeight - simulation->height[index + 1];
                } else {
                    columnTangent[2] =
                        simulation->height[rowStart + PORTAL_WAVE_SIDE - 2] - currentHeight;
                }
                if (row != PORTAL_WAVE_SIDE - 1) {
                    rowTangent[2] = currentHeight - simulation->height[index + PORTAL_WAVE_SIDE];
                } else {
                    rowTangent[2] = simulation->height[index - PORTAL_WAVE_SIDE] - currentHeight;
                }
                CrossProductWithXAxisFallback(columnTangent, rowTangent, normal);
                NormalizeVectorComponentsUnchecked(&normal[0], &normal[1], &normal[2]);
                normal[0] *= PORTAL_NORMAL_COMPONENT_SCALE;
                normal[1] *= PORTAL_NORMAL_COMPONENT_SCALE;
                normal[2] *= PORTAL_NORMAL_COMPONENT_SCALE;
                trackVertices[index].v.cn[0] = (u8)normal[0];
                trackVertices[index].v.cn[1] = (u8)normal[1];
                trackVertices[index].v.cn[2] = (u8)normal[2];
                recoveryVertices[index].v.cn[0] = (u8)normal[0];
                recoveryVertices[index].v.cn[1] = (u8)normal[1];
                recoveryVertices[index].v.cn[2] = (u8)normal[2];
                index++;
            } while (index < rowStart + PORTAL_WAVE_SIDE);
        }
    }
}
