#include "fullracehud.h"

void RenderFullViewportRaceHud(RacerPhysicsStateCandidate *racer,
                               RaceViewportRectangleCandidate *viewport,
                               RaceViewportCameraCandidate *camera,
                               f32 scale) {
    s32 shakeX, shakeY;
    u16 normalization;

    if (g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SUPPRESSED_MODE) {
        return;
    }
    if (racer->controlMode == RACER_CONTROL_ELIMINATED) {
        return;
    }
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                     G_IM_FMT_RGBA,
                     G_IM_SIZ_16b,
                     FULL_HUD_FRAMEBUFFER_WIDTH,
                     g_pRaceDepthBuffer);
    gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_OPA_SURF, G_RM_OPA_SURF2);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_FILL);
    gDPSetFillColor(g_pGraphicsCommandWriteCursor++,
                    ((u32)GPACK_ZDZ(G_MAXFBZ, 0) << 16) | GPACK_ZDZ(G_MAXFBZ, 0));
    /* The original bounds exclude the viewport origin from the lower-right corner. */
    gDPFillRectangle(g_pGraphicsCommandWriteCursor++,
                     viewport->left,
                     viewport->top,
                     viewport->width - 1,
                     viewport->height - 1);
    gDPPipeSync(g_pGraphicsCommandWriteCursor++);
    gDPSetColorImage(g_pGraphicsCommandWriteCursor++,
                     G_IM_FMT_RGBA,
                     G_IM_SIZ_16b,
                     FULL_HUD_FRAMEBUFFER_WIDTH,
                     g_pRaceColorBuffer);
    gDPSetCycleType(g_pGraphicsCommandWriteCursor++, G_CYC_1CYCLE);
    g_dwFullViewportHudDrawCount++;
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
    gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_adTextRaceHudRenderState);
    guPerspective((u32 *)&g_adFullHudProjectionMatrix,
                  &normalization,
                  FULL_HUD_FIELD_OF_VIEW,
                  FULL_HUD_ASPECT_RATIO,
                  FULL_HUD_NEAR_PLANE,
                  (f32)camera->farClipDistance * scale,
                  FULL_HUD_PROJECTION_SCALE);
    guScale((u32 *)&g_adFullHudScaleMatrix,
            FULL_HUD_WORLD_SCALE,
            FULL_HUD_WORLD_SCALE,
            FULL_HUD_WORLD_SCALE);
    gSPMatrix(g_pGraphicsCommandWriteCursor++,
              &g_adFullHudProjectionMatrix,
              G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    if ((u32)(g_sPhysicsRaceConfiguration.mode - RACE_CONFIGURATION_SOLO_LAPS) <
        FULL_HUD_MODE_PAIR_COUNT) {
        s32 x, y;

        x = shakeX + FULL_HUD_PICKUP_X;
        y = shakeY + FULL_HUD_COMPACT_PICKUP_Y;
        DrawRacerPickupQueue(racer, viewport->left + x, viewport->top + y);
    } else {
        s32 x, y;

        x = shakeX + FULL_HUD_PICKUP_X;
        y = shakeY + FULL_HUD_PICKUP_Y;
        DrawRacerPickupQueue(racer, viewport->left + x, viewport->top + y);
    }
    if (racer->cameraMode == TEXT_HUD_WEAPON_CAMERA_MODE) {
        s32 x, y;

        x = shakeX + FULL_HUD_WEAPON_X;
        y = shakeY + FULL_HUD_WEAPON_Y;
        DrawRacerWeaponHudModel(
            racer, viewport->left + x, viewport->top + y, FULL_HUD_WEAPON_SCALE);
    }
    if (!g_nFinishDetectionDisabled) {
        if ((u32)g_sPhysicsRaceConfiguration.mode < FULL_HUD_MODE_PAIR_COUNT ||
            (u32)(g_sPhysicsRaceConfiguration.mode - RACE_CONFIGURATION_MULTIPLAYER_LAPS) <
                FULL_HUD_MODE_PAIR_COUNT ||
            (u32)(g_sPhysicsRaceConfiguration.mode - GAME_SAVE_FIRST_PROGRESSION_MODE) <
                FULL_HUD_MODE_PAIR_COUNT ||
            g_sPhysicsRaceConfiguration.mode == GAME_SAVE_TOURNAMENT_MODE) {
            s32 x, y;

            x = shakeX + FULL_HUD_TURN_X;
            y = shakeY + FULL_HUD_TURN_Y;
            DrawTrackTurnDirectionIndicator(
                camera, racer, viewport->left + x, viewport->top + y, FULL_HUD_TURN_SCALE);
        }
    }
    if ((u32)(g_sPhysicsRaceConfiguration.mode - RACE_CONFIGURATION_SOLO_LAPS) >=
            FULL_HUD_MODE_PAIR_COUNT &&
        !g_nFinishDetectionDisabled) {
        DrawRaceProgressStrip(racer,
                              viewport,
                              camera,
                              shakeX + FULL_HUD_PROGRESS_X,
                              shakeY + FULL_HUD_PROGRESS_Y,
                              FULL_HUD_HORIZONTAL_PROGRESS);
    }
    if ((g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SINGLE_HIGH_SCORE_MODE) |
        (g_sPhysicsRaceConfiguration.mode == TEXT_HUD_SCORE_RANKING_MODE)) {
        s32 x, y;

        x = shakeX + FULL_HUD_CLOCK_X;
        y = shakeY + FULL_HUD_CLOCK_Y;
        DrawRacerScoreDigits(racer, viewport->left + x, viewport->top + y);
    } else {
        s32 x, y;

        x = shakeX + FULL_HUD_CLOCK_X;
        y = shakeY + FULL_HUD_CLOCK_Y;
        DrawRacerElapsedRaceTime(racer, viewport->left + x, viewport->top + y);
    }
    {
        s32 x, y;

        x = shakeX + viewport->left;
        x += FULL_HUD_LAP_X;
        y = shakeY + viewport->top;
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
        y = shakeY + viewport->top;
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
        y = shakeY + FULL_HUD_GAUGE_Y;
        DrawRacerSpeedometer(racer, viewport->left + x, viewport->top + y);
    }
    {
        s32 x, y;

        x = shakeX + FULL_HUD_HEALTH_X;
        y = shakeY + FULL_HUD_GAUGE_Y;
        DrawRacerHealthGauge(racer, viewport->left + x, viewport->top + y);
    }
    {
        s32 x, y;

        x = shakeX + FULL_HUD_HEALTH_X;
        y = shakeY + FULL_HUD_ENERGY_Y;
        DrawRacerWeaponEnergyGauge(racer, viewport->left + x, viewport->top + y);
    }
    if (g_nFinishDetectionDisabled) {
        DrawOffscreenOpponentMarkers(racer, viewport, camera, FULL_HUD_OFFSCREEN_MARKER_MODE);
    } else {
        DrawForwardRacerRadar(racer,
                              viewport,
                              camera,
                              (f32)(shakeX + FULL_HUD_RADAR_X),
                              (f32)(shakeY + FULL_HUD_RADAR_Y),
                              FULL_HUD_RADAR_WIDTH,
                              FULL_HUD_RADAR_HEIGHT);
    }
    if ((g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SINGLE_HIGH_SCORE_MODE) &
        (g_sPhysicsRaceConfiguration.mode != TEXT_HUD_SCORE_RANKING_MODE)) {
        s32 x, y;

        x = shakeX + viewport->left;
        x += FULL_HUD_RECORD_X;
        y = shakeY + viewport->top;
        y += FULL_HUD_RECORD_Y;
        if (racer->recordNotificationFrames) {
            BeginFontRendering(&g_pGraphicsCommandWriteCursor);
            SetFontBatchingEnabled(0);
            RenderFormattedStyledText(
                &g_pGraphicsCommandWriteCursor,
                g_szHudRecordTextFormat,
                FONT_ALIGN_CENTER,
                FULL_HUD_FONT_HEIGHT,
                TEXT_HUD_POSITION_COLOR,
                (s32)(racer->recordNotificationFrames * TEXT_HUD_RECORD_FADE_SCALE),
                x - TEXT_HUD_RECORD_X_OFFSET,
                y,
                TEXT_HUD_RECORD_REGION_SIZE,
                TEXT_HUD_RECORD_REGION_SIZE,
                g_awHudLapRecordText);
            EndFontRendering(&g_pGraphicsCommandWriteCursor);
            racer->recordNotificationFrames = (u32)racer->recordNotificationFrames - 1U;
        }
        {
            s32 x, y;

            x = shakeX + FULL_HUD_POPUP_X;
            y = shakeY + FULL_HUD_POPUP_Y;
            DrawRacerLapTimePopup(
                racer, viewport->left + x, viewport->top + y, FULL_HUD_FONT_HEIGHT);
        }
    }
}
