#ifndef XG1_N64_GUIDEDPROJECTILERENDER_H
#define XG1_N64_GUIDEDPROJECTILERENDER_H

/**
 * @file
 * History, texture, and display-list data of the track-guided area projectile and its renderer.
 */

#include "n64/graphics/matrix.h"
#include "n64/libultra/include/gu.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender.h"

/** History length, texture dimensions, and per-sample rendering increments. */
enum {
    GUIDED_PROJECTILE_HISTORY_COUNT = 6,   /*!< Six history samples, each updated for two ticks. */
    GUIDED_PROJECTILE_TEXTURE_FRAMES = 5,  /*!< Paired colour and intensity frames. */
    GUIDED_PROJECTILE_TEXTURE_WIDTH = 32,  /*!< Both texture widths in texels. */
    GUIDED_PROJECTILE_TEXTURE_HEIGHT = 32, /*!< Both texture heights in texels. */
    GUIDED_PROJECTILE_TEXTURE_MASK = 5,    /*!< Wrap period of 32 texels on both axes. */
    GUIDED_PROJECTILE_TEXTURE_SCALE = 0x1000, /*!< RSP texture scale in units of 1/65536. */
    GUIDED_PROJECTILE_DETAIL_TILE = 1,        /*!< Intensity texture tile. */
    GUIDED_PROJECTILE_DETAIL_TMEM = 256,      /*!< Intensity texture TMEM offset in 64-bit words. */
    GUIDED_PROJECTILE_DETAIL_LAST = 255, /*!< Last 16-bit load element of the 512-byte texture. */
    GUIDED_PROJECTILE_DETAIL_DXT = 1024, /*!< Load increment for a 32-texel intensity row. */
    GUIDED_PROJECTILE_DETAIL_LINE = 2,   /*!< Intensity row stride in 64-bit words. */
    GUIDED_PROJECTILE_SCROLL_STEP =
        16, /*!< Per-sample S/T upper-left increment in quarter texels. */
    GUIDED_PROJECTILE_TILE_LAST = 124,   /*!< Fixed lower-right S/T coordinate in quarter texels. */
    GUIDED_PROJECTILE_ALPHA_FIRST = 255, /*!< White primitive opacity for the newest sample. */
    GUIDED_PROJECTILE_ALPHA_STEP = 32    /*!< Opacity decrement for each older sample. */
};

/** Double-precision multiplier 0.75, narrowed after each successive history sample.
 * @ghidraAddress USA: 0x8009f008
 */
extern const f64 g_dGuidedProjectileScaleDecay;

/**
 * Incomplete prefix through the display-list pointer of a 624-byte shared pool slot.
 * Construction copies the 164-byte path probe and initialises all six history vectors.
 * Natural alignment supplies the four bytes before the eight-byte-aligned reflection records.
 * The ranges at 0x1d8, 0x1e4, and 0x1ec..0x247, the cleared word at 0x1e0, and the suffix
 * remain unfinished. Do not allocate, copy, or stride pool slots with this prefix.
 */
typedef struct {
    TrackPathProbeCandidate path; /*!< Current branch samples; active index is zero or one. */
    LookAt
        reflections[SCENE_MATRIX_BANK_COUNT]; /*!< View-dependent reflection axes for each bank. */
    f32 historyPositions[GUIDED_PROJECTILE_HISTORY_COUNT][3];  /*!< World-space sample positions. */
    f32 historyDirections[GUIDED_PROJECTILE_HISTORY_COUNT][3]; /*!< Forward direction per sample. */
    f32 historyUpVectors[GUIDED_PROJECTILE_HISTORY_COUNT]
                        [3]; /*!< Up direction negated by rendering. */
    f32 velocity[3];         /*!< Position difference consumed by the spatial sound callback. */
    RacerPhysicsStateCandidate *owner; /*!< Launching racer excluded from area influence. */
    s32 historyPhase; /*!< Tick phase in 0..11; arithmetic shift by one selects the newest sample.
                       */
    s32 remainingFrames;  /*!< Remaining updates, initially 600; exact zero requests removal. */
    u8 unrecovered1d8[4]; /*!< No access found in construction, update, render, or sound paths. */
    s32 textureScroll;    /*!< Upper-left texture coordinate, increased by four per update. */
    u32 unrecoveredClearedWord; /*!< Constructor clears offset 0x1e0; no reader is established. */
    u8 unrecovered1e4[4]; /*!< No access found in construction, update, render, or sound paths. */
    f32 scale; /*!< Uniform scale for the newest sample, decayed for successive samples. */
    u8 unrecovered1ec[92]; /*!< Unrecovered subtype storage before the shared position. */
    f32 position[3];       /*!< Current world position used for visibility and influence checks. */
    Gfx *displayList;      /*!< Start of the alternate list generated for the current view. */
} TrackGuidedAreaProjectilePrefix;

/** Reflection-texture, translucent material setup with twelve commands including termination.
 * @ghidraAddress USA: 0x8010dfc8
 */
extern Gfx g_adGuidedProjectileMaterial[12];
/** Two vertex batches and mesh triangles, with thirty-two commands including termination.
 * @ghidraAddress USA: 0x8014ccd0
 */
extern Gfx g_adGuidedProjectileMesh[32];

/**
 * Emit six reflected, textured history samples into one alternate display list.
 * Select one paired texture frame for the complete pass. Begin at historyPhase shifted right
 * by one, traverse backwards, and wrap negative indices to five. Build scale times orientation
 * from each stored direction and negated up vector, then add position minus camera eye.
 * Each sample consumes one scene matrix, uses white primitive RGB, reduces alpha by 32, adds
 * 16 to both tile origins, and narrows scale times double 0.75 for the following sample.
 * @param camera Readable camera with finite world-space eye coordinates.
 * @param object Writable prefix within a complete pool slot, with six valid history frames.
 * @param bufferIndex Reflection and matrix bank, zero or one.
 * @pre Active path sample is zero or one, and historyPhase is in 0..11. Direction and up
 * vectors form valid orientation frames. Matrix values are finite and fit signed 16.16.
 * Alternate command capacity includes 54 commands; the scene matrix pool has six free entries.
 * Graphics helpers preserve valid global cursors and object storage throughout the pass.
 * @ghidraAddress USA: 0x800feaa4
 */
void RenderTrackGuidedAreaProjectile(RacerCameraState *camera,
                                     TrackGuidedAreaProjectilePrefix *object,
                                     s32 bufferIndex);

#endif
