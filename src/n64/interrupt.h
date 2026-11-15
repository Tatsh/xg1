#ifndef XG1_INTERRUPT_H
#define XG1_INTERRUPT_H

#include "ultratypes.h"

/** Read CP0 Status through the monitor-resident SDK copy.
 * @ghidraAddress USA: 0x800762dc
 */
u32 __osGetSR_800762DC(void);

/** Bind the canonical SDK name to the monitor's resident copy in monitor callers. */
#define __osGetSR __osGetSR_800762DC

/** Write CP0 Status through the monitor-resident SDK copy.
 * @param status New CP0 Status word.
 * @ghidraAddress USA: 0x800762e8
 */
void __osSetSR_800762E8(u32 status);

/** Bind the canonical SDK name to the monitor's resident copy in monitor callers. */
#define __osSetSR __osSetSR_800762E8

/** @ghidraAddress USA: 0x800750d0 */
u32 __osDisableInt(void);

/** @ghidraAddress USA: 0x80075108 */
void __osRestoreInt(u32 mask);

#endif
