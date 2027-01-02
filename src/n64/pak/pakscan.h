#ifndef XG1_N64_PAKSCAN_H
#define XG1_N64_PAKSCAN_H

/**
 * @file
 * Scan of the controller ports for connected accessories.
 */

#include "n64/frontend/menu.h"

/** Accessory-scan modes and verified USA string-resource-seven identifiers. */
enum {
    PAK_SCAN_CONTROLLER_DISCONNECTED_TEXT = 29, /*!< Selected controller is not connected. */
    PAK_SCAN_NO_STORAGE_TEXT = 31,   /*!< Saving is unavailable without a Controller Pak. */
    PAK_SCAN_IDENTIFY_ACCESSORY = 0, /*!< Permit either storage or rumble accessories. */
    PAK_SCAN_NO_CAPACITY_HINT = -1   /*!< Open file management without a size requirement. */
};

/** Identify connected accessories, optionally open file management, and complete a scan request.
 * Clear the found flag on entry. A nonzero selected-controller index opens the disconnected
 * controller dialog; its result is ignored. Clear accessory classifications and all five rumble
 * arrays once before detection. Identify each plugged accessory whose controller record is
 * connected. Open file management only for ready storage with a captured Start-button request.
 * Accept ready storage or storage rejected for save capacity. If neither exists, offer RETRY
 * or IGNORE. RETRY clears all four file-manager requests and repeats detection without another
 * global reset. Detection failure marks every port missing and clears operation success.
 * Decrement the current shared request-stack index exactly once on exit. Other callback changes
 * remain visible, including port classifications, input records, requests, and stack index.
 * @param inputs Four readable frontend controller records, each with a thirty-six-byte stride.
 * @pre Shared accessory, request, and rumble state and SI queue are initialised. Nested dialogs
 * and file management have request capacity and eventually return. Caller serialises Pak I/O.
 * @ghidraAddress USA: 0x80071f68
 */
void ScanControllerPakPorts(MenuControllerInput *inputs);

#endif
