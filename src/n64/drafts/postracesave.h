#ifndef XG1_N64_DRAFTS_POSTRACESAVE_H
#define XG1_N64_DRAFTS_POSTRACESAVE_H

#include "n64/drafts/resultsinit.h"
#include "n64/gamesave.h"
#include "n64/raceresults.h"

/** Post-race save stages and localised notification text indices. */
enum {
    POST_RACE_SAVE_NOTIFICATION_STAGE = 5,  /*!< Wait for the pending notification dialog. */
    POST_RACE_SAVE_WRITE_STAGE = 7,         /*!< Wait for the Controller Pak save operation. */
    POST_RACE_SAVE_NO_PAK_STAGE = 8,        /*!< Continue without a usable Controller Pak port. */
    POST_RACE_SAVE_NOTIFICATION_TEXT = 17,  /*!< Main localised notification text. */
    POST_RACE_SAVE_FIRST_CHOICE_TEXT = 37,  /*!< First localised notification choice. */
    POST_RACE_SAVE_SECOND_CHOICE_TEXT = 11, /*!< Second localised notification choice. */
    POST_RACE_SAVE_HIDDEN_CHOICE = 0,       /*!< Hide the third choice. */
    POST_RACE_SAVE_RESUME_ENABLED = 1       /*!< Enable progression or tournament resume. */
};

/**
 * Queue a post-race notification or prepare the selected save fields and begin a Pak write.
 * A negative usable-port result selects stage eight without copying save data. A pending
 * notification opens its dialog and selects stage five before any snapshot copies.
 * Progression save preparation takes precedence over tournament preparation. Both paths then
 * copy common track records, primary profiles, options, selected mode, and selected track.
 * The saved acceleration scale, active entrant pointers, and unrelated save fields remain intact.
 * @param context Forwarded menu context; the routine does not dereference it.
 * @pre Live and saved runtime structures have the verified N64 layout. Profile and track arrays
 * are complete. Pak, menu, and serialisation dependencies are initialised.
 * @ghidraAddress USA: 0x800e7ba8
 */
void QueuePostRaceSaveSnapshot(void *context);

/**
 * Open a Controller Pak dialog session unless its operation screen is already present.
 * Store its port, main text, three choice texts, and completion callback for asynchronous use.
 * @param context Retained menu-context argument; this helper does not read it.
 * @param complete Completion callback with no arguments.
 * @param port Controller port, zero through three.
 * @param text Localised main-text index.
 * @param firstChoice Localised first-choice text index, or zero to hide it.
 * @param secondChoice Localised second-choice text index, or zero to hide it.
 * @param thirdChoice Localised third-choice text index, or zero to hide it.
 * @ghidraAddress USA: 0x800712f4
 */
void BeginControllerPakDialogSession(void *context,
                                     void (*complete)(void),
                                     s32 port,
                                     s32 text,
                                     s32 firstChoice,
                                     s32 secondChoice,
                                     s32 thirdChoice);

/**
 * Begin an asynchronous Controller Pak save write unless its operation screen is already present.
 * @param context Retained menu-context argument; this helper does not read it.
 * @param complete Completion callback with no arguments.
 * @param port Controller port, zero through three.
 * @param size Serialized save size in bytes.
 * @param exporter Callback writing the save into a supplied writable destination buffer and
 * returning the save-export status.
 * @ghidraAddress USA: 0x80071224
 */
void BeginControllerPakSaveWrite(
    void *context, void (*complete)(void), s32 port, u32 size, s32 (*exporter)(u8 *destination));

/**
 * Clear the pending notification and advance the post-race save prompt stage.
 * A nonzero Pak dialog result also clears progression, tournament, and progress save requests.
 * @ghidraAddress USA: 0x800ef604
 */
void CompletePostRaceResultsNotification(void);

#endif
