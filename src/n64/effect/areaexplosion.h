#ifndef XG1_N64_AREAEXPLOSION_H
#define XG1_N64_AREAEXPLOSION_H

/**
 * @file
 * Area explosion combat effect with its expanding shell and debris, its display lists, and its
 * renderer.
 */

#include "n64/graphics/matrix.h"
#include "n64/race/camera.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender.h"

/** Area explosion phases, kinds, detail limits, and texture parameters. */
enum {
    AREA_EXPLOSION_DEBRIS_COUNT = 10,  /*!< Debris pieces per explosion. */
    AREA_EXPLOSION_SHELL_FINISHED = 3, /*!< Shell phase after expansion; the shell is not drawn. */
    AREA_EXPLOSION_DEBRIS_FINISHED =
        5, /*!< Debris phase after the debris lifetime; debris is not drawn. */
    AREA_EXPLOSION_REDUCED_MODE =
        2, /*!< Race configuration mode that omits the halo, detail, and debris. */
    AREA_EXPLOSION_REDUCED_PLAYER_COUNT =
        3, /*!< Local player count from which the halo, detail, and debris are omitted. */
    AREA_EXPLOSION_TRIPLE_SHELL_FIRST =
        22, /*!< First kind drawn with the three sequential shell lists. */
    AREA_EXPLOSION_TRIPLE_SHELL_LAST =
        25, /*!< Last kind drawn with the three sequential shell lists. */
    AREA_EXPLOSION_RANDOM_ANGLE_BOUND =
        360, /*!< Bound, in degrees, of random shell angles and the initial texture phase. */
    AREA_EXPLOSION_ALPHA_MAX = 255,     /*!< Full colour and opacity byte. */
    AREA_EXPLOSION_TEXTURE_WIDTH = 32,  /*!< Width, in texels, of the intensity texture. */
    AREA_EXPLOSION_TEXTURE_HEIGHT = 32, /*!< Height, in texels, of the intensity texture. */
    AREA_EXPLOSION_TEXTURE_MASK = 5,    /*!< Texture wrap mask bits in each direction. */
    AREA_EXPLOSION_SCROLL_SHIFT = 3, /*!< Left shift from the texture phase to a tile coordinate. */
    AREA_EXPLOSION_SCROLL_MASK = 0xfff,    /*!< Mask of a scrolled tile coordinate. */
    AREA_EXPLOSION_TEXTURE_SCALE = 0x4000, /*!< Texture scale of the halo and the material shell. */
    AREA_EXPLOSION_DETAIL_TEXTURE_SCALE = 0x800, /*!< Texture scale of the detail mesh. */
    AREA_EXPLOSION_SHELL_TEXTURE_SCALE = 0x1000, /*!< Texture scale of the final shell lists. */
    AREA_EXPLOSION_DETAIL_TILE = 1,              /*!< Tile descriptor of the second texture. */
    AREA_EXPLOSION_HALO_COLOR = 128 /*!< Grey intensity of the halo primitive colour. */
};

/** Area explosion combat effect. */
typedef struct AreaExplosion AreaExplosion;

/**
 * Area explosion combat effect, a complete 624-byte combat-effect pool slot.
 * The subtype storage and the pool tail remain unrecovered.
 */
struct AreaExplosion {
    LookAt reflections[SCENE_MATRIX_BANK_COUNT]; /*!< Reflection look-at structure per matrix bank,
                                                    rebuilt from the camera, at 0x0. */
    s32 shellPhase;                              /*!< Shell phase, at 0x40. */
    s32 shellOpacity;                            /*!< Shell opacity, starting at 255, at 0x44. */
    f32 radius;          /*!< Current shell radius in world units, at 0x48. */
    f32 expansionWeight; /*!< Shell expansion weight on a 4096 scale, at 0x4c. */
    f32 maximumRadius;   /*!< Shell radius at full expansion in world units, selected by kind, at
                            0x50. */
    Gfx *shellModel; /*!< Material display list drawn before the shell lists, selected by kind, at
                        0x54. */
    f32 debrisPositions[AREA_EXPLOSION_DEBRIS_COUNT]
                       [3]; /*!< World position of each debris piece, at 0x58. */
    f32 debrisAngles[AREA_EXPLOSION_DEBRIS_COUNT]
                    [3]; /*!< Euler angles of each debris piece in degrees, at 0xd0. */
    f32 debrisVelocities[AREA_EXPLOSION_DEBRIS_COUNT]
                        [3]; /*!< Per-update displacement of each debris piece, at 0x148. */
    Gfx *debrisModels[AREA_EXPLOSION_DEBRIS_COUNT]; /*!< Display list of each debris piece, at
                                                       0x1c0. */
    f32 debrisAcceleration[3]; /*!< Per-update velocity change of every debris piece, at 0x1e8. */
    s32 remainingDebrisFrames; /*!< Remaining debris updates, at 0x1f4. */
    s32 debrisPhase;           /*!< Debris phase, at 0x1f8. */
    u32 includedRacerMask;     /*!< Bit per racer not excluded at creation, at 0x1fc. */
    s32 kind; /*!< Source effect kind selecting radius, damage, and shell lists, at 0x200. */
    s32 expansionProgress; /*!< Shell expansion from 0 to 255; no reader is recovered, at 0x204. */
    s32 texturePhase;      /*!< Texture scroll and debris Y rotation in degrees, at 0x208. */
    s32 debrisOpacity;     /*!< Debris opacity, at 0x20c. */
    f32 minimumDamage;     /*!< Damage at the edge of the damage radius, at 0x210. */
    f32 maximumDamage;     /*!< Damage at the explosion centre, at 0x214. */
    u8 unrecoveredSubtypeTail[0x30]; /*!< Unrecovered bytes at 0x218 through 0x247. */
    f32 position[3];                 /*!< World origin of the explosion, at 0x248. */
    Gfx *displayListStart; /*!< First command of the current alternate display list, at 0x254. */
    s16 renderFlags; /*!< Combat-effect flags, cleared by the allocator and set by the constructor,
                        at 0x258. */
    s16 effectType;  /*!< Pool kind passed to the allocator, at 0x25a. */
    AreaExplosion *next; /*!< Next slot in the active or free list, at 0x25c. */
    void (*update)(AreaExplosion *object, void *previous); /*!< Update callback, at 0x260. */
    void (*render)(RacerCameraState *camera,
                   AreaExplosion *object,
                   s32 bufferIndex); /*!< Render callback, at 0x264. */
    u8 unrecoveredPoolTail[8];       /*!< Unrecovered bytes at 0x268 through 0x26f. */
};

