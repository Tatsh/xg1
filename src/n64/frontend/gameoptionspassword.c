#include "n64/audio/sound.h"
#include "n64/frontend/gameoptions.h"
#include "n64/frontend/progresspassword.h"
#include "n64/frontend/trackselectionupdate.h"
#include "n64/frontend/vehicleselectionupdate.h"
#include "n64/results/postraceresults.h"

#define GAME_OPTIONS_PASSWORD_FAILURE_PITCH 1.0f

void HandleProgressPasswordEntryResult(s32 accepted, void *context) {
    if (accepted && !DecodeProgressUnlockPassword(g_szProgressPasswordEntryBuffer)) {
        QueueSoundEffectWithControls(TRACK_SELECTION_PASSWORD_FAILURE_SOUND,
                                     GAME_OPTIONS_PASSWORD_FAILURE_PITCH,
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
