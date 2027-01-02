#ifndef XG1_CONTROLLER_H
#define XG1_CONTROLLER_H

/**
 * @file
 * Controller status and pad records and controller initialisation at startup.
 */

#include "io.h"

/** Controller initialisation message and result values. */
enum {
    CONTROLLER_SI_COMPLETION_MESSAGE = 1, /*!< Message posted for the SI event during init. */
    CONTROLLER_PORT_NONE = -1             /*!< Result when no controller responds on any port. */
};

/** Status of each controller port, filled by osContInit.
 * @ghidraAddress USA: 0x80186000
 */
extern OSContStatus g_adControllerStatus[MAXCONTROLLERS];

/** Latest pad reading of each controller port, filled by osContGetReadData.
 * @ghidraAddress USA: 0x80186010
 */
extern OSContPad g_adControllerPadState[MAXCONTROLLERS];

/** Initialise the controllers and return the first port with a responding controller.
 * The pad records of the ports checked before the returned port are cleared.
 * @return The lowest port whose controller is present and responds, or CONTROLLER_PORT_NONE.
 * @ghidraAddress USA: 0x8004e224
 */
s32 InitializeControllersAndFindConnectedPort(void);

#endif
