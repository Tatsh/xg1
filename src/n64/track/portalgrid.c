#include "n64/track/portalgrid.h"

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
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register s32 x __asm__("$8");
    register s32 coordinate __asm__("$3");
#else
    s32 x;
    s32 coordinate;
#endif
    s32 index;
    f32 width;

    for (bank = 0; bank < PORTAL_GRID_BANKS; bank++) {
        for (row = 0; row < PORTAL_WAVE_SIDE; row++) {
            index = row * PORTAL_WAVE_SIDE;
            for (x = PORTAL_GRID_LEFT, column = 0; column < PORTAL_WAVE_SIDE;
                 column++, x += PORTAL_GRID_COLUMN_SPACING) {
                if (style == PORTAL_GRID_RECOVERY) {
                    coordinate =
                        (s32)(recoveryHeight[PORTAL_WAVE_SIDE - 1 - row] * PORTAL_GRID_HEIGHT);
                    simulation->vertices[bank][index].v.ob[1] = coordinate;
                    width = recoveryWidth[row];
                } else {
                    coordinate = (s32)(trackShape[PORTAL_WAVE_SIDE - 1 - row] * PORTAL_GRID_HEIGHT);
                    simulation->vertices[bank][index].v.ob[1] = coordinate;
                    width = trackShape[row];
                }
                coordinate = (s32)(x * width);
                simulation->vertices[bank][index].v.ob[0] = coordinate;
                simulation->vertices[bank][index].v.ob[2] = 0;
                simulation->vertices[bank][index].v.flag = 0;
                simulation->vertices[bank][index].v.tc[0] = textureS[column & 1];
                simulation->vertices[bank][index].v.tc[1] = textureT[row & 1];
                simulation->vertices[bank][index].v.cn[0] = 0;
                simulation->vertices[bank][index].v.cn[1] = column * PORTAL_GRID_NORMAL_STEP;
                simulation->vertices[bank][index].v.cn[2] = 0;
                simulation->vertices[bank][index].v.cn[3] = PORTAL_GRID_OPACITY;
                ++index;
            }
        }
    }
    for (index = 0; index < PORTAL_WAVE_SAMPLES; index++) {
        simulation->height[index] = 0;
        simulation->velocity[index] = 0;
    }
}
