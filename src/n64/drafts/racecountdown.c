#include "n64/drafts/racecountdown.h"

#include "n64/countdownsprite.h"
#include "n64/drafts/raceconfiguration.h"
#include "n64/drafts/raceprogressstrip.h"
#include "n64/drafts/textracehud.h"
#include "n64/font.h"
#include "n64/graphicsmemory.h"
#include "n64/scene.h"

void DrawRaceStartCountdown(s32 x, s32 y) {
    s32 oneOffset;
    s32 opacity;
    s32 twoOffset;
    s32 tick;
    s32 goOffset;
    s32 textY;
    const u16 *text;

    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_NOOP2);
    tick = g_nSimulationTick;
    if (g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_ATTRACT) {
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        SetFontBatchingEnabled(0);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szRaceDemoTextFormat,
                                  FONT_ALIGN_CENTER,
                                  RACE_COUNTDOWN_FONT_HEIGHT,
                                  RACE_COUNTDOWN_DEMO_SPACING,
                                  RACE_COUNTDOWN_DEMO_COLOR,
                                  0,
                                  RACE_COUNTDOWN_TEXT_Y,
                                  RACE_COUNTDOWN_SCREEN_WIDTH,
                                  RACE_COUNTDOWN_REGION_EXTENT,
                                  g_szRaceDemoLabel);
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
    } else if (tick <= RACE_COUNTDOWN_LAST_TICK) {
        if (g_nRaceLocalPlayerCount == 1 && g_awRaceStagePlacementMessage[0]) {
            opacity = (RACE_COUNTDOWN_GO_TICK - tick) * RACE_COUNTDOWN_MESSAGE_FADE_STEP;
            if (opacity > RACE_COUNTDOWN_ALPHA_MAXIMUM) {
                opacity = RACE_COUNTDOWN_ALPHA_MAXIMUM;
            }
            if (opacity < 0) {
                opacity = 0;
            }
            if (opacity > 0) {
                textY = RACE_COUNTDOWN_TEXT_Y;
                for (text = g_awRaceStagePlacementMessage; *text; text++) {
                    if (*text == '\r' || *text == '\n') {
                        textY = RACE_COUNTDOWN_MULTILINE_Y;
                        break;
                    }
                }
                BeginFontRendering(&g_pGraphicsCommandWriteCursor);
                SetFontBatchingEnabled(0);
                RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                          g_szHudRecordTextFormat,
                                          FONT_ALIGN_CENTER,
                                          RACE_COUNTDOWN_FONT_HEIGHT,
                                          RACE_COUNTDOWN_MESSAGE_COLOR,
                                          opacity,
                                          RACE_COUNTDOWN_MESSAGE_X,
                                          textY,
                                          RACE_COUNTDOWN_SCREEN_WIDTH,
                                          RACE_COUNTDOWN_SCREEN_HEIGHT,
                                          g_awRaceStagePlacementMessage);
                EndFontRendering(&g_pGraphicsCommandWriteCursor);
                gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
                gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
            }
        }
        twoOffset = tick - RACE_COUNTDOWN_TWO_TICK;
        oneOffset = tick - RACE_COUNTDOWN_ONE_TICK;
        goOffset = tick - RACE_COUNTDOWN_GO_TICK;
        if (twoOffset < 0) {
            DrawAnimatedCountdownSprite(
                RACE_COUNTDOWN_THREE_TEXTURE, tick - RACE_COUNTDOWN_THREE_TICK, x, y);
        }
        if (oneOffset < 0) {
            DrawAnimatedCountdownSprite(RACE_COUNTDOWN_TWO_TEXTURE, twoOffset, x, y);
        }
        DrawAnimatedCountdownSprite(RACE_COUNTDOWN_ONE_TEXTURE, oneOffset, x, y);
        DrawAnimatedCountdownSprite(RACE_COUNTDOWN_GO_TEXTURE, goOffset, x, y);
    }
}
