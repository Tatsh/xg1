#ifndef XG1_IO_H
#define XG1_IO_H

#include "ultratypes.h"

typedef struct {
    u16 type;
    u8 status;
    u8 error;
} OSContStatus;

/** @ghidraAddress USA: 0x8008aa88 */
void __osContGetInitData(u8 *presentMask, OSContStatus *status);

/** @ghidraAddress USA: 0x8008a494 */
void osContGetQuery(OSContStatus *status);

#define SP_STATUS_REG (*(volatile u32 *)0xA4040010)
#define SP_SET_YIELD 0x400

/** @ghidraAddress USA: 0x80089490 */
void __osSpSetStatus(u32 status);

/** @ghidraAddress USA: 0x80089610 */
u32 __osSpGetStatus(void);

/** @ghidraAddress USA: 0x80089570 */
void osSpTaskYield(void);

#endif
