#ifndef XG1_N64_SCENEEMITTERLOAD_H
#define XG1_N64_SCENEEMITTERLOAD_H

/**
 * @file
 * Placement records, initial data, and the loader of eight-particle scene emitters.
 */

#include "n64/scene/sceneemitterupdate.h"

/** Record length, initial particle state, and placement parameter conversion. */
enum {
    SCENE_EMITTER_RECORD_BYTES = 32,    /*!< Stream advance, including allocation failure. */
    SCENE_EMITTER_INITIAL_FLAGS = 3,    /*!< Low renderer flag bits enabled at construction. */
    SCENE_EMITTER_SIZE_DIVISOR = 65536, /*!< Signed integer divisor before scale conversion. */
    SCENE_EMITTER_INITIAL_ANGULAR_SPEED = 1820, /*!< Initial signed angle step per update. */
    SCENE_EMITTER_INITIAL_RADIUS = 100,         /*!< Quad corner displacement before scaling. */
    SCENE_EMITTER_FIRST_DELAY = 320,            /*!< Waiting ticks for the first particle. */
    SCENE_EMITTER_DELAY_STEP = 33,    /*!< Waiting-tick reduction for each later particle. */
    SCENE_EMITTER_DRIFT_THRESHOLD = 5 /*!< Parameter offset subtracted at or above five. */
};

/**
 * Complete 32-byte kind-three placement. Unread byte one and the final word remain
 * unfinished serialised data. The detached-animation caller copies the full record.
 */
typedef struct {
    u8 kind;             /*!< Scene dispatcher tag, three for this constructor. */
    u8 unrecovered01;    /*!< Unread serialised byte; no meaning established by its consumers. */
    s16 direction[3];    /*!< Nonzero signed direction, normalised for particle velocity. */
    s32 position[3];     /*!< World coordinates converted separately to float. */
    s32 size;            /*!< Signed size divided by 65536 with truncation towards zero. */
    u8 drift;            /*!< Values below five disable drift; others scale drift minus five. */
    u8 color[3];         /*!< Target RGB for particle interpolation. */
    u8 unrecovered1c[4]; /*!< Unread final serialised word; not established alignment. */
} SceneParticleEmitterRecord;

/**
 * Four initial vertices copied to each particle's two graphics banks.
 * Coordinates form a 200 by 100 quad, with a 4096-unit texture-coordinate extent.
 * @ghidraAddress USA: 0x80107328
 */
extern const Vtx g_adSceneEmitterInitialVertices[4];
/**
 * Horizontal scale of one when the signed integer size quotient is zero.
 * @ghidraAddress USA: 0x8009c200
 */
extern const f32 g_flSceneEmitterDefaultScale;
/**
 * Multiply the original integer direction length by 1/536 for the axial scale.
 * @ghidraAddress USA: 0x8009c208
 */
extern const f64 g_dSceneEmitterAxialScalePerDirectionUnit;
/**
 * Field influence per drift parameter unit above five, equal to 0.1.
 * @ghidraAddress USA: 0x8009c210
 */
extern const f64 g_dSceneEmitterDriftParameterScale;

/**
 * Allocate and initialise an eight-particle scene emitter from its placement.
 * Velocity is twice the normalised direction. X and Z scale use the signed size
 * quotient, substituting one for zero; Y uses the original direction length.
 * Particle centres initially equal the placement position. Copy both vertex banks,
 * set staggered waiting delays, and clear phase, opacity, angle, and texture scroll.
 * Other particle fields and detached orientation retain allocator storage.
 * @param record Readable complete placement, separate from the allocated scene object.
 * @return SCENE_EMITTER_RECORD_BYTES whether allocation succeeds or fails.
 * @pre Scene allocation is initialised. Direction is nonzero and the sum of its
 * squared signed components fits s32. Input storage remains readable across allocation.
 * @ghidraAddress USA: 0x800b2508
 */
s32 LoadSceneParticleEmitter(SceneParticleEmitterRecord *record);

#endif
