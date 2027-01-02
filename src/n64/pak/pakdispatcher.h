#ifndef XG1_N64_PAKDISPATCHER_H
#define XG1_N64_PAKDISPATCHER_H

/**
 * @file
 * Controller Pak request records, the request stack, and the operations that service them.
 */

#include "n64/input/rumbleupdate.h"
#include "n64/pak/controllerpak.h"
#include "n64/pak/pakdelete.h"
#include "n64/pak/pakread.h"
#include "n64/pak/pakscan.h"

/** Request stack dimensions and minimum frontend input settling interval. */
enum {
    PAK_OPERATION_STACK_CAPACITY = 6,       /*!< Records before the stack index. */
    PAK_OPERATION_INPUT_SETTLE_UPDATES = 9, /*!< Minimum unsigned frontend update count. */
    PAK_OPERATION_FIRST_IO = 1,             /*!< First request handled by the I/O dispatcher. */
    PAK_OPERATION_IO_LIMIT = 8              /*!< Exclusive bound of I/O request codes. */
};

/** Request codes; frontend callbacks service dialog and file-manager requests. */
typedef enum {
    PAK_OPERATION_SCAN = 1,         /*!< Identify controller accessories. */
    PAK_OPERATION_POLL = 2,         /*!< Refresh accessory status. */
    PAK_OPERATION_LIST = 3,         /*!< Read a port's directory. */
    PAK_OPERATION_DELETE = 4,       /*!< Delete a file with optional confirmation. */
    PAK_OPERATION_CAPACITY = 5,     /*!< Check save capacity. */
    PAK_OPERATION_LOAD = 6,         /*!< Read and deserialize a checksummed save. */
    PAK_OPERATION_WRITE = 7,        /*!< Serialize and write a checksummed save. */
    PAK_OPERATION_DIALOG = 10,      /*!< Display a nested localized dialog. */
    PAK_OPERATION_FILE_MANAGER = 11 /*!< Display the nested file manager. */
} ControllerPakOperationKind;

/** Offset-eight argument interpreted according to the request code. */
typedef union {
    s32 fileIndex;    /*!< Compacted display-row index for deletion. */
    u32 payloadBytes; /*!< Payload size before page rounding and checksum overhead. */
    u32 textId;       /*!< Localized dialog body identifier. */
} ControllerPakOperationArgument;

/** Offset-twelve argument shared by deletion and dialog button configuration. */
typedef union {
    s32 confirmDeletion; /*!< Nonzero requests deletion confirmation. */
    u32 buttonTextId;    /*!< First dialog button text identifier. */
} ControllerPakOperationPrompt;

/** Offset-twenty-eight payload callback or dialog substitution argument. */
typedef union {
    ControllerPakLoadPayload load; /*!< Nonzero accepts payload bytes preceding the checksum. */
    void (*save)(
        void *payload); /*!< Populate writable payload; caller ignores the return register. */
    const u16 *text;    /*!< Second substitution after the generated port-number string. */
} ControllerPakOperationCallback;

/**
 * Full forty-four-byte record with unfinished words at offsets 24 and 36.
 * Producer and dialog-reader searches do not classify these words as fields or padding.
 */
typedef struct {
    s32 operation; /*!< Request code or frontend-managed state. */
    s32 port;      /*!< Zero-based controller port, formatted as port plus one in dialogs. */
    ControllerPakOperationArgument argument; /*!< File index, payload size, or body text. */
    ControllerPakOperationPrompt prompt;     /*!< Confirmation flag or first button text. */
    u32 secondButtonTextId;                  /*!< Second button text identifier. */
    u32 thirdButtonTextId;                   /*!< Third button text identifier. */
    u8 unrecoveredBeforeCallback[4]; /*!< Unclassified word at offset 24, not proven padding. */
    ControllerPakOperationCallback callback; /*!< Payload callback or dialog string. */
    const u16 *thirdTextArgument;            /*!< Third substitution string. */
    u8 unrecoveredBeforeResult[4]; /*!< Unclassified word at offset 36, not proven padding. */
    s32 dialogResult; /*!< Selected response, initially minus one for nested dialogs. */
} ControllerPakOperation;

