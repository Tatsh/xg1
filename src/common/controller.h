#ifndef XG1_CONTROLLER_H
#define XG1_CONTROLLER_H

#include "io.h"

enum { CONTROLLER_SI_COMPLETION_MESSAGE = 1, CONTROLLER_PORT_NONE = -1 };

/** @ghidraAddress USA: 0x80186000 */
extern OSContStatus g_adControllerStatus[MAXCONTROLLERS];

/** @ghidraAddress USA: 0x80186010 */
extern OSContPad g_adControllerPadState[MAXCONTROLLERS];

/** @ghidraAddress USA: 0x8004e224 */
s32 InitializeControllersAndFindConnectedPort(void);

#endif
