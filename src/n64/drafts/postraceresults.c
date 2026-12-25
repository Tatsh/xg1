#include "postraceresults.h"

#include "n64/resultsmodel.h"

void RenderPostRaceResultsScreen(void *context) {
    u16 number[8];
    u16 timeText[16];
    s32 row;
    s32 lap;
    s32 ticks;
    s32 portrait;
    s32 opacity;
    s32 x;
    s32 colorFirst;
    s32 colorThird;
    u32 color;
    f32 pulse;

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
        g_nPostRaceResultsY = 44 + (8 - g_nPostRaceResultCount) * (8 - g_nPostRaceResultCount) / 3;
        g_nPostRaceResultsX = 32;
        g_nPostRaceResultsWidth = 256;
        g_nPostRaceResultsHeight = (27 - g_nPostRaceResultCount) * g_nPostRaceResultCount;
        g_nPostRaceResultsRowHeight = 27 - g_nPostRaceResultCount;
        gSPClearGeometryMode(g_pGraphicsCommandWriteCursor++, G_CULL_FRONT | G_CULL_BACK);
        for (row = 0; row < g_nPostRaceResultCount; row++) {
            if (g_nPostRaceResultCount >= 5) {
                if (g_adPostRaceResultRowStyles[row] == POST_RACE_ROW_POINTS) {
                    color =
                        g_adRankedPostRaceResults[row]->profile->humanControlled ? 0xff40ffff : -1;
                } else {
                    color = g_pPostRaceResults[row].profile->humanControlled ? 0xff40ffff : -1;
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
                        ticks = g_pPostRaceResults[row].racer->score == 1 ? 0xb3 : 0xb4;
                    } else {
                        ticks = g_pPostRaceResults[row].racer->score == 1 ? 0xb5 : 0xb6;
                    }
                    RenderFormattedStyledText(
                        &g_pGraphicsCommandWriteCursor,
                        "s",
                        SubstituteOneWideStringArgument(ResolveLocalizedMenuText(ticks), number));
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
                        ticks = g_pPostRaceResults[row].finishTicks;
                        if (ticks >= 0) {
                            FormatWideTextFromByteFormatString(timeText,
                                                               g_szResultsFinishTimeFormat,
                                                               ticks / 3600,
                                                               (ticks / 60) % 60,
                                                               ((ticks % 60) * 100) / 60);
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
                    portrait = g_pPostRaceResults[row].profile->vehicleIndex;
                    if (!g_pPostRaceResults[row].profile->humanControlled) {
                        portrait += 10;
                    }
                    if (DrawAnimatedResultsCell(
                            98, g_wResultsResourceHandle, portrait, 26, -8, 4, 0)) {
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
                    for (lap = 0; lap < 3; lap++) {
                        ticks = g_pPostRaceResults[row].racer->lapTicks[lap];
                        if (ticks > 0) {
                            if (g_pPostRaceResults[row].highlightedLapIndex == lap) {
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
                                    pulse = (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) +
                                             1.0) *
                                            0.5;
                                    colorFirst =
                                        (s32)((f64)(pulse * 255.0f) + (1.0 - (f64)pulse) * 192.0);
                                    colorThird = (s32)((1.0 - (f64)pulse) * 192.0);
                                    color = RESULTS_COLOR(colorFirst, colorFirst, colorThird);
                                } else {
                                    pulse = (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) +
                                             1.0) *
                                            0.5;
                                    colorFirst =
                                        (s32)((f64)(pulse * 128.0f) + (1.0 - (f64)pulse) * 255.0);
                                    color = RESULTS_COLOR(colorFirst, colorFirst, colorFirst);
                                }
                                RenderFormattedStyledText(
                                    &g_pGraphicsCommandWriteCursor, g_szResultsColorFormat, color);
                            } else if (!DrawAnimatedResultsCell(60, 0, 0, 0, -4, 4, 0)) {
                                continue;
                            }
                            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                      "dbibi",
                                                      ticks / 3600,
                                                      ':',
                                                      (ticks / 60) % 60,
                                                      '.',
                                                      ((ticks % 60) * 100) / 60);
                        } else if (DrawAnimatedResultsCell(60, 0, 0, 0, 0, 0, 0)) {
                            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor, "a", "---");
                        }
                    }
                } else {
                    if (DrawAnimatedResultsCell(16, 0, 0, 0, 0, 0, 0)) {
                        RenderFormattedStyledText(
                            &g_pGraphicsCommandWriteCursor, "Cd", 0x808080, row + 1);
                    }
                    portrait = g_adRankedPostRaceResults[row]->profile->vehicleIndex;
                    if (!g_adRankedPostRaceResults[row]->profile->humanControlled) {
                        portrait += 10;
                    }
                    if (DrawAnimatedResultsCell(
                            144, g_wResultsResourceHandle, portrait, 40, -24, 4, 0)) {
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
            opacity = RESULTS_CLAMP(RESULTS_HEADER_OPACITY);
            if (opacity > 0) {
                x = g_nPostRaceResultsX;
                BeginFontRendering(&g_pGraphicsCommandWriteCursor);
                RenderFormattedStyledText(
                    &g_pGraphicsCommandWriteCursor, "/mzcl", 0, 5, 0x808080, opacity);
                if (g_nFinishDetectionDisabled) {
                    if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_FINISH_TIMES) {
                        x += 98;
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "rs",
                                                  x,
                                                  g_nPostRaceResultsY - 5,
                                                  88,
                                                  1,
                                                  ResolveLocalizedMenuText(0xa8));
                        RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                                  "rs",
                                                  x + 88,
                                                  g_nPostRaceResultsY - 5,
                                                  70,
                                                  1,
                                                  ResolveLocalizedMenuText(0xa7));
                    }
                } else if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_FINISH_TIMES) {
                    x += 114;
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              x,
                                              g_nPostRaceResultsY - 5,
                                              74,
                                              1,
                                              ResolveLocalizedMenuText(0xb2));
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              x + 74,
                                              g_nPostRaceResultsY - 5,
                                              68,
                                              1,
                                              ResolveLocalizedMenuText(0xbd));
                } else if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_LAP_TIMES) {
                    x += 76;
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rsa",
                                              x,
                                              g_nPostRaceResultsY - 5,
                                              60,
                                              1,
                                              ResolveLocalizedMenuText(0xb7),
                                              " 1");
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rsa",
                                              x + 60,
                                              g_nPostRaceResultsY - 5,
                                              60,
                                              1,
                                              ResolveLocalizedMenuText(0xb7),
                                              " 2");
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rsa",
                                              x + 120,
                                              g_nPostRaceResultsY - 5,
                                              60,
                                              1,
                                              ResolveLocalizedMenuText(0xb7),
                                              " 3");
                } else if (g_adPostRaceResultRowStyles[0] == POST_RACE_ROW_POINTS) {
                    x += 160;
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              x,
                                              g_nPostRaceResultsY - 5,
                                              48,
                                              1,
                                              ResolveLocalizedMenuText(0xb9));
                    RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                              "rs",
                                              x + 48,
                                              g_nPostRaceResultsY - 5,
                                              48,
                                              1,
                                              ResolveLocalizedMenuText(0xbe));
                    if (g_nPostRaceTargetPoints > 0) {
                        if (!g_nPostRaceProgressionResult) {
                            pulse =
                                (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) + 1.0) * 0.5;
                            colorFirst = (s32)((f64)(pulse * 128.0f) + (1.0 - (f64)pulse) * 255.0);
                            colorThird = (s32)((f64)(pulse * 128.0f) + (1.0 - (f64)pulse) * 64.0);
                            RenderFormattedStyledText(
                                &g_pGraphicsCommandWriteCursor,
                                g_szResultsColorFormat,
                                RESULTS_COLOR(colorFirst, colorThird, colorThird));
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
            pulse = (sinf((f32)((f64)(f32)g_nPostRaceResultsTick * 0.125)) + 1.0) * 0.5;
            colorFirst = (s32)((f64)(pulse * 128.0f) + (1.0 - (f64)pulse) * 255.0);
            RenderFormattedStyledText(&g_pGraphicsCommandWriteCursor,
                                      g_szResultsColorFormat,
                                      RESULTS_COLOR(colorFirst, colorFirst, colorFirst));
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