/** Full request-stack region ending at the accessory PFS records. */
typedef struct {
    ControllerPakOperation requests[PAK_OPERATION_STACK_CAPACITY]; /*!< Nested requests. */
    s32 stackIndex; /*!< Current record or minus one when idle; producers push and helpers pop. */
    s32 foundThisScan;      /*!< A usable Pak was identified during the latest scan. */
    s32 operationSucceeded; /*!< Result supplied to the session callback. */
    s32 sessionComplete;    /*!< UI completion prevents further I/O dispatch. */
    void (*completion)(void *context, s32 succeeded); /*!< Optional session completion callback. */
    void *previousFocus; /*!< Frontend descriptor restored when the operation layer closes. */
} ControllerPakOperationState;

/** Shared request stack and session fields. @ghidraAddress USA: 0x8016ec28 */
extern ControllerPakOperationState g_adControllerPakOperationState;
/** Request stack and session state. @ghidraAddress USA: 0x8016ec28 */
extern ControllerPakOperation g_adControllerPakOperations[PAK_OPERATION_STACK_CAPACITY];
/** Current request stack index, or minus one when idle. @ghidraAddress USA: 0x8016ed30 */
extern s32 g_nPakOperationRequestStackIndex;
/** Completed frontend session prevents further dispatch. @ghidraAddress USA: 0x8016ed3c */
extern s32 g_nControllerPakSessionComplete;
/** Nonzero starts below all existing requests; cleared on entry.
 * @ghidraAddress USA: 0x800975b0
 */
extern s32 g_nControllerPakRestartOperationScan;
/** Frontend update count tested as unsigned before I/O.
 * @ghidraAddress USA: 0x800961a4
 */
extern s32 g_nFrontendInputUpdateCount;
/** Four controller records with thirty-six-byte stride.
 * @ghidraAddress USA: 0x8016a470
 */
extern MenuControllerInput g_adFrontendControllerInputs[CONTROLLER_PORT_COUNT];

/**
 * Dispatch nested requests while transferring SI ownership between scheduler and pak work.
 * Snapshot the current stack index unless restart requests a lower bound of minus one.
 * Wait for an eligible I/O request and settled frontend input. A request below the snapshot
 * also waits while the supplied screen exists. Notification waits publish the worker flags.
 * Release the bus request, wait for the scheduler yield indication to clear, then redirect
 * SI completion to the pak queue. Return when the stack arrives at the entry bound; otherwise
 * dispatch a valid I/O request unless the session has completed. Helpers may push nested
 * dialogs or pop requests. Restore the previous SI queue at the start of each iteration;
 * return still has the pak queue installed, matching the original scheduler protocol.
 * @param screen Frontend screen descriptor, or the worker's minus-one pointer sentinel.
 * @pre Live stack indices address the six request records. Message queues and scheduler
 * notifications are initialized. Other threads eventually supply requests and release
 * the bus. Operation-specific ports, files, buffers, and callbacks are valid.
 * @ghidraAddress USA: 0x80070b48
 */
void ProcessControllerPakOperations(void *screen);

/** Controller status changes and identification mode for a polling request. */
enum {
    PAK_POLL_PORT_PRESENT_BIT = 1, /*!< Bit selected after shifting the port-presence mask. */
    PAK_POLL_STATUS_CHANGED = 2,   /*!< Query-status bit requiring accessory identification. */
    PAK_POLL_WARN_ON_FAILURE = 1   /*!< Show the helper's storage failure warning. */
};

