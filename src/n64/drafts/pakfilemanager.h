#ifndef XG1_N64_DRAFTS_PAKFILEMANAGER_H
#define XG1_N64_DRAFTS_PAKFILEMANAGER_H

#include "n64/drafts/pakdispatcher.h"

/** Directory rows, action entries, request initialization, and fade controls. */
enum {
    PAK_FILE_MANAGER_FILE_COUNT = 16,    /*!< File rows preceding the two action buttons. */
    PAK_FILE_MANAGER_REFRESH_ENTRY = 16, /*!< REFRESH button, verified from USA text 34. */
    PAK_FILE_MANAGER_EXIT_ENTRY = 17,    /*!< EXIT button, verified from USA text 100. */
    PAK_FILE_MANAGER_NO_RESPONSE = -1,   /*!< Nested request has not returned a response. */
    PAK_FILE_MANAGER_CONFIRM_DELETE =
        1,                             /*!< Require the deletion helper to ask for confirmation. */
    PAK_FILE_MANAGER_CLOSE_STEP = -32, /*!< Signed opacity decrement after an exit action. */
    PAK_FILE_MANAGER_FULL_OPACITY = 255,    /*!< Upper opacity clamp, which also stops fading. */
    PAK_FILE_MANAGER_SOUND_VOLUME = 0xa000, /*!< Exit sound volume in unsigned 16.16 units. */
    PAK_FILE_MANAGER_SOUND_PAN = 64         /*!< Centred pan for the exit sound. */
};

/**
 * Existing complete request-stack region, including its shared index and session fields.
 * The two unfinished words in each request remain explicitly unresolved in its shared type.
 * This aliases the existing request-array symbol at the same address.
 * @ghidraAddress USA: 0x8016ec28
 */
extern ControllerPakOperationState g_adControllerPakOperationState;

/** Frontend descriptor that opens and runs the nested Controller Pak file manager.
 * @ghidraAddress USA: 0x800976a4
 */
extern MenuScreenDescriptor g_sControllerPakFileManagerScreen;

/** Panel opacity, clamped to zero through 255 each update.
 * @ghidraAddress USA: 0x80097a94
 */
extern s32 g_nPakFileManagerOpacity;
/** Signed per-update opacity increment; a negative value also suppresses input.
 * @ghidraAddress USA: 0x80097a98
 */
extern s32 g_nPakFileManagerOpacityStep;
/** Zero-based controller port whose directory the panel displays.
 * @ghidraAddress USA: 0x80097a9c
 */
extern s32 g_nPakFileManagerPort;

/**
 * Update file-manager input, queue nested directory work, and advance the panel fade.
 * Input is active only for the current file-manager request and a nonnegative fade step.
 * Always update entries and select EXIT if no entry is selected, including inactive updates.
 * Without an activated entry, B or Z starts closing and queues the menu acceptance sound.
 * REFRESH pushes a list request; file rows push a confirmed-delete request. Only the required
 * request fields are written before publishing the increased stack index. EXIT starts fading
 * out. Clamp opacity and stop at either endpoint; reaching zero while active pops the request,
 * closes the current screen, and focuses the Pak operation layer. Activity is captured before
 * entry callbacks and is not recomputed after they run or after a nested request is pushed.
 * @param inputs Four readable frontend controller records; callbacks may update their state.
 * @param active Nonzero permits input if the request and fade gates also pass.
 * @pre Current stack index addresses one of the six requests. Push actions have a spare slot.
 * Active controller port and displayed Pak port are valid. Menu entries form a terminated list
 * with the sixteen file rows and two action buttons. Screen, focus, and sound services run.
 * Opacity addition preserves the original signed interpretation of a wrapping 32-bit sum.
 * @ghidraAddress USA: 0x80074298
 */
void UpdateControllerPakFileManagerScreen(MenuControllerInput *inputs, s32 active);

/**
 * Push a file-manager request and dispatch nested frontend operations until completion.
 * Only operation, port, required bytes, and response are initialised in the nested record.
 * @param port Zero-based controller port displayed by the manager.
 * @param requiredBytes Byte-capacity hint forwarded unchanged in the nested request.
 * @return Response word from the completed request; the capacity helper ignores the result.
 * @pre The six-entry request stack has room for the nested record. The current file-manager
 * screen and I/O dispatcher are initialised and eventually complete the nested operation.
 * @ghidraAddress USA: 0x80071650
 */
s32 RunNestedControllerPakFileManager(s32 port, u32 requiredBytes);

/** Push a directory-listing request for one controller port.
 * @param inputs Unused frontend callback context, retained by the request interface.
 * @param port Zero-based controller port whose directory will be read.
 * @pre The request stack has a free record and its index is valid.
 * @ghidraAddress USA: 0x80071770
 */
void QueueControllerPakFileListing(void *inputs, s32 port);

#endif
