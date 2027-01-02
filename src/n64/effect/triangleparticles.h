#ifndef XG1_N64_TRIANGLEPARTICLES_H
#define XG1_N64_TRIANGLEPARTICLES_H

/**
 * @file
 * Layout, ring data, update, and rendering of racer triangle particle emitters.
 */

#include "n64/race/racerphysics.h"
#include "n64/runtime/graphicsmemory.h"

/** Racer triangle geometry and storage dimensions. */
enum {
    RACER_TRIANGLE_SLOT_COUNT = 15,  /*!< Particle records in one emitter allocation. */
    RACER_TRIANGLE_VERTEX_COUNT = 3, /*!< Vertices allocated for each active particle. */
    RACER_TRIANGLE_RING_POINTS = 30, /*!< Shared sine/cosine positions around the local ring. */
    RACER_TRIANGLE_RING_STEP = 10,   /*!< Ring samples between successive triangle corners. */
    RACER_TRIANGLE_MATERIAL_COMMANDS = 21, /*!< Setup commands including the end marker. */
    RACER_TRIANGLE_FADE_TICKS = 16,        /*!< Remaining ticks when a particle enters fading. */
    RACER_TRIANGLE_FADE_ALPHA_STEP = 8     /*!< Alpha removed on each fading tick. */
};

/** Particle update phases; rendering accepts every nonzero phase value. */
typedef enum {
    RACER_TRIANGLE_INACTIVE = 0, /*!< Slot does not render or integrate motion. */
    RACER_TRIANGLE_STEADY = 1,   /*!< Initial lifetime before the final sixteen fade ticks. */
    RACER_TRIANGLE_FADING = 2    /*!< Opacity falls by eight each update until expiry. */
} RacerTriangleParticlePhase;

/** Complete forty-eight-byte particle record, updated independently of its rendered vertices. */
typedef struct {
    f32 position[3];     /*!< World centre integrated by velocity each update. */
    f32 velocity[3];     /*!< Per-tick displacement, then incremented by acceleration. */
    f32 acceleration[3]; /*!< Per-tick velocity increment. */
    u8 color[4];         /*!< Primitive red, green, blue, and alpha components. */
    s16 phase;           /*!< RacerTriangleParticlePhase; zero marks an available slot. */
    s16 remainingTicks;  /*!< Phase timer; fade expiry decrements emitter activeCount. */
    f32 scale;           /*!< Multiplier of the shared local ring coordinates. */
} RacerTriangleParticle;

/** Complete 0x300-byte allocation with an unfinished common scene-header range at 0x24. */
struct RacerTriangleParticleEmitter {
    SceneObject scene; /*!< Scene callbacks and list prefix; its inherited range remains partial. */
    f32 position[3];   /*!< Emitter origin, refreshed from the racer's second chassis endpoint. */
    Gfx *displayListStart; /*!< Private display list generated after the reserved vertices. */
    u32 renderFlags;       /*!< Construction enables deferred scene rendering with bit zero. */
    u8 unrecoveredSceneHeaderTail[4]; /*!< Unresolved scene bytes at 0x24, not proven padding. */
    RacerTriangleParticle particles[RACER_TRIANGLE_SLOT_COUNT]; /*!< Fifteen motion records. */
    RacerPhysicsStateCandidate *racer; /*!< Source of the currently selected track frame. */
    s16 activeCount;      /*!< Number of nonzero particle phases, from zero through fifteen. */
    s16 emissionCooldown; /*!< Two-tick delay after an emission, decremented by the updater. */
};

/** Signed local ring pair; index zero is sine-derived X and index one is cosine-derived Y. */
typedef s16 RacerTriangleRingPoint[2];

/** Shared local ring, generated as signed sine/cosine times 25 with fifteen fractional bits.
 * Construction fills thirty positions using unsigned SDK angle increments of 0x888.
 * @ghidraAddress USA: 0x8017f560
 */
