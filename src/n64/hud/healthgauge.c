#include "n64/hud/healthgauge.h"

void DrawRacerHealthGauge(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 activeColors;
    s32 index;

    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++,
                       g_pRaceHudTextures[HEALTH_GAUGE_TEXTURE].data +
                           g_pRaceHudTextures[HEALTH_GAUGE_TEXTURE].paletteOffset);
    if (racer->finishState) {
        activeColors = racer->cachedHudHealth;
    } else {
        activeColors = racer->health * HEALTH_GAUGE_HEALTH_SCALE;
        racer->cachedHudHealth = activeColors;
    }
    if (activeColors > HEALTH_GAUGE_PALETTE_COLORS) {
        activeColors = HEALTH_GAUGE_PALETTE_COLORS;
    }
    for (index = 0; index < HEALTH_GAUGE_PALETTE_COLORS; index++) {
        g_awHealthGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][index] =
            HEALTH_GAUGE_INACTIVE_COLOR;
    }
    for (index = 0; index < activeColors; index++) {
        g_awHealthGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][index] =
            g_awHudHealthEnergyColors[index];
    }
    gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++,
                      HEALTH_GAUGE_FIRST_PALETTE,
                      g_awHealthGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank]);
    gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++,
                      HEALTH_GAUGE_FIRST_PALETTE + 1,
                      g_awHealthGaugePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank] +
                          HEALTH_GAUGE_PALETTE_SLICE_COLORS);
    DrawCi8TextureScreenRectangle(&g_pRaceHudTextures[HEALTH_GAUGE_TEXTURE], x, y);
    if (racer->impactFlashFrames) {
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        255,
                        255,
                        255,
                        (u32)(racer->impactFlashFrames * HEALTH_GAUGE_FLASH_ALPHA_SCALE));
        DrawCi8TextureScreenRectangle(
            &g_pRaceHudTextures[HEALTH_GAUGE_FLASH_TEXTURE], x, y + HEALTH_GAUGE_FLASH_Y);
    }
}
