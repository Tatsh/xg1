#include "common/sceneanimation.h"
#include "n64/drafts/postraceresults.h"
#include "n64/drafts/resultsupdate.h"
#include "n64/presentation.h"
#include "n64/resource.h"
#include "n64/scene.h"
#include "n64/sound.h"

enum {
    RESULT_OUTCOME_AUTO_TRANSITION_LEAD = 30,
    RESULT_OUTCOME_TRANSITION_OPEN_STYLE = 0,
    RESULT_OUTCOME_SILENCE_MUSIC_TRACK = 0
};

#define RESULT_OUTCOME_FRAME_STEP 0.5f
#define RESULT_OUTCOME_SKIP_BUTTONS (CONT_A | CONT_B | CONT_G | CONT_START)

void UpdateResultOutcomePresentation(MenuControllerInput *input, s32 active) {
    SceneAnimationState *state;
    MenuControllerInput *selectedInput;

    state = GetResourceHandlePointer(g_wResultPresentationStateHandle);
    AdvanceSceneAnimationState(state, RESULT_OUTCOME_FRAME_STEP);
    if (active) {
        selectedInput = input + g_nFrontendActiveControllerPort;
        if (selectedInput->pressedButtons & RESULT_OUTCOME_SKIP_BUTTONS) {
            QueueSoundEffectWithControls(
                RESULTS_ACCEPT_SOUND, 1.0f, RESULTS_MENU_SOUND_VOLUME, RESULTS_SOUND_PAN_CENTER, 0);
            SetMusicFadeDurations(RESULTS_MUSIC_FADE_TICKS, 0);
            RequestMusicTrack(RESULT_OUTCOME_SILENCE_MUSIC_TRACK);
            SetMenuTransitionParameters(RESULT_OUTCOME_TRANSITION_OPEN_STYLE,
                                        RESULTS_OUTCOME_OPEN_STEP,
                                        RESULTS_TRANSITION_CLOSE_STYLE,
                                        RESULTS_TRANSITION_CLOSE_STEP,
                                        RESULTS_TRANSITION_WHITE);
            RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
        } else if (state->frame >= state->frameCount - RESULT_OUTCOME_AUTO_TRANSITION_LEAD) {
            if (g_nPostRaceUnlockKind) {
                SetMenuTransitionParameters(RESULT_OUTCOME_TRANSITION_OPEN_STYLE,
                                            RESULTS_OUTCOME_OPEN_STEP,
                                            RESULTS_OUTCOME_CLOSE_STYLE,
                                            RESULTS_TRANSITION_CLOSE_STEP,
                                            RESULTS_TRANSITION_WHITE);
                RequestMenuScreenTransition(&g_sResultNotificationPresentationScreen, 0);
            } else {
                SetMusicFadeDurations(RESULTS_MUSIC_FADE_TICKS, 0);
                RequestMusicTrack(RESULT_OUTCOME_SILENCE_MUSIC_TRACK);
                SetMenuTransitionParameters(RESULT_OUTCOME_TRANSITION_OPEN_STYLE,
                                            RESULTS_OUTCOME_OPEN_STEP,
                                            RESULTS_TRANSITION_CLOSE_STYLE,
                                            RESULTS_TRANSITION_CLOSE_STEP,
                                            RESULTS_TRANSITION_WHITE);
                RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
            }
        }
    }
    g_nSimulationTick = g_nMenuWorkerFrameCounter;
}
