#ifndef XG1_N64_SCATTERWIPE_H
#define XG1_N64_SCATTERWIPE_H

/**
 * @file
 * Screen wipe drawn with overlapping, independently transformed greyscale tiles.
 */

#include "n64/frontend/menu.h"
#include "n64/frontend/menuquad.h"
#include "n64/transition/framebuffertiles.h"

/** Tile-grid geometry, deterministic motion, and colour progression. */
enum {
    SCATTER_WIPE_ROWS = 6,          /*!< Forty-pixel rows covering the 240-pixel screen height. */
    SCATTER_WIPE_COLUMNS = 8,       /*!< Forty-pixel columns covering the 320-pixel screen width. */
    SCATTER_WIPE_GRID_STEP = 40,    /*!< Distance between neighbouring tile centres in pixels. */
    SCATTER_WIPE_FIRST_CENTER = 20, /*!< Initial X and Y tile centres in pixels. */
    SCATTER_WIPE_HALF_EXTENT = 21,  /*!< Quad half extent, giving two pixels of overlap. */
    SCATTER_WIPE_COLOR_MAX = 255,   /*!< Maximum brightness and progress alpha. */
    SCATTER_WIPE_DEPTH_MASK = 1023, /*!< Random bits selected for tile Z displacement. */
    SCATTER_WIPE_DEPTH_BIAS = 330,  /*!< Bias subtracted before quadratic displacement scaling. */
    SCATTER_WIPE_YAW_MASK = 511,    /*!< Random bits selected for tile yaw in degrees. */
    SCATTER_WIPE_YAW_BIAS = 256,    /*!< Bias subtracted before quadratic yaw scaling. */
    SCATTER_WIPE_QUADRATIC_DIVISOR = 65536, /*!< Integer motion divisor, truncated towards zero. */
    SCATTER_WIPE_BRIGHTNESS_RATE = 2,   /*!< Progress multiplier for even-diagonal brightness. */
    SCATTER_WIPE_BRIGHTNESS_DELAY = 128 /*!< Offset before clamping even-diagonal brightness. */
};

/** Select the smaller value; arguments may be evaluated more than once.
 * @param a First integer expression without side effects.
 * @param b Second integer expression without side effects.
 * @return The smaller value.
 */
#define SCATTER_WIPE_MIN(a, b) ((a) <= (b) ? (a) : (b))
/** Select the greater value; arguments may be evaluated more than once.
 * @param a First integer expression without side effects.
 * @param b Second integer expression without side effects.
 * @return The greater value.
 */
#define SCATTER_WIPE_MAX(a, b) ((a) <= (b) ? (b) : (a))

/** Unit scale supplied to each scattered tile's model matrix.
 * @ghidraAddress USA: 0x8004c010
 */
extern const f32 g_flScatteredWipeMatrixScale;

/** Draw forty-eight overlapping, independently transformed greyscale wipe tiles.
 * Select translucent shading and the shared perspective matrix. Seed each tile from
 * the captured seed multiplied by row plus column, truncated to the generator's low
 * 32-bit seed argument. Equal diagonals therefore have equal random trajectories.
 * Scale Z displacement and yaw by squared remaining progress with signed integer
 * division. Odd diagonals use full brightness; even diagonals fade from black after
 * their delay. Alpha is progress for every tile. Allocate one menu matrix, queue one
 * untextured quad, and flush it immediately for each tile, including transparent tiles.
 * @param progress Transition progress in zero through 255; not clamped by this function.
 * @param red Red channel passed by the fade dispatcher and ignored.
 * @param green Green channel passed by the fade dispatcher and ignored.
 * @param blue Blue channel passed by the fade dispatcher and ignored.
 * @pre Projection and perspective normalisation are initialised. The current menu frame
 * has forty-eight free matrices and sufficient vertex storage. Graphics command and quad
 * buffers have sufficient space. The captured seed is initialised; global RNG is modified.
 * @ghidraAddress USA: 0x80060724
 */
void DrawScatteredTileScreenWipe(s32 progress, s32 red, s32 green, s32 blue);

#endif
