#ifndef XG1_TEXTENTRY_H
#define XG1_TEXTENTRY_H

#include "n64/frontend/menuentry.h"

enum { TEXT_ENTRY_FULL_SCREEN_KEY_Y_OFFSET = 10, TEXT_ENTRY_FULL_SCREEN_CONTROL_Y_OFFSET = 16 };

/** Keyboard character-table dimensions. */
enum {
    TEXT_ENTRY_CHARACTER_PAGES = 2,         /*!< Upper- and lower-case keyboard pages. */
    TEXT_ENTRY_CHARACTER_KEYS_PER_PAGE = 50 /*!< Number of character keys before the text field. */
};

/** Upper- and lower-case key characters, each followed by punctuation and digits.
 * @ghidraAddress USA: 0x8010c33c
 */
extern const u8 g_abTextEntryCharacterPages[TEXT_ENTRY_CHARACTER_PAGES]
                                           [TEXT_ENTRY_CHARACTER_KEYS_PER_PAGE];

/** Current upper- or lower-case keyboard page.
 * @ghidraAddress USA: 0x8010c458
 */
extern s32 g_nTextEntryCharacterPage;

/** Localisation table index supplied to OpenTextEntryDialog.
 * The progress-password prompt disables vowel keys.
 * @ghidraAddress USA: 0x8017a9a0
 */
extern u32 g_dwTextEntryPromptTextId;

typedef void (*TextEntryCompletionCallback)(s32 accepted, void *context);

/**
 * Open the text-entry keyboard with an optional initial byte string.
 * Copy the initial string into the 64-byte edit buffer, set the cursor at its end,
 * and insert the keyboard screen after the executing menu layer with focus.
 * @param promptTextId Localised prompt identifier displayed by the keyboard.
 * @param maximumLength Maximum number of editable bytes; values above 63 become 63.
 * @param destination Optional source of initial text and destination on acceptance.
 * @param context Context forwarded to the completion callback.
 * @param callback Optional callback invoked when editing ends.
 * @param fullScreen Nonzero to use the full-screen keyboard layout.
 * @param promptArgument Optional wide-string substitution argument for the prompt.
 * @pre Initial text, when present, is terminated within 63 bytes. The menu stack has
 * room for another layer and the keyboard descriptor and entry table are initialised.
 * @ghidraAddress USA: 0x800dcfe8
 */
void OpenTextEntryDialog(u32 promptTextId,
                         u32 maximumLength,
                         u8 *destination,
                         void *context,
                         TextEntryCompletionCallback callback,
                         s32 fullScreen,
                         const u16 *promptArgument);

/** @ghidraAddress USA: 0x800db1b8 */
void InitializeTextEntryKeyboard(void *context);

/** Refresh the 50 character-key values and disabled flags for the selected keyboard page.
 * Empty keys are disabled. For the progress-password prompt, vowels in either case are also
 * disabled; all other nonempty characters are selectable.
 * @pre The page index selects one of the two complete 50-character tables.
 * @ghidraAddress USA: 0x800db000
 */
void RefreshTextEntryCharacterKeys(void);

/** Insert a character at the current text cursor when the buffer has capacity.
 * Shifts the suffix, including its terminator, and advances the length and cursor.
 * @param character Character byte to insert.
 * @pre The text buffer is terminated and 0 <= cursor <= length <= maximumLength <= 63.
 * @ghidraAddress USA: 0x800db110
 */
void InsertTextEntryCharacterAtCursor(u8 character);

/** @ghidraAddress USA: 0x8017a998 */
extern u8 g_bTextEntryControllerPort;

/** @ghidraAddress USA: 0x800db24c */
void ReleaseTextEntryKeyboard(void *context);

/** @ghidraAddress USA: 0x8010b8ac */
extern MenuEntry g_adTextEntryKeyboardEntries[];

/** @ghidraAddress USA: 0x8017a9b4 */
extern s32 g_nTextEntryFullScreenLayout;

/** @ghidraAddress USA: 0x8017a940 */
extern s32 g_nTextEntryCursorWidth;
/** @ghidraAddress USA: 0x8017a944 */
extern s32 g_nTextEntryTextWidth;
/** @ghidraAddress USA: 0x8017a948 */
extern s32 g_nTextEntryCharacterWidth;
/** @ghidraAddress USA: 0x8017a9b0 */
extern s32 g_nTextEntryOpacity;

/**
 * Scroll the text to follow the cursor and draw the field, text, and blinking caret.
 * @ghidraAddress USA: 0x800dc724
 */
s32 HandleTextEntryFieldWidget(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
