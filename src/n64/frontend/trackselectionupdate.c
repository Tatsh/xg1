#include "n64/frontend/trackselectionupdate.h"

void UpdateTrackSelectionMenu(MenuControllerInput *input, s32 active) {
    s32 track;
    s32 selected;

    if (g_nTrackSelectionFrame >= TRACK_SELECTION_INPUT_DELAY) {
        selected = UpdateMenuEntryInput(g_adTrackSelectionMenuEntries, input, active);
    } else {
        selected = MENU_ENTRY_NOT_FOUND;
    }
    if (active) {
        if (selected >= 0) {
            track = g_adTrackSelectionMenuEntries[selected].value.index;
            if (g_sLiveGameSave.selectedRaceMode == RACE_CONFIGURATION_MULTIPLAYER_LABELS) {
                g_sLiveGameSave.selectedTrackIndex = track < TRACK_ITEM_EXTRA_SELECTION_OFFSET ?
                                                         track + TRACK_CATEGORY_EXTRA_TRACK_BASE :
                                                         track + TRACK_ITEM_EXTRA_SELECTION_OFFSET;
                if (g_nTrackSelectionAdvanceRaceMode) {
                    g_nTrackSelectionAdvanceRaceMode = 0;
                    AdvanceRaceModeStage();
                } else {
                    SetMenuTransitionParameters(TRACK_SELECTION_OPEN_STYLE,
                                                TRACK_SELECTION_OPEN_STEP,
                                                TRACK_SELECTION_CLOSE_STYLE,
                                                TRACK_SELECTION_CLOSE_STEP,
                                                TRACK_SELECTION_TRANSITION_WHITE);
                    RequestMenuScreenTransition(&g_sVehicleSelectionScreen, 0);
                }
            } else if (g_sLiveGameSave.tracks[track].unlocked) {
                g_sLiveGameSave.selectedTrackIndex = track;
                if (g_nTrackSelectionAdvanceRaceMode) {
                    g_nTrackSelectionAdvanceRaceMode = 0;
                    AdvanceRaceModeStage();
                } else {
                    SetMenuTransitionParameters(TRACK_SELECTION_OPEN_STYLE,
                                                TRACK_SELECTION_OPEN_STEP,
                                                TRACK_SELECTION_CLOSE_STYLE,
                                                TRACK_SELECTION_CLOSE_STEP,
                                                TRACK_SELECTION_TRANSITION_WHITE);
                    RequestMenuScreenTransition(&g_sVehicleSelectionScreen, 0);
                }
            } else {
                g_szProgressPasswordEntryBuffer[0] = 0;
                OpenTextEntryDialog(TRACK_SELECTION_PASSWORD_PROMPT,
                                    TRACK_SELECTION_PASSWORD_LENGTH,
                                    (u8 *)g_szProgressPasswordEntryBuffer,
                                    (void *)(long)track,
                                    HandleLockedTrackPasswordResult,
                                    0,
                                    0);
            }
        } else {
            MenuControllerInput *selectedInput = input + g_nFrontendActiveControllerPort;

            if ((selectedInput->pressedButtons & (CONT_B | CONT_G)) &&
                (g_pFrontendScreenBeforeTransition == &g_sRaceModeSelectionScreen ||
                 g_pFrontendScreenBeforeTransition == &g_sVehicleSelectionScreen ||
                 g_pFrontendScreenBeforeTransition == &g_sPostRaceResultsScreen)) {
                QueueSoundEffectWithControls(SOUND_EFFECT_MENU_ACCEPT,
                                             1.0f,
                                             TRACK_SELECTION_SOUND_VOLUME,
                                             TRACK_SELECTION_SOUND_PAN,
                                             0);
                SetMenuTransitionParameters(TRACK_SELECTION_OPEN_STYLE,
                                            TRACK_SELECTION_OPEN_STEP,
                                            TRACK_SELECTION_CANCEL_STYLE,
                                            TRACK_SELECTION_CLOSE_STEP,
                                            TRACK_SELECTION_TRANSITION_WHITE);
                RequestMenuScreenTransition(&g_sRaceModeSelectionScreen, 0);
            }
        }
    }
    track = GetSelectedMenuEntryIndex(g_adTrackSelectionMenuEntries);
    if (track < TRACK_SELECTION_END_TRACK_ENTRY) {
        if (track >= TRACK_SELECTION_FIRST_TRACK_ENTRY) {
            track -= TRACK_SELECTION_FIRST_TRACK_ENTRY;
        } else {
            track = MENU_ENTRY_NOT_FOUND;
        }
    } else {
        track = MENU_ENTRY_NOT_FOUND;
    }
    if (track == g_nTrackSelectionPreviewTrack) {
        if (track >= 0) {
            g_nTrackSelectionPreviewOpacity =
                TRACK_SELECTION_OPACITY_ONE - g_nTrackSelectionPreviewOpacity <
                        TRACK_SELECTION_FADE_STEP ?
                    TRACK_SELECTION_OPACITY_ONE :
                    g_nTrackSelectionPreviewOpacity + TRACK_SELECTION_FADE_STEP;
        } else {
            g_nTrackSelectionPreviewOpacity = 0;
        }
    } else {
        if (g_nTrackSelectionPreviewTrack >= 0 || g_nTrackSelectionPreviewOpacity <= 0) {
            if (g_nTrackSelectionPreviewOpacity > TRACK_SELECTION_OPACITY_ONE - 1) {
                g_nTrackSelectionOutgoingPreviewTrack = g_nTrackSelectionPreviewTrack;
                g_nTrackSelectionOutgoingPreviewOpacity = TRACK_SELECTION_OPACITY_ONE;
            }
            g_nTrackSelectionPreviewTrack = track;
            g_nTrackSelectionPreviewOpacity = 0;
        } else {
            g_nTrackSelectionPreviewOpacity =
                g_nTrackSelectionPreviewOpacity < TRACK_SELECTION_EMPTY_FADE_STEP ?
                    0 :
                    g_nTrackSelectionPreviewOpacity - TRACK_SELECTION_EMPTY_FADE_STEP;
        }
    }
    if (g_nTrackSelectionOutgoingPreviewOpacity > 0) {
        g_nTrackSelectionOutgoingPreviewOpacity =
            g_nTrackSelectionOutgoingPreviewOpacity < TRACK_SELECTION_FADE_STEP ?
                0 :
                g_nTrackSelectionOutgoingPreviewOpacity - TRACK_SELECTION_FADE_STEP;
        if (g_nTrackSelectionOutgoingPreviewOpacity <= 0) {
            g_nTrackSelectionOutgoingPreviewTrack = MENU_ENTRY_NOT_FOUND;
        }
    }
    track = (g_nTrackSelectionTitleYFixed16 * TRACK_SELECTION_SMOOTH_WEIGHT +
             TRACK_SELECTION_TITLE_TARGET_Y) /
            TRACK_SELECTION_SMOOTH_DIVISOR;
    if (TRACK_SELECTION_ABS(g_nTrackSelectionTitleYFixed16 - TRACK_SELECTION_TITLE_TARGET_Y) >=
            TRACK_SELECTION_SNAP_DISTANCE &&
        g_nTrackSelectionTitleYFixed16 != track) {
        g_nTrackSelectionTitleYFixed16 = track;
    } else {
        g_nTrackSelectionTitleYFixed16 = TRACK_SELECTION_TITLE_TARGET_Y;
    }
    UpdateStandaloneSceneAnimationPlayback();
    g_nTrackSelectionFrame++;
}