extern RacerTriangleRingPoint g_awRacerTriangleParticleRing[RACER_TRIANGLE_RING_POINTS];

/** Initial downward acceleration of each particle, minus 0.7 world units per tick squared.
 * @ghidraAddress USA: 0x8009f108
 */
extern const f32 g_flRacerTriangleParticleInitialVerticalAcceleration;

/** Advance lifetimes, motion, and the emitter's racer-relative origin.
 * @param emitter Writable scene emitter.
 * @param previous Unused previous scene object supplied by scene traversal.
 * @ghidraAddress USA: 0x80101134
 */
void UpdateRacerTriangleParticles(RacerTriangleParticleEmitter *emitter, SceneObject *previous);

/** Allocate a racer triangle-particle emitter and initialise its shared trigonometric ring.
 * @param racer Racer whose position initialises the emitter and whose later state it follows.
 * @return New emitter, or null when allocation fails.
 * @pre Scene allocation and sine/cosine services are initialised.
 * @ghidraAddress USA: 0x80100fa8
 */
RacerTriangleParticleEmitter *CreateRacerTriangleParticlePool(RacerPhysicsStateCandidate *racer);

/** Material and 32-by-32 intensity texture setup for primitive-coloured triangle particles.
 * @ghidraAddress USA: 0x8010e1d8
 */
extern Gfx g_adRacerTriangleParticleMaterial[RACER_TRIANGLE_MATERIAL_COMMANDS];

/** Fifteen four-byte RGB palette entries; the fourth byte is unused by emission.
 * @ghidraAddress USA: 0x8010e280
 */
extern u8 g_aRacerTriangleParticleColors[RACER_TRIANGLE_SLOT_COUNT][4];
/** Initial scale for emission modes outside one through four.
 * @ghidraAddress USA: 0x8009f124
 */
extern const f32 g_flRacerTriangleParticleDefaultScale;
/** Initial scale for emission mode one.
 * @ghidraAddress USA: 0x8009f128
 */
extern const f32 g_flRacerTriangleParticleModeOneScale;
/** Initial scale for emission mode two.
 * @ghidraAddress USA: 0x8009f12c
 */
extern const f32 g_flRacerTriangleParticleModeTwoScale;
/** Initial scale for emission modes three and four.
 * @ghidraAddress USA: 0x8009f130
 */
extern const f32 g_flRacerTriangleParticleModeThreeFourScale;

/** Generate a private display list and camera-facing geometry for racer triangle particles.
 * Zero activeCount emits only an end marker. Otherwise three vertices per active particle are
 * reserved before commands. The selected racer track direction crossed with its lateral vector
 * supplies the normalised, negated orientation up vector. A separate camera-relative emitter
 * translation consumes one scene matrix in the supplied bank. Each nonzero particle phase draws
 * a randomly rotated triangle using three ring positions ten samples apart, scaled and oriented
 * around its world centre. Position conversion truncates before narrowing to signed halfwords.
 * Only vertex XYZ and ST change; flags and vertex colour remain untouched. Primitive colour
 * supplies the particle RGBA, and the display list ends after all fifteen slots are examined.
 * @param camera Readable camera eye and target vectors with a nondegenerate view direction.
 * @param emitter Writable complete emitter with valid racer and initialised shared ring.
 * @param bank Scene matrix bank, zero or one.
 * @pre activeCount equals the number of nonzero phases. The alternate graphics arena has room
 * for activeCount times three vertices, three commands per active particle, and three additional
 * commands. A zero-count emitter requires one command. One scene matrix is free when nonempty.
 * Track sample index is zero or one. Coordinates are finite and conversions fit signed 32 bits.
 * @ghidraAddress USA: 0x80101298
 */
void RenderRacerTriangleParticles(RacerCameraState *camera,
                                  RacerTriangleParticleEmitter *emitter,
                                  s32 bank);

#endif
