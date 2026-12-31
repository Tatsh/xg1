#include "n64/hud/racecountdown.h"

#include "n64/frontend/countdownsprite.h"
#include "n64/hud/raceprogressstrip.h"
#include "n64/hud/textracehud.h"
#include "n64/race/raceconfiguration.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/scene/scene.h"
#include "n64/text/font.h"

#define LIMIT_ALPHA(value)                                                                         \
    ((value) <= RACE_COUNTDOWN_ALPHA_MAXIMUM ? (value) : RACE_COUNTDOWN_ALPHA_MAXIMUM)

void DrawRaceStartCountdown(s32 x, s32 y) {
    s32 tick;
    s32 fade;
    s32 opacity;
    s32 offset;
    s32 threeOffset;
    s32 oneOffset;
    s32 goOffset;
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
            fade = (RACE_COUNTDOWN_GO_TICK - tick) * RACE_COUNTDOWN_MESSAGE_FADE_STEP;
            /* The original tests a separately capped copy before clearing the opacity. */
            opacity = LIMIT_ALPHA(fade);
            if (LIMIT_ALPHA(fade) <= 0) {
                opacity = 0;
            }
            if (opacity > 0) {
                offset = RACE_COUNTDOWN_TEXT_Y;
                for (text = g_awRaceStagePlacementMessage; *text; text++) {
                    if (*text == '\r' || *text == '\n') {
                        offset = RACE_COUNTDOWN_MULTILINE_Y;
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
                                          offset,
                                          RACE_COUNTDOWN_SCREEN_WIDTH,
                                          RACE_COUNTDOWN_SCREEN_HEIGHT,
                                          g_awRaceStagePlacementMessage);
                EndFontRendering(&g_pGraphicsCommandWriteCursor);
                gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adRaceHudTextureSetup);
                gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
            }
        }
        offset = tick - RACE_COUNTDOWN_TWO_TICK;
        threeOffset = tick - RACE_COUNTDOWN_THREE_TICK;
        oneOffset = tick - RACE_COUNTDOWN_ONE_TICK;
        goOffset = tick - RACE_COUNTDOWN_GO_TICK;
        if (offset < 0) {
            DrawAnimatedCountdownSprite(RACE_COUNTDOWN_THREE_TEXTURE, threeOffset, x, y);
        }
        if (oneOffset < 0) {
            DrawAnimatedCountdownSprite(RACE_COUNTDOWN_TWO_TEXTURE, offset, x, y);
        }
        DrawAnimatedCountdownSprite(RACE_COUNTDOWN_ONE_TEXTURE, oneOffset, x, y);
        DrawAnimatedCountdownSprite(RACE_COUNTDOWN_GO_TEXTURE, goOffset, x, y);
    }
}
