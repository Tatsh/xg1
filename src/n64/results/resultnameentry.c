#include "n64/results/resultnameentry.h"

#include "n64/frontend/menu.h"
#include "n64/frontend/textentry.h"
#include "n64/save/saveprofile.h"

/** Localised prompts for profile and ranked-record name entry. */
enum {
    RESULT_NAME_PROMPT_RANK_ONE = 158,       /*!< First-place record prompt in non-score races. */
    RESULT_NAME_PROMPT_RANK_TWO = 159,       /*!< Second-place record prompt in non-score races. */
    RESULT_NAME_PROMPT_RANK_THREE = 160,     /*!< Third-place record prompt in non-score races. */
    RESULT_NAME_PROMPT_SCORE_RANK_ONE = 161, /*!< First-place record prompt in score mode. */
    RESULT_NAME_PROMPT_SCORE_RANK_TWO = 162, /*!< Second-place record prompt in score mode. */
    RESULT_NAME_PROMPT_SCORE_RANK_THREE = 163, /*!< Third-place record prompt in score mode. */
    RESULT_NAME_PROMPT_PROFILE = 164           /*!< Profile-only name prompt. */
};

/** Result-name entry modes and accepted record ranks. */
enum {
    RESULT_NAME_SCORE_RACE_MODE = 2, /*!< Race mode using score-record rank prompts. */
    RESULT_NAME_FIRST_RANK = 1,      /*!< First-place record rank. */
    RESULT_NAME_SECOND_RANK = 2,     /*!< Second-place record rank. */
    RESULT_NAME_THIRD_RANK = 3,      /*!< Third-place record rank. */
    RESULT_NAME_RANKED_KEYBOARD = 1  /*!< Use the ranked-result keyboard layout. */
};

void OpenResultRecordNameEntry(SelectionProfilePrefixCandidate *profile,
                               char *recordName,
                               const u16 *promptText,
                               s32 recordKind) {
    u32 prompt;
    g_pResultRecordNameEntryTarget = recordName;
    g_nFrontendControllerPortOverride = profile->identity.controllerIndex;
    if (recordKind > 0) {
        if (g_sPhysicsRaceConfiguration.mode == RESULT_NAME_SCORE_RACE_MODE) {
            switch (recordKind) {
            case RESULT_NAME_FIRST_RANK:
                prompt = RESULT_NAME_PROMPT_SCORE_RANK_ONE;
                break;
            case RESULT_NAME_SECOND_RANK:
                prompt = RESULT_NAME_PROMPT_SCORE_RANK_TWO;
                break;
            case RESULT_NAME_THIRD_RANK:
                prompt = RESULT_NAME_PROMPT_SCORE_RANK_THREE;
                break;
            default:
                return;
            }
        } else {
            switch (recordKind) {
            case RESULT_NAME_FIRST_RANK:
                prompt = RESULT_NAME_PROMPT_RANK_ONE;
                break;
            case RESULT_NAME_SECOND_RANK:
                prompt = RESULT_NAME_PROMPT_RANK_TWO;
                break;
            case RESULT_NAME_THIRD_RANK:
                prompt = RESULT_NAME_PROMPT_RANK_THREE;
                break;
            default:
                return;
            }
        }
        OpenTextEntryDialog(prompt,
                            SAVE_NAME_CHARACTERS,
                            (u8 *)profile->identity.name,
                            profile,
                            HandleEntrantNameEntryResult,
                            RESULT_NAME_RANKED_KEYBOARD,
                            promptText);
    } else {
        OpenTextEntryDialog(RESULT_NAME_PROMPT_PROFILE,
                            SAVE_NAME_CHARACTERS,
                            (u8 *)profile->identity.name,
                            profile,
                            HandleEntrantNameEntryResult,
                            0,
                            promptText);
    }
}
