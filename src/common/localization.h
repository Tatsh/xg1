#ifndef XG1_LOCALIZATION_H
#define XG1_LOCALIZATION_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80095f5c */
extern u16 g_wInterfaceStringTableResourceHandle;

/** @ghidraAddress USA: 0x8005d840 */
u16 *ResolveLocalizedMenuText(u32 stringIndex);

#endif
