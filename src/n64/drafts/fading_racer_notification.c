#include "n64/drafts/textracehud.h"

void DrawFadingRacerNotification(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight) {
    if (racer->recordNotificationFrames) {
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontBatchingEnabled(0);
        RenderFormattedStyledText(
            &g_pGraphicsCommandWriteCursor,
            g_szHudRecordTextFormat,
            FONT_ALIGN_CENTER,
            fontHeight,
            TEXT_HUD_POSITION_COLOR,
            (s32)(racer->recordNotificationFrames * TEXT_HUD_RECORD_FADE_SCALE),
            x - TEXT_HUD_RECORD_X_OFFSET,
            y,
            TEXT_HUD_RECORD_REGION_SIZE,
            TEXT_HUD_RECORD_REGION_SIZE,
            g_awHudLapRecordText);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        --racer->recordNotificationFrames;
    }
}
