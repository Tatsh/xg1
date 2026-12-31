#ifndef XG1_N64_TEXTENTRYUPDATE_H
#define XG1_N64_TEXTENTRYUPDATE_H

#include "io.h"
#include "n64/audio/sound.h"
#include "n64/frontend/textentry.h"

/** Dialog phases; the update dispatch compares the stored word as an unsigned enumeration. */
typedef enum {
    TEXT_ENTRY_OPENING = 0, /*!< The dialog opens until the open amount reaches one. */
    TEXT_ENTRY_EDITING = 1, /*!< Controller input edits the text and selects keys. */
    TEXT_ENTRY_CLOSING = 2  /*!< The dialog closes until the open amount falls to zero. */
} TextEntryDialogState;

enum {
    TEXT_ENTRY_FIELD_INDEX = TEXT_ENTRY_CHARACTER_KEYS_PER_PAGE,
    TEXT_ENTRY_BUFFER_CAPACITY = 64,
    TEXT_ENTRY_CHARACTER_VARIANTS = 90,
    TEXT_ENTRY_SOUND_VOLUME = 0xa000,
    TEXT_ENTRY_SOUND_PAN_CENTER = 64
};

#define TEXT_ENTRY_CURSOR (g_adTextEntryKeyboardEntries[TEXT_ENTRY_FIELD_INDEX].option.textCursor)
#define TEXT_ENTRY_CONSUMED_BUTTONS                                                                \
    (CONT_START | CONT_G | CONT_B | CONT_L | CONT_R | CONT_E | CONT_D | CONT_C | CONT_F)
#define TEXT_ENTRY_OPEN_FULL_SCREEN_STEP 0.02
#define TEXT_ENTRY_OPEN_WINDOW_STEP 0.1
#define TEXT_ENTRY_OPEN_AMOUNT 1.0
#define TEXT_ENTRY_CLOSE_STEP 0.2
#define TEXT_ENTRY_OPACITY_SCALE 255.0
#define TEXT_ENTRY_MIN(a, b) ((a) <= (b) ? (a) : (b))
#define TEXT_ENTRY_MAX(a, b) ((a) >= (b) ? (a) : (b))

/** @ghidraAddress USA: 0x8017a950 */
extern u8 g_szTextEntryBuffer[TEXT_ENTRY_BUFFER_CAPACITY];
/** @ghidraAddress USA: 0x8017a990 */
extern TextEntryCompletionCallback g_pTextEntryCompletionCallback;
/** @ghidraAddress USA: 0x8017a994 */
extern void *g_pTextEntryCompletionContext;
/** @ghidraAddress USA: 0x8017a99c */
extern TextEntryDialogState g_nTextEntryDialogState;
/** @ghidraAddress USA: 0x8017a9a8 */
extern f64 g_dTextEntryOpenAmount;
/** @ghidraAddress USA: 0x8017a9bc */
extern s32 g_nTextEntryLength;
/** @ghidraAddress USA: 0x8010c454 */
extern u8 *g_pTextEntryDestination;
/** @ghidraAddress USA: 0x8010c3a0 */
extern const u16 g_awTextEntryCharacterVariants[TEXT_ENTRY_CHARACTER_VARIANTS];

/** Compare entered text with the sixteen ROM cheat names, ignoring ASCII letter case.
 * A matching name toggles its bit in saved runtime feature flags and plays an enable or
 * disable sound. The first matching name wins; nonmatching input leaves flags unchanged.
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
