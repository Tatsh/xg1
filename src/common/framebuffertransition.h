#ifndef XG1_FRAMEBUFFERTRANSITION_H
#define XG1_FRAMEBUFFERTRANSITION_H

#include "gbi.h"

typedef struct {
    s32 identifier;
    u32 *(*buildTransform)(s32 progress);
    void (*prepareFrame)(s32 progress);
    void (*renderTile)(s32 progress, s32 column, s32 row, Vtx *vertices);
    void (*finishFrame)(s32 progress);
} FramebufferTileTransition;

/** @ghidraAddress USA: 0x8010d330 */
extern FramebufferTileTransition g_adFramebufferTileTransitions[];

/** @ghidraAddress USA: 0x8010d36c */
extern FramebufferTileTransition *g_pFramebufferTileTransition;

/** @ghidraAddress USA: 0x8017abe8 */
extern s32 g_nFramebufferTileTransitionProgress;

/** @ghidraAddress USA: 0x800ef650 */
void SelectFramebufferTileTransition(s32 identifier, s32 progress);

#endif
