#ifndef XG1_N64_PAKOPERATIONUI_H
#define XG1_N64_PAKOPERATIONUI_H

/**
 * @file
 * Update of the Controller Pak operation layer from worker notifications and nested screens.
 */

#include "n64/pak/pakdispatcher.h"

/**
 * Coordinate the Controller Pak operation layer with worker notifications and nested screens.
 * A negative request index or nonzero session-complete flag closes the executing screen, restores
 * any current previous-focus pointer, invokes the current completion callback with context and
 * current success value, then sets session completion to one. Already-complete sessions repeat
 * these actions. Helpers may change the focus pointer, callback, or result before they are read.
 * I/O codes one through seven send the update-message address without blocking only when both
 * worker-wait flags are nonzero. Send failures are ignored. Other codes query focused screen;
 * only the operation layer, Pak dialog, or file manager permits nested screen changes. Reread
 * the request index and code after the focus query. Code ten selects the dialog, eleven the file
 * manager; other codes perform no further action. Focus an existing selected screen or insert it
 * at the executing-layer selector with focus requested. Every helper return value is ignored
 * except the screen-query pointers and presence predicate.
 * @param context Opaque value forwarded unchanged to an optional completion callback.
 * @pre Nonnegative indices before request reads address the six-record stack, including after
 * helper mutations. Menu services and notification queue are valid when used. Nonnull focus and
 * callback pointers remain valid through calls. Worker flags may change asynchronously; this
 * function does not wait for notification delivery or serialise competing initialisers.
 * @ghidraAddress USA: 0x80070954
 */
void UpdateControllerPakOperationUi(void *context);

#endif
