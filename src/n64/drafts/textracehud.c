#include "textracehud.h"

void DrawTextRaceHudAndOverlays(RacerPhysicsStateCandidate *racer,
                                RaceViewportRectangleCandidate *viewport,
                                RaceViewportCameraCandidate *camera,
                                f32 scale,
                                s32 xOffset,
                                s32 yOffset) {
    char places[TEXT_HUD_PLACE_COUNT][TEXT_HUD_PLACE_CAPACITY] = {"1st", "2nd", "3rd", "4th"};
    char text[TEXT_HUD_BUFFER_CAPACITY];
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
            position = racer->trackProbe.racePosition - 1;
        } else {
            position = racer->finishPosition - 1;
        }
        if (position != 0) {
            color = TEXT_HUD_POSITION_COLOR;
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szHudAsciiTextFormat,
                                      FONT_ALIGN_CENTER,
                                      TEXT_HUD_FONT_HEIGHT,
                                      color,
                                      viewport->left + (xOffset + TEXT_HUD_POSITION_X) + shakeX,
                                      viewport->top + (yOffset + TEXT_HUD_POSITION_Y) + shakeY,
                                      TEXT_HUD_REGION_WIDTH,
                                      TEXT_HUD_REGION_HEIGHT,
                                      places[position]);
        } else {
            s32 fontHeight;

            pulse = g_nSimulationTick & TEXT_HUD_PULSE_PHASE_MASK;
            if (!(g_nSimulationTick & TEXT_HUD_PULSE_DIRECTION_BIT)) {
                pulse = ~g_nSimulationTick & TEXT_HUD_PULSE_PHASE_MASK;
            }
            pulse <<= TEXT_HUD_PULSE_FRACTION_SHIFT;
            color = (InterpolateIntegersFixed12(TEXT_HUD_OPAQUE, 0, pulse) << 16) |
                    TEXT_HUD_POSITION_COLOR;
            fontHeight = InterpolateIntegersFixed12(
                TEXT_HUD_POSITION_FONT_MAXIMUM, TEXT_HUD_POSITION_FONT_MINIMUM, pulse);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szHudAsciiTextFormat,
                                      FONT_ALIGN_CENTER,
                                      fontHeight,
                                      color,
                                      viewport->left + (xOffset + TEXT_HUD_POSITION_X) + shakeX,
                                      viewport->top + (yOffset + TEXT_HUD_POSITION_Y) + shakeY,
                                      TEXT_HUD_REGION_WIDTH,
                                      TEXT_HUD_REGION_HEIGHT,
                                      places[position]);
        }
        {
            s32 x, y;

            x = xOffset + viewport->left + shakeX + TEXT_HUD_BOOST_X;
            y = yOffset + viewport->top + shakeY + TEXT_HUD_BOOST_Y;
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szHudBoostTextFormat,
                                      FONT_ALIGN_LEFT,
                                      TEXT_HUD_FONT_HEIGHT,
                                      TEXT_HUD_BOOST_COLOR,
                                      x,
                                      y,
                                      TEXT_HUD_REGION_WIDTH,
                                      TEXT_HUD_REGION_HEIGHT,
                                      g_szHudBoostLabel,
                                      racer->boostTimerCount);
        }
    } else {
        s32 x, y;

        x = xOffset + viewport->left + shakeX + TEXT_HUD_BOOST_X;
        y = yOffset + viewport->top + shakeY + TEXT_HUD_COMPACT_BOOST_Y;
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szHudBoostTextFormat,
                                  FONT_ALIGN_LEFT,
                                  TEXT_HUD_FONT_HEIGHT,
                                  TEXT_HUD_BOOST_COLOR,
                                  x,
                                  y,
                                  TEXT_HUD_REGION_WIDTH,
                                  TEXT_HUD_REGION_HEIGHT,
                                  g_szHudBoostLabel,
                                  racer->boostTimerCount);
    }
    {
        s32 x, y;

        x = xOffset + viewport->left + shakeX + TEXT_HUD_LAP_X;
        y = yOffset + viewport->top + shakeY + TEXT_HUD_LAP_Y;
        if (!g_nFinishDetectionDisabled) {
            s32 lap;

            lap = racer->trackProbe.path.progress >> 16;
            lap -= lap != 0;
            if (lap >= g_nRaceLapCount) {
                lap = g_nRaceLapCount - 1;
            }
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szHudLapTextFormat,
                                      FONT_ALIGN_RIGHT,
                                      TEXT_HUD_FONT_HEIGHT,
                                      TEXT_HUD_LAP_COLOR,
                                      x,
                                      y,
                                      TEXT_HUD_REGION_WIDTH,
                                      TEXT_HUD_REGION_HEIGHT,
                                      lap + 1,
                                      g_szHudLapTotalLabel);
        }
    }
    if (g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SCORE_RANKING_MODE) {
        s32 x, y;

        x = xOffset + viewport->left + shakeX + TEXT_HUD_SCORE_X;
        y = yOffset + viewport->top + shakeY + TEXT_HUD_SCORE_Y;
        if (!g_nFinishDetectionDisabled) {
            sprintf(text, g_szHudScoreFormat, racer->score);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szHudAsciiTextFormat,
                                      FONT_ALIGN_RIGHT,
                                      TEXT_HUD_FONT_HEIGHT,
                                      TEXT_HUD_SCORE_COLOR,
                                      x,
                                      y,
                                      TEXT_HUD_REGION_WIDTH,
                                      TEXT_HUD_REGION_HEIGHT,
                                      text);
        }
    } else {
        DrawRacerElapsedLapTimeText(racer,
                                    viewport->left + (xOffset + TEXT_HUD_CLOCK_X) + shakeX,
                                    viewport->top + (yOffset + TEXT_HUD_CLOCK_Y) + shakeY);
    }
    {
        s32 x, y;

        x = xOffset + viewport->left + shakeX + TEXT_HUD_SPEED_X;
        y = yOffset + viewport->top + shakeY + TEXT_HUD_SPEED_Y;
        if (!racer->finishState) {
            racer->cachedHudSpeed =
                __builtin_sqrtf(racer->frameDisplacement[0] * racer->frameDisplacement[0] +
                                racer->frameDisplacement[1] * racer->frameDisplacement[1] +
                                racer->frameDisplacement[2] * racer->frameDisplacement[2]) *
                TEXT_HUD_SPEED_SCALE;
        }
        sprintf(text, g_szHudIntegerFormat, racer->cachedHudSpeed);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szHudAsciiTextFormat,
                                  FONT_ALIGN_RIGHT,
                                  TEXT_HUD_FONT_HEIGHT,
                                  TEXT_HUD_SPEED_COLOR,
                                  x,
                                  y,
                                  TEXT_HUD_REGION_WIDTH,
                                  TEXT_HUD_REGION_HEIGHT,
                                  text);
    }
    DrawRacerHealthText(racer,
                        viewport->left + (xOffset + TEXT_HUD_HEALTH_X) + shakeX,
                        viewport->top + (yOffset + TEXT_HUD_HEALTH_Y) + shakeY);
    {
        s32 x, y;
        s32 energy;
        s32 paletteIndex;
        u16 packed;
        u32 red, blue, color;

        x = xOffset + viewport->left + shakeX + TEXT_HUD_ENERGY_X;
        y = yOffset + viewport->top + shakeY + TEXT_HUD_ENERGY_Y;
        energy = (s32)racer->weaponEnergy;
        paletteIndex = energy * TEXT_HUD_ENERGY_PALETTE_SCALE;
        if (paletteIndex >= HUD_ENERGY_COLOR_COUNT) {
            paletteIndex = HUD_ENERGY_COLOR_COUNT - 1;
        }
        packed = g_awHudHealthEnergyColors[paletteIndex];
        red = packed >> 11;
        blue = packed << 2;
        color = (red << 3) | ((packed << 5) & 0xf800) | ((blue & 0xf8) << 16) | FONT_OPAQUE_ALPHA;
        sprintf(text, g_szHudIntegerFormat, energy);
        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                  g_szHudEnergyTextFormat,
                                  FONT_ALIGN_LEFT,
                                  TEXT_HUD_FONT_HEIGHT,
                                  color,
                                  x,
                                  y,
                                  TEXT_HUD_REGION_WIDTH,
                                  TEXT_HUD_REGION_HEIGHT,
                                  g_szHudEnergyLabel,
                                  text);
    }
    if (g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SINGLE_HIGH_SCORE_MODE &&
        g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SCORE_RANKING_MODE) {
        s32 x, y;

        x = xOffset + viewport->left + shakeX + TEXT_HUD_POPUP_X;
        y = yOffset + viewport->top + shakeY + TEXT_HUD_POPUP_Y;
        if (racer->recordNotificationFrames) {
            BeginFontRendering(&g_pGraphicsCommandWriteCursor);
            SetFontBatchingEnabled(0);
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szHudRecordTextFormat,
                FONT_ALIGN_CENTER,
                TEXT_HUD_FONT_HEIGHT,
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
        DrawRacerLapTimePopup(racer,
                              viewport->left + (xOffset + TEXT_HUD_POPUP_X) + shakeX,
                              viewport->top + (yOffset + TEXT_HUD_POPUP_Y) + shakeY,
                              TEXT_HUD_FONT_HEIGHT);
    }
    EndFontRendering(&g_pGraphicsCommandWriteCursor);
    if (racer->cameraMode == TEXT_HUD_WEAPON_CAMERA_MODE) {
        DrawRacerWeaponHudModel(racer,
                                viewport->left + (xOffset + TEXT_HUD_WEAPON_X) + shakeX,
                                viewport->top + (yOffset + TEXT_HUD_WEAPON_Y) + shakeY,
                                TEXT_HUD_WEAPON_SCALE);
    }
    if (g_nFinishDetectionDisabled) {
        DrawOffscreenOpponentMarkers(racer, viewport, camera, TEXT_HUD_OFFSCREEN_MARKER_MODE);
    } else {
        DrawRearRacerRadar(racer,
                           viewport,
                           camera,
                           viewport->left + (xOffset + TEXT_HUD_RADAR_X) + shakeX,
                           viewport->top + (yOffset + TEXT_HUD_RADAR_Y) + shakeY,
                           TEXT_HUD_RADAR_HALF_WIDTH,
                           TEXT_HUD_RADAR_TEXTURE);
    }
}
