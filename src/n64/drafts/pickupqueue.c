#include "n64/drafts/pickupqueue.h"

void DrawRacerPickupQueue(RacerPhysicsStateCandidate *racer, s32 x, s32 y) {
    s32 index;
    s32 frame;
    s32 weight;
    s32 colorWeight;
    s32 color;
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 position;
    const u8 *sourceColor;
    u32 packedColor;

    position = x;
    frame = (g_nSimulationTick / PICKUP_QUEUE_TICKS_PER_FRAME) & (PICKUP_QUEUE_FRAME_COUNT - 1);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++,
                       g_pRaceHudTextures[PICKUP_QUEUE_ICON_TEXTURE].data +
                           g_pRaceHudTextures[PICKUP_QUEUE_ICON_TEXTURE].paletteOffset);
    for (index = 0; index < racer->boostTimerCount; index++) {
        if (racer->boostTimers[index] == PICKUP_QUEUE_READY_TIMER) {
            gDPSetRenderMode(
                g_pGraphicsCommandWriteCursor++, PICKUP_QUEUE_READY_RENDER_MODE, G_RM_OPA_SURF2);
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PICKUP_QUEUE_COLOR_MAX,
                            PICKUP_QUEUE_COLOR_MAX,
                            PICKUP_QUEUE_COLOR_MAX,
                            PICKUP_QUEUE_COLOR_MAX);
            DrawCi8TextureOrientedQuad(&g_pRaceHudTextures[PICKUP_QUEUE_ICON_TEXTURE],
                                       position + PICKUP_QUEUE_ICON_CENTER,
                                       y + PICKUP_QUEUE_ICON_CENTER,
                                       g_nSimulationTick,
                                       0,
                                       0,
                                       PICKUP_QUEUE_NO_TARGET,
                                       PICKUP_QUEUE_NO_TARGET);
            DrawCi8TextureScreenRectangle(
                &g_pRaceHudTextures[PICKUP_QUEUE_FRAME_TEXTURE + frame], position, y);
        } else {
            weight = (f64)racer->boostTimers[index] * g_dPickupQueueCountdownWeightScale;
            colorWeight = weight * 2;
            if (weight > PICKUP_QUEUE_WEIGHT_ONE / 2) {
                colorWeight = PICKUP_QUEUE_WEIGHT_ONE;
            }
            sourceColor = g_aabPickupQueuePaletteColors[0];
            for (color = 0; color < PICKUP_QUEUE_PALETTE_COLORS; color++) {
                red = (InterpolateIntegersFixed12(
                           PICKUP_QUEUE_COLOR_MAX, *sourceColor++, colorWeight) /
                       PICKUP_QUEUE_COMPONENT_STEP) &
                      PICKUP_QUEUE_COMPONENT_MASK;
                green = (InterpolateIntegersFixed12(
                             PICKUP_QUEUE_COLOR_MAX, *sourceColor++, colorWeight) /
                         PICKUP_QUEUE_COMPONENT_STEP) &
                        PICKUP_QUEUE_COMPONENT_MASK;
                blue = InterpolateIntegersFixed12(
                           PICKUP_QUEUE_COLOR_MAX, *sourceColor++, colorWeight) /
                       PICKUP_QUEUE_COMPONENT_STEP;
                sourceColor++;
                packedColor = GPACK_RGBA5551(red * PICKUP_QUEUE_COMPONENT_STEP,
                                             green * PICKUP_QUEUE_COMPONENT_STEP,
                                             blue * PICKUP_QUEUE_COMPONENT_STEP,
                                             1);
                g_aawPickupQueuePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank][color] =
                    packedColor;
            }
            gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
            alpha = InterpolateIntegersFixed12(0, PICKUP_QUEUE_ALPHA_TARGET, weight);
            if (alpha > PICKUP_QUEUE_COLOR_MAX) {
                alpha = PICKUP_QUEUE_COLOR_MAX;
            }
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                            0,
                            0,
                            PICKUP_QUEUE_COLOR_MAX,
                            PICKUP_QUEUE_COLOR_MAX,
                            PICKUP_QUEUE_COLOR_MAX,
                            alpha);
            gDPLoadTLUT_pal16(
                g_pGraphicsCommandWriteCursor++,
                PICKUP_QUEUE_PALETTE_BANK,
                g_aawPickupQueuePaletteBuffers[g_nHudViewportIndex][g_nViewportMatrixBank]);
            DrawCi8TextureOrientedQuad(
                &g_pRaceHudTextures[PICKUP_QUEUE_ICON_TEXTURE],
                position + PICKUP_QUEUE_ICON_CENTER,
                y + PICKUP_QUEUE_ICON_CENTER,
                (f32)(racer->boostTimers[index] * PICKUP_QUEUE_ANGLE_PER_TICK),
                0,
                0,
                PICKUP_QUEUE_NO_TARGET,
                PICKUP_QUEUE_NO_TARGET);
            DrawCi8TextureOrientedQuad(
                &g_pRaceHudTextures[PICKUP_QUEUE_FRAME_TEXTURE + frame],
                position + PICKUP_QUEUE_ICON_CENTER,
                y + PICKUP_QUEUE_ICON_CENTER,
                (f32)(racer->boostTimers[index] * PICKUP_QUEUE_ANGLE_PER_TICK),
                0,
                0,
                PICKUP_QUEUE_NO_TARGET,
                PICKUP_QUEUE_NO_TARGET);
        }
        position += PICKUP_QUEUE_ICON_SPACING;
    }
}
