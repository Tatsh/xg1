#ifndef XG1_INTERRUPT_H
#define XG1_INTERRUPT_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x800762dc */
u32 __osGetSR_800762DC(void);

/** @ghidraAddress USA: 0x800762e8 */
void __osSetSR_mfs(u32 status);

/** @ghidraAddress USA: 0x800750d0 */
u32 __osDisableInt_800750D0(void);

/** @ghidraAddress USA: 0x80075108 */
void __osRestoreInt_80075108(u32 mask);

#endif
