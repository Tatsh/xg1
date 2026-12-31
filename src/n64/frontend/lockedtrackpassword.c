#include "n64/frontend/progresspassword.h"
#include "n64/frontend/trackselection.h"
#include "n64/frontend/trackselectionupdate.h"
#include "n64/frontend/vehicleselectionupdate.h"
#include "n64/race/racerphysics.h"

#define TRACK_SELECTION_PASSWORD_FAILURE_PITCH 1.0f

void HandleLockedTrackPasswordResult(s32 accepted, void *context) {
    s32 track = (s32)(long)context;

    if (!accepted) {
        return;
    }

    if (DecodeProgressUnlockPassword(g_szProgressPasswordEntryBuffer) &&
        g_sLiveGameSave.tracks[track].unlocked) {
        g_sPhysicsRaceConfiguration.recordTrackIndex = track;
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
        QueueSoundEffectWithControls(TRACK_SELECTION_PASSWORD_FAILURE_SOUND,
                                     TRACK_SELECTION_PASSWORD_FAILURE_PITCH,
                                     TRACK_SELECTION_PASSWORD_FAILURE_VOLUME,
                                     TRACK_SELECTION_SOUND_PAN,
                                     0);
        StartAnimatedLocalizedTextBanner(TRACK_SELECTION_PASSWORD_FAILURE_BANNER,
                                         0,
                                         TRACK_SELECTION_PASSWORD_BANNER_RED,
                                         0,
                                         0,
                                         0,
                                         0,
                                         0);
    }
}
