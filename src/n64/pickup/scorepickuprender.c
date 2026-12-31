#include "n64/pickup/scorepickuprender.h"

#include "n64/frontend/wavingpanelmesh.h"
#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"

void RenderScorePickupArtwork(const f32 cameraPosition[3],
                              ScorePickupState *state,
                              f32 position[3],
                              s32 bufferIndex) {
    f32 matrix[4][4];
    f32 transform[4][4];
    f32 scale;
    WavingArtworkPanel *artwork = state->artwork;

    if (state->phase != SCORE_PICKUP_HIDDEN) {
        gSPDisplayList(g_pAlternateDisplayListCursor++, g_adScorePickupArtworkSetup);
        switch ((u32)state->phase) {
        case SCORE_PICKUP_GROWING:
        case SCORE_PICKUP_EXPIRING:
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_COLOR_WHITE,
                            (s32)((u32)state->phaseProgress * SCORE_PICKUP_MAX_OPACITY) /
                                SCORE_PICKUP_FULL_PROGRESS);
            scale = state->phaseProgress * g_dScorePickupProgressScale;
            break;
        case SCORE_PICKUP_COLLECTED:
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_COLOR_WHITE,
                            (s32)((u32)state->phaseProgress * SCORE_PICKUP_MAX_OPACITY) /
                                SCORE_PICKUP_FULL_PROGRESS);
            scale = g_flScorePickupCollectedScale;
            break;
        default:
            gDPSetPrimColor(g_pAlternateDisplayListCursor++,
                            0,
                            0,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_COLOR_WHITE,
                            SCORE_PICKUP_MAX_OPACITY);
            scale = g_flScorePickupAvailableScale;
            break;
        }
        BuildTranslationMatrixF(
            matrix, -SCORE_PICKUP_ARTWORK_HALF_WIDTH, -SCORE_PICKUP_ARTWORK_HALF_HEIGHT, 0.0f);
        BuildScaleMatrix4x4(transform, scale, -scale, scale);
        MultiplyMatrices4x4AliasSafe(matrix, transform, matrix);
        CopyMatrixWithAddedTranslation(matrix, matrix, 0.0f, SCORE_PICKUP_WORLD_LIFT, 0.0f);
        BuildDirectionUpOrientationMatrixF(transform,
                                           state->forwardDirection[0],
                                           state->forwardDirection[1],
                                           state->forwardDirection[2],
                                           state->upVector[0],
                                           state->upVector[1],
                                           state->upVector[2]);
        MultiplyMatrices4x4AliasSafe(matrix, transform, matrix);
        CopyMatrixWithAddedTranslation(matrix,
                                       matrix,
                                       position[0] - cameraPosition[0],
                                       position[1] - cameraPosition[1],
                                       position[2] - cameraPosition[2]);
        PackFloatMatrixToRspFixed(matrix, &g_pSceneMatrixBuffer[g_nSceneMatrixCount][bufferIndex]);
        gSPMatrix(g_pAlternateDisplayListCursor++,
                  &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][bufferIndex],
                  G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        RenderWavingPanelMesh(artwork, SCORE_PICKUP_COLOR_WHITE, 1, 1, 0);
    }
    gSPEndDisplayList(g_pAlternateDisplayListCursor++);
}
