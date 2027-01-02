#ifndef XG1_N64_SCENEEMITTER_H
#define XG1_N64_SCENEEMITTER_H

/**
 * @file
 * Layout, display lists, and the renderer of eight-particle scene emitters.
 */

#include "n64/graphics/raceviewportcamera.h"
#include "n64/scene/scene.h"

/** Fixed dimensions and graphics limits of the eight-particle scene effect. */
enum {
    SCENE_EMITTER_PARTICLE_COUNT = 8,  /*!< Number of independently animated quads. */
    SCENE_EMITTER_SETUP_COMMANDS = 29, /*!< Commands through the setup list terminator. */
    SCENE_EMITTER_TEXTURE_SIZE = 32,   /*!< Width and height of each intensity texture. */
    SCENE_EMITTER_SCROLL_TILE = 1,     /*!< Second texture tile receives animated coordinates. */
    SCENE_EMITTER_COLOR_MAX = 255,     /*!< White component and maximum eight-bit opacity. */
    SCENE_EMITTER_TRIG_SHIFT = 15,     /*!< Fractional bits in SDK sine and cosine results. */
    SCENE_EMITTER_FOG_END = 1000       /*!< Far fog position in the SDK normalised range. */
};

/** Phase storage uses unsigned halfwords in the original particle records. */
typedef enum {
    SCENE_PARTICLE_WAITING = 0,   /*!< Invisible delay before the next emission. */
    SCENE_PARTICLE_FADING_IN = 1, /*!< Opacity increases through fixed-point interpolation. */
    SCENE_PARTICLE_STEADY = 2,    /*!< Motion continues at full opacity. */
    SCENE_PARTICLE_FADING_OUT = 3 /*!< Opacity falls while colour approaches the target. */
} SceneParticlePhase;

/** One 160-byte particle record; vertex attributes persist across geometry updates. */
typedef struct {
    Vtx vertices[SCENE_MATRIX_BANK_COUNT][4]; /*!< Four vertices per graphics bank. */
    f32 position[3];                          /*!< Particle centre before the emitter transform. */
    u8 color[3];                              /*!< Interpolated primitive RGB components. */
    u16 angle;                                /*!< Rotation in one-turn unsigned SDK angle units. */
    s16 angularVelocity; /*!< Angle subtracted per simulation tick, modulo 65536. */
    u16 radius;          /*!< Quad corner displacement before emitter scaling. */
    u16 phaseTicks;      /*!< Delay, interpolation weight, or duration according to phase. */
    u16 phase;           /*!< A SceneParticlePhase value; zero suppresses rendering. */
    u16 alpha;           /*!< Primitive opacity uses only the low byte. */
    s32 colorWeight;     /*!< White-to-target interpolation weight with 12 fractional bits. */
} SceneEmitterParticle;

/**
 * Full 0x560-byte emitter allocation with unfinished storage at 0x528.
 * Natural vertex alignment accounts for bytes 0x24 through 0x27.
 */
typedef struct {
    SceneObject scene;     /*!< Scene list callbacks and linkage prefix. */
    f32 position[3];       /*!< World position relative to the camera during rendering. */
    Gfx *displayListStart; /*!< First command of the most recently generated list. */
    u32 renderFlags;       /*!< Scene renderer flags; construction sets the low two bits. */
    SceneEmitterParticle particles[SCENE_EMITTER_PARTICLE_COUNT]; /*!< Particle records. */
    u8 unrecoveredAfterParticles[4]; /*!< Unresolved bytes at 0x528, not proven padding. */
    f32 scale[3];                    /*!< Scale along the emitter transform axes. */
    f32 velocity[3];                 /*!< Per-tick displacement of active particles. */
    f32 direction[3];      /*!< Detached orientation from animation direction components. */
    u8 targetColor[3];     /*!< Target RGB components for particle colour interpolation. */
    f32 fieldInfluence;    /*!< Multiplier of shared displacement during later phases. */
    u16 textureS;          /*!< Animated tile S coordinate, wrapped to 14 bits by the updater. */
    u16 textureT;          /*!< Animated tile T coordinate, wrapped to 14 bits by the updater. */
    u32 cachedRenderFrame; /*!< Frame of the last vertex and colour refresh across both banks. */
} EightParticleSceneEmitter;

/**
 * Nonzero selects depth comparison and translucent depth mode. Initial value is one.
 * Standalone animation temporarily clears this flag.
 * @ghidraAddress USA: 0x80107238
 */
extern s32 g_nSceneEmitterDepthComparison;

/**
 * Two-texture setup list with 32 by 32 intensity images and its end command.
 * @ghidraAddress USA: 0x80107240
 */
extern Gfx g_adSceneEmitterSetup[SCENE_EMITTER_SETUP_COMMANDS];

/**
 * Append an emitter list and one matrix to the current scene graphics buffers.
 * Active particles refresh only on a new render frame; only the selected vertex bank changes.
 * Further calls during the same frame draw existing vertices and colours in either bank.
 * @param camera Readable viewport camera with a horizontal view direction and fog configuration.
 * @param sceneObject Writable full emitter allocation with eight particle records.
 * @param bufferIndex Graphics matrix and vertex bank, zero or one.
 * @pre Graphics buffers have space for one matrix and at most 38 commands. Fog start differs
 * from 1000. Matrix inputs are nondegenerate, and coordinate conversions fit signed 32 bits.
 * @ghidraAddress USA: 0x800b2b8c
 */
void RenderEightParticleSceneEmitter(RaceViewportCameraCandidate *camera,
                                     SceneObject *sceneObject,
                                     s32 bufferIndex);

#endif
