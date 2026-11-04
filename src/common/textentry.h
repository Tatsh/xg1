#ifndef XG1_TEXTENTRY_H
#define XG1_TEXTENTRY_H

#include "menuentry.h"

enum { TEXT_ENTRY_FULL_SCREEN_KEY_Y_OFFSET = 10, TEXT_ENTRY_FULL_SCREEN_CONTROL_Y_OFFSET = 16 };

/** @ghidraAddress USA: 0x800db1b8 */
void InitializeTextEntryKeyboard(void *context);

/** @ghidraAddress USA: 0x800db000 */
void RefreshTextEntryCharacterKeys(void);

/** @ghidraAddress USA: 0x8017a998 */
extern u8 g_bTextEntryControllerPort;

/** @ghidraAddress USA: 0x800db24c */
void ReleaseTextEntryKeyboard(void *context);

/** @ghidraAddress USA: 0x8010b8ac */
extern MenuEntry g_adTextEntryKeyboardEntries[];

/** @ghidraAddress USA: 0x8017a9b4 */
extern s32 g_nTextEntryFullScreenLayout;

#endif
