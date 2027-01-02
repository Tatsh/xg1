#ifndef XG1_N64_PAKWRITE_H
#define XG1_N64_PAKWRITE_H

/**
 * @file
 * Save-file framing, shared Controller Pak I/O state, port initialisation, and error dialogs.
 */

#include "n64/libultra/include/pfsallocatefile.h"
#include "n64/libultra/include/pfsfilestate.h"
#include "n64/libultra/include/pfsreadwritefile.h"
#include "n64/pak/nestedpakdialog.h"
#include "n64/pak/pakdispatcher.h"

/** Save-file framing and the localized failure dialog. */
enum {
    PAK_SAVE_PAGE_BYTES = 256,   /*!< File allocation quantum in bytes. */
    PAK_SAVE_CHECKSUM_BYTES = 4, /*!< Trailing word excluded from its own checksum. */
    PAK_SAVE_WARNING_TEXT = 40,  /*!< Unable-to-save warning, verified in USA string resource 7. */
    PAK_RECOVERY_REQUIRE_STORAGE =
        2 /*!< Prompt for storage if the identified accessory is rumble. */
};

/** Localized capacity dialog identifiers and their response indices. */
enum {
    PAK_CAPACITY_DIRECTORY_SLOTS = 16,      /*!< Maximum Controller Pak directory entries. */
    PAK_CAPACITY_DIRECTORY_FULL_TEXT = 30,  /*!< Directory has no unused entry. */
    PAK_CAPACITY_BYTES_FULL_TEXT = 32,      /*!< Storage has insufficient free bytes. */
    PAK_CAPACITY_CHANGE_PAK_TEXT = 15,      /*!< CHANGE PAK choice. */
    PAK_CAPACITY_DELETE_NOTES_TEXT = 27,    /*!< DELETE NOTES choice. */
    PAK_CAPACITY_IGNORE_TEXT = 118,         /*!< IGNORE choice. */
    PAK_CAPACITY_CHANGE_PAK_RESPONSE = 0,   /*!< Retry with another Pak. */
    PAK_CAPACITY_DELETE_NOTES_RESPONSE = 1, /*!< Open file management and retry. */
    PAK_CAPACITY_IGNORE_RESPONSE = 2        /*!< Reject this Pak for saving. */
};

/** Word pattern written across the rounded file buffer before serialization. */
#define PAK_SAVE_FILL_PATTERN 0xdeadbeefU

/**
 * Contiguous I/O view from the operation result through the four SDK handles.
 * This is a view into existing runtime state, not an allocation or array-stride type.
 */
typedef struct {
    s32 operationSucceeded; /*!< Shared result; recovery may clear it. */
    s32 sessionComplete;    /*!< Frontend completion prevents further I/O dispatch. */
    void (*completion)(void *context, s32 succeeded); /*!< Optional session completion callback. */
    void *previousFocus; /*!< Frontend descriptor restored when the operation layer closes. */
    OSPfs ports[CONTROLLER_PORT_COUNT]; /*!< Four complete SDK handles beginning at offset 16. */
} ControllerPakIoPrefix;

/** Shared I/O state beginning at the operation result. @ghidraAddress USA: 0x8016ed38 */
extern ControllerPakIoPrefix g_adControllerPakIoState;
/** Company code used for save-file identity. @ghidraAddress USA: 0x80097578 */
extern u16 g_wPakSaveCompanyCode;
/** Game code used for save-file identity. @ghidraAddress USA: 0x8009757c */
extern u32 g_dwPakSaveGameCode;
/** Four encoded extension bytes used for save-file identity. @ghidraAddress USA: 0x80097580 */
extern u8 g_adPakSaveExtensionName[4];
/** Sixteen encoded name bytes used for save-file identity. @ghidraAddress USA: 0x80097584 */
extern u8 g_adPakSaveGameName[16];

/**
 * Identify a port and recover from accessory errors through nested dialogs.
 * Clear its five rumble parameters once on entry. Every retry clears all four captured
 * file-manager requests. Successful storage verification publishes the ready state and
 * found-this-scan flag; a new-Pak notice is suppressed if an earlier port already has storage.
 * Missing, changed, other-device, and fatal-identity errors select distinct recovery paths.
 * For fatal-identity errors, probe for a Rumble Pak before offering repair. Ignore the repair
 * result and identify again after a repair request. Nested frontend mutations remain visible.
 * @param inputs Frontend input records supplied by the dispatcher; unused by this helper.
 * @param port Valid zero-based controller port.
 * @param recoveryMode PAK_RECOVERY_REQUIRE_STORAGE for save operations, with their caller-provided
 * failure warning and a retry/cancel dialog when a Rumble Pak is identified.
 * Other values suppress that Rumble Pak prompt and enable the helper's failure warning.
 * @pre Port state, SI queue, nested request capacity, and frontend services are initialised.
 * @ghidraAddress USA: 0x80071c18
 */
void InitializeControllerPakPortWithRecovery(MenuControllerInput *inputs,
                                             s32 port,
                                             s32 recoveryMode);
/**
 * Translate a Pak status into retry, repair, file management, or cancellation.
 * Cancellation updates shared operation and accessory status.
 * @param error SDK return status, including zero on success.
 * @param port Valid zero-based controller port.
 * @param requiredBytes Rounded file size used by recovery file management, or
 * PAK_LOAD_NO_SIZE_HINT when a load has not supplied a required-capacity hint.
 * @return Nonzero requests restarting the operation; zero continues with the shared result.
 * @ghidraAddress USA: 0x80072884
 */
s32 HandleControllerPakOperationError(s32 error, s32 port, s32 requiredBytes);
#endif
