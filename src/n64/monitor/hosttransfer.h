#ifndef XG1_N64_HOSTTRANSFER_H
#define XG1_N64_HOSTTRANSFER_H

/**
 * @file
 * Host file requests and byte-stream transfers through the cartridge monitor mailbox.
 */

#include "ultratypes.h"

/** Submit a host file request through the cartridge monitor mailbox and wait for completion.
 * Write the three argument registers before the command. Poll after 1,000 delay iterations;
 * nonzero monitor status enters the debugger, and zero command state ends the wait.
 * @param command Host request code written to the command register.
 * @param argument1 First request argument word.
 * @param argument2 Second request argument word.
 * @param argument3 Third request argument word.
 * @return Host result word after the command register clears.
 * @pre Cartridge monitor register access is available.
 * @ghidraAddress USA: 0x80075cdc
 */
u32 SubmitCartridgeMonitorHostRequest(u32 command, s32 argument1, u32 argument2, u32 argument3);

/** Submit the first host-transfer request while preserving interrupt state.
 * The request opcode is 0x101; its host-side operation has not been identified.
 * @return Host result after restoring the previous interrupt state.
 * @pre Cartridge monitor register access is available.
 * @ghidraAddress USA: 0x80075db4
 */
u32 SendHostCommand101(void);

/** Submit monitor command 0x707 while interrupts are disabled.
 * @param argument1 First monitor request argument, forwarded unchanged.
 * @param argument2 Second monitor request argument, forwarded unchanged.
 * @param argument3 Third monitor request argument, forwarded unchanged.
 * @return Monitor result after restoring the previous interrupt state.
 * @pre Cartridge monitor register access is available.
 * @ghidraAddress USA: 0x80076114
 */
u32 SendHostCommand707(s32 argument1, u32 argument2, u32 argument3);

/** Count a terminated byte string including its terminator.
 * @param string Readable terminated byte string.
 * @return Number of bytes transferred when copying the full string.
 * @ghidraAddress USA: 0x80075d94
 */
u32 GetStringSizeIncludingTerminator(const char *string);

/** Open a named file through the cartridge monitor host request service.
 * @param name Readable terminated filename copied to the monitor transfer window.
 * @param mode Host-defined open mode forwarded unchanged; screenshot export passes zero.
 * @return Host result with its upper halfword set to ones when result bit fifteen is set.
 * Callers use the result as a file handle.
 * @pre Monitor service is initialised and filename fits its transfer window. Interrupt state
 * is restored after submitting the request.
 * @ghidraAddress USA: 0x80075e00
 */
s32 OpenHostTransferFile(const char *name, s32 mode);

/** Submit the monitor's second filename request with caller flags.
 * The ROM has no identified caller, so the request's file operation is unresolved.
 * @param name Readable terminated filename copied to the monitor transfer window.
 * @param flags Request argument forwarded unchanged.
 * @return Host result with the upper halfword set when result bit fifteen is set.
 * @pre Monitor service is available and the filename fits its transfer window.
 * @ghidraAddress USA: 0x80075e90
 */
s32 SendHostFilenameRequest(const char *name, s32 flags);

/** Close a host file through the cartridge monitor while preserving interrupt state.
 * @param file Host file handle forwarded to the close request.
 * @return Host result with its upper halfword set to ones when result bit fifteen is set.
 * @pre Monitor service is available.
 * @ghidraAddress USA: 0x80075f20
 */
s32 CloseHostTransferFile(s32 file);

/** Transfer a byte stream to a monitor host file in chunks of at most 32 KiB.
 * A zero host reply ends transfer; positive partial writes advance the buffer and remaining
 * length. Interrupt state is restored after the transfer loop.
 * @param file Host file handle forwarded to each write request.
 * @param data Readable source bytes for the requested size.
 * @param size Unsigned byte count, possibly zero.
 * @return Total bytes acknowledged before completion or a zero reply.
 * @pre Monitor service is available and host acknowledgements do not exceed the requested chunk.
 * @ghidraAddress USA: 0x8007604c
 */
u32 WriteCartridgeMonitorStream(s32 file, const void *data, u32 size);

/** Read a monitor host file into RAM in chunks of at most 32 KiB.
 * A zero reply ends transfer; positive partial reads advance the destination and remaining
 * length. Interrupt state is restored after the transfer loop.
 * @param file Host file handle forwarded to each read request.
 * @param data Writable destination bytes for the requested size.
 * @param size Unsigned byte count, possibly zero.
 * @return Total bytes received before completion or a zero reply.
 * @pre Monitor service is available and host replies do not exceed the requested chunk.
 * @ghidraAddress USA: 0x80075f88
 */
u32 ReadCartridgeMonitorStream(s32 file, void *data, u32 size);

#endif
