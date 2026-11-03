#ifndef XG1_IO_H
#define XG1_IO_H

#include "ultratypes.h"

#define SP_STATUS_REG (*(volatile u32 *)0xA4040010)
#define SP_SET_YIELD 0x400

/** @ghidraAddress USA: 0x80089490 */
void __osSpSetStatus(u32 status);

/** @ghidraAddress USA: 0x80089610 */
u32 __osSpGetStatus(void);

/** @ghidraAddress USA: 0x80089570 */
void osSpTaskYield(void);

#endif
