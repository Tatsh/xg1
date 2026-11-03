#ifndef XG1_MENU_H
#define XG1_MENU_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80095f58 */
extern u32 g_dwMenuLocalizationIdentifier;

/** @ghidraAddress USA: 0x80096188 */
extern s32 g_nMenuScreenCount;

/** @ghidraAddress USA: 0x8005d830 */
u32 GetMenuLocalizationIdentifier(void);

/** @ghidraAddress USA: 0x8005e80c */
s32 GetMenuScreenCount(void);

#endif
