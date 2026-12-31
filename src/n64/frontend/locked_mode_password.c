#include "n64/audio/sound.h"
#include "n64/frontend/modeselection.h"
#include "n64/frontend/progresspassword.h"
#include "n64/frontend/vehicleselectionupdate.h"
#include "n64/race/racerai.h"
#include "n64/race/racerphysics.h"
#include "n64/results/postraceresults.h"
#include "n64/results/resultsinit.h"
#include "n64/save/gamesaveread.h"

enum {
    LOCKED_MODE_REJECT_SOUND = 41,
    LOCKED_MODE_REJECT_BANNER_TEXT = 142,
    LOCKED_MODE_REJECT_BANNER_RED = 255,
    LOCKED_MODE_SOUND_VOLUME = 0x10000,
    LOCKED_MODE_SOUND_PAN = 0x40
};

void HandleLockedRaceModePasswordResult(s32 accepted, void *context) {
    s32 mode = (s32)context;

    if (accepted) {
        if (DecodeProgressUnlockPassword(g_szProgressPasswordEntryBuffer)) {
            if ((mode == GAME_SAVE_SECOND_PROGRESSION_MODE &&
                 g_adRaceProgressionUnlocks.secondSeriesUnlocked) ||
                (mode == GAME_SAVE_THIRD_PROGRESSION_MODE &&
                 g_adRaceProgressionUnlocks.thirdSeriesUnlocked)) {
                g_sPhysicsRaceConfiguration.mode = mode;
                g_nExpandedModeCategory = MODE_SELECTION_DIFFICULTY_CATEGORY;
                SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries,
                                       g_nRaceDifficulty + MODE_SELECTION_FIRST_DIFFICULTY_ENTRY);
                return;
            }
        }
        QueueSoundEffectWithControls(
            LOCKED_MODE_REJECT_SOUND, 1.0f, LOCKED_MODE_SOUND_VOLUME, LOCKED_MODE_SOUND_PAN, 0);
        StartAnimatedLocalizedTextBanner(
            LOCKED_MODE_REJECT_BANNER_TEXT, 0, LOCKED_MODE_REJECT_BANNER_RED, 0, 0, 0, 0, 0);
    }
}
