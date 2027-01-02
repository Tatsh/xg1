#ifndef XG1_FRAMEBUFFERTRANSITION_H
#define XG1_FRAMEBUFFERTRANSITION_H

/**
 * @file
 * Screen transition patterns of the scene playlist and the table of captured-framebuffer tile
 * transitions.
 */

#include "gbi.h"
#include "n64/transition/topleftwipe.h"

/**
 * Pattern drawn by RenderScreenTransitionPattern, one of the TRANSITION_ patterns of
 * transitionpattern.h, or a negative value that clears the framebuffer instead.
 *
 * The playlist entry renderer writes it before each entry.
 *
 * @ghidraAddress USA: 0x8017a938
 */
extern s32 g_nScreenTransitionPattern;
/**
 * Signed 16.16 progress of the screen transition pattern, where 65536 is one whole unit.
 *
 * @ghidraAddress USA: 0x8017a934
 */
extern s32 g_nScreenTransitionProgressFixed16;
/**
 * Nonzero draws both regions of the transition pattern with the depth-only render mode.
 *
 * The playlist entry renderer clears it, and the playlist overlay sets it before redrawing the
 * pattern into the depth buffer.
 *
 * @ghidraAddress USA: 0x8017a93c
 */
extern s32 g_nScreenTransitionDepthOnly;
/**
 * Order in which the 80 tiles of the dissolve pattern appear, a permutation of zero through 79.
 *
 * The dissolve pattern indexes the table by column, from zero through nine, and then by row. The
 * last two columns therefore read the 20 bytes after the table, as in the original.
 *
 * @ghidraAddress USA: 0x8010b804
 */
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
/**
 * Draw the current screen transition pattern as two complementary regions.
 *
 * A negative pattern clears the framebuffer to the colour instead. Otherwise the first region
 * writes depth zero without changing colour, and the second region draws the opaque primitive
 * colour at maximum depth, or only depth when g_nScreenTransitionDepthOnly is nonzero.
 *
 * @param red Primitive red component, from zero through 255.
 * @param green Primitive green component, from zero through 255.
 * @param blue Primitive blue component, from zero through 255.
 * @ghidraAddress USA: 0x800d8660
 */
void RenderScreenTransitionPattern(s32 red, s32 green, s32 blue);

/** Conversion of fold progress to the alpha of its fade. */
enum {
    FRAMEBUFFER_FOLD_ALPHA_SHIFT = 8, /*!< Right shift from fold progress to alpha. */
    FRAMEBUFFER_FOLD_MAX_ALPHA = 255  /*!< Upper clamp of the fade alpha. */
};

/**
 * Callbacks of one captured-framebuffer tile transition, with a twenty-byte N64 stride.
 *
 * Each callback receives the progress recorded in g_nFramebufferTileTransitionProgress, and a null
 * callback is skipped.
 */
typedef struct {
    s32 identifier;                       /*!< Selector of the transition, or zero at the end. */
    u32 *(*buildTransform)(s32 progress); /*!< Build the packed matrix applied to every tile. */
    void (*prepareFrame)(s32 progress);   /*!< Emit state before the tiles are drawn. */
    void (*renderTile)(s32 progress,
                       s32 column,
                       s32 row,
                       Vtx *vertices); /*!< Draw one tile from its column, row, and vertices. */
    void (*finishFrame)(s32 progress); /*!< Emit state after the tiles are drawn. */
} FramebufferTileTransition;

/**
 * Tile transitions, ended by a record with a zero identifier and null callbacks.
 *
 * Identifier one folds the framebuffer with a fade, and identifier two scatters its tiles.
 *
 * @ghidraAddress USA: 0x8010d330
 */
extern FramebufferTileTransition g_adFramebufferTileTransitions[];

/**
 * Selected tile transition, or the terminating record when no identifier matched.
 *
 * @ghidraAddress USA: 0x8010d36c
 */
extern FramebufferTileTransition *g_pFramebufferTileTransition;

/**
 * Progress passed to every callback of the selected tile transition.
 *
 * @ghidraAddress USA: 0x8017abe8
 */
extern s32 g_nFramebufferTileTransitionProgress;

/** Random state captured before the scatter effect seeds each tile from its coordinates.
 * @ghidraAddress USA: 0x8017abf0
 */
extern u64 g_qwFramebufferScatterSeed;

/**
 * Record the progress and select the tile transition with an identifier.
 *
 * @param identifier The identifier to find in g_adFramebufferTileTransitions.
 * @param progress The progress passed to the callbacks of the transition.
 * @ghidraAddress USA: 0x800ef650
 */
void SelectFramebufferTileTransition(s32 identifier, s32 progress);

/**
 * Fade the folded framebuffer towards black with a primitive-alpha colour combiner.
 *
 * @param progress Fold progress; alpha is progress shifted right by eight and clamped to zero
 *     through 255.
 * @ghidraAddress USA: 0x800f005c
 */
void SetFramebufferFoldFade(s32 progress);

#endif
