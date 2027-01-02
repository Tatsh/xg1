#ifndef XG1_N64_PAKPORT_H
#define XG1_N64_PAKPORT_H

/**
 * @file
 * Per-port accessory types, rumble effect state, and file-manager requests.
 */

#include "n64/libultra/include/pfsidentify.h"
#include "n64/pak/pakverify.h"
#include "n64/pak/pakwrite.h"

/** Contiguous eighty-byte rumble state, with one four-port array per effect parameter. */
typedef struct {
    s32 motorRunning[CONTROLLER_PORT_COUNT];           /*!< Stored motor-on indications. */
    s32 needsInitialization[CONTROLLER_PORT_COUNT];    /*!< Accessory reidentification requests. */
    s32 framesRemaining[CONTROLLER_PORT_COUNT];        /*!< Effect updates remaining per port. */
    s32 randomActivationPeriod[CONTROLLER_PORT_COUNT]; /*!< One-in-N activation periods. */
    s32 decayFrameThreshold[CONTROLLER_PORT_COUNT];    /*!< Remaining-frame decay thresholds. */
} ControllerRumbleEffectState;

/** Existing rumble arrays viewed as their contiguous state region; no new storage is allocated.
 * @ghidraAddress USA: 0x8016eef8
 */
extern ControllerRumbleEffectState g_adControllerRumbleEffects;

/** Each accessory array has one entry per controller, indexed by port. */
typedef struct {
    s32 accessoryTypes[CONTROLLER_PORT_COUNT]; /*!< Accessory classification for each port. */
    ControllerRumbleEffectState effects;       /*!< Motor flags and current requests. */
} ControllerPortState;

/** Accessory types at 0x8016eee8 precede the rumble effects at 0x8016eef8.
 * @ghidraAddress USA: 0x8016eee8
 */
extern ControllerPortState g_sControllerPorts;

/** Accessory states and verified USA resource-seven dialog identifiers. */
enum {
    PAK_PORT_UNIDENTIFIED = 0, /*!< Accessory has not yet been classified. */
    PAK_PORT_MISSING = 1,      /*!< No Controller Pak is present. */
    PAK_PORT_ACCESS_ERROR = 3, /*!< Access or read/write verification failed. */
    PAK_PORT_CHANGED = 6, /*!< SDK reported a newly inserted Pak; identification must restart. */
    PAK_PORT_ACCESS_ERROR_TEXT = 20, /*!< Error accessing the selected Controller Pak. */
    PAK_PORT_OTHER_DEVICE_TEXT = 21, /*!< Request insertion of a Controller Pak instead. */
    PAK_PORT_ABNORMAL_TEXT = 22,     /*!< Abnormality in the selected Controller Pak. */
    PAK_PORT_INSERTED_TEXT = 23,     /*!< A newly inserted Controller Pak will be used. */
    PAK_PORT_MISSING_TEXT = 28,      /*!< No Controller Pak was found. */
    PAK_PORT_REPAIR_TEXT = 35,       /*!< ATTEMPT REPAIR button. */
    PAK_PORT_RETRY_TEXT = 36,        /*!< RETRY button. */
    PAK_PORT_CANCEL_TEXT = 11,       /*!< CANCEL button. */
    PAK_PORT_IGNORE_TEXT = 118,      /*!< IGNORE button. */
    PAK_PORT_RETRY_RESPONSE = 0,     /*!< First dialog button requests another identification. */
    PAK_PORT_REPAIR_RESPONSE = 1     /*!< Second button attempts identity repair before retrying. */
};

/** Per-port Start-button requests to open the file manager after identification.
 * The frontend captures controller button bit twelve; any identification retry clears all four.
 * @ghidraAddress USA: 0x800961a0
 */
extern u8 g_abPakFileManagerRequests[CONTROLLER_PORT_COUNT];

#endif
