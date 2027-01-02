#ifndef XG1_N64_SPRITEPARTICLES_H
#define XG1_N64_SPRITEPARTICLES_H

/**
 * @file
 * Layout, texture, display lists, and the renderer of animated sprite particle emitters.
 */

#include "common/vector.h"
#include "n64/graphics/matrix.h"
#include "n64/graphics/raceviewportcamera.h"

/** Dimensions of the twelve-slot animated particle effect. */
enum {
    ANIMATED_PARTICLE_COUNT = 12,          /*!< Number of particle slots in each emitter. */
    ANIMATED_PARTICLE_FRAMES = 8,          /*!< Number of quad texture-coordinate frames. */
    ANIMATED_PARTICLE_FRAME_TICKS = 3,     /*!< Simulation ticks per animation frame. */
    ANIMATED_PARTICLE_ATLAS_WIDTH = 192,   /*!< Packed CI4 image width in texels. */
    ANIMATED_PARTICLE_ATLAS_HEIGHT = 20,   /*!< Packed CI4 image height in texels. */
    ANIMATED_PARTICLE_PALETTE_COLORS = 16, /*!< RGBA16 entries in each CI4 palette. */
    ANIMATED_PARTICLE_QUAD_VERTICES = 4,   /*!< Vertices used by each particle quad. */
    ANIMATED_PARTICLE_SETUP_COMMANDS = 13  /*!< Shared setup commands through list termination. */
};

/** Squared far-distance multiplier for refreshing emitter visibility. */
#define ANIMATED_PARTICLE_VISIBILITY_RANGE_SQUARED 5.0
/** Squared far-distance multiplier for drawing particle geometry. */
#define ANIMATED_PARTICLE_DRAW_RANGE_SQUARED 1.5

/** Complete 40-byte particle motion record. */
typedef struct {
    s32 age;         /*!< Positive animation age; zero and negative values suppress drawing. */
    f32 position[3]; /*!< World-space centre, advanced by velocity on each update. */
    f32 velocity[3]; /*!< Per-update displacement, smoothed towards targetVelocity. */
    f32 targetVelocity[3]; /*!< Target displacement used by the motion update. */
} AnimatedSpriteParticle;

/**
 * Full 552-byte emitter allocation, with unfinished storage at 0x24.
 * The constructor, updater, renderer, and common scene-list paths do not establish its purpose.
 */
typedef struct {
    SceneObject scene; /*!< Scene callbacks and list linkage; its common prefix remains partial. */
    f32 position[3];   /*!< Emitter origin in world coordinates. */
    Gfx *displayListStart; /*!< Common scene display-list member; this renderer emits directly. */
    u32 renderFlags;       /*!< Constructor sets mask 0x08 to bypass generic object culling. */
    u8 unrecovered24[4];   /*!< Unresolved bytes at 0x24..0x27, not proven alignment padding. */
    s32 lastVisibleTick;   /*!< Last tick satisfying the outer range and forward-view tests. */
    s32 directional;  /*!< Nonzero selects the second texture and per-particle facing adjustment. */
    f32 direction[3]; /*!< Normalised launch direction or negated track-path direction. */
    f32 up[3];        /*!< Negated track up vector used when spawning particles. */
    AnimatedSpriteParticle particles[ANIMATED_PARTICLE_COUNT]; /*!< Fixed-stride particle slots. */
} AnimatedSpriteParticleEmitter;

/** CI4 image followed immediately by its sixteen RGBA16 palette entries. */
typedef struct {
    u8 indices[ANIMATED_PARTICLE_ATLAS_WIDTH * ANIMATED_PARTICLE_ATLAS_HEIGHT /
               2];                                 /*!< Packed CI4. */
    u16 palette[ANIMATED_PARTICLE_PALETTE_COLORS]; /*!< RGBA16 palette for the packed image. */
} AnimatedParticleTexture;

/**
 * Default particle texture and palette, selected when directional is zero.
 * @ghidraAddress USA: 0x80151a18
 */
extern AnimatedParticleTexture g_sAnimatedParticleTexture;
/**
 * Directional particle texture and palette, selected when directional is nonzero.
 * @ghidraAddress USA: 0x80152398
 */
extern AnimatedParticleTexture g_sDirectionalParticleTexture;
/**
 * Eight four-vertex quads with animation-dependent texture coordinates.
 * @ghidraAddress USA: 0x8010e330
 */
extern Vtx g_adAnimatedParticleFrames[ANIMATED_PARTICLE_FRAMES][ANIMATED_PARTICLE_QUAD_VERTICES];
/**
 * Particle geometry, texture, combine, and translucent render setup.
 * @ghidraAddress USA: 0x8010e530
 */
extern Gfx g_adAnimatedParticleSetup[ANIMATED_PARTICLE_SETUP_COMMANDS];

/**
 * Draw active particle quads and refresh the emitter visibility tick.
 * Geometry requires a forward-facing emitter strictly inside the inner distance threshold.
 * Emitters between the inner and outer thresholds refresh visibility without drawing.
 * @param camera Readable full camera with a valid racer and active track-path sample.
 * @param sceneObject Writable emitter; rendering changes only lastVisibleTick.
 * @param bufferIndex Matrix graphics bank, zero or one.
 * @pre Main display-list storage has room for at most 51 commands. Scene matrix storage has
 * room for one matrix per active particle. Inputs to orientation construction are finite.
 * The camera racer path sample is in range. Particle age division uses signed C division.
 * @ghidraAddress USA: 0x80102500
 */
void RenderAnimatedSpriteParticles(RaceViewportCameraCandidate *camera,
                                   SceneObject *sceneObject,
                                   s32 bufferIndex);

#endif