/** Refresh all four controller statuses and complete the current Pak request.
 * Write back and invalidate the shared status array around the SI query. Query the
 * accessory-presence mask, then reidentify plugged, connected ports whose status
 * changed or whose stored accessory type is below ready. A failed presence query
 * skips identification but still pops one operation from the request stack.
 * @param inputs Four frontend controller records with thirty-six-byte stride.
 * @pre The serial queue and controller statuses are initialised; callers have exclusive use of the
 * SI bus.
 * @ghidraAddress USA: 0x800721c0
 */
void PollControllerPakPortStatus(MenuControllerInput *inputs);
/** Read and compact the selected port's directory into the shared display rows.
 * Clear only row presence flags on each restart. Identify storage when necessary,
 * then query free capacity and inspect all sixteen directory slots. Empty SDK slots
 * are skipped. Successful records replace the next compacted row, including its
 * original directory index and save-identity comparison. Save identity requires
 * matching company, game, first extension byte zero, and all sixteen game-name bytes.
 * A changed Pak requests identification and restarts only if storage becomes ready.
 * Other errors offer retry or cancel. Cancellation marks an access error and clears
 * the operation result; already published rows remain. Always pop one request on exit.
 * @param inputs Four controller input records forwarded to identification.
 * @param port Valid zero-based controller port.
 * @pre SDK handles, row storage, shared request stack, and nested dialogs are initialised.
 * Callbacks may modify shared state. The routine rereads it after each nested operation.
 * @ghidraAddress USA: 0x800722f0
 */
void ListControllerPakFiles(MenuControllerInput *inputs, s32 port);
/** Check unrounded save capacity, allowing replacement of an existing save.
 * Identify storage when needed, then query free bytes and used directory entries. Recovery
 * can restart both queries. Successful save lookup and state retrieval add the old file size
 * to free capacity and subtract one used slot; lookup and state errors are ignored here.
 * Compare the wrapping byte sum and requested size as signed 32-bit values. A shortage or
 * sixteen occupied slots opens CHANGE PAK, DELETE NOTES, and IGNORE choices. CHANGE PAK
 * retries directly; DELETE NOTES runs the file manager and retries; IGNORE rejects the port
 * and clears success. Other responses return without an additional success change.
 * Always decrement the shared request-stack index once on return.
 * @param inputs Four frontend controller records.
 * @param port Valid zero-based controller port.
 * @param payloadBytes Requested byte count, compared as signed 32 bits without page rounding
 * or checksum overhead, and forwarded unchanged to file management.
 * @pre SDK handles, shared I/O state, and nested frontend services are valid. Recovery
 * eventually stops retrying. SDK count outputs are defined whenever recovery permits their
 * use; the original does not initialise them before osPfsNumFiles.
 * @ghidraAddress USA: 0x80072a20
 */
void EnsureControllerPakSaveCapacity(MenuControllerInput *inputs, s32 port, u32 payloadBytes);
/**
 * Serialize once, append a checksum, and write a page-rounded Controller Pak file.
 * Fill the entire allocation before serialization; checksum every byte before its trailing
 * word, including unwritten payload space and page rounding. Retry initialization, file lookup,
 * sizing, allocation, and writing without reserializing. Reacquire the movable buffer before
 * each write. On failure run the localized unable-to-save dialog. Always free the temporary
 * handle and pop the operation request on return. Shared success state records the result.
 * @param inputs Four frontend controller records.
 * @param port Valid zero-based controller port.
 * @param payloadBytes Size before page rounding and checksum overhead.
 * @param save Valid callback writing at most the rounded file size minus four bytes.
 * @pre Rounded size is positive, fits the signed SDK byte count, and fits the movable heap.
 * Allocation succeeds; the ROM does not check failure. Serialization preserves the saved
 * buffer pointers. Pak state, nested request capacity, input, and UI services are valid.
 * Recovery eventually stops retrying. A failed write can produce a partially updated Pak file.
 * @ghidraAddress USA: 0x80073004
 */
void WriteChecksummedControllerPakSave(MenuControllerInput *inputs,
                                       s32 port,
                                       u32 payloadBytes,
                                       void (*save)(void *payload));

#endif
