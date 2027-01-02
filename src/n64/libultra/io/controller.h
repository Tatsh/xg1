#ifndef XG1_N64_LIBULTRA_IO_CONTROLLER_H
#define XG1_N64_LIBULTRA_IO_CONTROLLER_H

/**
 * @file
 * Controller-interface initialisation constants and globals, including the EEPROM timer queue.
 */

#include "n64/libultra/include/initialize.h"

/** Controller power-up delay and time conversion units. */
enum {
    CONT_POWER_UP_USEC = 500000,   /*!< Minimum microseconds since power-up before probing. */
    CONT_USEC_PER_SECOND = 1000000 /*!< Microseconds in one second. */
};

/** Nonzero after controller initialisation begins; failures do not clear the latch.
 * @ghidraAddress USA: 0x8009b6d8
 */
extern s32 g_nControllerInterfaceInitialized;
/** Single-message EEPROM timer queue created during first controller initialisation.
 * @ghidraAddress USA: 0x80160930
 */
extern OSMesgQueue g_adOsEepromTimerQueue;
/** Backing message slot for the EEPROM timer queue.
 * @ghidraAddress USA: 0x80160948
 */
extern OSMesg g_pOsEepromTimerMessage;

#endif
