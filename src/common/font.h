#ifndef XG1_FONT_H
#define XG1_FONT_H

#include "ultratypes.h"

/** @ghidraAddress USA: 0x80175f3c */
extern s32 g_nFontBatchingEnabled;

/** @ghidraAddress USA: 0x80061cf4 */
void SetFontBatchingEnabled(s32 enabled);

#endif
