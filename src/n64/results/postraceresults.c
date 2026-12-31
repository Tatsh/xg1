#include "n64/results/postraceresults.h"

#include "n64/results/resultsmodel.h"

enum {
    RESULTS_PANEL_ROW_LIMIT = 8,
    RESULTS_PANEL_OFFSET_DIVISOR = 3,
    RESULTS_PANEL_ROW_SPAN = 27,
    POST_RACE_RESULTS_PANEL_LEFT = 32,
    POST_RACE_RESULTS_PANEL_TOP = 44,
    POST_RACE_RESULTS_PANEL_WIDTH = 256
};

/* Fewer rows move the panel down quadratically and make each row taller. */
static __inline__ void LayoutResultsPanel(s32 rows, s32 left, s32 top, s32 width) {
    g_nPostRaceResultsY = top + (RESULTS_PANEL_ROW_LIMIT - rows) *
                                    (RESULTS_PANEL_ROW_LIMIT - rows) / RESULTS_PANEL_OFFSET_DIVISOR;
    g_nPostRaceResultsX = left;
    g_nPostRaceResultsWidth = width;
    g_nPostRaceResultsHeight = (RESULTS_PANEL_ROW_SPAN - rows) * rows;
    g_nPostRaceResultsRowHeight = RESULTS_PANEL_ROW_SPAN - rows;
    gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
}

static __inline__ void
SetResultsTextColor(Gfx **displayList, const char *format, s32 red, s32 green, s32 blue) {
    RenderFormattedStyledText(displayList, format, RESULTS_COLOR(red, green, blue));
}

