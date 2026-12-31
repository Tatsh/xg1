#include "n64/hud/textracehud.h"

#define XG1_FADING_RACER_NOTIFICATION_DEFINITION extern __inline__
#include "n64/results/fading_racer_notification.c"
#undef XG1_FADING_RACER_NOTIFICATION_DEFINITION

#define XG1_RACER_PICKUP_COUNT_TEXT_DEFINITION extern __inline__
#include "n64/hud/pickupcounttext.c"
#undef XG1_RACER_PICKUP_COUNT_TEXT_DEFINITION

#define XG1_RACER_LAP_TEXT_DEFINITION extern __inline__
#include "n64/hud/racerlaptext.c"
#undef XG1_RACER_LAP_TEXT_DEFINITION

#define XG1_RACER_SCORE_TEXT_DEFINITION extern __inline__
#include "n64/hud/racerscoretext.c"
#undef XG1_RACER_SCORE_TEXT_DEFINITION

#define XG1_RACER_SPEED_TEXT_DEFINITION extern __inline__
#include "n64/hud/racerspeedtext.c"
#undef XG1_RACER_SPEED_TEXT_DEFINITION

#define XG1_RACER_WEAPON_ENERGY_TEXT_DEFINITION extern __inline__
#include "n64/hud/hudweaponenergy.c"
#undef XG1_RACER_WEAPON_ENERGY_TEXT_DEFINITION

static __inline__ void DrawRacerPositionText(RaceViewportRectangleCandidate *viewport,
                                             s32 x,
                                             s32 y,
                                             s32 shakeX,
                                             s32 shakeY,
                                             s32 fontHeight,
                                             u32 color,
                                             char *text) {
    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                              g_szHudAsciiTextFormat,
                              FONT_ALIGN_CENTER,
                              fontHeight,
                              color,
                              viewport->left + x + shakeX,
                              viewport->top + y + shakeY,
                              TEXT_HUD_REGION_WIDTH,
                              TEXT_HUD_REGION_HEIGHT,
                              text);
}

