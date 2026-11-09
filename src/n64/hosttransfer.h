#ifndef XG1_N64_HOSTTRANSFER_H
#define XG1_N64_HOSTTRANSFER_H

#include "ultratypes.h"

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

#endif
