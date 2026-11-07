#ifndef XG1_FRAMEBUFFERTRANSITION_H
#define XG1_FRAMEBUFFERTRANSITION_H

#include "gbi.h"

/** @ghidraAddress USA: 0x8017a938 */
extern s32 g_nScreenTransitionPattern;
/** @ghidraAddress USA: 0x8017a934 */
extern s32 g_nScreenTransitionProgressFixed16;
/** @ghidraAddress USA: 0x8017a93c */
extern s32 g_nScreenTransitionDepthOnly;
/** @ghidraAddress USA: 0x8010b804 */
extern const u8 g_aabScreenTransitionTileOrder[8][10];

/** @ghidraAddress USA: 0x800d8040 */
void DrawTopLeftDiagonalScreenWipe(s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner);
/** @ghidraAddress USA: 0x800d8348 */
void DrawBottomRightDiagonalScreenWipe(s32 progress, s32 red, s32 green, s32 blue, s32 colorCorner);
/** @ghidraAddress USA: 0x800d8660 */
void RenderScreenTransitionPattern(s32 red, s32 green, s32 blue);

enum { FRAMEBUFFER_FOLD_ALPHA_SHIFT = 8, FRAMEBUFFER_FOLD_MAX_ALPHA = 255 };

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

/** @ghidraAddress USA: 0x800f005c */
void SetFramebufferFoldFade(s32 progress);

#endif
