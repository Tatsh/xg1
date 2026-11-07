#include "raceprogressstrip.h"

void DrawRaceProgressStrip(RacerPhysicsStateCandidate *racer,
                           RaceViewportRectangleCandidate *viewport,
                           RaceViewportCameraCandidate *camera,
                           s32 x,
                           s32 y,
                           s32 vertical) {
    Vtx *vertices;
    s32 scroll;
    s32 i;
    f32 relative;
    f32 edgeOpacity;
    f32 hitOpacity;
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    gDPLoadTLUT_pal256(g_pGraphicsCommandWriteCursor++,
                       g_pRaceHudTextures[PROGRESS_MARKER_TEXTURE].data +
                           g_pRaceHudTextures[PROGRESS_MARKER_TEXTURE].paletteOffset);
    gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                        g_pRaceHudTextures[PROGRESS_STRIP_TEXTURE].data +
                            g_pRaceHudTextures[PROGRESS_STRIP_TEXTURE].pixelOffset,
                        G_IM_FMT_CI,
                        G_IM_SIZ_8b,
                        g_pRaceHudTextures[PROGRESS_STRIP_TEXTURE].width,
                        g_pRaceHudTextures[PROGRESS_STRIP_TEXTURE].height,
                        0,
                        G_TX_WRAP,
                        G_TX_CLAMP,
                        PROGRESS_TEXTURE_MASK,
                        G_TX_NOMASK,
                        PROGRESS_TEXTURE_SHIFT,
                        G_TX_NOLOD);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    PROGRESS_ALPHA_MAX,
                    PROGRESS_ALPHA_MAX,
                    PROGRESS_ALPHA_MAX,
                    PROGRESS_STRIP_ALPHA);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, PROGRESS_CC_STRIP, PROGRESS_CC_STRIP);
    vertices = (Vtx *)g_pAlternateDisplayListCursor;
    if (!vertical) {
        scroll = (racer->trackProbe.path.progress / PROGRESS_TEXTURE_SCROLL_DIVISOR) &
                 PROGRESS_TEXTURE_PERIOD_MASK;
        PROGRESS_VERTEX(vertices[0], x - PROGRESS_STRIP_OUTER_HALF, y, scroll, 0, 0);
        PROGRESS_VERTEX(vertices[1],
                        x - PROGRESS_STRIP_INNER_HALF,
                        y,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[2],
                        x - PROGRESS_STRIP_OUTER_HALF,
                        y + PROGRESS_STRIP_THICKNESS,
                        scroll,
                        PROGRESS_TEXTURE_HEIGHT,
                        0);
        PROGRESS_VERTEX(vertices[3],
                        x - PROGRESS_STRIP_INNER_HALF,
                        y + PROGRESS_STRIP_THICKNESS,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[4],
                        x - PROGRESS_STRIP_INNER_HALF,
                        y,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[5],
                        x + PROGRESS_STRIP_INNER_HALF,
                        y,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[6],
                        x - PROGRESS_STRIP_INNER_HALF,
                        y + PROGRESS_STRIP_THICKNESS,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[7],
                        x + PROGRESS_STRIP_INNER_HALF,
                        y + PROGRESS_STRIP_THICKNESS,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[8],
                        x + PROGRESS_STRIP_INNER_HALF,
                        y,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[9],
                        x + PROGRESS_STRIP_OUTER_HALF,
                        y,
                        scroll + PROGRESS_TEXTURE_OUTER_END,
                        0,
                        0);
        PROGRESS_VERTEX(vertices[10],
                        x + PROGRESS_STRIP_INNER_HALF,
                        y + PROGRESS_STRIP_THICKNESS,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[11],
                        x + PROGRESS_STRIP_OUTER_HALF,
                        y + PROGRESS_STRIP_THICKNESS,
                        scroll + PROGRESS_TEXTURE_OUTER_END,
                        PROGRESS_TEXTURE_HEIGHT,
                        0);
    } else {
        scroll = -((racer->trackProbe.path.progress / PROGRESS_TEXTURE_SCROLL_DIVISOR) &
                   PROGRESS_TEXTURE_PERIOD_MASK);
        PROGRESS_VERTEX(vertices[0], x, y - PROGRESS_STRIP_OUTER_HALF, scroll, 0, 0);
        PROGRESS_VERTEX(vertices[1],
                        x,
                        y - PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[2],
                        x + PROGRESS_STRIP_THICKNESS,
                        y - PROGRESS_STRIP_OUTER_HALF,
                        scroll,
                        PROGRESS_TEXTURE_HEIGHT,
                        0);
        PROGRESS_VERTEX(vertices[3],
                        x + PROGRESS_STRIP_THICKNESS,
                        y - PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[4],
                        x,
                        y - PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[5],
                        x,
                        y + PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[6],
                        x + PROGRESS_STRIP_THICKNESS,
                        y - PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_START,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[7],
                        x + PROGRESS_STRIP_THICKNESS,
                        y + PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[8],
                        x,
                        y + PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        0,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[9],
                        x,
                        y + PROGRESS_STRIP_OUTER_HALF,
                        scroll + PROGRESS_TEXTURE_OUTER_END,
                        0,
                        0);
        PROGRESS_VERTEX(vertices[10],
                        x + PROGRESS_STRIP_THICKNESS,
                        y + PROGRESS_STRIP_INNER_HALF,
                        scroll + PROGRESS_TEXTURE_INNER_END,
                        PROGRESS_TEXTURE_HEIGHT,
                        PROGRESS_STRIP_ALPHA);
        PROGRESS_VERTEX(vertices[11],
                        x + PROGRESS_STRIP_THICKNESS,
                        y + PROGRESS_STRIP_OUTER_HALF,
                        scroll + PROGRESS_TEXTURE_OUTER_END,
                        PROGRESS_TEXTURE_HEIGHT,
                        0);
    }
    g_pAlternateDisplayListCursor =
        (Gfx *)((Vtx *)g_pAlternateDisplayListCursor + PROGRESS_STRIP_VERTICES);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_PUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, PROGRESS_STRIP_VERTICES, 0);
    gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0, 1, 2, 3, 0);
    gSP2Triangles(g_pGraphicsCommandWriteCursor++, 4, 5, 6, 0, 5, 6, 7, 0);
    gSP2Triangles(g_pGraphicsCommandWriteCursor++, 8, 9, 10, 0, 9, 10, 11, 0);
    gDPLoadTextureBlock(g_pGraphicsCommandWriteCursor++,
                        g_pRaceHudTextures[PROGRESS_MARKER_TEXTURE].data +
                            g_pRaceHudTextures[PROGRESS_MARKER_TEXTURE].pixelOffset,
                        G_IM_FMT_CI,
                        G_IM_SIZ_8b,
                        g_pRaceHudTextures[PROGRESS_MARKER_TEXTURE].width,
                        g_pRaceHudTextures[PROGRESS_MARKER_TEXTURE].height,
                        0,
                        G_TX_CLAMP,
                        G_TX_CLAMP,
                        G_TX_NOMASK,
                        G_TX_NOMASK,
                        G_TX_NOLOD,
                        G_TX_NOLOD);
    gSPPopMatrix(g_pGraphicsCommandWriteCursor++, G_MTX_PROJECTION);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, PROGRESS_CC_MARKER, PROGRESS_CC_MARKER);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    for (i = g_nCollisionRacerLimit - 1; i >= 0; i--) {
        relative = (u16)g_adRacerPhysicsStates[i].trackProbe.path.progress -
                   (u16)racer->trackProbe.path.progress;
        if (relative < -PROGRESS_HALF_PERIOD) {
            relative += PROGRESS_PERIOD;
        }
        if (relative > PROGRESS_HALF_PERIOD) {
            relative -= PROGRESS_PERIOD;
        }
        relative *= PROGRESS_SCALE;
        relative = (s32)relative << G_TEXTURE_IMAGE_FRAC;
        if (relative < -PROGRESS_VISIBLE_HALF || relative > PROGRESS_VISIBLE_HALF) {
            continue;
        }
        edgeOpacity = 1.0f;
        if (relative < -PROGRESS_SOLID_HALF) {
            edgeOpacity = (relative + PROGRESS_VISIBLE_HALF) * PROGRESS_EDGE_SCALE;
        }
        if (relative > PROGRESS_SOLID_HALF) {
            edgeOpacity = (PROGRESS_VISIBLE_HALF - relative) * PROGRESS_EDGE_SCALE;
        }
        relative -= PROGRESS_MARKER_OFFSET;
        hitOpacity = PROGRESS_ALPHA_MAX;
        if (g_adRacerPhysicsStates[i].lastHitTick != PROGRESS_NO_HIT &&
            g_nSimulationTick - g_adRacerPhysicsStates[i].lastHitTick < PROGRESS_HIT_FADE_TICKS) {
            hitOpacity *= (f32)((g_nSimulationTick - g_adRacerPhysicsStates[i].lastHitTick) *
                                PROGRESS_HIT_FADE_SCALE);
        }
        gDPPipeSync(g_pGraphicsCommandWriteCursor++);
        gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                        0,
                        0,
                        PROGRESS_ALPHA_MAX,
                        PROGRESS_ALPHA_MAX,
                        PROGRESS_ALPHA_MAX,
                        (u32)hitOpacity);
        gDPSetEnvColor(
            g_pGraphicsCommandWriteCursor++,
            PROGRESS_ALPHA_MAX,
            PROGRESS_ALPHA_MAX,
            PROGRESS_ALPHA_MAX,
            (u32)((PROGRESS_ALPHA_MAX - g_adRacerPhysicsStates[i].transparency) * edgeOpacity));
        if (!vertical) {
            if (g_adRacerPhysicsStates[i].controlMode == RACER_CONTROL_HUMAN) {
                gSPTextureRectangle(
                    g_pGraphicsCommandWriteCursor++,
                    (u32)((x << G_TEXTURE_IMAGE_FRAC) + relative - PROGRESS_MARKER_CENTER),
                    (y << G_TEXTURE_IMAGE_FRAC),
                    (u32)(((x + PROGRESS_HUMAN_MARKER_RIGHT) << G_TEXTURE_IMAGE_FRAC) + relative -
                          PROGRESS_MARKER_CENTER),
                    ((y + PROGRESS_MARKER_SIZE) << G_TEXTURE_IMAGE_FRAC),
                    G_TX_RENDERTILE,
                    g_adRacerPhysicsStates[i].vehicleParameters->vehicleIndex *
                        PROGRESS_MARKER_TEXTURE_STRIDE,
                    0,
                    PROGRESS_TEXTURE_STEP,
                    PROGRESS_TEXTURE_STEP);
            } else {
                gSPTextureRectangle(
                    g_pGraphicsCommandWriteCursor++,
                    (u32)((x << G_TEXTURE_IMAGE_FRAC) + relative),
                    (y << G_TEXTURE_IMAGE_FRAC),
                    (u32)(((x + PROGRESS_AI_MARKER_SIZE) << G_TEXTURE_IMAGE_FRAC) + relative),
                    ((y + PROGRESS_AI_MARKER_SIZE) << G_TEXTURE_IMAGE_FRAC),
                    G_TX_RENDERTILE,
                    g_adRacerPhysicsStates[i].vehicleParameters->vehicleIndex *
                        PROGRESS_MARKER_TEXTURE_STRIDE,
                    PROGRESS_AI_TEXTURE_ROW,
                    PROGRESS_TEXTURE_STEP,
                    PROGRESS_TEXTURE_STEP);
            }
        } else {
            if (g_adRacerPhysicsStates[i].controlMode == RACER_CONTROL_HUMAN) {
                gSPTextureRectangle(
                    g_pGraphicsCommandWriteCursor++,
                    ((x << G_TEXTURE_IMAGE_FRAC) - PROGRESS_MARKER_CENTER),
                    (u32)((y << G_TEXTURE_IMAGE_FRAC) - relative),
                    (((x + PROGRESS_HUMAN_MARKER_RIGHT) << G_TEXTURE_IMAGE_FRAC) -
                     PROGRESS_MARKER_CENTER),
                    (u32)(((y + PROGRESS_MARKER_SIZE) << G_TEXTURE_IMAGE_FRAC) - relative),
                    G_TX_RENDERTILE,
                    g_adRacerPhysicsStates[i].vehicleParameters->vehicleIndex *
                        PROGRESS_MARKER_TEXTURE_STRIDE,
                    0,
                    PROGRESS_TEXTURE_STEP,
                    PROGRESS_TEXTURE_STEP);
            } else {
                gSPTextureRectangle(
                    g_pGraphicsCommandWriteCursor++,
                    (x << G_TEXTURE_IMAGE_FRAC),
                    (u32)((y << G_TEXTURE_IMAGE_FRAC) - relative),
                    ((x + PROGRESS_AI_MARKER_SIZE) << G_TEXTURE_IMAGE_FRAC),
                    (u32)(((y + PROGRESS_AI_MARKER_SIZE) << G_TEXTURE_IMAGE_FRAC) - relative),
                    G_TX_RENDERTILE,
                    g_adRacerPhysicsStates[i].vehicleParameters->vehicleIndex *
                        PROGRESS_MARKER_TEXTURE_STRIDE,
                    PROGRESS_AI_TEXTURE_ROW,
                    PROGRESS_TEXTURE_STEP,
                    PROGRESS_TEXTURE_STEP);
            }
        }
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
}
