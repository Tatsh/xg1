#ifndef XG1_FRAMEBUFFERTRANSITION_H
#define XG1_FRAMEBUFFERTRANSITION_H

#include "gbi.h"
#include "n64/transition/topleftwipe.h"

/** @ghidraAddress USA: 0x8017a938 */
extern s32 g_nScreenTransitionPattern;
/** @ghidraAddress USA: 0x8017a934 */
extern s32 g_nScreenTransitionProgressFixed16;
/** @ghidraAddress USA: 0x8017a93c */
extern s32 g_nScreenTransitionDepthOnly;
/** @ghidraAddress USA: 0x8010b804 */
extern const u8 g_aabScreenTransitionTileOrder[8][10];

/** Draw complementary depth and colour regions meeting at the lower-right corner.
 * Reserve five menu vertices and initialise every field, including zero vertex alpha.
 * The two moving edge points subtract signed, truncating fixed-point products from
 * the screen width and height. Emit eleven graphics commands. The first region uses
 * depth-only state at depth zero; the complementary region uses the supplied opaque
 * primitive colour at maximum depth, with render mode selected by the shared depth flag.
 * @param progress Signed 16.16 progress, normally zero through 65536; not clamped.
 * @param red Primitive red component; only the low byte enters the command.
 * @param green Primitive green component; only the low byte enters the command.
 * @param blue Primitive blue component; only the low byte enters the command.
 * @param colorCorner Nonzero colours the corner triangle; zero colours its complement.
 * @pre The current menu frame has five free vertices and the display list has eleven
 * free command slots. Screen-space transform and primitive-colour combination are active.
 * Signed width/height products fit 32 bits; final coordinates narrow to signed sixteen bits.
 * @ghidraAddress USA: 0x800d8348
 */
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

/** Random state captured before the scatter effect seeds each tile from its coordinates.
 * @ghidraAddress USA: 0x8017abf0
 */
extern u64 g_qwFramebufferScatterSeed;

/** @ghidraAddress USA: 0x800ef650 */
void SelectFramebufferTileTransition(s32 identifier, s32 progress);

/** @ghidraAddress USA: 0x800f005c */
void SetFramebufferFoldFade(s32 progress);

#endif
