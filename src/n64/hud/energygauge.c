#include "n64/hud/energygauge.h"

void DrawRacerWeaponEnergyGauge(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 activeColors;
    s32 index;

    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    ENERGY_GAUGE_OPAQUE_COMPONENT,
                    ENERGY_GAUGE_OPAQUE_COMPONENT,
                    ENERGY_GAUGE_OPAQUE_COMPONENT,
                    ENERGY_GAUGE_OPAQUE_COMPONENT);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++,
                       g_pRaceHudTextures[ENERGY_GAUGE_TEXTURE].data +
                           g_pRaceHudTextures[ENERGY_GAUGE_TEXTURE].paletteOffset);
    activeColors = racer->weaponEnergy * ENERGY_GAUGE_ENERGY_SCALE;
    if (activeColors > ENERGY_GAUGE_PALETTE_COLORS) {
        activeColors = ENERGY_GAUGE_PALETTE_COLORS;
    }
    for (index = 0; index < ENERGY_GAUGE_PALETTE_COLORS; index++) {
        g_awWeaponEnergyGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][index] =
            ENERGY_GAUGE_INACTIVE_COLOR;
    }
    for (index = 0; index < activeColors; index++) {
        g_awWeaponEnergyGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][index] =
            g_awHudHealthEnergyColors[index];
    }
    gDPLoadTLUT_pal16(
        g_pGraphicsCommandWriteCursor++,
        ENERGY_GAUGE_FIRST_PALETTE,
        g_awWeaponEnergyGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank]);
    gDPLoadTLUT_pal16(
        g_pGraphicsCommandWriteCursor++,
        ENERGY_GAUGE_FIRST_PALETTE + 1,
        g_awWeaponEnergyGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank] +
            ENERGY_GAUGE_PALETTE_SLICE_COLORS);
    DrawCi8TextureScreenRectangle(&g_pRaceHudTextures[ENERGY_GAUGE_TEXTURE], x, y);
}
