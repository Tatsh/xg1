#ifndef XG1_N64_TEXTENTRYUPDATE_H
#define XG1_N64_TEXTENTRYUPDATE_H

/**
 * @file
 * Per-frame update of the text entry dialog, with its edit buffer, completion callback, dialog
 * phase, and open amount.
 */

#include "io.h"
#include "n64/audio/sound.h"
#include "n64/frontend/textentry.h"

/** Dialog phases; the update dispatch compares the stored word as an unsigned enumeration. */
typedef enum {
    TEXT_ENTRY_OPENING = 0, /*!< The dialog opens until the open amount rises to one. */
    TEXT_ENTRY_EDITING = 1, /*!< Controller input edits the text and selects keys. */
    TEXT_ENTRY_CLOSING = 2  /*!< The dialog closes until the open amount falls to zero. */
} TextEntryDialogState;

/** Keyboard entry layout, buffer size, and sound parameters of the text entry dialog. */
enum {
    TEXT_ENTRY_FIELD_INDEX = TEXT_ENTRY_CHARACTER_KEYS_PER_PAGE, /*!< Text field entry index. */
    TEXT_ENTRY_BUFFER_CAPACITY = 64,    /*!< Edit buffer size including the terminator. */
    TEXT_ENTRY_CHARACTER_VARIANTS = 90, /*!< Halfwords of the character variant table. */
    TEXT_ENTRY_SOUND_VOLUME = 0xa000,   /*!< Volume of the dialog sound effects. */
    TEXT_ENTRY_SOUND_PAN_CENTER = 64    /*!< Centre pan of the dialog sound effects. */
};

/** Cursor index of the text field entry, as an assignable expression. */
#define TEXT_ENTRY_CURSOR (g_adTextEntryKeyboardEntries[TEXT_ENTRY_FIELD_INDEX].option.textCursor)
/** Buttons cleared from the pressed and repeated input after an editing frame. */
#define TEXT_ENTRY_CONSUMED_BUTTONS                                                                \
    (CONT_START | CONT_G | CONT_B | CONT_L | CONT_R | CONT_E | CONT_D | CONT_C | CONT_F)
/** Open amount added per frame by the full-screen layout. */
#define TEXT_ENTRY_OPEN_FULL_SCREEN_STEP 0.02
/** Open amount added per frame by the windowed layout. */
#define TEXT_ENTRY_OPEN_WINDOW_STEP 0.1
/** Open amount of a fully open dialog. */
#define TEXT_ENTRY_OPEN_AMOUNT 1.0
/** Open amount subtracted per frame while the dialog closes. */
#define TEXT_ENTRY_CLOSE_STEP 0.2
/** Opacity of a fully open dialog, the factor converting the open amount to opacity. */
#define TEXT_ENTRY_OPACITY_SCALE 255.0
/**
 * Smaller of two values, preferring the first when equal.
 *
 * @param a The first value, evaluated up to twice.
 * @param b The second value, evaluated up to twice.
 */
#define TEXT_ENTRY_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Larger of two values, preferring the first when equal.
 *
 * @param a The first value, evaluated up to twice.
 * @param b The second value, evaluated up to twice.
 */
#define TEXT_ENTRY_MAX(a, b) ((a) >= (b) ? (a) : (b))

/**
 * Terminated byte string being edited, copied from and to the destination.
 *
 * @ghidraAddress USA: 0x8017a950
 */
extern u8 g_szTextEntryBuffer[TEXT_ENTRY_BUFFER_CAPACITY];
/**
 * Optional callback invoked with one on acceptance and zero on cancellation or a cheat toggle.
 *
 * @ghidraAddress USA: 0x8017a990
 */
extern TextEntryCompletionCallback g_pTextEntryCompletionCallback;
/**
 * Context forwarded to the completion callback.
 *
 * @ghidraAddress USA: 0x8017a994
 */
extern void *g_pTextEntryCompletionContext;
/**
 * Current phase of the text entry dialog.
 *
 * @ghidraAddress USA: 0x8017a99c
 */
extern TextEntryDialogState g_nTextEntryDialogState;
/**
 * Dialog open amount from zero when closed to TEXT_ENTRY_OPEN_AMOUNT when open.
 *
 * @ghidraAddress USA: 0x8017a9a8
 */
extern f64 g_dTextEntryOpenAmount;
/**
 * Number of bytes in the edit buffer before its terminator.
 *
 * @ghidraAddress USA: 0x8017a9bc
 */
extern s32 g_nTextEntryLength;
/**
 * Optional initial text and the destination of the accepted text.
 *
 * @ghidraAddress USA: 0x8010c454
 */
extern u8 *g_pTextEntryDestination;
/**
 * Groups of interchangeable characters, each ending with zero, followed by an empty group.
 * C-up and C-down cycle the character at the cursor forwards and backwards within its group.
 *
 * @ghidraAddress USA: 0x8010c3a0
 */
extern const u16 g_awTextEntryCharacterVariants[TEXT_ENTRY_CHARACTER_VARIANTS];

/** Compare entered text with the sixteen ROM cheat names, ignoring ASCII letter case.
 * A matching name toggles its bit in saved runtime feature flags and plays an enable or
 * disable sound. Only the bit of the first matching name is toggled; nonmatching input does not
 * change the flags.
 * @return One after toggling a cheat, or zero when no cheat name matches.
 * @pre The text buffer and all sixteen cheat names are terminated and the sound service is ready.
 * @ghidraAddress USA: 0x800db328
 */
s32 ToggleCheatFromEnteredText(void);

/**
 * Advance the text entry dialog by one frame.
 * Opening and closing phases step the open amount. While editing and active, the selected
 * controller commits, cancels, or toggles a cheat, changes the key page, deletes, cycles the
 * character variant at the cursor, and moves the cursor. Handled buttons are then cleared from
 * the controller input. The dialog opacity follows the open amount, and the keyboard entries
 * receive input only while editing.
 * @param input Frontend controller input, indexed by the active controller port.
 * @param active Nonzero when the dialog accepts editing input this frame.
 * @ghidraAddress USA: 0x800db480
 */
void UpdateTextEntryDialog(MenuControllerInput *input, s32 active);

#endif
