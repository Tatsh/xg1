#ifndef XG1_CONTROLLERPAK_H
#define XG1_CONTROLLERPAK_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80070934 */
u32 CalculateControllerPakFileSize(u32 size);

/** @ghidraAddress USA: 0x80070b48 */
void ProcessControllerPakOperations(void *screen);

/** @ghidraAddress USA: 0x800750a8 */
void ControllerPakWorkerThreadMain(void *argument);

#endif
