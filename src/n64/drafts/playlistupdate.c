#include "n64/drafts/playlistupdate.h"

#include "n64/drafts/postraceresults.h"
#include "n64/drafts/raceconfiguration.h"
#include "n64/drafts/tournamentroster.h"
#include "n64/libultra/include/io.h"
#include "n64/sound.h"

void UpdateScenePlaylistPresentation(MenuControllerInput *inputs, s32 allowExit) {
    s32 remaining, step, i;
    ScenePlaylistSequenceEntry *entry;
    LensFlareSource *flare;

    AdvanceSceneAnimationState(g_adScenePlaylistAnimations[g_nScenePlaylistCurrentEntry].state,
                               PLAYLIST_UPDATE_FRAME_STEP);
    if (g_nScenePlaylistOutgoingEntry >= 0) {
        AdvanceSceneAnimationState(g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry].state,
                                   PLAYLIST_UPDATE_FRAME_STEP);
    }
    if (g_nScenePlaylistOutgoingEntry >= 0) {
        remaining = PLAYLIST_UPDATE_FIXED_ONE - g_nScenePlaylistTransitionProgressFixed16;
        step = g_nScenePlaylistTransitionStepFixed16;
        g_nScenePlaylistTransitionProgressFixed16 += remaining < step ? remaining : step;
        if (g_nScenePlaylistTransitionProgressFixed16 > PLAYLIST_UPDATE_FIXED_LAST) {
            for (i = 0; i < SCENE_PLAYLIST_SLOT_COUNT; i++) {
                if (((ScenePlaylistAnimationPrefixCandidate *)
                         g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                             .state)
                        ->slots[i]
                        .active &&
                    ((ScenePlaylistAnimationPrefixCandidate *)
                         g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                             .state)
                            ->slots[i]
                            .kind == PLAYLIST_UPDATE_FLARE_KIND) {
                    flare = ((ScenePlaylistAnimationPrefixCandidate *)
                                 g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                                     .state)
                                ->slots[i]
                                .boundObject;
                    flare->views[0].visibility = 0;
                    flare->views[0].projectedVisible = 0;
                    flare->views[0].occluded = PLAYLIST_UPDATE_OCCLUDED;
                }
            }
            g_nScenePlaylistOutgoingEntry = PLAYLIST_TRANSITION_NONE;
            g_nScenePlaylistTransitionProgressFixed16 = PLAYLIST_UPDATE_FIXED_ONE;
            if (g_dwFrontendSessionInitializationMarker && g_nScenePlaylistTextClockFixed16 < 0 &&
                g_nScenePlaylistSequenceIndex == PLAYLIST_UPDATE_TEXT_START_SEQUENCE) {
                g_nScenePlaylistTextClockFixed16 = 0;
            }
        } else if (g_nScenePlaylistTransitionProgressFixed16 > PLAYLIST_UPDATE_HALF_FADE) {
            for (i = 0; i < SCENE_PLAYLIST_SLOT_COUNT; i++) {
                if (((ScenePlaylistAnimationPrefixCandidate *)
                         g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                             .state)
                        ->slots[i]
                        .active &&
                    ((ScenePlaylistAnimationPrefixCandidate *)
                         g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                             .state)
                            ->slots[i]
                            .kind == PLAYLIST_UPDATE_FLARE_KIND) {
                    flare = ((ScenePlaylistAnimationPrefixCandidate *)
                                 g_adScenePlaylistAnimations[g_nScenePlaylistOutgoingEntry]
                                     .state)
                                ->slots[i]
                                .boundObject;
                    flare->views[0].occluded = PLAYLIST_UPDATE_OCCLUDED;
                }
            }
        }
    }
    if ((u32)g_nScenePlaylistSequenceIndex < PLAYLIST_UPDATE_SEQUENCE_COUNT) {
        entry = &g_adScenePlaylistSequence[g_nScenePlaylistSequenceIndex];
        if (g_adScenePlaylistAnimations[g_nScenePlaylistCurrentEntry].state->frame >=
            g_adScenePlaylistAnimations[g_nScenePlaylistCurrentEntry].state->frameCount -
                (PLAYLIST_UPDATE_HALF_FADE / entry->transitionStepFixed16 + 1)) {
            g_nScenePlaylistOutgoingEntry = g_nScenePlaylistCurrentEntry;
            g_nScenePlaylistTransitionProgressFixed16 = 0;
            g_nScenePlaylistSequenceIndex++;
            g_nScenePlaylistTransitionStepFixed16 = entry->transitionStepFixed16;
            g_nScenePlaylistOutgoingTransitionPattern = entry->transitionPattern;
            g_nScenePlaylistOutgoingOverlayEnabled = g_nScenePlaylistCurrentOverlayEnabled;
            g_nScenePlaylistCurrentSoundChannelOffset ^= g_nScenePlaylistOutgoingSoundChannelOffset;
            g_nScenePlaylistOutgoingSoundChannelOffset ^= g_nScenePlaylistCurrentSoundChannelOffset;
            g_nScenePlaylistCurrentSoundChannelOffset ^= g_nScenePlaylistOutgoingSoundChannelOffset;
            if (g_dwFrontendSessionInitializationMarker &&
                g_nScenePlaylistTextClockFixed16 < PLAYLIST_UPDATE_TEXT_END &&
                g_nScenePlaylistSequenceIndex >= PLAYLIST_UPDATE_REPEAT_LIMIT) {
                g_nScenePlaylistSequenceIndex = PLAYLIST_UPDATE_REPEAT_FIRST;
            }
            if ((u32)g_nScenePlaylistSequenceIndex >= PLAYLIST_UPDATE_SEQUENCE_COUNT) {
                if (allowExit) {
                    StopScenePlaylistSounds();
                    ConfigureRaceModeAndEntrants(RACE_CONFIGURATION_ATTRACT);
                }
            } else {
                g_nScenePlaylistCurrentEntry =
                    g_adScenePlaylistSequence[g_nScenePlaylistSequenceIndex].animationIndex;
                g_nScenePlaylistCurrentOverlayEnabled =
                    (u32)g_nScenePlaylistTextClockFixed16 - PLAYLIST_UPDATE_TEXT_START >
                            PLAYLIST_UPDATE_TEXT_SPAN - 1 ?
                        g_adScenePlaylistSequence[g_nScenePlaylistSequenceIndex].overlayEnabled :
                        0;
                SeekSceneAnimationFrame(
                    g_adScenePlaylistAnimations[g_nScenePlaylistCurrentEntry].state,
                    0,
                    SCENE_ANIMATION_REBUILD_SLOTS);
            }
        }
    }
    AdvanceSceneAnimationState(g_pScenePlaylistOverlayAnimationState, PLAYLIST_UPDATE_FRAME_STEP);
    if (g_pScenePlaylistOverlayAnimationState->frame >=
        g_pScenePlaylistOverlayAnimationState->frameCount - 1) {
        SeekSceneAnimationFrame(
            g_pScenePlaylistOverlayAnimationState, 0, SCENE_ANIMATION_REBUILD_SLOTS);
    }
    if (allowExit &&
        inputs[g_nFrontendActiveControllerPort].pressedButtons & (CONT_A | CONT_START)) {
        StopScenePlaylistSounds();
        QueueSoundEffectWithControls(PLAYLIST_UPDATE_EXIT_SOUND,
                                     PLAYLIST_UPDATE_EXIT_PITCH,
                                     PLAYLIST_UPDATE_EXIT_VOLUME,
                                     PLAYLIST_UPDATE_EXIT_PAN,
                                     0);
        SetMenuTransitionParameters(PLAYLIST_UPDATE_OPEN_STYLE,
                                    PLAYLIST_UPDATE_OPEN_STEP,
                                    PLAYLIST_UPDATE_CLOSE_STYLE,
                                    PLAYLIST_UPDATE_CLOSE_STEP,
                                    PLAYLIST_UPDATE_TRANSITION_COLOR);
        RequestMenuScreenTransition(&g_sRaceModeSelectionScreen, 0);
    }
    g_nScenePlaylistUpdateCount++;
    if (g_nScenePlaylistTextClockFixed16 >= 0) {
        g_nScenePlaylistTextClockFixed16 += PLAYLIST_UPDATE_TEXT_STEP;
    }
    g_nSimulationTick = g_nMenuWorkerFrameCounter;
}
