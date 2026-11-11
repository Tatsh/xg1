#include "n64/drafts/menufade.h"
#include "n64/drafts/postracesave.h"
#include "n64/drafts/raceinterface.h"
#include "n64/drafts/resultsupdate.h"

enum {
    RESULTS_SAVE_INITIAL_STAGE = 0,
    RESULTS_SAVE_NO_PAK_STAGE = 1,
    RESULTS_SAVE_POLL_STAGE = 3,
    RESULTS_SAVE_AFTER_POLL_STAGE = 4,
    RESULTS_SAVE_NOTIFICATION_STAGE = 5,
    RESULTS_SAVE_AFTER_NOTIFICATION_STAGE = 6,
    RESULTS_SAVE_WRITE_STAGE = 7,
    RESULTS_SAVE_ACCESSORY_PROMPT_STAGE = 9,
    RESULTS_ACCESSORY_CHANGED_TEXT = 25,
    RESULTS_ACCESSORY_CONFIRM_TEXT = 125
};

s32 UpdateRaceResultsSavePromptSequence(MenuControllerInput *input) {
    s32 port;
    s32 nextStage;

    if (IsMenuScreenPresent(g_apfnPakOperationCallbacks)) {
        return 0;
    }
    switch ((u32)g_nRaceResultsSavePromptStage) {
    case RESULTS_SAVE_INITIAL_STAGE:
        if (IsMenuScreenPresent(g_adTextEntryScreenDescriptor)) {
            return 0;
        }
        if (FindUsableControllerPakPort() < 0) {
            nextStage = RESULTS_SAVE_NO_PAK_STAGE;
        } else {
            nextStage = RESULTS_SAVE_BEGIN;
        }
        goto setStage;
    case RESULTS_SAVE_BEGIN:
        if (FindUsableControllerPakPort() < 0) {
            /* The completion callback ignores the status poll's arguments. */
            BeginControllerPakStatusPoll(input,
                                         (void (*)(void *, s32))AdvanceRaceResultsSavePromptStage);
            nextStage = RESULTS_SAVE_POLL_STAGE;
            goto setStage;
        }
        goto queueSnapshot;
    case RESULTS_SAVE_AFTER_POLL_STAGE:
    case RESULTS_SAVE_AFTER_NOTIFICATION_STAGE:
    queueSnapshot:
        QueuePostRaceSaveSnapshot(input);
        return 0;
    case POST_RACE_SAVE_NO_PAK_STAGE:
        g_nRaceResultsSavePromptStage = RESULTS_SAVE_COMPLETE;
        if (!g_nPostRaceCanContinue || g_nPostRacePendingMenuChoice == RESULTS_CHOICE_EXIT) {
            return 0;
        }
        for (port = 0; port < CONTROLLER_PORT_COUNT; port++) {
            if (g_anPostRaceRumblePakPresent[port] &&
                g_anControllerAccessoryTypes[port] != CONTROLLER_RUMBLE_PAK_READY) {
                BeginControllerPakDialogSession(input,
                                                AdvanceRaceResultsSavePromptStage,
                                                port,
                                                RESULTS_ACCESSORY_CHANGED_TEXT,
                                                RESULTS_ACCESSORY_CONFIRM_TEXT,
                                                0,
                                                0);
                nextStage = RESULTS_SAVE_ACCESSORY_PROMPT_STAGE;
                goto setStage;
            }
        }
        return 0;
    case RESULTS_SAVE_NO_PAK_STAGE:
    case RESULTS_SAVE_POLL_STAGE:
    case RESULTS_SAVE_NOTIFICATION_STAGE:
    case RESULTS_SAVE_WRITE_STAGE:
    case RESULTS_SAVE_ACCESSORY_PROMPT_STAGE:
        return 0;
    case RESULTS_SAVE_COMPLETE:
    default:
        return 1;
    }
setStage:
    g_nRaceResultsSavePromptStage = nextStage;
    return 0;
}
