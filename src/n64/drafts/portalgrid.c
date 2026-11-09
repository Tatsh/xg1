#include "n64/drafts/portalgrid.h"

void InitializePortalMembraneGrids(PortalMembraneSimulation *simulation, s32 style) {
    u16 textureS[2] = {PORTAL_GRID_TEXTURE_MINIMUM, PORTAL_GRID_TEXTURE_MAXIMUM};
    u16 textureT[2] = {PORTAL_GRID_TEXTURE_MINIMUM, PORTAL_GRID_TEXTURE_MAXIMUM};
    f32 trackShape[PORTAL_WAVE_SIDE] = {
        0.01f, 0.17f, 0.34f, 0.5f, 0.64f, 0.77f, 0.87f, 0.94f, 0.98f, 1.0f};
    f32 recoveryWidth[PORTAL_WAVE_SIDE] = {
        0.01f, 0.34f, 0.64f, 0.87f, 0.98f, 0.98f, 0.87f, 0.64f, 0.34f, 0.01f};
    f32 recoveryHeight[PORTAL_WAVE_SIDE] = {
        -1.0f, -0.94f, -0.77f, -0.5f, -0.17f, 0.17f, 0.5f, 0.77f, 0.94f, 1.0f};
    s32 bank;
    s32 row;
    s32 column;
    s32 x;
    s32 normalY;
    s32 index;
    f32 width;

    for (bank = 0; bank < PORTAL_GRID_BANKS; bank++) {
        for (row = 0; row < PORTAL_WAVE_SIDE; row++) {
            index = row * PORTAL_WAVE_SIDE;
            for (column = 0, x = PORTAL_GRID_LEFT, normalY = 0; column < PORTAL_WAVE_SIDE; column++,
                index++,
                x += PORTAL_GRID_COLUMN_SPACING,
                normalY += PORTAL_GRID_NORMAL_STEP) {
                if (style == PORTAL_GRID_RECOVERY) {
                    simulation->vertices[bank][index].v.ob[1] =
                        (s32)(recoveryHeight[PORTAL_WAVE_SIDE - 1 - row] * PORTAL_GRID_HEIGHT);
                    width = recoveryWidth[row];
                } else {
                    simulation->vertices[bank][index].v.ob[1] =
                        (s32)(trackShape[PORTAL_WAVE_SIDE - 1 - row] * PORTAL_GRID_HEIGHT);
                    width = trackShape[row];
                }
                simulation->vertices[bank][index].v.ob[0] = (s32)(x * width);
                simulation->vertices[bank][index].v.ob[2] = 0;
                simulation->vertices[bank][index].v.flag = 0;
                simulation->vertices[bank][index].v.tc[0] = textureS[column & 1];
                simulation->vertices[bank][index].v.tc[1] = textureT[row & 1];
                simulation->vertices[bank][index].v.cn[0] = 0;
                simulation->vertices[bank][index].v.cn[1] = normalY;
                simulation->vertices[bank][index].v.cn[2] = 0;
                simulation->vertices[bank][index].v.cn[3] = PORTAL_GRID_OPACITY;
            }
        }
    }
    for (index = 0; index < PORTAL_WAVE_SAMPLES; index++) {
        simulation->height[index] = 0;
        simulation->velocity[index] = 0;
    }
}
