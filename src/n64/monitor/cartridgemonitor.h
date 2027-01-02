#ifndef XG1_N64_CARTRIDGEMONITOR_H
#define XG1_N64_CARTRIDGEMONITOR_H

/**
 * @file
 * Mailboxes, memory regions, exception vector templates, and saved state of the cartridge ROM
 * monitor.
 */

#include "common/libultra/include/ultratypes.h"

/** Host command mailbox in the cartridge's uncached PI window. */
#define CARTRIDGE_MONITOR_COMMAND_REGISTER ((volatile u32 *)0xb1fffff0UL)
/** Target response mailbox; zero completes or cancels a command. */
#define CARTRIDGE_MONITOR_RESPONSE_REGISTER ((volatile u32 *)0xb1fffffcUL)
/** Shared transfer window; the state query writes its packed response to the first word. */
#define CARTRIDGE_MONITOR_DATA_WINDOW ((volatile u32 *)0xb1fe0000UL)
/** Host-supplied target address. */
#define CARTRIDGE_MONITOR_ADDRESS_REGISTER ((volatile u32 *)0xb1fffff4UL)
/** Host-supplied byte count. */
#define CARTRIDGE_MONITOR_LENGTH_REGISTER ((volatile u32 *)0xb1fffff8UL)

/** Inclusive address limit before monitor-private high-address relocation. */
#define CARTRIDGE_MONITOR_DIRECT_ADDRESS_LIMIT 0xefffffffUL

/** One entry in the ROM monitor memory-access table. */
typedef struct {
    u32 endAddress;   /*!< Last address in this contiguous access region. */
    u32 capabilities; /*!< Allowed transfer directions and required copy mechanism. */
} CartridgeMonitorMemoryRegion;

/** ROM memory regions, ordered by inclusive end address; the final entry covers all addresses.
 * @ghidraAddress USA: 0x80097ab0
 */
extern const CartridgeMonitorMemoryRegion g_asCartridgeMonitorMemoryRegions[];

/** Instruction words copied from each monitor template into an exception vector. */
#define CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT 5

/** Five instruction words copied into the general exception vector.
 * @ghidraAddress USA: 0x80076188
 */
extern const u32
    g_awGeneralExceptionMonitorVectorTemplate[CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT];

/** Five instruction words copied into the TLB exception vector.
 * @ghidraAddress USA: 0x800761c0
 */
extern const u32
    g_awTlbExceptionMonitorVectorTemplate[CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT];

/** Original general exception vector words.
 * The monitor runs them in place, then resumes the vector.
 * @ghidraAddress USA: 0x8007619c
 */
extern u32 g_awOriginalGeneralExceptionVectorWords[CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT];

/** Original TLB exception vector words.
 * The monitor runs them in place, then resumes the vector.
 * @ghidraAddress USA: 0x800761d4
 */
extern u32 g_awOriginalTlbExceptionVectorWords[CARTRIDGE_MONITOR_VECTOR_TEMPLATE_WORD_COUNT];

/** Verified host commands and target handshake responses. */
enum {
    CARTRIDGE_MONITOR_COMMAND_IDLE = 0,        /*!< Wait for another host command. */
    CARTRIDGE_MONITOR_COMMAND_ACKNOWLEDGE = 1, /*!< Awaited after completion. */
    CARTRIDGE_MONITOR_COMMAND_CANCEL = 2,      /*!< Cancel the captured command. */
    CARTRIDGE_MONITOR_COMMAND_NOP = 0x10,      /*!< Complete without changing monitor state. */
    CARTRIDGE_MONITOR_COMMAND_RESUME = 0x11,   /*!< Return only when resume is permitted. */
    CARTRIDGE_MONITOR_COMMAND_DISABLE_INTERRUPTS = 0x12, /*!< Clear state and live IE. */
    CARTRIDGE_MONITOR_COMMAND_CLEAR_EXCEPTION = 0x13,    /*!< Clear code and resume permission. */
    CARTRIDGE_MONITOR_COMMAND_ALLOW_RESUME = 0x14,       /*!< Set resume permission to 0xff. */
    CARTRIDGE_MONITOR_COMMAND_PREVENT_RESUME = 0x15,     /*!< Clear resume permission. */
    CARTRIDGE_MONITOR_COMMAND_READ_EXCEPTION = 0x16,     /*!< Reply with both state bytes. */
    CARTRIDGE_MONITOR_COMMAND_READ_MEMORY = 0x17, /*!< Read host-window bytes into target memory. */
    CARTRIDGE_MONITOR_COMMAND_WRITE_MEMORY =
        0x18, /*!< Write target-memory bytes to the host window. */
    CARTRIDGE_MONITOR_COMMAND_INITIALIZE_TRANSFER = 0x19, /*!< Reinitialise transfer. */
    CARTRIDGE_MONITOR_RESPONSE_COMPLETE = 0, /*!< Completion or cancellation response. */
    CARTRIDGE_MONITOR_RESPONSE_COMMAND_ACCEPTED = 0x101, /*!< Receipt acknowledgement. */
    CARTRIDGE_MONITOR_IDLE_DELAY = 1000,                 /*!< Idle or cancel wait iterations. */
    CARTRIDGE_MONITOR_HANDSHAKE_DELAY = 500,             /*!< Mailbox-change wait iterations. */
    CARTRIDGE_MONITOR_RESUME_ENABLED = 0xff, /*!< Nonzero permission byte used by the host. */
    CARTRIDGE_MONITOR_INITIAL_EXCEPTION_CODE =
        1,                                     /*!< Initial exception state before host commands. */
    CARTRIDGE_MONITOR_RESUME_STATE_SHIFT = 24, /*!< Resume byte position in the state reply. */
    CARTRIDGE_MONITOR_EXCEPTION_STATE_SHIFT = 16,  /*!< Exception reply byte shift. */
    CARTRIDGE_MONITOR_TRANSFER_TARGET_TO_HOST = 1, /*!< Target bytes replace window bytes. */
    CARTRIDGE_MONITOR_TRANSFER_HOST_TO_TARGET = 2, /*!< Window bytes replace target bytes. */
    CARTRIDGE_MONITOR_REGION_PI_BYTES = 4, /*!< Both source and destination require PI byte I/O. */
    CARTRIDGE_MONITOR_REGION_WORD_STORES =
        8 /*!< Target destination requires aligned word stores. */
};