void RenderPostRaceResultsScreen(void *context) {
    u16 number[8];
    u16 timeText[16];
    s32 row;
    s32 column;
    s32 ticks;
    s32 text;
    s32 elapsed;
    s32 targetBlue;
    s32 whiteGreen;
    s32 promptGreen;
    s32 goldLevel;
    s32 promptLevel;
    s32 whiteLevel;
    s32 goldBlue;
    s32 channel;
    s32 targetRed;
    s32 targetGreen;
    u32 color;
    u32 highlight;
    f32 goldPulse;
    f32 whitePulse;
    f32 targetPulse;
    f32 promptPulse;

    RenderStandaloneSceneAnimationPlayback();
    if (g_nPostRaceResultsTick > 0) {
        if (g_pPostRaceResultsModel) {
            RenderRotatingResultsModelPreview();
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_adMenuOrthographicProjection,
                      G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
            gSPMatrix(g_pGraphicsCommandWriteCursor++,
                      &g_sMenuIdentityMatrix,
                      G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
            if (g_adPostRaceResultsMenuEntries[2].flags & MENU_ENTRY_HIDDEN) {
                gDPPipeSync(g_pGraphicsCommandWriteCursor++);
                gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_XLU_SURF, G_RM_NOOP2);
                gDPSetCombineMode(g_pGraphicsCommandWriteCursor++, G_CC_SHADE, G_CC_SHADE);
                if (g_nPostRaceCanContinue) {
                    QueueMenuTexturedQuadXY(
                        &g_pGraphicsCommandWriteCursor,
                        0,
                        219,
                        160,
                        3,
                        0,
                        0,
                        0,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 2) << 24) | 0xffffff,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 8) << 24) | 0x404040,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 8) << 24) | 0x404040,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 2) << 24) | 0xffffff);
                } else {
                    QueueMenuTexturedQuadXY(
                        &g_pGraphicsCommandWriteCursor,
                        0,
                        219,
                        320,
                        3,
                        0,
                        0,
                        0,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 2) << 24) | 0xffffff,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 8) << 24) | 0x404040,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 8) << 24) | 0x404040,
                        ((RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) / 2) << 24) | 0xffffff);
                }
                FlushMenuQuadBatch(&g_pGraphicsCommandWriteCursor);
            }
        }
        LayoutResultsPanel(g_nPostRaceResultCount,
                           POST_RACE_RESULTS_PANEL_LEFT,
                           POST_RACE_RESULTS_PANEL_TOP,
                           POST_RACE_RESULTS_PANEL_WIDTH);
        for (row = 0; row < g_nPostRaceResultCount; row++) {
            if (g_nPostRaceResultCount >= 5) {
                if (g_adPostRaceResultRowStyles[row] == POST_RACE_ROW_POINTS ?
                        g_adRankedPostRaceResults[row]->profile->humanControlled :
                        g_pPostRaceResults[row].profile->humanControlled) {
                    color = 0xff40ffff;
                } else {
                    color = -1;
                }
            } else {
                color = 0x00ffffff;
            }
            if (g_sPhysicsRaceConfiguration.mode == 4 || g_sPhysicsRaceConfiguration.mode == 2) {
                if (!BeginAnimatedResultsRow(row, 0, 1, 0, color)) {
                    continue;
                }
                if (DrawAnimatedResultsCell(144,
                                            g_wResultsResourceHandle,
                                            g_pPostRaceResults[row].profile->vehicleIndex,
                                            40,
                                            -24,
                                            4,
                                            0)) {
                    RenderFormattedStyledText(
                        &g_pGraphicsCommandWriteCursor, "a", g_pPostRaceResults[row].profile->name);
                }
                if (DrawAnimatedResultsCell(-1, 0, 0, 0, 0, 0, 0)) {
                    FormatWideSignedInteger(number, g_pPostRaceResults[row].racer->score);
                    if (g_sPhysicsRaceConfiguration.mode == 4) {
                        text = g_pPostRaceResults[row].racer->score == 1 ? 0xb3 : 0xb4;
                    } else {
                        text = g_pPostRaceResults[row].racer->score == 1 ? 0xb5 : 0xb6;
                    }
                    RenderFormattedStyledText(
                        &g_pGraphicsCommandWriteCursor,
                        "s",
                        SubstituteOneWideStringArgument(ResolveLocalizedMenuText(text), number));
                }
            } else if (g_nFinishDetectionDisabled) {
                if (!BeginAnimatedResultsRow(row, 1, 2, 0, color)) {
                    continue;
                }
                if (g_adPostRaceResultRowStyles[row] == POST_RACE_ROW_FINISH_TIMES) {
                    if (DrawAnimatedResultsCell(98,
                                                g_wResultsResourceHandle,
                                                g_pPostRaceResults[row].profile->vehicleIndex,
                                                26,
                                                -8,
                                                4,
                                                0)) {
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "a",
                                                  g_pPostRaceResults[row].profile->name);
                    }
                    if (DrawAnimatedResultsCell(88, 0, 0, 0, 0, 0, 0)) {
                        elapsed = g_pPostRaceResults[row].finishTicks;
                        if (elapsed >= 0) {
                            FormatWideTextFromByteFormatString(timeText,
                                                               g_szResultsFinishTimeFormat,
                                                               elapsed / 3600,
                                                               (elapsed / 60) % 60,
                                                               ((elapsed % 60) * 100) / 60);
                            RenderFormattedStyledText(
                                &g_pGraphicsCommandWriteCursor, "s", timeText);
                        } else {
                            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                      "s",
                                                      ResolveLocalizedMenuText(0xa9));
                        }
                    }
                    if (DrawAnimatedResultsCell(70, 0, 0, 0, 0, 0, 0)) {
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor,
                            "db",
                            (g_pPostRaceResults[row].racer->health <= 100.0f ?
                                 g_pPostRaceResults[row].racer->health :
                                 100.0f) <= 0.0f ?
                                0 :
                                (s32)(g_pPostRaceResults[row].racer->health <= 100.0f ?
                                          g_pPostRaceResults[row].racer->health :
                                          100.0f),
                            '%');
                    }
                } else {
                    if (DrawAnimatedResultsCell(
                            144,
                            g_wResultsResourceHandle,
                            g_adRankedPostRaceResults[row]->profile->vehicleIndex,
                            40,
                            -24,
                            4,
                            0)) {
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "a",
                                                  g_adRankedPostRaceResults[row]->profile->name);
                    }
                    if (DrawAnimatedResultsCell(-1, 0, 0, 0, 0, 0, 0)) {
                        FormatWideSignedInteger(number,
                                                g_adRankedPostRaceResults[row]->profile->points);
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor,
                            "s",
                            SubstituteOneWideStringArgument(
                                ResolveLocalizedMenuText(
                                    g_adRankedPostRaceResults[row]->profile->points == 1 ? 0xbf :
                                                                                           0xc1),
                                number));
                    }
                }
            } else {
                if (!BeginAnimatedResultsRow(row, 2, 3, 0, color)) {
                    continue;
                }
                if (g_adPostRaceResultRowStyles[row] == POST_RACE_ROW_FINISH_TIMES) {
                    if (DrawAnimatedResultsCell(16, 0, 0, 0, 0, 0, 0)) {
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor, "Cd", 0x808080, row + 1);
                    }
                    if (DrawAnimatedResultsCell(98,
                                                g_wResultsResourceHandle,
                                                g_pPostRaceResults[row].profile->humanControlled ?
                                                    g_pPostRaceResults[row].profile->vehicleIndex :
                                                    g_pPostRaceResults[row].profile->vehicleIndex +
                                                        10,
                                                26,
                                                -8,
                                                4,
                                                0)) {
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "a",
                                                  g_pPostRaceResults[row].profile->name);
                    }
                    if (g_pPostRaceResults[row].finishTicks >= 0) {
                        if (DrawAnimatedResultsCell(71, 0, 0, 0, -10, 4, 0)) {
                            RenderFormattedStyledText(
                                &g_pGraphicsCommandWriteCursor,
                                "dbibi",
                                g_pPostRaceResults[row].finishTicks / 3600,
                                ':',
                                (g_pPostRaceResults[row].finishTicks / 60) % 60,
                                '.',
                                ((g_pPostRaceResults[row].finishTicks % 60) * 100) / 60);
                        }
                        if (row) {
                            if (DrawAnimatedResultsCell(71, 0, 0, 0, -10, 4, 0)) {
                                if (g_pPostRaceResults[row].gapTicks >= 3600) {
                                    RenderFormattedStyledText(
                                        &g_pGraphicsCommandWriteCursor,
                                        "bdbibi",
                                        '+',
                                        g_pPostRaceResults[row].gapTicks / 3600,
                                        ':',
                                        (g_pPostRaceResults[row].gapTicks / 60) % 60,
                                        '.',
                                        ((g_pPostRaceResults[row].gapTicks % 60) * 100) / 60);
                                } else {
                                    RenderFormattedStyledText(
                                        &g_pGraphicsCommandWriteCursor,
                                        "bdbi",
                                        '+',
                                        (g_pPostRaceResults[row].gapTicks / 60) % 60,
                                        '.',
                                        ((g_pPostRaceResults[row].gapTicks % 60) * 100) / 60);
                                }
                            }
                        } else if (DrawAnimatedResultsCell(71, 0, 0, 0, 0, 0, 0)) {
                            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor, "a", "---");
                        }
                    } else if (DrawAnimatedResultsCell(-1, 0, 0, 0, 0, 0, 0)) {
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor, "s", ResolveLocalizedMenuText(0x7c));
                    }
                } else if (g_adPostRaceResultRowStyles[row] == POST_RACE_ROW_LAP_TIMES) {
                    if (DrawAnimatedResultsCell(76, 0, 0, 0, 6, 2, 0)) {
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "a",
                                                  g_pPostRaceResults[row].profile->name);
                    }
                    for (column = 0; column < 3; column++) {
                        ticks = g_pPostRaceResults[row].racer->lapTicks[column];
                        if (ticks > 0) {
                            if (g_pPostRaceResults[row].highlightedLapIndex == column) {
                                if (g_nPostRaceLapHighlightStartTick < 0) {
                                    g_nPostRaceLapHighlightStartTick =
                                        g_nMenuWorkerFrameCounter + 7;
                                }
                                if (g_nPostRaceLapHighlightStartTick > g_nMenuWorkerFrameCounter) {
                                    DrawAnimatedResultsCell(60, 0, 0, 0, 0, 0, 0);
                                    continue;
                                }
                                if (!DrawAnimatedResultsCell(
                                        60,
                                        0,
                                        0,
                                        0,
                                        -4,
                                        4,
                                        RESULTS_CLAMP((g_nMenuWorkerFrameCounter -
                                                       g_nPostRaceLapHighlightStartTick) *
                                                      8))) {
                                    continue;
                                }
                                if (g_nPostRaceResultCount >= 5 &&
                                    g_pPostRaceResults[row].profile->humanControlled) {
                                    goldPulse =
                                        (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) +
                                         1.0) *
                                        0.5;
                                    goldLevel = (s32)((f64)(goldPulse * 255.0f) +
                                                      (1.0 - (f64)goldPulse) * 192.0);
                                    goldBlue = (s32)((1.0 - (f64)goldPulse) * 192.0);
                                    channel = goldBlue;
                                    highlight = RESULTS_COLOR(goldLevel, goldLevel, goldBlue);
                                } else {
                                    whitePulse =
                                        (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) +
                                         1.0) *
                                        0.5;
                                    whiteLevel = (s32)((f64)(whitePulse * 128.0f) +
                                                       (1.0 - (f64)whitePulse) * 255.0);
                                    whiteGreen = whiteLevel;
                                    channel = whiteGreen;
                                    highlight = RESULTS_COLOR(channel, whiteGreen, channel);
                                }
                                RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                          g_szResultsColorFormat,
                                                          highlight);
                                RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                          "dbibi",
                                                          ticks / 3600,
                                                          ':',
                                                          (ticks / 60) % 60,
                                                          '.',
                                                          ((ticks % 60) * 100) / 60);
                            } else if (DrawAnimatedResultsCell(60, 0, 0, 0, -4, 4, 0)) {
                                RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                          "dbibi",
                                                          ticks / 3600,
                                                          ':',
                                                          (ticks / 60) % 60,
                                                          '.',
                                                          ((ticks % 60) * 100) / 60);
                            }
                        } else if (DrawAnimatedResultsCell(60, 0, 0, 0, 0, 0, 0)) {
                            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor, "a", "---");
                        }
                    }
                } else {
                    if (DrawAnimatedResultsCell(16, 0, 0, 0, 0, 0, 0)) {
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor, "Cd", 0x808080, row + 1);
                    }
                    if (DrawAnimatedResultsCell(
                            144,
                            g_wResultsResourceHandle,
                            g_adRankedPostRaceResults[row]->profile->humanControlled ?
                                g_adRankedPostRaceResults[row]->profile->vehicleIndex :
                                g_adRankedPostRaceResults[row]->profile->vehicleIndex + 10,
                            40,
                            -24,
                            4,
                            0)) {
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "a",
                                                  g_adRankedPostRaceResults[row]->profile->name);
                    }
                    if (DrawAnimatedResultsCell(48, 0, 0, 0, 0, 0, 0)) {
                        if (g_adRankedPostRaceResults[row]->animatedAwardedPoints <
                            g_adRankedPostRaceResults[row]->awardedPoints) {
                            if (g_nPostRacePointsNextTick < 0) {
                                g_nPostRacePointsNextTick = g_nMenuWorkerFrameCounter + 40;
                            } else if (g_nPostRacePointsNextTick <= g_nMenuWorkerFrameCounter) {
                                g_adRankedPostRaceResults[row]->animatedAwardedPoints++;
                                QueueSoundEffectWithControls(46, 1.0f, 50000, 64, 0);
                                g_nPostRacePointsNextTick = g_nMenuWorkerFrameCounter + 20;
                            }
                        }
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor,
                            "d",
                            g_adRankedPostRaceResults[row]->animatedAwardedPoints);
                    }
                    if (DrawAnimatedResultsCell(48, 0, 0, 0, 0, 0, 0)) {
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor,
                            "d",
                            g_adRankedPostRaceResults[row]->profile->points +
                                g_adRankedPostRaceResults[row]->animatedAwardedPoints -
                                g_adRankedPostRaceResults[row]->awardedPoints);
                    }
                }
            }
            EndAnimatedResultsRow();
        }
        DrawResultsPanelBorder();
        if (g_sPhysicsRaceConfiguration.mode != 4 && g_sPhysicsRaceConfiguration.mode != 2) {
            row = RESULTS_CLAMP(RESULTS_HEADER_OPACITY);
            if (row > 0) {
                column = g_nPostRaceResultsX;
                BeginFontRendering(&g_pGraphicsCommandWriteCursor);
                RenderFormattedStyledText(
                    &g_pGraphicsCommandWriteCursor, "/mzcl", 0, 5, 0x808080, row);
                if (g_nFinishDetectionDisabled) {
                    if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_FINISH_TIMES) {
                        column += 98;
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "rs",
                                                  column,
                                                  g_nPostRaceResultsY - 5,
                                                  88,
                                                  1,
                                                  ResolveLocalizedMenuText(0xa8));
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "rs",
                                                  column + 88,
                                                  g_nPostRaceResultsY - 5,
                                                  70,
                                                  1,
                                                  ResolveLocalizedMenuText(0xa7));
                    }
                } else if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_FINISH_TIMES) {
                    column += 114;
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              column,
                                              g_nPostRaceResultsY - 5,
                                              74,
                                              1,
                                              ResolveLocalizedMenuText(0xb2));
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              column + 74,
                                              g_nPostRaceResultsY - 5,
                                              68,
                                              1,
                                              ResolveLocalizedMenuText(0xbd));
                } else if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_LAP_TIMES) {
                    column += 76;
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rsa",
                                              column,
                                              g_nPostRaceResultsY - 5,
                                              60,
                                              1,
                                              ResolveLocalizedMenuText(0xb7),
                                              " 1");
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rsa",
                                              column + 60,
                                              g_nPostRaceResultsY - 5,
                                              60,
                                              1,
                                              ResolveLocalizedMenuText(0xb7),
                                              " 2");
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rsa",
                                              column + 120,
                                              g_nPostRaceResultsY - 5,
                                              60,
                                              1,
                                              ResolveLocalizedMenuText(0xb7),
                                              " 3");
                } else if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_POINTS) {
                    column += 160;
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              column,
                                              g_nPostRaceResultsY - 5,
                                              48,
                                              1,
                                              ResolveLocalizedMenuText(0xb9));
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              column + 48,
                                              g_nPostRaceResultsY - 5,
                                              48,
                                              1,
                                              ResolveLocalizedMenuText(0xbe));
                    if (g_nPostRaceTargetPoints > 0) {
                        if (!g_nPostRaceProgressionResult) {
                            targetPulse =
                                (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) + 1.0) * 0.5;
                            targetRed = (s32)((f64)(targetPulse * 128.0f) +
                                              (1.0 - (f64)targetPulse) * 255.0);
                            targetGreen = (s32)((f64)(targetPulse * 128.0f) +
                                                (1.0 - (f64)targetPulse) * 64.0);
                            targetBlue = targetGreen;
                            SetResultsTextColor(&g_pGraphicsCommandWriteCursor,
                                                g_szResultsColorFormat,
                                                targetRed,
                                                targetGreen,
                                                targetBlue);
                        } else {
                            RenderFormattedStyledText(
                                &g_pGraphicsCommandWriteCursor, g_szResultsColorFormat, 0xc0c0c0);
                        }
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "mrsad",
                                                  4,
                                                  g_nPostRaceResultsX,
                                                  25,
                                                  g_nPostRaceResultsWidth,
                                                  1,
                                                  ResolveLocalizedMenuText(0xbb),
                                                  ": ",
                                                  g_nPostRaceTargetPoints);
                    }
                }
                EndFontRendering(&g_pGraphicsCommandWriteCursor);
            }
        }
    }
    if (g_nPostRaceMenuOpacity > 0) {
        BeginFontRendering(&g_pGraphicsCommandWriteCursor);
        if (g_nRaceResultsSavePromptStage == 1 &&
            (g_nPostRaceSessionSavePending || g_nPostRaceTournamentSavePending ||
             g_nPostRaceProgressSavePending)) {
            promptPulse = (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) + 1.0) * 0.5;
            promptLevel = (s32)((f64)(promptPulse * 128.0f) + (1.0 - (f64)promptPulse) * 255.0);
            promptGreen = promptLevel;
            SetResultsTextColor(&g_pGraphicsCommandWriteCursor,
                                g_szResultsColorFormat,
                                promptLevel,
                                promptGreen,
                                promptLevel);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      "/rzls",
                                      g_nPostRaceResultsX,
                                      25,
                                      320,
                                      240,
                                      5,
                                      g_nPostRaceMenuOpacity,
                                      ResolveLocalizedMenuText(0x1a));
        }
        if (g_nPostRacePasswordVisible) {
            SetFontQuadRenderMode(&g_pGraphicsCommandWriteCursor, 0);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      "/mrzcglsaa",
                                      2,
                                      20,
                                      219,
                                      1,
                                      1,
                                      16,
                                      0x808080,
                                      0x404040,
                                      g_nPostRaceMenuOpacity,
                                      ResolveLocalizedMenuText(0x8b),
                                      ": ",
                                      g_szProgressPasswordEntryBuffer);
        }
        EndFontRendering(&g_pGraphicsCommandWriteCursor);
        g_dwMenuWidgetDefaultTextColorRgb = 0xc0c0c0;
        g_dwMenuWidgetSecondaryTextColorRgb = 0xffff;
        g_nMenuWidgetFontPixelHeight = 16;
        g_nMenuWidgetTextOpacity = g_nPostRaceMenuOpacity;
        RenderMenuEntryLayers(g_adPostRaceResultsMenuEntries, context);
    }
    if (g_nPostRaceSpriteOpacity > 0) {
        BeginSpriteRendering(&g_pGraphicsCommandWriteCursor);
        gDPSetRenderMode(g_pGraphicsCommandWriteCursor++, G_RM_AA_XLU_SURF, G_RM_AA_XLU_SURF2);
        gDPSetCombineMode(
            g_pGraphicsCommandWriteCursor++, G_CC_MODULATEIA_PRIM, G_CC_MODULATEIA_PRIM);
        gDPSetPrimColor(
            g_pGraphicsCommandWriteCursor++, 0, 0, 255, 255, 255, (u8)g_nPostRaceSpriteOpacity);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     GetResourceHandlePointer(g_wPostRaceResultsSpriteHandle),
                                     0,
                                     224,
                                     768,
                                     0x10000);
        RenderSpriteWithUniformScale(&g_pGraphicsCommandWriteCursor,
                                     GetResourceHandlePointer(g_wPostRaceResultsSpriteHandle),
                                     1,
                                     224,
                                     768,
                                     0x10000);
        EndSpriteRendering(&g_pGraphicsCommandWriteCursor);
    }
    if (g_nPauseTransitionOpacity > 0) {
        DrawFadingRaceStatusPanel(160, 120, 0, 0);
    }
}
