#ifndef XG1_N64_SCROLLINGQUADPAIR_H
#define XG1_N64_SCROLLINGQUADPAIR_H

/**
 * @file
 * Settings, vertices, and the renderer of the pair of depth-scrolling scene animation quads.
 */

#include "n64/runtime/graphicsmemory.h"

/** Fixed pair dimensions and signed depth-scroll arithmetic. */
enum {
    SCROLLING_QUAD_COUNT = 2,          /*!< Original parameter records and quads drawn per call. */
    SCROLLING_QUAD_VERTEX_COUNT = 4,   /*!< Shared vertices used by each pair of triangles. */
    SCROLLING_QUAD_DEPTH_PERIOD = 256, /*!< Divisor for the truncated signed depth remainder. */
    SCROLLING_QUAD_DEPTH_CENTER = 128  /*!< Offset subtracted after the signed remainder. */
};

/** Twelve-byte record with natural trailing alignment after the three signed angles.
 * @ghidraAddress USA: 0x8010dc18
 */
typedef struct {
    f32 scrollSpeed; /*!< Depth units per signed menu-worker frame before truncation. */
    s16 roll;        /*!< First Euler rotation angle in degrees. */
    s16 pitch;       /*!< Second Euler rotation angle in degrees. */
    s16 yaw;         /*!< Third Euler rotation angle in degrees. */
} SceneAnimationScrollingQuadSettings;

/** Two original speed/angle records, with a twelve-byte stride.
 * The renderer reads speed before reserving each matrix, and angles after translation.
 * @ghidraAddress USA: 0x8010dc18
 */
extern SceneAnimationScrollingQuadSettings
    g_adSceneAnimationScrollingQuadSettings[SCROLLING_QUAD_COUNT];

/** Four original white vertices spanning X from minus 240 to 240 and Y from minus 160 to 160.
 * Both quads reference this same allocation; vertex texture coordinates and flags are zero.
 * @ghidraAddress USA: 0x8010dbd8
 */
extern Vtx g_adSceneAnimationScrollingQuadVertices[SCROLLING_QUAD_VERTEX_COUNT];

/** Draw two scrolling, rotated quads using the caller-selected primitive colour.
 * Clear fog, lighting, and both culling modes; select one-cycle translucent depth-tested decal
 * rendering with primitive colour and alpha. For each record, truncate frame times speed to
 * signed integer, take its signed remainder by 256, and subtract 128 for translation Z.
 * Reserve a matrix in the current scene bank before calling translation, rotation, and packed
 * matrix concatenation. Push and multiply the resulting modelview, draw shared vertices as
 * triangles zero/one/two and zero/two/three, then pop. Finish with a pipe sync, enable fog and
 * back-face culling, and select two-cycle mode. Lighting, front-face culling, render mode,
 * and combiner are not restored. The signed frame and allocation globals are reread per quad.
 * @pre Graphics storage has room for sixteen commands. Each allocation selects a valid scene
 * matrix slot and bank. Matrix services and the modelview stack are initialised. Products of
 * frame and speed are finite and representable as signed 32-bit integers after truncation.
 * @ghidraAddress USA: 0x800fa384
 */
void RenderSceneAnimationScrollingQuadPair(void);

#endif