/** High word of the saved 64-bit CP0 status slot at context offset 0x178.
 * The interrupt-disable command clears bit zero here, preserving the immediately following low
 * word. Both declarations view the existing eight-byte slot written by the assembly context
 * saver. Preserve the original big-endian word selection; this is not the live CPU status.
 * @ghidraAddress USA: 0x8015eb60
 */
extern u32 g_dwCartridgeMonitorSavedStatusHighWord;
/** Low word of the same saved CP0 status slot, preserved by command processing.
 * The assembly context restore loads the full eight-byte slot and supplies its low word to CP0.
 * @ghidraAddress USA: 0x8015eb64
 */
extern u32 g_dwCartridgeMonitorSavedStatusLowWord;
/** Current monitor exception code; initialisation and exception return use one.
 * Exception entry stores its selected code and clears resume permission.
 * @ghidraAddress USA: 0x8015ed08
 */
extern u8 g_bCartridgeMonitorExceptionCode;
/** Nonzero permits a requested resume; commands set zero or 0xff.
 * @ghidraAddress USA: 0x8015ed0a
 */
extern u8 g_bCartridgeMonitorResumeEnabled;
/** Mask of exception codes that the monitor handles; installation clears the breakpoint and
 * coprocessor-unusable bits.
 * @ghidraAddress USA: 0x8015ed20
 */
extern u32 g_dwCartridgeMonitorExceptionFilter;

/** Install the monitor's exception vectors before enabling host communication.
 * Save the resident vector words, install both monitor stubs, flush the caches,
 * and enable the monitor's exception filter.
 * @pre The vector locations and saved-word buffers are writable.
 * @ghidraAddress USA: 0x800761f8
 */
void InstallCartridgeMonitorExceptionVectors(void);

/** Write back and invalidate every line of the monitor-visible data cache.
 * @ghidraAddress USA: 0x800762a4
 */
void WritebackInvalidateMonitorDataCache(void);

/** Invalidate every line of the monitor-visible instruction cache.
 * @ghidraAddress USA: 0x800762c0
 */
void InvalidateMonitorInstructionCache(void);

/** Initialise host mailboxes and monitor state with interrupts temporarily disabled.
 * @pre Cartridge registers and exception-vector storage are mapped and writable.
 * @ghidraAddress USA: 0x80075a20
 */
void InitializeCartridgeHostMonitor(void);

/** Service cartridge monitor commands until a resume request is permitted.
 * Poll idle commands with a delay. A direct cancellation clears the response and delays again.
 * Other commands receive COMMAND_ACCEPTED before waiting for the command mailbox to change.
 * Reread the mailbox separately to check cancellation, then dispatch the original captured ID.
 * Complete the response and wait while the mailbox equals ACKNOWLEDGE. A resume request lasts
 * only for its current iteration; a cleared permission byte requires another resume command.
 * Transfer reinitialisation clears the response both before and after its helper.
 * The interrupt-disable command clears exception state, masks bit zero of the saved status
 * high word, and clears SR_IE in the live CPU status through canonical SDK accessors.
 * @pre The monitor stack, shared context, PI helpers, and host mailboxes are initialised.
 * Host and transfer services eventually complete their handshakes. Caller runs with the monitor's
 * required exception/interrupt ownership. This routine does not restore CPU or cache state.
 * @ghidraAddress USA: 0x80075a8c
 */
void ProcessCartridgeMonitorCommands(void);

/** Transfer bytes between a host window and address ranges with verified access capabilities.
 * Read the target address and length from the adjacent command-mailbox words. Split copies at
 * memory-map boundaries and select PI byte access or RAM access for each range. Unreadable target
 * ranges produce zero host-window bytes; unsupported target writes are skipped.
 * @param direction One of the two CARTRIDGE_MONITOR_TRANSFER directions.
 * @pre Host parameters select valid mapped ranges and byte counts. PI and memory services are
 * available, destination storage is writable, and shared transfer state is exclusively managed.
 * @ghidraAddress USA: 0x80075704
 */
void TransferCartridgeMonitorMemory(s32 direction);

/** Initialise the cartridge transfer handshake and publish saved cartridge words.
 * Wait for a nonzero cartridge word at offset 0x10 and copy it to offset 0x50. Publish transfer
 * signatures, save eight words from the cartridge base, and read/write every word of the first
 * 1 MiB. Delay, write the eight saved words to cartridge offset 0x60, and publish completion
 * signatures. Writes use the cartridge mapping; the routine does not allocate a RAM image.
 * @pre Cartridge mapping, PI services, and host response are available. The monitor exclusively
 * manages the transfer windows and the host eventually supplies the initial marker.
 * @ghidraAddress USA: 0x800758b4
 */
void InitializeCartridgeTransferHandshake(void);

#endif
