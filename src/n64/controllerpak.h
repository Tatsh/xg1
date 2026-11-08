#ifndef XG1_CONTROLLERPAK_H
#define XG1_CONTROLLERPAK_H

#include "menuentry.h"
#include "ultratypes.h"

#define CONTROLLER_PORT_COUNT 4
#define CONTROLLER_PAK_READY 2
#define CONTROLLER_PAK_SAVE_CAPACITY_REJECTED 4
#define CONTROLLER_RUMBLE_PAK_READY 5

enum {
    PAK_FONT_END = 0,
    PAK_FONT_SPACE = 0x0F,
    PAK_FONT_ZERO = 0x10,
    PAK_FONT_A = 0x1A,
    PAK_FONT_EXCLAMATION = 0x34,
    PAK_FONT_QUOTE,
    PAK_FONT_HASH,
    PAK_FONT_APOSTROPHE,
    PAK_FONT_ASTERISK,
    PAK_FONT_PLUS,
    PAK_FONT_COMMA,
    PAK_FONT_MINUS,
    PAK_FONT_PERIOD,
    PAK_FONT_SLASH,
    PAK_FONT_COLON,
    PAK_FONT_EQUALS,
    PAK_FONT_QUESTION,
    PAK_FONT_AT
};

/** @ghidraAddress USA: 0x800706d0 */
u16 DecodeControllerPakFontCharacter(u8 character);

/** @ghidraAddress USA: 0x800707bc */
u8 EncodeControllerPakNameGlyph(u16 character);

/** @ghidraAddress USA: 0x8016eee8 */
extern s32 g_anControllerAccessoryTypes[CONTROLLER_PORT_COUNT];

/** Nonzero after a usable Controller Pak is found during accessory scanning.
 * Port identification sets the flag on success; retries and cancellation do not clear it.
 * @ghidraAddress USA: 0x8016ed34
 */
extern s32 g_nControllerPakFoundThisScan;

/** @ghidraAddress USA: 0x800713fc */
s32 FindUsableControllerPakPort(void);

/** @ghidraAddress USA: 0x800975c8 */
extern MenuEntry g_adPakDialogButtonDescriptors[];

/** @ghidraAddress USA: 0x8015e9d8 */
extern u16 g_wPakDialogBackgroundResourceHandle;

/** @ghidraAddress USA: 0x80073bc4 */
void ReleaseControllerPakDialogScreen(void *context);

/** @ghidraAddress USA: 0x800976b8 */
extern MenuEntry g_adPakFileManagerFileRowDescriptors[];

/** @ghidraAddress USA: 0x8007426c */
void ReleaseControllerPakFileManagerScreen(void *context);

/** @ghidraAddress USA: 0x80070934 */
u32 CalculateControllerPakFileSize(u32 size);

/** @ghidraAddress USA: 0x800750a8 */
void ControllerPakWorkerThreadMain(void *argument);

#endif
