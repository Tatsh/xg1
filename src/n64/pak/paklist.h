#ifndef XG1_N64_PAKLIST_H
#define XG1_N64_PAKLIST_H

/**
 * @file
 * Contiguous view of the Controller Pak directory runtime at the operation-array address.
 */

#include "n64/pak/pakfilerow.h"
#include "n64/pak/pakport.h"

/** Contiguous shared directory runtime, including existing request and SDK state.
 * Request fields retain their documented unresolved ranges. This is an alias of
 * existing storage, not an allocation or array-stride type.
 */
typedef struct {
    ControllerPakOperationState operations;    /*!< Request stack and session results. */
    OSPfs ports[CONTROLLER_PORT_COUNT];        /*!< SDK handles for the four controller ports. */
    s32 accessoryTypes[CONTROLLER_PORT_COUNT]; /*!< Current accessory classifications. */
    ControllerRumbleEffectState rumble;        /*!< Five shared four-port effect arrays. */
    ControllerPakFileRow rows[PAK_FILE_ROW_COUNT]; /*!< Compacted display rows. */
    s32 freeBytes; /*!< Available byte capacity; failed SDK queries may preserve its old value. */
} ControllerPakDirectoryRuntime;

/** Directory runtime alias of the existing operation-array address.
 * @ghidraAddress USA: 0x8016ec28
 */
extern ControllerPakDirectoryRuntime g_adControllerPakDirectoryRuntime;

#endif