void DrawTextRaceHudAndOverlays(RacerPhysicsStateCandidate *racer,
                                RaceViewportRectangleCandidate *viewport,
                                RaceViewportCameraCandidate *camera,
                                f32 scale,
                                s32 xOffset,
                                s32 yOffset) {
    char places[TEXT_HUD_PLACE_COUNT][TEXT_HUD_PLACE_CAPACITY] = {"1st", "2nd", "3rd", "4th"};
    s32 shakeX, shakeY;

    if (g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SUPPRESSED_MODE) {
        return;
    }
    if (racer->controlMode == RACER_CONTROL_ELIMINATED) {
        if (g_nFinishDetectionDisabled &&
            g_nRaceLocalPlayerCount >= TEXT_HUD_MESSAGE_MINIMUM_RACERS) {
            RenderCenteredViewportMessage(viewport);
        }
        return;
    }
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTextRaceHudRenderState);
    BeginFontRendering(&g_pGraphicsCommandWriteCursor);
    SetFontBatchingEnabled(0);
    if (racer->steeringDisruption != 0) {
        f32 range;
        s16 limit;

        range = racer->steeringDisruption * TEXT_HUD_SHAKE_SCALE;
        if (range < TEXT_HUD_MINIMUM_SHAKE) {
            range = TEXT_HUD_MINIMUM_SHAKE_FLOAT;
        }
        limit = (s16)range;
        shakeX = GenerateBoundedGameRandom(limit) - range * TEXT_HUD_HALF_SHAKE;
        shakeY = GenerateBoundedGameRandom(limit) - range * TEXT_HUD_HALF_SHAKE;
    } else {
        shakeX = shakeY = 0;
    }
    if (!g_nFinishDetectionDisabled) {
        s32 position;
        s32 pulse;
        u32 color;

        if (!racer->finishState) {
            position = racer->trackProbe.racePosition;
        } else {
            position = racer->finishPosition;
        }
        position--;
        if (position != 0) {
            char *text;

            color = TEXT_HUD_POSITION_COLOR;
            text = places[position];
            DrawRacerPositionText(viewport,
                                  xOffset + TEXT_HUD_POSITION_X,
                                  yOffset + TEXT_HUD_POSITION_Y,
                                  shakeX,
                                  shakeY,
                                  TEXT_HUD_FONT_HEIGHT,
                                  color,
                                  text);
        } else {
            s32 fontHeight;
            char *text;

            if (g_nSimulationTick & TEXT_HUD_PULSE_DIRECTION_BIT) {
                pulse = g_nSimulationTick & TEXT_HUD_PULSE_PHASE_MASK;
            } else {
                pulse = ~g_nSimulationTick & TEXT_HUD_PULSE_PHASE_MASK;
            }
            pulse <<= TEXT_HUD_PULSE_FRACTION_SHIFT;
            color = (InterpolateIntegersFixed12(TEXT_HUD_OPAQUE, 0, pulse) << 16) |
                    TEXT_HUD_POSITION_COLOR;
            fontHeight = InterpolateIntegersFixed12(
                TEXT_HUD_POSITION_FONT_MAXIMUM, TEXT_HUD_POSITION_FONT_MINIMUM, pulse);
            text = places[position];
            DrawRacerPositionText(viewport,
                                  xOffset + TEXT_HUD_POSITION_X,
                                  yOffset + TEXT_HUD_POSITION_Y,
                                  shakeX,
                                  shakeY,
                                  fontHeight,
                                  color,
                                  text);
        }
        DrawRacerPickupCountText(racer,
                                 xOffset + viewport->left + shakeX + TEXT_HUD_BOOST_X,
                                 yOffset + viewport->top + shakeY + TEXT_HUD_BOOST_Y);
    } else {
        DrawRacerPickupCountText(racer,
                                 xOffset + viewport->left + shakeX + TEXT_HUD_BOOST_X,
                                 yOffset + viewport->top + shakeY + TEXT_HUD_COMPACT_BOOST_Y);
    }
    DrawRacerLapText(racer,
                     xOffset + viewport->left + shakeX + TEXT_HUD_LAP_X,
                     yOffset + viewport->top + shakeY + TEXT_HUD_LAP_Y);
    if (g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SCORE_RANKING_MODE) {
        DrawRacerScoreText(racer,
                           xOffset + viewport->left + shakeX + TEXT_HUD_SCORE_X,
                           yOffset + viewport->top + shakeY + TEXT_HUD_SCORE_Y);
    } else {
        s32 x, y;

        x = xOffset + TEXT_HUD_CLOCK_X;
        y = yOffset + TEXT_HUD_CLOCK_Y;
        DrawRacerElapsedLapTimeText(racer, viewport->left + x + shakeX, viewport->top + y + shakeY);
    }
    DrawRacerSpeedText(racer,
                       xOffset + viewport->left + shakeX + TEXT_HUD_SPEED_X,
                       yOffset + viewport->top + shakeY + TEXT_HUD_SPEED_Y);
    {
        s32 x, y;

        x = xOffset + TEXT_HUD_HEALTH_X;
        y = yOffset + TEXT_HUD_HEALTH_Y;
        DrawRacerHealthText(racer, viewport->left + x + shakeX, viewport->top + y + shakeY);
    }
    DrawRacerWeaponEnergyText(racer,
                              xOffset + viewport->left + shakeX + TEXT_HUD_ENERGY_X,
                              yOffset + viewport->top + shakeY + TEXT_HUD_ENERGY_Y);
    if (g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SINGLE_HIGH_SCORE_MODE &&
        g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SCORE_RANKING_MODE) {
        DrawFadingRacerNotification(racer,
                                    xOffset + viewport->left + shakeX + TEXT_HUD_POPUP_X,
                                    yOffset + viewport->top + shakeY + TEXT_HUD_POPUP_Y,
                                    TEXT_HUD_FONT_HEIGHT);
        {
            s32 x, y;

            x = xOffset + TEXT_HUD_POPUP_X;
            y = yOffset + TEXT_HUD_POPUP_Y;
            DrawRacerLapTimePopup(racer,
                                  viewport->left + x + shakeX,
                                  viewport->top + y + shakeY,
                                  TEXT_HUD_FONT_HEIGHT);
        }
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    if (racer->cameraMode == TEXT_HUD_WEAPON_CAMERA_MODE) {
        s32 x, y;

        x = xOffset + TEXT_HUD_WEAPON_X;
        y = yOffset + TEXT_HUD_WEAPON_Y;
        DrawRacerWeaponHudModel(
            racer, viewport->left + x + shakeX, viewport->top + y + shakeY, TEXT_HUD_WEAPON_SCALE);
    }
    if (g_nFinishDetectionDisabled) {
        DrawOffscreenOpponentMarkers(racer, viewport, camera, TEXT_HUD_OFFSCREEN_MARKER_MODE);
    } else {
        s32 x, y;

        x = xOffset + TEXT_HUD_RADAR_X;
        y = yOffset + TEXT_HUD_RADAR_Y;
        DrawRearRacerRadar(racer,
                           viewport,
                           camera,
                           viewport->left + x + shakeX,
                           viewport->top + y + shakeY,
                           TEXT_HUD_RADAR_HALF_WIDTH,
                           TEXT_HUD_RADAR_TEXTURE);
    }
}
