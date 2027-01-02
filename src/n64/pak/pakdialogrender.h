#ifndef XG1_N64_PAKDIALOGRENDER_H
#define XG1_N64_PAKDIALOGRENDER_H

/**
 * @file
 * Fade state, message format, and renderer of the Controller Pak dialog screen.
 */

#include "common/libultra/include/ultratypes.h"

/** Dialog opacity advanced and clamped by the dialog update callback.
 * The renderer rereads this signed value after drawing and text helper calls.
 * @ghidraAddress USA: 0x80097698
 */
extern s32 g_nPakDialogOpacity;

/** Signed fade step added to dialog opacity each update. @ghidraAddress USA: 0x8009769c */
extern s32 g_nPakDialogOpacityStep;

/** Updates elapsed since the current dialog fade began. @ghidraAddress USA: 0x800976a0 */
extern s32 g_nPakDialogElapsedFrames;

/** Wrapped message style, font height, colour, opacity, region, and wide-string commands.
 * The complete eight-byte string is /mzclrs followed by its terminator.
 * @ghidraAddress USA: 0x8004c73c
 */
extern const char g_szPakDialogMessageFormat[8];

/** Render the current Controller Pak dialog and its button layers.
 * Capture the current request before drawing the frame. Except for the controller-disconnected
 * message, draw two copies of the dialog sprite at heights selected separately from
 * the current second and third button visibility. Their primitive alpha is signed opacity
 * divided by eight. Format the captured request's one-based port, resolve its message, and
 * substitute the port plus its two optional strings. Render wrapped centred message text,
 * then publish grey default text, yellow selected text, font height sixteen, and current
 * opacity for the button layers. Helper changes to the stack index do not replace the captured
 * request; changes to that request, opacity, and visibility are observed at later reads.
 * @param context Screen context forwarded unchanged to RenderMenuEntryLayers.
 * @pre The stack index selects one of the six complete request records. Port plus one fits
 * its eight-code-unit temporary buffer. Referenced substitution strings are terminated.
 * Graphics, sprite, localisation, font, substitution, and menu services are initialised and
 * synchronous, with sufficient storage. The dialog resource handle resolves when sprites draw.
 * @ghidraAddress USA: 0x80073d8c
 */
void RenderControllerPakDialogScreen(void *context);

#endif
