#ifndef XG1_N64_PAKDELETE_H
#define XG1_N64_PAKDELETE_H

/**
 * @file
 * Queueing and execution of Controller Pak file deletion.
 */

#include "n64/frontend/menu.h"

/**
 * Push a deletion request for the next Controller Pak operation stack slot.
 * @param inputs Unused frontend input array retained for the caller's common request interface.
 * @param port Controller port for the nested request.
 * @param fileIndex Display-row index to delete.
 * @param confirm Nonzero requires a confirmation dialog before deletion.
 * @pre The request stack has room for another 44-byte entry.
 * @ghidraAddress USA: 0x80071820
 */
void QueueControllerPakFileDeletion(MenuControllerInput *inputs,
                                    s32 port,
                                    s32 fileIndex,
                                    s32 confirm);

/** Delete a displayed Controller Pak file, optionally confirming its decoded game name.
 * An absent row pops the current request without SDK or UI calls. Confirmation decodes all
 * sixteen name bytes; an unsupported glyph resets the buffer to "OTHER GAME." and trailing
 * zeroes, but subsequent decoding continues. A positive confirmation response pops the current
 * request and returns; zero and negative responses proceed with deletion.
 * On a deletion error, RETRY response zero restarts deletion. Other responses continue to a
 * lookup. A successful lookup means the file still exists and opens the same error dialog;
 * response zero retries deletion. Other lookup results or nonzero dialog responses refresh
 * the directory through ListControllerPakFiles, without another local request pop.
 * Row identity words are reread for SDK calls. Nested services may change the shared stack.
 * @param inputs Frontend input records forwarded unchanged to the final directory refresh.
 * @param port Controller port zero through three, used only for a present row.
 * @param fileIndex Display-row index zero through fifteen, independent of its SDK directory slot.
 * @param confirm Nonzero opens the confirmation dialog before the first deletion attempt.
 * @pre The indexed row and request-stack word exist. A present row requires an initialised Pak
 * handle, valid identity arrays, serialised SDK access, and available nested UI services.
 * The request stack has room for nested dialogs. Directory-refresh inputs satisfy its interface.
 * Row and SDK state remain allocated across all callbacks. SDK deletion can partially modify
 * storage even when it returns an error; this routine does not roll those changes back.
 * @ghidraAddress USA: 0x8007261c
 */
void DeleteControllerPakFileWithPrompt(MenuControllerInput *inputs,
                                       s32 port,
                                       s32 fileIndex,
                                       s32 confirm);

#endif
