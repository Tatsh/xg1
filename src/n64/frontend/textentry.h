#ifndef XG1_TEXTENTRY_H
#define XG1_TEXTENTRY_H

/**
 * @file
 * Text entry keyboard dialog, with its character pages, keyboard entries, layout state, and text
 * field widget.
 */

#include "n64/frontend/menuentry.h"

/** Vertical offsets applied to the keyboard entries by the full-screen layout. */
enum {
    TEXT_ENTRY_FULL_SCREEN_KEY_Y_OFFSET = 10,    /*!< Offset of each character key in pixels. */
    TEXT_ENTRY_FULL_SCREEN_CONTROL_Y_OFFSET = 16 /*!< Offset of the last entry in pixels. */
};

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

/**
 * Completion callback of the text entry dialog.
 *
 * @param accepted One when the text was accepted, or zero on cancellation or a cheat toggle.
 * @param context The context supplied to OpenTextEntryDialog.
 */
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

/**
 * Initialise the keyboard screen.
 *
 * The full-screen layout moves each character key down by TEXT_ENTRY_FULL_SCREEN_KEY_Y_OFFSET
 * and the last entry by TEXT_ENTRY_FULL_SCREEN_CONTROL_Y_OFFSET. The routine then refreshes the
 * character keys, initialises the keyboard entries, and records the controller port override.
 *
 * @param context The screen context forwarded to the entry initialisation.
 * @ghidraAddress USA: 0x800db1b8
 */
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

/**
 * Controller port recorded when the keyboard opens, displayed from one in the prompt.
 *
 * @ghidraAddress USA: 0x8017a998
 */
extern u8 g_bTextEntryControllerPort;

/**
 * Release the keyboard entries and undo the full-screen vertical offsets.
 *
 * @param context The screen context forwarded to the entry release.
 * @ghidraAddress USA: 0x800db24c
 */
void ReleaseTextEntryKeyboard(void *context);

/**
 * Keyboard entries, the 50 character keys followed by the text field and a null-callback
 * terminator.
 *
 * @ghidraAddress USA: 0x8010b8ac
 */
extern MenuEntry g_adTextEntryKeyboardEntries[];

/**
 * Non-zero when the open dialog uses the full-screen layout.
 *
 * @ghidraAddress USA: 0x8017a9b4
 */
extern s32 g_nTextEntryFullScreenLayout;

/**
 * Width in pixels of the text before the cursor, at least two.
 *
 * @ghidraAddress USA: 0x8017a940
 */
extern s32 g_nTextEntryCursorWidth;
/**
 * Width in pixels of the complete text in the field.
 *
 * @ghidraAddress USA: 0x8017a944
 */
extern s32 g_nTextEntryTextWidth;
/**
 * Width in pixels of the character at the cursor, or eight past the end of the text.
 *
 * @ghidraAddress USA: 0x8017a948
 */
extern s32 g_nTextEntryCharacterWidth;
/**
 * Dialog opacity from 0 to 255, derived from the open amount each frame.
 *
 * @ghidraAddress USA: 0x8017a9b0
 */
extern s32 g_nTextEntryOpacity;

/**
 * Scroll the text to follow the cursor and draw the field, text, and blinking caret.
 * @param entries The keyboard entries.
 * @param index The index of the text field entry.
 * @param event The menu entry event.
 * @param buttons Unused controller button bits.
 * @param context Unused menu callback context.
 * @return Zero for every event.
 * @ghidraAddress USA: 0x800dc724
 */
s32 HandleTextEntryFieldWidget(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
