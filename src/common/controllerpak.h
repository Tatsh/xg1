#ifndef XG1_CONTROLLERPAK_H
#define XG1_CONTROLLERPAK_H

#include "menuentry.h"
#include "ultratypes.h"

#define CONTROLLER_PORT_COUNT 4
#define CONTROLLER_PAK_READY 2
#define CONTROLLER_PAK_SAVE_CAPACITY_REJECTED 4

/** @ghidraAddress USA: 0x8016eee8 */
extern s32 g_anControllerAccessoryTypes[CONTROLLER_PORT_COUNT];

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

/** @ghidraAddress USA: 0x80070b48 */
void ProcessControllerPakOperations(void *screen);

/** @ghidraAddress USA: 0x800750a8 */
void ControllerPakWorkerThreadMain(void *argument);

#endif
