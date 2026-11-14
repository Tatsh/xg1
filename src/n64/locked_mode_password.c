#include "n64/drafts/gamesaveread.h"
#include "n64/drafts/modeselection.h"
#include "n64/drafts/postraceresults.h"
#include "n64/drafts/racerai.h"
#include "n64/drafts/racerphysics.h"
#include "n64/drafts/resultsinit.h"
#include "n64/drafts/vehicleselectionupdate.h"
#include "n64/progresspassword.h"
#include "n64/sound.h"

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
