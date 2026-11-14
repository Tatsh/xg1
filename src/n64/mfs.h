#ifndef XG1_MFS_H
#define XG1_MFS_H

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

/** @ghidraAddress USA: 0x8015e9e0 */
extern volatile s32 g_nSpinDelayCounter;

/** @ghidraAddress USA: 0x800751ac */
void BusyWaitIterations(s32 count);

/** @ghidraAddress USA: 0x80075138 */
void WriteMfsCmdReg(volatile u32 *reg, u32 value);

/** @ghidraAddress USA: 0x80075170 */
u32 ReadMfsCmdReg(volatile u32 *reg);

/** @ghidraAddress USA: 0x800751f4 */
u32 ReadPiMappedByte(volatile u8 *address);

/** @ghidraAddress USA: 0x80075460 */
void WritePiMappedByte(volatile u8 *address, u8 value);

/** @ghidraAddress USA: 0x80075690 */
void CopyBetweenPiMappedByteRanges(volatile u8 *destination, volatile u8 *source, u32 count);

/** @ghidraAddress USA: 0x80075234 */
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

/** @ghidraAddress USA: 0x800754d8 */
void WriteRamBufferThroughPiWords(volatile u8 *destination, const u8 *source, u32 count);

/** @ghidraAddress USA: 0x800755c4 */
void FillPiMappedMemoryBytes(volatile u8 *destination, u8 value, u32 count);

/** @ghidraAddress USA: 0x80075310 */
void StoreByteThroughAlignedRamWord(u8 *address, u32 value);

#endif
