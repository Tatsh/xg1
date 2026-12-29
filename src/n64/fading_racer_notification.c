#include "n64/drafts/textracehud.h"

#ifndef XG1_FADING_RACER_NOTIFICATION_DEFINITION
#define XG1_FADING_RACER_NOTIFICATION_DEFINITION
#endif

XG1_FADING_RACER_NOTIFICATION_DEFINITION void
DrawFadingRacerNotification(RacerPhysicsStateCandidate *racer, s32 x, s32 y, s32 fontHeight) {
    s32 opacity;

    if (racer->recordNotificationFrames) {
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontBatchingEnabled(0);
        opacity = racer->recordNotificationFrames * TEXT_HUD_RECORD_FADE_SCALE;
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szHudRecordTextFormat,
                                  FONT_ALIGN_CENTER,
                                  fontHeight,
                                  TEXT_HUD_POSITION_COLOR,
                                  opacity,
                                  x - TEXT_HUD_RECORD_X_OFFSET,
                                  y,
                                  TEXT_HUD_RECORD_REGION_SIZE,
                                  TEXT_HUD_RECORD_REGION_SIZE,
                                  g_awHudLapRecordText);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        --racer->recordNotificationFrames;
    }
}
