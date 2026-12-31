#ifndef XG1_PROJECTILERENDER_H
#define XG1_PROJECTILERENDER_H

#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponprojectile.h"

enum {
    PROJECTILE_TRAIL_VERTICES_PER_POINT = PROJECTILE_TRAIL_SIDES + 1,
    PROJECTILE_TRAIL_VERTEX_COUNT = PROJECTILE_TRAIL_POINT_CAPACITY *
        PROJECTILE_TRAIL_VERTICES_PER_POINT,
    PROJECTILE_TRAIL_TEXTURE_EXTENT = 32,
    PROJECTILE_TRAIL_TEXTURE_MASK = 5,
    PROJECTILE_TRAIL_FIRST_S = 0x2f80,
    PROJECTILE_TRAIL_LAST_S = 0x80,
    PROJECTILE_TRAIL_S_STEP = 0x300,
    PROJECTILE_TRAIL_CENTER_T = 1792,
    PROJECTILE_TRAIL_EDGE_T = 256,
    PROJECTILE_HALO_RANDOM_RANGE = 64,
    PROJECTILE_HALO_COLOR_MINIMUM = 192,
    PROJECTILE_RENDER_ALPHA = 128,
    PROJECTILE_RENDER_WHITE = 255,
    PROJECTILE_TRAIL_BATCH_VERTICES = 32,
    PROJECTILE_TRAIL_BATCH_ADVANCE = 28,
    PROJECTILE_TRAIL_FINAL_VERTICES = 8
};

#define PROJECTILE_HALO_ROTATION_SCALE 0.1
#define PROJECTILE_TRAIL_INITIAL_RADIUS 5.0f
#define PROJECTILE_TRAIL_NORMAL_SCALE (1.0f / PROJECTILE_NORMAL_SCALE)

/** @ghidraAddress USA: 0x80109bf0 */
extern Gfx g_adProjectileModelMaterial[13];
/** @ghidraAddress USA: 0x80109c58 */
extern Gfx g_adProjectileTrailSetup[14];
/** @ghidraAddress USA: 0x80109d08 */
extern Gfx g_adProjectileHaloQuad[5];
/** @ghidraAddress USA: 0x801359e8 */
extern u8 g_abProjectileHaloTexture[PROJECTILE_TRAIL_TEXTURE_EXTENT *
                                    PROJECTILE_TRAIL_TEXTURE_EXTENT / 2];
/** @ghidraAddress USA: 0x8010da80 */
extern Gfx g_adProjectileTrailBatchTriangles[22];
/** @ghidraAddress USA: 0x8010db30 */
extern Gfx g_adProjectileTrailFinalTriangles[4];

/**
 * @ghidraAddress USA: 0x800c5f9c
 */
void RenderRacerWeaponProjectile(RacerCameraState *camera,
                                 RacerWeaponProjectileCandidate *projectile,
                                 s32 bufferIndex);

#endif
