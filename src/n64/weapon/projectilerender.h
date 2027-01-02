#ifndef XG1_PROJECTILERENDER_H
#define XG1_PROJECTILERENDER_H

/**
 * @file
 * Trail vertex layout, halo and trail display lists, and the renderer of racer weapon
 * projectiles.
 */

#include "n64/graphics/matrix.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/weaponprojectile.h"

/** Trail vertex layout, texture coordinates, halo colour, and vertex batches. */
enum {
    PROJECTILE_TRAIL_VERTICES_PER_POINT = PROJECTILE_TRAIL_SIDES + 1, /*!< Centre and sides. */
    PROJECTILE_TRAIL_VERTEX_COUNT = PROJECTILE_TRAIL_POINT_CAPACITY *
        PROJECTILE_TRAIL_VERTICES_PER_POINT, /*!< Vertices reserved for the whole trail, 64. */
    PROJECTILE_TRAIL_TEXTURE_EXTENT = 32,    /*!< Width and height in texels of the halo texture. */
    PROJECTILE_TRAIL_TEXTURE_MASK = 5,       /*!< Texture wrap mask, the base-2 logarithm of 32. */
    PROJECTILE_TRAIL_FIRST_S = 0x2f80,       /*!< S coordinate of the oldest trail point. */
    PROJECTILE_TRAIL_LAST_S = 0x80,          /*!< S coordinate of the newest trail point. */
    PROJECTILE_TRAIL_S_STEP = 0x300,      /*!< S coordinate per point between oldest and newest. */
    PROJECTILE_TRAIL_CENTER_T = 1792,     /*!< T coordinate of each trail centre vertex. */
    PROJECTILE_TRAIL_EDGE_T = 256,        /*!< T coordinate of each trail side vertex. */
    PROJECTILE_HALO_RANDOM_RANGE = 64,    /*!< Random divisor of each halo colour component. */
    PROJECTILE_HALO_COLOR_MINIMUM = 192,  /*!< Smallest halo colour component. */
    PROJECTILE_RENDER_ALPHA = 128,        /*!< Primitive alpha of the halo and the trail. */
    PROJECTILE_RENDER_WHITE = 255,        /*!< Primitive colour component of the trail. */
    PROJECTILE_TRAIL_BATCH_VERTICES = 32, /*!< Vertices loaded by each of the two full batches. */
    PROJECTILE_TRAIL_BATCH_ADVANCE = 28,  /*!< Vertex offset from one batch to the next. */
    PROJECTILE_TRAIL_FINAL_VERTICES = 8   /*!< Vertices loaded by the final batch at 56. */
};

/** Halo roll in degrees per world unit of lateral offset from the camera. */
#define PROJECTILE_HALO_ROTATION_SCALE 0.1
/** Trail radius at the oldest point, in world units. */
#define PROJECTILE_TRAIL_INITIAL_RADIUS 5.0f
/** Scale from stored fixed-point trail normals to unit length. */
#define PROJECTILE_TRAIL_NORMAL_SCALE (1.0f / PROJECTILE_NORMAL_SCALE)

/**
 * Material drawn before the projectile model.
 * @ghidraAddress USA: 0x80109bf0
 */
extern Gfx g_adProjectileModelMaterial[13];
/**
 * Render setup drawn before the halo and before the trail.
 * @ghidraAddress USA: 0x80109c58
 */
extern Gfx g_adProjectileTrailSetup[14];
/**
 * Camera-facing quad of the projectile halo.
 * @ghidraAddress USA: 0x80109d08
 */
extern Gfx g_adProjectileHaloQuad[5];
/**
 * 32 by 32 texel, four-bit intensity halo texture.
 * @ghidraAddress USA: 0x801359e8
 */
extern u8 g_abProjectileHaloTexture[PROJECTILE_TRAIL_TEXTURE_EXTENT *
                                    PROJECTILE_TRAIL_TEXTURE_EXTENT / 2];
/**
 * Triangles of one 32-vertex trail batch.
 * @ghidraAddress USA: 0x8010da80
 */
extern Gfx g_adProjectileTrailBatchTriangles[22];
/**
 * Triangles of the final eight-vertex trail batch.
 * @ghidraAddress USA: 0x8010db30
 */
extern Gfx g_adProjectileTrailFinalTriangles[4];

/**
 * Render a racer weapon projectile model, its halo, and its three-sided trail for one view.
 * Trail vertices are rebuilt only when the buffer index differs from the cached index. An
 * expired projectile draws only its trail.
 * @param camera Camera providing eye, target, and up vectors.
 * @param projectile Writable projectile with a valid trail history and materials.
 * @param bufferIndex Matrix bank, zero or one; also identifies the cached trail allocation.
 * @ghidraAddress USA: 0x800c5f9c
 */
void RenderRacerWeaponProjectile(RacerCameraState *camera,
                                 RacerWeaponProjectileCandidate *projectile,
                                 s32 bufferIndex);

#endif
