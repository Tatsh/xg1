#include "common/sceneanimation.h"
#include "n64/audio/sound.h"
#include "n64/resource/resource.h"
#include "n64/results/postraceresults.h"
#include "n64/results/presentation.h"
#include "n64/results/resultnotification.h"
#include "n64/results/resultsupdate.h"
#include "n64/scene/scene.h"

enum {
    RESULT_NOTIFICATION_LOOP_FRAME = 300,
    RESULT_NOTIFICATION_SILENCE_MUSIC_TRACK = 0,
    RESULT_NOTIFICATION_TRANSITION_OPEN_STYLE = 0,
    RESULT_NOTIFICATION_TRANSITION_CLOSE_STYLE = 0,
    RESULT_NOTIFICATION_TRANSITION_COLOR = 0
};

#define RESULT_NOTIFICATION_FRAME_STEP 0.5f
#define RESULT_NOTIFICATION_SKIP_BUTTONS (CONT_A | CONT_B | CONT_G | CONT_START)

void UpdateResultNotificationPresentation(MenuControllerInput *input, s32 active) {
    SceneAnimationState *state;
    MenuControllerInput *selectedInput;

    state = GetResourceHandlePointer(g_wResultPresentationStateHandle);
    AdvanceSceneAnimationState(state, RESULT_NOTIFICATION_FRAME_STEP);
    if (state->frame >= state->frameCount - 1) {
        SeekSceneAnimationFrame(
            state, RESULT_NOTIFICATION_LOOP_FRAME, SCENE_ANIMATION_REBUILD_SLOTS);
        g_nResultNotificationTextFullyVisible = 1;
    }
    if (active) {
        selectedInput = input + g_nFrontendActiveControllerPort;
        if (selectedInput->pressedButtons & RESULT_NOTIFICATION_SKIP_BUTTONS) {
            QueueSoundEffectWithControls(
                RESULTS_ACCEPT_SOUND, 1.0f, RESULTS_MENU_SOUND_VOLUME, RESULTS_SOUND_PAN_CENTER, 0);
            SetMusicFadeDurations(RESULTS_MUSIC_FADE_TICKS, 0);
            RequestMusicTrack(RESULT_NOTIFICATION_SILENCE_MUSIC_TRACK);
            SetMenuTransitionParameters(RESULT_NOTIFICATION_TRANSITION_OPEN_STYLE,
                                        RESULTS_TRANSITION_OPEN_STEP,
                                        RESULT_NOTIFICATION_TRANSITION_CLOSE_STYLE,
                                        RESULTS_TRANSITION_CLOSE_STEP,
                                        RESULT_NOTIFICATION_TRANSITION_COLOR);
            RequestMenuScreenTransition(&g_sScenePlaylistPresentationScreen, 0);
        }
    }
    g_nSimulationTick = g_nMenuWorkerFrameCounter;
}