/** Debris mesh scale per world unit of maximum radius, one fourteenth. */
#define AREA_EXPLOSION_DEBRIS_SCALE 0.0714285746216774f
/** First combiner cycle with primitive colour and texel-one alpha times primitive alpha. */
#define AREA_EXPLOSION_CC_TINTED_ALPHA 0, 0, 0, PRIMITIVE, TEXEL1, 0, PRIMITIVE, 0
/** First combiner cycle with texel-zero colour and texel-one alpha times primitive alpha. */
#define AREA_EXPLOSION_CC_TEXTURE_ALPHA 0, 0, 0, TEXEL0, TEXEL1, 0, PRIMITIVE, 0
/** Second combiner cycle passing the combined colour and alpha. */
#define AREA_EXPLOSION_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED
/**
 * Anti-aliased, depth-compared, force-blended two-cycle render mode of the effect.
 * @param depthMode Depth mode, ZMODE_DEC for the halo and ZMODE_XLU otherwise.
 */
#define AREA_EXPLOSION_RENDER_MODE(depthMode)                                                      \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | (depthMode) | FORCE_BL |                  \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/**
 * Packed four-bit intensity texels of the 32 by 32 explosion texture.
 * @ghidraAddress USA: 0x8013e0d8
 */
extern u8
    g_abAreaExplosionTexture[AREA_EXPLOSION_TEXTURE_WIDTH * AREA_EXPLOSION_TEXTURE_HEIGHT / 2];
/**
 * Setup display list drawn before the halo and the shell.
 * @ghidraAddress USA: 0x80108d10
 */
extern Gfx g_adAreaExplosionSetup[12];
/**
 * Shell mesh, drawn for the halo and for kinds outside the sequential range.
 * @ghidraAddress USA: 0x8013db70
 */
extern Gfx g_adAreaExplosionShell[46];
/**
 * Detail mesh drawn with the second tile at twice the shell opacity.
 * @ghidraAddress USA: 0x8013da98
 */
extern Gfx g_adAreaExplosionDetail[27];
/**
 * First of the three shell meshes drawn for the sequential kinds.
 * @ghidraAddress USA: 0x8013dce0
 */
extern Gfx g_adAreaExplosionTripleShellFirst[32];
/**
 * Second of the three shell meshes drawn for the sequential kinds.
 * @ghidraAddress USA: 0x8013dde0
 */
extern Gfx g_adAreaExplosionTripleShellSecond[14];
/**
 * Third of the three shell meshes drawn for the sequential kinds.
 * @ghidraAddress USA: 0x8013de50
 */
extern Gfx g_adAreaExplosionTripleShellThird[8];
/**
 * Setup display list drawn before the debris.
 * @ghidraAddress USA: 0x801077f0
 */
extern Gfx g_adAreaExplosionDebrisSetup[12];

/**
 * Build an alternate display list for the shell and append the debris to the graphics commands.
 * An unfinished shell draws the halo, the material, the detail mesh, and the shell lists. The
 * halo, the detail mesh, and the debris are omitted in the reduced mode or from three local
 * players. Finished debris is not drawn.
 * @param camera Camera supplying the eye, target, and up vector.
 * @param object Area explosion to draw.
 * @param bufferIndex Matrix and reflection buffer bank, either zero or one.
 * @pre The display-list cursors and the scene-matrix buffer have sufficient free space.
 * @ghidraAddress USA: 0x800b7300
 */
void RenderAreaExplosionWithDebris(RacerCameraState *camera,
                                   AreaExplosion *object,
                                   s32 bufferIndex);

#endif
