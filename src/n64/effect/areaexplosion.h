#ifndef XG1_N64_AREAEXPLOSION_H
#define XG1_N64_AREAEXPLOSION_H

#include "n64/graphics/matrix.h"
#include "n64/race/camera.h"
#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponrender.h"

enum {
    AREA_EXPLOSION_DEBRIS_COUNT = 10,
    AREA_EXPLOSION_SHELL_FINISHED = 3,
    AREA_EXPLOSION_DEBRIS_FINISHED = 5,
    AREA_EXPLOSION_REDUCED_MODE = 2,
    AREA_EXPLOSION_REDUCED_PLAYER_COUNT = 3,
    AREA_EXPLOSION_TRIPLE_SHELL_FIRST = 22,
    AREA_EXPLOSION_TRIPLE_SHELL_LAST = 25,
    AREA_EXPLOSION_RANDOM_ANGLE_BOUND = 360,
    AREA_EXPLOSION_ALPHA_MAX = 255,
    AREA_EXPLOSION_TEXTURE_WIDTH = 32,
    AREA_EXPLOSION_TEXTURE_HEIGHT = 32,
    AREA_EXPLOSION_TEXTURE_MASK = 5,
    AREA_EXPLOSION_SCROLL_SHIFT = 3,
    AREA_EXPLOSION_SCROLL_MASK = 0xfff,
    AREA_EXPLOSION_TEXTURE_SCALE = 0x4000,
    AREA_EXPLOSION_DETAIL_TEXTURE_SCALE = 0x800,
    AREA_EXPLOSION_SHELL_TEXTURE_SCALE = 0x1000,
    AREA_EXPLOSION_DETAIL_TILE = 1,
    AREA_EXPLOSION_HALO_COLOR = 128
};

typedef struct AreaExplosion AreaExplosion;

/* Full pool stride; subtype storage and the pool tail remain unfinished. */
struct AreaExplosion {
    LookAt reflections[SCENE_MATRIX_BANK_COUNT];
    s32 shellPhase;
    s32 shellOpacity;
    f32 radius;
    f32 expansionWeight;
    f32 maximumRadius;
    Gfx *shellModel;
    f32 debrisPositions[AREA_EXPLOSION_DEBRIS_COUNT][3];
    f32 debrisAngles[AREA_EXPLOSION_DEBRIS_COUNT][3];
    f32 debrisVelocities[AREA_EXPLOSION_DEBRIS_COUNT][3];
    Gfx *debrisModels[AREA_EXPLOSION_DEBRIS_COUNT];
    f32 debrisAcceleration[3];
    s32 remainingDebrisFrames;
    s32 debrisPhase;
    u32 includedRacerMask;
    s32 kind;
    s32 expansionProgress;
    s32 texturePhase;
    s32 debrisOpacity;
    f32 minimumDamage;
    f32 maximumDamage;
    u8 unrecoveredSubtypeTail[0x30]; /* +0x218 */
    f32 position[3];
    Gfx *displayListStart;
    s16 renderFlags;
    s16 effectType;
    AreaExplosion *next;
    void (*update)(AreaExplosion *object, void *previous);
    void (*render)(RacerCameraState *camera, AreaExplosion *object, s32 bufferIndex);
    u8 unrecoveredPoolTail[8]; /* +0x268 */
};

#define AREA_EXPLOSION_DEBRIS_SCALE 0.0714285746216774f
#define AREA_EXPLOSION_CC_TINTED_ALPHA 0, 0, 0, PRIMITIVE, TEXEL1, 0, PRIMITIVE, 0
#define AREA_EXPLOSION_CC_TEXTURE_ALPHA 0, 0, 0, TEXEL0, TEXEL1, 0, PRIMITIVE, 0
#define AREA_EXPLOSION_CC_PASS 0, 0, 0, COMBINED, 0, 0, 0, COMBINED
#define AREA_EXPLOSION_RENDER_MODE(depthMode)                                                      \
    (AA_EN | Z_CMP | IM_RD | CLR_ON_CVG | CVG_DST_WRAP | (depthMode) | FORCE_BL |                  \
     GBL_c1(G_BL_CLR_FOG, G_BL_A_SHADE, G_BL_CLR_IN, G_BL_1MA) |                                   \
     GBL_c2(G_BL_CLR_IN, G_BL_A_IN, G_BL_CLR_MEM, G_BL_1MA))

/** @ghidraAddress USA: 0x8013e0d8 */
extern u8
    g_abAreaExplosionTexture[AREA_EXPLOSION_TEXTURE_WIDTH * AREA_EXPLOSION_TEXTURE_HEIGHT / 2];
/** @ghidraAddress USA: 0x80108d10 */
extern Gfx g_adAreaExplosionSetup[12];
/** @ghidraAddress USA: 0x8013db70 */
extern Gfx g_adAreaExplosionShell[46];
/** @ghidraAddress USA: 0x8013da98 */
extern Gfx g_adAreaExplosionDetail[27];
/** @ghidraAddress USA: 0x8013dce0 */
extern Gfx g_adAreaExplosionTripleShellFirst[32];
/** @ghidraAddress USA: 0x8013dde0 */
extern Gfx g_adAreaExplosionTripleShellSecond[14];
/** @ghidraAddress USA: 0x8013de50 */
extern Gfx g_adAreaExplosionTripleShellThird[8];
/** @ghidraAddress USA: 0x801077f0 */
extern Gfx g_adAreaExplosionDebrisSetup[12];

/** @ghidraAddress USA: 0x800b7300 */
void RenderAreaExplosionWithDebris(RacerCameraState *camera,
                                   AreaExplosion *object,
                                   s32 bufferIndex);

#endif
