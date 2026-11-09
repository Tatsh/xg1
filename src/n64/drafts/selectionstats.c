#include "n64/drafts/selectionstats.h"

#include "n64/localization.h"
#include "n64/spatialsound.h"

void DrawVehicleSelectionStatistics(s32 vehicle,
                                    const s32 *statistics,
                                    s32 left,
                                    s32 right,
                                    s32 top,
                                    s32 bottom,
                                    s32 opacity,
                                    s32 selectedVehicle) {
    s32 startX = (right * SELECTION_STATS_INSET_NUMERATOR + SELECTION_STATS_INSET_BIAS) /
                     SELECTION_STATS_INSET_DIVISOR -
                 SELECTION_STATS_RIGHT_OFFSET;
    s32 y = bottom * g_dSelectionStatisticsBottomScale - g_dSelectionStatisticsRowOffset;
    s32 nameX = (left * SELECTION_STATS_INSET_NUMERATOR + SELECTION_STATS_INSET_BIAS) /
                    SELECTION_STATS_INSET_DIVISOR +
                SELECTION_STATS_LEFT_OFFSET;
    s32 nameY = bottom * g_dSelectionStatisticsBottomScale - g_dSelectionStatisticsNameOffset;
    s32 index, x;
    s16 spriteY;
    const s32 *statistic;
    const SpriteFrame *frames;

    (void)vehicle;
    (void)top;
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    RenderFormattedStyledText(
        &g_pGraphicsCommandWriteCursor,
        g_szSelectionStatisticsClassFormat,
        FONT_ALIGN_RIGHT,
        SELECTION_STATS_CLASS_HEIGHT,
        SELECTION_STATS_CLASS_COLOR,
        opacity,
        startX,
        y - SELECTION_STATS_CLASS_Y_OFFSET,
        SELECTION_STATS_CLASS_REGION_WIDTH,
        SELECTION_STATS_REGION_HEIGHT,
        ResolveLocalizedMenuText(SELECTION_STATS_CLASS_TEXT_BASE +
                                 g_anSelectionStatisticsClassTextOffsets[selectedVehicle]));
    if (g_nVehicleSelectionPlayerCount == SELECTION_STATS_SINGLE_PLAYER &&
        g_nVehicleSelectionMinimumPlayers == g_nVehicleSelectionPlayerCount) {
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szSelectionStatisticsNameFormat,
                                  FONT_ALIGN_LEFT,
                                  SELECTION_STATS_NAME_HEIGHT,
                                  nameX,
                                  nameY,
                                  SELECTION_STATS_NAME_REGION_WIDTH,
                                  SELECTION_STATS_REGION_HEIGHT,
                                  g_apSelectionStatisticsVehicleNames[selectedVehicle]);
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
    gDPSetPrimColor(g_pGraphicsCommandWriteCursor++,
                    0,
                    0,
                    SELECTION_STATS_WHITE_COMPONENT,
                    SELECTION_STATS_WHITE_COMPONENT,
                    SELECTION_STATS_WHITE_COMPONENT,
                    opacity);
    spriteY = y * SELECTION_STATS_PIXEL_SCALE;
    for (index = 0, x = startX, statistic = statistics; index < SELECTION_STATISTIC_COUNT;
         index++, x += SELECTION_STATS_COLUMN_STEP, statistic++) {
        frames = GetResourceHandlePointer(g_wVehicleSelectionStatsSpriteHandle);
        RenderSpriteWithUniformScale(
            &g_pGraphicsCommandWriteCursor,
            frames,
            SPATIAL_SOUND_MAX(SPATIAL_SOUND_MIN(*statistic / SELECTION_STATS_VALUE_SCALE,
                                                SELECTION_STATS_MAXIMUM_LEVEL),
                              0) +
                SELECTION_STATS_FIRST_LEVEL_FRAME,
            (s16)((x - SELECTION_STATS_LEVEL_X_OFFSET) * SELECTION_STATS_PIXEL_SCALE),
            spriteY,
            SELECTION_STATS_UNITY_SCALE);
        frames = GetResourceHandlePointer(g_wVehicleSelectionStatsSpriteHandle);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     frames,
                                     g_abSelectionStatisticsLabelFrames[index],
                                     (s16)(x * SELECTION_STATS_PIXEL_SCALE),
                                     spriteY,
                                     SELECTION_STATS_UNITY_SCALE);
    }
    EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
}
