#ifndef XG1_N64_CARTRIDGEMONITOR_H
#define XG1_N64_CARTRIDGEMONITOR_H

#include "common/libultra/include/ultratypes.h"

/** Host command mailbox in the cartridge's uncached PI window. */
#define CARTRIDGE_MONITOR_COMMAND_REGISTER ((volatile u32 *)0xb1fffff0UL)
/** Target response mailbox; zero completes or cancels a command. */
#define CARTRIDGE_MONITOR_RESPONSE_REGISTER ((volatile u32 *)0xb1fffffcUL)
/** Shared transfer window; the state query writes its packed response to the first word. */
#define CARTRIDGE_MONITOR_DATA_WINDOW ((volatile u32 *)0xb1fe0000UL)

/** Verified host commands and target handshake responses. */
enum {
    CARTRIDGE_MONITOR_COMMAND_IDLE = 0,        /*!< Wait for another host command. */
    CARTRIDGE_MONITOR_COMMAND_ACKNOWLEDGE = 1, /*!< Awaited after completion. */
    CARTRIDGE_MONITOR_COMMAND_CANCEL = 2,      /*!< Cancel the captured command. */
    CARTRIDGE_MONITOR_COMMAND_NOP = 0x10,      /*!< Complete without changing monitor state. */
    CARTRIDGE_MONITOR_COMMAND_RESUME = 0x11,   /*!< Return only when resume is permitted. */
    CARTRIDGE_MONITOR_COMMAND_DISABLE_INTERRUPTS = 0x12,  /*!< Clear state and live IE. */
    CARTRIDGE_MONITOR_COMMAND_CLEAR_EXCEPTION = 0x13,     /*!< Clear code and resume permission. */
    CARTRIDGE_MONITOR_COMMAND_ALLOW_RESUME = 0x14,        /*!< Set resume permission to 0xff. */
    CARTRIDGE_MONITOR_COMMAND_PREVENT_RESUME = 0x15,      /*!< Clear resume permission. */
    CARTRIDGE_MONITOR_COMMAND_READ_EXCEPTION = 0x16,      /*!< Reply with both state bytes. */
    CARTRIDGE_MONITOR_COMMAND_READ_MEMORY = 0x17,         /*!< Target memory to host window. */
    CARTRIDGE_MONITOR_COMMAND_WRITE_MEMORY = 0x18,        /*!< Host window to target memory. */
    CARTRIDGE_MONITOR_COMMAND_INITIALIZE_TRANSFER = 0x19, /*!< Reinitialise transfer. */
    CARTRIDGE_MONITOR_RESPONSE_COMPLETE = 0, /*!< Completion or cancellation response. */
    CARTRIDGE_MONITOR_RESPONSE_COMMAND_ACCEPTED = 0x101, /*!< Receipt acknowledgement. */
    CARTRIDGE_MONITOR_IDLE_DELAY = 1000,                 /*!< Idle or cancel wait iterations. */
    CARTRIDGE_MONITOR_HANDSHAKE_DELAY = 500,             /*!< Mailbox-change wait iterations. */
    CARTRIDGE_MONITOR_RESUME_ENABLED = 0xff,      /*!< Nonzero permission byte used by the host. */
    CARTRIDGE_MONITOR_RESUME_STATE_SHIFT = 24,    /*!< Resume byte position in the state reply. */
    CARTRIDGE_MONITOR_EXCEPTION_STATE_SHIFT = 16, /*!< Exception reply byte shift. */
    CARTRIDGE_MONITOR_TRANSFER_WRITE = 1, /*!< Transfer-window bytes replace target memory. */
    CARTRIDGE_MONITOR_TRANSFER_READ = 2   /*!< Target memory replaces transfer-window bytes. */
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
 * ranges produce zero window bytes for reads; unsupported writes are skipped.
 * @param direction CARTRIDGE_MONITOR_TRANSFER_READ or CARTRIDGE_MONITOR_TRANSFER_WRITE.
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
