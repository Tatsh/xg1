#ifndef XG1_IO_H
#define XG1_IO_H

#include "os.h"

/** @ghidraAddress USA: 0x8008a630 */
s32 osContStartReadData(OSMesgQueue *queue);

#define SR_IE 0x00000001U
#define SR_IBIT3 0x00000400U

typedef struct {
    u16 type;
    u8 status;
    u8 error;
} OSContStatus;

/** @ghidraAddress USA: 0x8008aa88 */
void __osContGetInitData(u8 *presentMask, OSContStatus *status);

/** @ghidraAddress USA: 0x8008a494 */
void osContGetQuery(OSContStatus *status);

/** @ghidraAddress USA: 0x8008b9e0 */
u16 __osSumcalc(const u8 *data, s32 length);

enum { PFS_ID_CHECKSUM_DATA_BYTES = 28 };

/** @ghidraAddress USA: 0x8008ba3c */
s32 __osIdCheckSum(u16 *data, u16 *sum, u16 *inverseSum);

#define SP_STATUS_REG (*(volatile u32 *)0xA4040010)
#define SI_STATUS_REG (*(volatile u32 *)0xA4800018)
#define AI_STATUS_REG (*(volatile u32 *)0xA450000C)
#define PI_STATUS_REG (*(volatile u32 *)0xA4600010)
#define PI_STATUS_DMA_BUSY 0x01
#define PI_STATUS_IO_BUSY 0x02
#define SP_PC_REG (*(volatile u32 *)0xA4080000)
#define SP_SET_YIELD 0x400
#define SP_CLR_HALT 0x1
#define SP_CLR_BROKE 0x4
#define SP_CLR_SSTEP 0x20
#define SP_SET_INTR_BREAK 0x100
#define K1BASE 0xA0000000U

typedef struct OSSpTask OSSpTask;

/** @ghidraAddress USA: 0x8008941c */
void osSpTaskStartGo(OSSpTask *task);

/** @ghidraAddress USA: 0x80089140 */
s32 __osAiDeviceBusy(void);

/** @ghidraAddress USA: 0x800894a0 */
s32 __osSpSetPc(u32 pc);

/** @ghidraAddress USA: 0x80089460 */
s32 __osSpDeviceBusy(void);

/** @ghidraAddress USA: 0x8008a390 */
s32 __osSiDeviceBusy(void);

/** @ghidraAddress USA: 0x8008a3c0 */
s32 __osSiRawWriteIo(u32 deviceAddress, u32 value);

/** @ghidraAddress USA: 0x8008a340 */
s32 __osSiRawReadIo(u32 deviceAddress, u32 *value);

/** @ghidraAddress USA: 0x80090120 */
s32 osPiRawReadIo(u32 deviceOffset, u32 *value);

/** @ghidraAddress USA: 0x80000308 */
extern u32 g_dwRomBaseAddress;

/** @ghidraAddress USA: 0x8008a604 */
void __osSiRelAccess(void);

/** @ghidraAddress USA: 0x8009b6c8 */
extern s32 g_nSiAccessQueueInitialized;

/** @ghidraAddress USA: 0x8008a570 */
void __osSiCreateAccessQueue(void);

/** @ghidraAddress USA: 0x8008a5c0 */
void __osSiGetAccess(void);

/** @ghidraAddress USA: 0x8009b808 */
extern s32 g_nPiAccessQueueInitialized;

/** @ghidraAddress USA: 0x800916c0 */
void __osPiCreateAccessQueue(void);

/** @ghidraAddress USA: 0x80091710 */
void __osPiGetAccess(void);

/** @ghidraAddress USA: 0x80091754 */
void __osPiRelAccess(void);

/** @ghidraAddress USA: 0x80089490 */
void __osSpSetStatus(u32 status);

/** @ghidraAddress USA: 0x80089610 */
u32 __osSpGetStatus(void);

/** @ghidraAddress USA: 0x80089570 */
void osSpTaskYield(void);

#endif
