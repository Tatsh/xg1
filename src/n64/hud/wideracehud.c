#include "n64/hud/wideracehud.h"

void RenderWideSplitRaceHud(RacerPhysicsStateCandidate *racer,
                            RaceViewportRectangleCandidate *viewport,
                            RaceViewportCameraCandidate *camera,
                            f32 scale,
                            s32 yOffset) {
    s32 shakeX, shakeY;
#if defined(__mips__) && !defined(XG1_LIBDRAGON_BUILD)
    register Gfx **fontCursor __asm__("$4");
#else
    Gfx **fontCursor;
#endif
    Gfx **cursor;
    Mtx *projection;
    u16 normalization;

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
    cursor = &g_pGraphicsCommandWriteCursor;
    gSPDisplayList((*cursor)++, g_adTextRaceHudRenderState);
    projection = &g_adWideHudProjectionMatrix;
    guPerspective((u32 *)projection,
                  &normalization,
                  FULL_HUD_FIELD_OF_VIEW,
                  FULL_HUD_ASPECT_RATIO,
                  FULL_HUD_NEAR_PLANE,
                  (f32)camera->farClipDistance * scale,
                  FULL_HUD_PROJECTION_SCALE);
    guScale((u32 *)&g_adWideHudScaleMatrix,
            FULL_HUD_WORLD_SCALE,
            FULL_HUD_WORLD_SCALE,
            FULL_HUD_WORLD_SCALE);
    gSPMatrix((*cursor)++, projection, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    if (!g_nFinishDetectionDisabled) {
        s32 x, y;
        x = shakeX + FULL_HUD_PICKUP_X;
        y = yOffset + FULL_HUD_PICKUP_Y;
        DrawRacerPickupQueue(racer, viewport->left + x, viewport->top + y + shakeY);
    } else {
        s32 x, y;
        x = shakeX + FULL_HUD_PICKUP_X;
        y = yOffset + FULL_HUD_COMPACT_PICKUP_Y;
        DrawRacerPickupQueue(racer, viewport->left + x, viewport->top + y + shakeY);
    }
    if (racer->cameraMode == TEXT_HUD_WEAPON_CAMERA_MODE) {
        s32 x, y;
        x = shakeX + WIDE_HUD_WEAPON_X;
        y = yOffset + WIDE_HUD_WEAPON_Y;
        DrawRacerWeaponHudModel(
            racer, viewport->left + x, viewport->top + y + shakeY, WIDE_HUD_WEAPON_SCALE);
    }
    if ((u32)(g_sPhysicsRaceConfiguration.mode - RACE_CONFIGURATION_SOLO_LAPS) >=
            FULL_HUD_MODE_PAIR_COUNT &&
        !g_nFinishDetectionDisabled) {
        s32 x, y;
        x = shakeX + FULL_HUD_PROGRESS_X;
        y = yOffset + WIDE_HUD_PROGRESS_Y;
        DrawRaceProgressStrip(racer,
                              viewport,
                              camera,
                              viewport->left + x,
                              viewport->top + y + shakeY,
                              FULL_HUD_HORIZONTAL_PROGRESS);
    }
    if ((g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SINGLE_HIGH_SCORE_MODE) |
        (g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SCORE_RANKING_MODE)) {
        s32 x, y;
        x = shakeX + FULL_HUD_CLOCK_X;
        y = yOffset + FULL_HUD_CLOCK_Y;
        DrawRacerScoreDigits(racer, viewport->left + x, viewport->top + y + shakeY);
    } else {
        s32 x, y;
        x = shakeX + FULL_HUD_CLOCK_X;
        y = yOffset + FULL_HUD_CLOCK_Y;
        DrawRacerElapsedLapTime(racer, viewport->left + x, viewport->top + y + shakeY);
    }
    {
        s32 x, y;
        x = shakeX + viewport->left;
        x += FULL_HUD_LAP_X;
        y = yOffset + viewport->top;
        y += shakeY;
        y += FULL_HUD_LAP_Y;
        if (!g_nFinishDetectionDisabled) {
            s32 lap;
            gSPDisplayList(g_pGraphicsCommandWriteCursor, g_adRaceHudTextureSetup);
            g_pGraphicsCommandWriteCursor++;
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            FULL_HUD_COLOR_MAXIMUM,
                            FULL_HUD_COLOR_MAXIMUM,
                            FULL_HUD_COLOR_MAXIMUM,
                            FULL_HUD_COLOR_MAXIMUM);
            g_pGraphicsCommandWriteCursor++;
            lap = racer->trackProbe.path.progress >> GU_MTX_FRACTION_BITS;
            lap -= lap != 0;
            if (lap >= g_nRaceLapCount) {
                lap = g_nRaceLapCount - 1;
            }
            DrawPalettedTextureRectangle(
                &g_pRaceHudTextures[lap + FULL_HUD_LAP_TEXTURE_BASE], x, y);
        }
    }
    {
        s32 x, y;
        x = shakeX + viewport->left;
        x += FULL_HUD_POSITION_X;
        y = yOffset + viewport->top;
        y += shakeY;
        y += FULL_HUD_POSITION_Y;
        if ((u32)(g_sPhysicsRaceConfiguration.mode - RACE_CONFIGURATION_SOLO_LAPS) >=
                FULL_HUD_MODE_PAIR_COUNT &&
            !g_nFinishDetectionDisabled) {
            s32 position;
            s32 suffix;
            gSPDisplayList(g_pGraphicsCommandWriteCursor, g_adRaceHudTextureSetup);
            g_pGraphicsCommandWriteCursor++;
            gDPSetPrimColor(g_pGraphicsCommandWriteCursor,
                            0,
                            0,
                            FULL_HUD_COLOR_MAXIMUM,
                            FULL_HUD_COLOR_MAXIMUM,
                            FULL_HUD_COLOR_MAXIMUM,
                            FULL_HUD_COLOR_MAXIMUM);
            g_pGraphicsCommandWriteCursor++;
            if (!racer->finishState) {
                position = racer->trackProbe.racePosition;
            } else {
                position = racer->finishPosition;
            }
            DrawPalettedTextureRectangle(
                &g_pRaceHudTextures[position + FULL_HUD_POSITION_TEXTURE_BASE], x, y);
            switch (position) {
            case 1:
                suffix = FULL_HUD_FIRST_SUFFIX_TEXTURE;
                break;
            case 2:
                suffix = FULL_HUD_SECOND_SUFFIX_TEXTURE;
                break;
            case 3:
                suffix = FULL_HUD_THIRD_SUFFIX_TEXTURE;
                break;
            default:
                suffix = FULL_HUD_OTHER_SUFFIX_TEXTURE;
                break;
            }
            DrawPalettedTextureRectangle(
                &g_pRaceHudTextures[suffix], x + FULL_HUD_SUFFIX_X, y + FULL_HUD_SUFFIX_Y);
        }
    }
    {
        s32 x, y;
        x = shakeX + FULL_HUD_SPEED_X;
        y = yOffset + WIDE_HUD_GAUGE_Y;
        DrawRacerSpeedometer(racer, viewport->left + x, viewport->top + y + shakeY);
    }
    {
        s32 x, y;
        x = shakeX + FULL_HUD_HEALTH_X;
        y = yOffset + WIDE_HUD_GAUGE_Y;
        DrawRacerHealthGauge(racer, viewport->left + x, viewport->top + y + shakeY);
    }
    {
        s32 x, y;
        x = shakeX + FULL_HUD_HEALTH_X;
        y = yOffset + WIDE_HUD_ENERGY_Y;
        DrawRacerWeaponEnergyGauge(racer, viewport->left + x, viewport->top + y + shakeY);
    }
    if (g_nFinishDetectionDisabled) {
        DrawOffscreenOpponentMarkers(racer, viewport, camera, FULL_HUD_OFFSCREEN_MARKER_MODE);
    } else {
        s32 x, y;
        x = shakeX + FULL_HUD_RADAR_X;
        y = yOffset + WIDE_HUD_RADAR_Y;
        DrawRearRacerRadar(racer,
                           viewport,
                           camera,
                           (f32)(viewport->left + x),
                           (f32)(viewport->top + y + shakeY),
                           FULL_HUD_RADAR_HALF_WIDTH,
                           WIDE_HUD_RADAR_TEXTURE);
    }
    if ((g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SINGLE_HIGH_SCORE_MODE) &
        (g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SCORE_RANKING_MODE)) {
        s32 x, y;
        x = shakeX + viewport->left;
        x += FULL_HUD_RECORD_X;
        y = yOffset + viewport->top;
        y += shakeY;
        y += WIDE_HUD_RECORD_Y;
        if (racer->recordNotificationFrames) {
            s32 opacity;

            fontCursor = &g_pGraphicsCommandWriteCursor;
            BeginFontRendering(fontCursor);
            SetFontBatchingEnabled(0);
            opacity = (s32)(racer->recordNotificationFrames * TEXT_HUD_RECORD_FADE_SCALE);
            fontCursor = &g_pGraphicsCommandWriteCursor;
            RenderFormattedStyledText(fontCursor,
                                      g_szHudRecordTextFormat,
                                      FONT_ALIGN_CENTER,
                                      FULL_HUD_FONT_HEIGHT,
                                      TEXT_HUD_POSITION_COLOR,
                                      opacity,
                                      x - TEXT_HUD_RECORD_X_OFFSET,
                                      y,
                                      TEXT_HUD_RECORD_REGION_SIZE,
                                      TEXT_HUD_RECORD_REGION_SIZE,
                                      g_awHudLapRecordText);
            fontCursor = &g_pGraphicsCommandWriteCursor;
            EndFontRendering(fontCursor);
            racer->recordNotificationFrames = (u32)racer->recordNotificationFrames - 1U;
        }
        {
            s32 x, y;
            x = shakeX + FULL_HUD_POPUP_X;
            y = yOffset + WIDE_HUD_POPUP_Y;
            DrawRacerLapTimePopup(
                racer, viewport->left + x, viewport->top + y + shakeY, FULL_HUD_FONT_HEIGHT);
        }
    }
}
