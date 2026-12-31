#ifndef XG1_CONTROLLERPAK_H
#define XG1_CONTROLLERPAK_H

#include "n64/frontend/menuentry.h"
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

/** Begin the asynchronous accessory scan and report its result to completion.
 * @param context Unused argument retained by the original interface.
 * @param completion Called after scanning with the operation screen and success result.
 * @ghidraAddress USA: 0x80070f80
 */
void BeginControllerPakPortScan(void *context, void (*completion)(void *, s32));

/** Begin the asynchronous free-capacity check for one usable Pak.
 * @param context Opaque callback context retained for completion.
 * @param completion Called after capacity checking with context and success result.
 * @param port Controller port selected for the check.
 * @param payloadBytes Serialized payload length before Pak page rounding.
 * @ghidraAddress USA: 0x800710a4
 */
void BeginControllerPakCapacityCheck(void *context,
                                     void (*completion)(void *, s32),
                                     s32 port,
                                     u32 payloadBytes);

/** Begin asynchronous save loading and deserialization for one usable Pak.
 * @param context Opaque callback context retained for completion.
 * @param completion Called after loading with context and success result.
 * @param port Controller port selected for the load.
 * @param load Reader called with payload bytes and their signed length.
 * @ghidraAddress USA: 0x80071168
 */
void BeginControllerPakSaveLoad(void *context,
                                void (*completion)(void *, s32),
                                s32 port,
                                s32 (*load)(const u8 *, s32));

/** @ghidraAddress USA: 0x800975c8 */
extern MenuEntry g_adPakDialogButtonDescriptors[];

/**
 * Configure the three dialog buttons from the current nested Pak request.
 * Hide button text 29 and absent optional buttons; absent first text uses the default label.
 * Reset dialog fade state, select the first menu entry, and load the dialog artwork.
 * @param context Opaque frontend context forwarded to menu callback initialisation.
 * @pre The Pak request stack index selects a valid record and the menu/resource services are ready.
 * @ghidraAddress USA: 0x80073a0c
 */
void InitializeControllerPakDialogScreen(void *context);

/** @ghidraAddress USA: 0x8015e9d8 */
extern u16 g_wPakDialogBackgroundResourceHandle;

/** @ghidraAddress USA: 0x80073bc4 */
void ReleaseControllerPakDialogScreen(void *context);

/** Advance dialog input and opacity, then close the finished nested request.
 * Controller activity resets the timeout counter. A no-storage message chooses its
 * second response automatically after 901 idle updates. Selection starts the fade out;
 * reaching zero pops the request and restores the Pak operation screen.
 * @param inputs Controller records indexed by the active frontend port.
 * @param active Nonzero permits button selection and the idle timeout response.
 * @pre The current request index and active controller port address valid records.
 * The button list and frontend screen services are initialized.
 * @ghidraAddress USA: 0x80073c00
 */
void UpdateControllerPakDialogScreen(MenuControllerInput *inputs, s32 active);

/** @ghidraAddress USA: 0x800976b8 */
extern MenuEntry g_adPakFileManagerFileRowDescriptors[];

/** @ghidraAddress USA: 0x8007426c */
void ReleaseControllerPakFileManagerScreen(void *context);

/** @ghidraAddress USA: 0x80070934 */
u32 CalculateControllerPakFileSize(u32 size);

/** @ghidraAddress USA: 0x800750a8 */
void ControllerPakWorkerThreadMain(void *argument);

#endif
