#include "n64/transition/scatteredtile.h"

#include "common/random.h"
#include "n64/graphics/raceviewport.h"
#include "n64/libultra/include/gu.h"

enum {
    SCATTER_PROGRESS_DIVISOR = 256,
    SCATTER_ALPHA_MAXIMUM = 255,
    SCATTER_QUADRATIC_DIVISOR = 65536,
    SCATTER_COLUMN_HASH_MULTIPLIER = 57,
    SCATTER_ROW_HASH_MULTIPLIER = 73,
    SCATTER_ROW_HASH_SHIFT = 3,
    SCATTER_DEPTH_RANDOM_MASK = 4095,
    SCATTER_DEPTH_RANDOM_BIAS = 3072,
    SCATTER_ANGLE_RANDOM_MASK = 2047,
    SCATTER_ANGLE_RANDOM_BIAS = 1024,
    SCATTER_HALF_TURN = 180,
    SCATTER_QUARTER_TURN = 90,
    SCATTER_ANGLE_ALPHA_RANGE = 64,
    SCATTER_ALPHA_BASE = 192,
    SCATTER_TILE_WIDTH = 40,
    SCATTER_TILE_HEIGHT = 30,
    SCATTER_TILE_VERTICES = 4
};

#define SCATTER_MIN(a, b) ((a) <= (b) ? (a) : (b))
#define SCATTER_MAX(a, b) ((a) >= (b) ? (a) : (b))
#define SCATTER_ABS(value) ((value) < 0 ? -(value) : (value))

void RenderScatteredFramebufferTile(s32 progress, s32 column, s32 row, Vtx *vertices) {
    Mtx *matrix;
    s32 quadratic;
    s32 depth;
    s32 roll;
    s32 pitch;
    s32 yaw;
    s32 angle;
    s32 facing;
    s32 opacity;
    s32 frontAlpha;
    s32 backAlpha;
    s32 i;

    matrix = &g_pSceneMatrixBuffer[g_nSceneMatrixCount++][g_nViewportMatrixBank];
    SeedMixed64RandomGenerator(((column * SCATTER_COLUMN_HASH_MULTIPLIER) ^
                                ((row * SCATTER_ROW_HASH_MULTIPLIER) >> SCATTER_ROW_HASH_SHIFT)) *
                               g_qwFramebufferScatterSeed);
    progress =
        SCATTER_MAX(0, SCATTER_MIN(progress / SCATTER_PROGRESS_DIVISOR, SCATTER_ALPHA_MAXIMUM));
    quadratic = progress * progress;
    depth =
        ((s32)(NextMixed64RandomValue() & SCATTER_DEPTH_RANDOM_MASK) - SCATTER_DEPTH_RANDOM_BIAS) *
        quadratic / SCATTER_QUADRATIC_DIVISOR;
    roll =
        ((s32)(NextMixed64RandomValue() & SCATTER_ANGLE_RANDOM_MASK) - SCATTER_ANGLE_RANDOM_BIAS) *
        quadratic / SCATTER_QUADRATIC_DIVISOR;
    pitch =
        ((s32)(NextMixed64RandomValue() & SCATTER_ANGLE_RANDOM_MASK) - SCATTER_ANGLE_RANDOM_BIAS) *
        quadratic / SCATTER_QUADRATIC_DIVISOR;
    yaw =
        ((s32)(NextMixed64RandomValue() & SCATTER_ANGLE_RANDOM_MASK) - SCATTER_ANGLE_RANDOM_BIAS) *
        progress / SCATTER_PROGRESS_DIVISOR;
    /* Expanding the remainder preserves the compiler's register choices for both faces. */
    angle = SCATTER_ABS(roll) - SCATTER_ABS(roll) / SCATTER_HALF_TURN * SCATTER_HALF_TURN;
    facing = SCATTER_QUARTER_TURN - angle;
    opacity = SCATTER_ALPHA_MAXIMUM - progress;
    frontAlpha =
        (facing * SCATTER_ANGLE_ALPHA_RANGE / SCATTER_QUARTER_TURN + SCATTER_ALPHA_BASE) * opacity;
    backAlpha = ((angle - SCATTER_QUARTER_TURN) * SCATTER_ANGLE_ALPHA_RANGE / SCATTER_QUARTER_TURN +
                 SCATTER_ALPHA_BASE) *
                opacity;
    for (i = 0; i < SCATTER_TILE_VERTICES; i++) {
        s32 horizontal;
        s32 vertical;
        u8 alpha;
        u8 *alphaChannel;

        /* Halving each signed extent in its branch preserves the original delay slots. */
        if (i != 1 && i != 2) {
            horizontal = -SCATTER_TILE_WIDTH;
            horizontal /= 2;
        } else {
            horizontal = SCATTER_TILE_WIDTH;
            horizontal /= 2;
        }
        vertices[i].v.ob[0] = horizontal;

        if (!(i & 2)) {
            vertical = -SCATTER_TILE_HEIGHT;
            vertical /= 2;
            vertices[i].v.ob[1] = vertical;
        } else {
            vertical = SCATTER_TILE_HEIGHT;
            vertical /= 2;
            vertices[i].v.ob[1] = vertical;
        }

        vertices[i].v.ob[2] = 0;
        alphaChannel = &vertices[i].v.cn[3];
        alpha = SCATTER_MAX(0,
                            SCATTER_MIN(facing >= 0 ? frontAlpha / SCATTER_PROGRESS_DIVISOR :
                                                      backAlpha / SCATTER_PROGRESS_DIVISOR,
                                        SCATTER_ALPHA_MAXIMUM));
        *alphaChannel = alpha;
    }
    guPosition((u32 *)matrix,
               roll,
               pitch,
               yaw,
               g_flFramebufferScatterMatrixScale,
               column * SCATTER_TILE_WIDTH + SCATTER_TILE_WIDTH / 2,
               row * SCATTER_TILE_HEIGHT + SCATTER_TILE_HEIGHT / 2,
               depth);
    gSPMatrix(g_pGraphicsCommandWriteCursor++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPVertex(g_pGraphicsCommandWriteCursor++, vertices, SCATTER_TILE_VERTICES, 0);
    gSP2Triangles(g_pGraphicsCommandWriteCursor++, 0, 2, 1, 0, 0, 3, 2, 0);
}
