#ifndef XG1_MFS_H
#define XG1_MFS_H

/**
 * @file
 * Interrupt control, busy waiting, and byte and word access to PI-mapped memory for the cartridge
 * monitor.
 */

#include "ultratypes.h"

/** Preserve and disable the interrupt state for a cartridge monitor request.
 * @return Previous interrupt enable state.
 * @ghidraAddress USA: 0x800750d0
 */
u32 __osDisableInt_800750D0(void);

/** Restore the interrupt state saved by the monitor's disable routine.
 * @param state Previous interrupt enable state.
 * @ghidraAddress USA: 0x80075108
 */
void __osRestoreInt_80075108(u32 state);

/** Iteration counter of BusyWaitIterations.
 * @ghidraAddress USA: 0x8015e9e0
 */
extern volatile s32 g_nSpinDelayCounter;

/** Delay by incrementing g_nSpinDelayCounter from zero until it arrives at a count.
 * @param count Number of increments; nonpositive values return after clearing the counter.
 * @ghidraAddress USA: 0x800751ac
 */
void BusyWaitIterations(s32 count);

/** Wait until PI_STATUS_REG reports neither DMA nor I/O busy, then write a PI-mapped word.
 * @param reg Word-aligned PI-mapped address.
 * @param value Word to write.
 * @ghidraAddress USA: 0x80075138
 */
void WriteMfsCmdReg(volatile u32 *reg, u32 value);

/** Wait until PI_STATUS_REG reports neither DMA nor I/O busy, then read a PI-mapped word.
 * @param reg Word-aligned PI-mapped address.
 * @return The word read from the address.
 * @ghidraAddress USA: 0x80075170
 */
u32 ReadMfsCmdReg(volatile u32 *reg);

/** Read one byte of PI-mapped memory through a read of its aligned word.
 * @param address PI-mapped byte address.
 * @return The byte at the address in big-endian order, zero-extended.
 * @ghidraAddress USA: 0x800751f4
 */
u32 ReadPiMappedByte(volatile u8 *address);

/** Replace one byte of PI-mapped memory with a read-modify-write of its aligned word.
 * @param address PI-mapped byte address.
 * @param value Byte to store in big-endian position.
 * @ghidraAddress USA: 0x80075460
 */
void WritePiMappedByte(volatile u8 *address, u8 value);

/** Copy bytes between PI-mapped ranges one byte at a time in increasing address order.
 * @param destination PI-mapped destination range.
 * @param source PI-mapped source range.
 * @param count Number of bytes to copy.
 * @ghidraAddress USA: 0x80075690
 */
void CopyBetweenPiMappedByteRanges(volatile u8 *destination, volatile u8 *source, u32 count);

/** Copy PI-mapped bytes into RAM with byte stores.
 * Peel source bytes until the PI address is word-aligned, copy whole words as four big-endian
 * bytes, and finish any trailing bytes.
 * @param source Readable PI-mapped address range.
 * @param destination Writable RAM range of count bytes.
 * @param count Number of bytes to copy.
 * @ghidraAddress USA: 0x80075234
 */
void CopyPiMappedBytesToRam(volatile u8 *source, u8 *destination, u32 count);

/** Copy PI-mapped source bytes into a target through aligned RAM word stores.
 * Peel source bytes until the PI address is word-aligned, copy whole words as
 * four big-endian bytes, and finish any trailing bytes. Every destination write
 * uses an aligned word read-modify-write, so neighbouring bytes retain their values.
 * @param source Readable PI-mapped address range.
 * @param destination Writable RAM address range, including surrounding aligned words.
 * @param count Number of bytes to copy; zero leaves both ranges untouched.
 * @pre Ranges cover count bytes; destination writes can safely access the containing
 * aligned words. Source and destination do not overlap.
 * @ghidraAddress USA: 0x8007534c
 */
void CopyPiMappedBytesUsingWordStores(volatile u8 *source, u8 *destination, u32 count);

/** Copy RAM bytes into PI-mapped memory.
 * Write single bytes until the PI address is word-aligned, write whole words assembled from
 * four big-endian source bytes, and finish any trailing bytes.
 * @param destination PI-mapped destination range.
 * @param source Readable RAM range of count bytes.
 * @param count Number of bytes to copy.
 * @ghidraAddress USA: 0x800754d8
 */
void WriteRamBufferThroughPiWords(volatile u8 *destination, const u8 *source, u32 count);

/** Fill PI-mapped memory with a byte value.
 * Write single bytes until the PI address is word-aligned, write whole words of four copies of
 * the value, and finish any trailing bytes.
 * @param destination PI-mapped destination range.
 * @param value Fill byte.
 * @param count Number of bytes to fill.
 * @ghidraAddress USA: 0x800755c4
 */
void FillPiMappedMemoryBytes(volatile u8 *destination, u8 value, u32 count);

/** Replace one RAM byte with a read-modify-write of its aligned word.
 * @param address RAM byte address.
 * @param value Value whose low eight bits are stored in big-endian position.
 * @ghidraAddress USA: 0x80075310
 */
void StoreByteThroughAlignedRamWord(u8 *address, u32 value);

#endif
