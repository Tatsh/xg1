#include "n64/frontend/trackrecordpreview.h"

#include "common/widestring.h"
#include "n64/save/gamesavestate.h"
#include "n64/text/font.h"

void DrawTrackHighScorePreview(s32 trackIndex, s32 opacity, s32 stationary) {
    u16 time[TRACK_PREVIEW_TIME_BUFFER];
    s32 baseline, tipY, alpha;
    s32 row, offset, ticks, rowUnits, rowTop;
    s32 valueX;
    f32 fraction;
    Vtx *vertices;

    if (trackIndex % TRACK_PREVIEW_GROUP_SIZE == 0) {
        baseline = TRACK_PREVIEW_FIRST_Y;
        tipY = TRACK_PREVIEW_FIRST_TIP_Y;
    } else if (trackIndex % TRACK_PREVIEW_GROUP_SIZE == 1) {
        baseline = TRACK_PREVIEW_SECOND_Y;
        tipY = TRACK_PREVIEW_SECOND_TIP_Y;
    } else {
        baseline = TRACK_PREVIEW_THIRD_Y;
        tipY = TRACK_PREVIEW_THIRD_TIP_Y;
    }
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adMenuOrthographicProjection,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_sMenuIdentityMatrix,
              G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
    vertices = &g_pMenuGraphicsFrame->vertices[g_pMenuGraphicsFrame->vertexCount];
    g_pMenuGraphicsFrame->vertexCount += TRACK_PREVIEW_VERTEX_COUNT;
    vertices[0].v.ob[0] = TRACK_PREVIEW_LEFT;
    vertices[0].v.ob[1] = baseline + TRACK_PREVIEW_TOP_OFFSET;
    vertices[0].v.ob[2] = 0;
    vertices[0].v.flag = 0;
    vertices[0].v.tc[0] = 0;
    vertices[0].v.tc[1] = 0;
    vertices[0].v.cn[0] = 0;
    vertices[0].v.cn[1] = 0;
    vertices[0].v.cn[2] = 0;
    vertices[0].v.cn[3] = 0;
    vertices[1].v.ob[0] = TRACK_PREVIEW_LEFT;
    vertices[1].v.ob[1] = baseline + TRACK_PREVIEW_BOTTOM_OFFSET;
    vertices[1].v.ob[2] = 0;
    vertices[1].v.flag = 0;
    vertices[1].v.tc[0] = 0;
    vertices[1].v.tc[1] = 0;
    vertices[1].v.cn[0] = 0;
    vertices[1].v.cn[1] = 0;
    vertices[1].v.cn[2] = 0;
    vertices[1].v.cn[3] = 0;
    vertices[2].v.ob[0] = TRACK_PREVIEW_RIGHT;
    vertices[2].v.ob[1] = tipY;
    vertices[2].v.ob[2] = 0;
    vertices[2].v.flag = 0;
    vertices[2].v.tc[0] = 0;
    vertices[2].v.tc[1] = 0;
    vertices[2].v.cn[0] = TRACK_PREVIEW_COLOR_MAX;
    vertices[2].v.cn[1] = TRACK_PREVIEW_COLOR_MAX;
    vertices[2].v.cn[2] = TRACK_PREVIEW_COLOR_MAX;
    alpha = opacity / TRACK_PREVIEW_ALPHA_DIVISOR;
    vertices[2].v.cn[3] = alpha;
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, TRACK_PREVIEW_VERTEX_COUNT, 0);
    gSP1Triangle(g_pGraphicsCommandWriteCursor++, 0, 1, 2, 0);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szTrackPreviewTitleFormat,
                              TRACK_PREVIEW_TITLE_HEIGHT,
                              TRACK_PREVIEW_TEXT_RGB,
                              alpha);
    valueX = TRACK_PREVIEW_VALUE_X;
    for (row = 0; row < TRACK_RECORD_RANKS; row++) {
        rowUnits = row * TRACK_PREVIEW_ROW_UNITS;
        ticks = g_sLiveGameSave.tracks[trackIndex].lapRecords[row].ticks;
        offset = 0;
        if (!stationary) {
            fraction = (f32)(TRACK_PREVIEW_OPACITY_ONE - opacity) * TRACK_PREVIEW_FRACTION_SCALE;
            fraction = fraction * fraction * fraction * TRACK_PREVIEW_CUBIC_SCALE;
            fraction = (TRACK_RECORD_RANKS - 1 - row) * TRACK_PREVIEW_RANK_DELAY - fraction;
            fraction = TRACK_PREVIEW_MIN(fraction, 0.0f);
            offset = fraction;
        }
        if (g_sLiveGameSave.selectedRaceMode == TRACK_PREVIEW_POINTS_MODE) {
            s32 x;
            s32 y;

            rowTop = rowUnits * TRACK_PREVIEW_ROW_UNIT_HEIGHT;
            x = valueX + offset;
            y = baseline + rowTop;
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szTrackPreviewScoreFormat,
                                      TRACK_PREVIEW_VALUE_LAYOUT,
                                      x,
                                      y,
                                      TRACK_PREVIEW_VALUE_WIDTH,
                                      TRACK_PREVIEW_TEXT_SCALE,
                                      g_sLiveGameSave.tracks[trackIndex].scoreRecords[row].points);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szTrackPreviewNameFormat,
                                      TRACK_PREVIEW_NAME_LAYOUT,
                                      x + TRACK_PREVIEW_NAME_OFFSET,
                                      y,
                                      TRACK_PREVIEW_TEXT_SCALE,
                                      TRACK_PREVIEW_TEXT_SCALE,
                                      g_sLiveGameSave.tracks[trackIndex].scoreRecords[row].name);
        } else {
            s32 x;
            s32 y;

            rowTop = rowUnits * TRACK_PREVIEW_ROW_UNIT_HEIGHT;
            FormatWideTextFromByteFormatString(
                time,
                g_szTrackPreviewTimeFormat,
                ticks / (TRACK_PREVIEW_TICKS_PER_SECOND * TRACK_PREVIEW_SECONDS_PER_MINUTE),
                (ticks / TRACK_PREVIEW_TICKS_PER_SECOND) % TRACK_PREVIEW_SECONDS_PER_MINUTE,
                ((ticks % TRACK_PREVIEW_TICKS_PER_SECOND) * TRACK_PREVIEW_HUNDREDTHS) /
                    TRACK_PREVIEW_TICKS_PER_SECOND);
            x = valueX + offset;
            y = baseline + rowTop;
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szTrackPreviewWideTimeFormat,
                                      TRACK_PREVIEW_VALUE_LAYOUT,
                                      x,
                                      y,
                                      TRACK_PREVIEW_TIME_WIDTH,
                                      TRACK_PREVIEW_TEXT_SCALE,
                                      time);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szTrackPreviewNameFormat,
                                      TRACK_PREVIEW_NAME_LAYOUT,
                                      x + TRACK_PREVIEW_NAME_OFFSET,
                                      y,
                                      TRACK_PREVIEW_TEXT_SCALE,
                                      TRACK_PREVIEW_TEXT_SCALE,
                                      g_sLiveGameSave.tracks[trackIndex].lapRecords[row].name);
        }
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
}
