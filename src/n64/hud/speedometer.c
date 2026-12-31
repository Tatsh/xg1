#include "n64/hud/speedometer.h"

#include "n64/hud/fullracehud.h"
#include "n64/hud/racehud.h"
#include "n64/runtime/raceworker.h"

void DrawRacerSpeedometer(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 speed;
    s32 boost;
    s32 index;
    s32 activeColors;

    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 255, 255);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++,
                       g_pRaceHudTextures[SPEEDOMETER_GAUGE_TEXTURE].data +
                           g_pRaceHudTextures[SPEEDOMETER_GAUGE_TEXTURE].paletteOffset);
    if (racer->finishState) {
        speed = racer->cachedHudSpeed;
    } else {
        speed = sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                      racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                      racer->frameDisplacement[2] * racer->frameDisplacement[2]) *
                g_flSpeedometerDisplayScale;
        racer->cachedHudSpeed = speed;
    }
    boost = 0;
    for (index = 0; index < racer->boostTimerCount; index++) {
        if (racer->boostTimers[index] != SPEEDOMETER_NO_BOOST_TIMER &&
            g_anSpeedometerPreviousPaletteBanks[g_nHudViewportIndex]) {
            boost = 1;
        }
    }
    if (boost) {
        gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++, 0, g_awSpeedometerBoostPalette);
    }
    activeColors = (f64)racer->forwardSpeed * g_dSpeedometerGaugeScale;
    if (activeColors > SPEEDOMETER_PALETTE_COLORS) {
        activeColors = SPEEDOMETER_PALETTE_COLORS;
    }
    for (index = 0; index < SPEEDOMETER_PALETTE_COLORS; index++) {
        g_aawSpeedometerPaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][index] =
            SPEEDOMETER_INACTIVE_COLOR;
    }
    activeColors = SPEEDOMETER_PALETTE_COLORS - 1 - activeColors;
    for (index = SPEEDOMETER_PALETTE_COLORS - 1; index > activeColors; index--) {
        g_aawSpeedometerPaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][index] =
            g_awSpeedometerGradient[index];
    }
    gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++,
                      SPEEDOMETER_FIRST_GAUGE_PALETTE,
                      g_aawSpeedometerPaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank]);
    gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++,
                      SPEEDOMETER_FIRST_GAUGE_PALETTE + 1,
                      g_aawSpeedometerPaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank] +
                          SPEEDOMETER_PALETTE_SLICE_COLORS);
    gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++,
                      SPEEDOMETER_FIRST_GAUGE_PALETTE + 2,
                      g_aawSpeedometerPaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank] +
                          2 * SPEEDOMETER_PALETTE_SLICE_COLORS);
    gDPLoadTLUT_pal16(g_pGraphicsCommandWriteCursor++,
                      SPEEDOMETER_FIRST_GAUGE_PALETTE + 3,
                      g_aawSpeedometerPaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank] +
                          3 * SPEEDOMETER_PALETTE_SLICE_COLORS);
    DrawCi8TextureScreenRectangle(&g_pRaceHudTextures[SPEEDOMETER_GAUGE_TEXTURE], x, y);
    DrawPalettedTextureRectangle(&g_pRaceHudTextures[SPEEDOMETER_DIGIT_TEXTURE_BASE + speed % 10],
                                 x + SPEEDOMETER_ONES_X,
                                 y);
    speed /= 10;
    if (speed > 0) {
        DrawPalettedTextureRectangle(
            &g_pRaceHudTextures[SPEEDOMETER_DIGIT_TEXTURE_BASE + speed % 10],
            x + SPEEDOMETER_TENS_X,
            y);
    }
    speed /= 10;
    if (speed > 0) {
        DrawPalettedTextureRectangle(
            &g_pRaceHudTextures[SPEEDOMETER_DIGIT_TEXTURE_BASE + speed % 10],
            x + SPEEDOMETER_HUNDREDS_X,
            y);
    }
    if (!g_nRacePaused) {
        g_anSpeedometerPreviousPaletteBanks[g_nHudViewportIndex] = g_nViewportMatrixBank;
    } else {
        g_anSpeedometerPreviousPaletteBanks[g_nHudViewportIndex] = 0;
    }
}
