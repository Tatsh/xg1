#include "n64/frontend/modeselection.h"

void UpdateRaceModeSelectionMenu(MenuControllerInput *input, s32 active) {
    s32 selected;
    s32 index;
    s32 titleY;
    MenuControllerInput *controller;

    if (g_nRaceModeSelectionFrame >= MODE_SELECTION_INPUT_DELAY) {
        selected = UpdateMenuEntryInput(g_adRaceModeSelectionMenuEntries, input, active);
    } else {
        selected = MENU_ENTRY_NOT_FOUND;
    }
    if (active) {
        if ((u32)selected < MODE_CATEGORY_COUNT) {
            s32 category;

            category = g_adRaceModeSelectionMenuEntries[selected].value.index;
            if (category == MODE_SELECTION_OPTIONS_CATEGORY) {
                SetMenuTransitionParameters(MODE_SELECTION_OPEN_STYLE,
                                            MODE_SELECTION_OPEN_STEP,
                                            MODE_SELECTION_CLOSE_STYLE,
                                            MODE_SELECTION_CLOSE_STEP,
                                            MODE_SELECTION_TRANSITION_WHITE);
                RequestMenuScreenTransition(&g_sGameOptionsScreen, 0);
            } else {
                g_nExpandedModeCategory = category;
                if (g_abRaceModeCategories[g_sPhysicsRaceConfiguration.mode] ==
                    g_nExpandedModeCategory) {
                    for (index = MODE_SELECTION_FIRST_MODE_ENTRY;
                         index < MODE_SELECTION_FIRST_DIFFICULTY_ENTRY;
                         index++) {
                        if (g_adRaceModeSelectionMenuEntries[index].value.index ==
                            g_sPhysicsRaceConfiguration.mode) {
                            SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries, index);
                            break;
                        }
                    }
                } else {
                    for (index = MODE_SELECTION_FIRST_MODE_ENTRY;
                         index < MODE_SELECTION_FIRST_DIFFICULTY_ENTRY;
                         index++) {
                        if (g_abRaceModeCategories[g_adRaceModeSelectionMenuEntries[index]
                                                       .value.index] == g_nExpandedModeCategory) {
                            SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries, index);
                            break;
                        }
                    }
                }
            }
        } else if ((u32)(selected - MODE_SELECTION_FIRST_MODE_ENTRY) < GAME_SAVE_MAX_RACE_MODE) {
            selected = g_adRaceModeSelectionMenuEntries[selected].value.index;
            if ((selected == GAME_SAVE_SECOND_PROGRESSION_MODE &&
                 !g_adRaceProgressionUnlocks.secondSeriesUnlocked) ||
                (selected == GAME_SAVE_THIRD_PROGRESSION_MODE &&
                 !g_adRaceProgressionUnlocks.thirdSeriesUnlocked)) {
                g_szProgressPasswordEntryBuffer[0] = 0;
                OpenTextEntryDialog(MODE_SELECTION_PASSWORD_PROMPT,
                                    MODE_SELECTION_PASSWORD_LENGTH,
                                    (u8 *)g_szProgressPasswordEntryBuffer,
                                    (void *)(long)selected,
                                    HandleLockedRaceModePasswordResult,
                                    0,
                                    0);
            } else if ((u32)(selected - GAME_SAVE_FIRST_PROGRESSION_MODE) < 2 ||
                       selected == GAME_SAVE_THIRD_PROGRESSION_MODE ||
                       selected == RACE_CONFIGURATION_SINGLE_RACE) {
                g_sPhysicsRaceConfiguration.mode = selected;
                g_nExpandedModeCategory = MODE_SELECTION_DIFFICULTY_CATEGORY;
                SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries,
                                       g_nRaceDifficulty + MODE_SELECTION_FIRST_DIFFICULTY_ENTRY);
            } else {
                SetMenuTransitionParameters(MODE_SELECTION_OPEN_STYLE,
                                            MODE_SELECTION_OPEN_STEP,
                                            MODE_SELECTION_CLOSE_STYLE,
                                            MODE_SELECTION_CLOSE_STEP,
                                            MODE_SELECTION_TRANSITION_WHITE);
                ConfigureRaceModeAndEntrants(selected);
            }
        } else if (selected >= MODE_SELECTION_FIRST_DIFFICULTY_ENTRY) {
            g_nRaceDifficulty = selected - MODE_SELECTION_FIRST_DIFFICULTY_ENTRY;
            SetMenuTransitionParameters(MODE_SELECTION_OPEN_STYLE,
                                        MODE_SELECTION_OPEN_STEP,
                                        MODE_SELECTION_CLOSE_STYLE,
                                        MODE_SELECTION_CLOSE_STEP,
                                        MODE_SELECTION_TRANSITION_WHITE);
            ConfigureRaceModeAndEntrants(g_sPhysicsRaceConfiguration.mode);
        } else if ((controller = input + g_nFrontendActiveControllerPort)->pressedButtons &
                   (CONT_B | CONT_G)) {
            QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                         1.0f,
                                         MODE_SELECTION_SOUND_VOLUME,
                                         MODE_SELECTION_SOUND_PAN_CENTER,
                                         0);
            if (g_nExpandedModeCategory == MODE_SELECTION_DIFFICULTY_CATEGORY) {
                g_nExpandedModeCategory = g_abRaceModeCategories[g_sPhysicsRaceConfiguration.mode];
                for (index = MODE_SELECTION_FIRST_MODE_ENTRY;
                     index < MODE_SELECTION_FIRST_DIFFICULTY_ENTRY;
                     index++) {
                    if (g_adRaceModeSelectionMenuEntries[index].value.index ==
                        g_sPhysicsRaceConfiguration.mode) {
                        SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries, index);
                        break;
                    }
                }
            } else if (g_nExpandedModeCategory >= 0) {
                SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries, g_nExpandedModeCategory);
                g_nExpandedModeCategory = MENU_ENTRY_NOT_FOUND;
            } else {
                SetMenuTransitionParameters(MODE_SELECTION_OPEN_STYLE,
                                            MODE_SELECTION_OPEN_STEP,
                                            MODE_SELECTION_CANCEL_CLOSE_STYLE,
                                            MODE_SELECTION_CLOSE_STEP,
                                            MODE_SELECTION_TRANSITION_WHITE);
                RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
            }
        }
    }
    if (g_nExpandedModeCategory == MODE_SELECTION_DIFFICULTY_CATEGORY) {
        if (g_flRaceModeTopTextScrollSpeed != 0) {
            g_flRaceModeTopTextScroll += g_flRaceModeTopTextScrollSpeed;
            if (g_flRaceModeTopTextScroll > g_nRaceModeScrollingTextSpan) {
                g_flRaceModeTopTextScrollSpeed = 0;
                g_flRaceModeTopTextScroll = g_flRaceModeTopTextHiddenOffset;
            }
        } else if (GenerateBoundedGameRandom(MODE_SELECTION_SCROLL_CHANCE_RANGE) <
                   MODE_SELECTION_SCROLL_START_CHANCE) {
            g_flRaceModeTopTextScroll = 0;
            g_flRaceModeTopTextScrollSpeed =
                (f32)GenerateBoundedGameRandom(MODE_SELECTION_TOP_SCROLL_SPEED_VARIANTS) *
                    g_dRaceModeTopTextScrollSpeedStep +
                g_dRaceModeTopTextScrollBaseSpeed;
        }
        if (g_flRaceModeBottomTextScrollSpeed != 0) {
            g_flRaceModeBottomTextScroll += g_flRaceModeBottomTextScrollSpeed;
            if (g_flRaceModeBottomTextScroll > g_nRaceModeScrollingTextSpan) {
                g_flRaceModeBottomTextScrollSpeed = 0;
                g_flRaceModeBottomTextScroll = g_flRaceModeBottomTextHiddenOffset;
            }
        } else if (GenerateBoundedGameRandom(MODE_SELECTION_SCROLL_CHANCE_RANGE) <
                   MODE_SELECTION_SCROLL_START_CHANCE) {
            g_flRaceModeBottomTextScroll = 0;
            g_flRaceModeBottomTextScrollSpeed =
                (f32)GenerateBoundedGameRandom(MODE_SELECTION_BOTTOM_SCROLL_SPEED_VARIANTS) *
                    g_dRaceModeBottomTextScrollSpeedStep +
                g_dRaceModeBottomTextScrollBaseSpeed;
        }
    } else {
        g_flRaceModeTopTextScrollSpeed = 0;
        g_flRaceModeBottomTextScrollSpeed = 0;
        g_flRaceModeTopTextScroll = g_flRaceModeInactiveTextScroll;
        g_flRaceModeBottomTextScroll = g_flRaceModeInactiveTextScroll;
    }
    titleY = (g_nRaceModeTitleYFixed16 * MODE_SELECTION_TITLE_SMOOTHING_WEIGHT +
              MODE_SELECTION_TITLE_TARGET_Y) /
             MODE_SELECTION_TITLE_SMOOTHING_DIVISOR;
    if (MODE_SELECTION_ABS(g_nRaceModeTitleYFixed16 - MODE_SELECTION_TITLE_TARGET_Y) >=
            MODE_SELECTION_TITLE_SNAP_DISTANCE &&
        g_nRaceModeTitleYFixed16 != titleY) {
        g_nRaceModeTitleYFixed16 = titleY;
    } else {
        g_nRaceModeTitleYFixed16 = MODE_SELECTION_TITLE_TARGET_Y;
    }
    UpdateStandaloneSceneAnimationPlayback();
    g_nRaceModeSelectionFrame++;
}
