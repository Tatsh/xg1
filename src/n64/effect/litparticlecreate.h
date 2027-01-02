#ifndef XG1_N64_LITPARTICLECREATE_H
#define XG1_N64_LITPARTICLECREATE_H

/**
 * @file
 * Placement records, constants, and the constructor of lit track particle emitters.
 */

#include "n64/effect/litparticleupdate.h"

/**
 * Serialised 32-byte kind-13 particle-emitter record. Unread stream parameters are unfinished,
 * not inferred alignment. The constructor returns the complete record length even on failure.
 */
typedef struct {
    u8 kind;               /*!< Scene-stream dispatcher kind, thirteen for this emitter. */
    u8 unrecovered01;      /*!< Unread byte; 99 in twelve level records, zero in the template. */
    s16 launchVelocity[3]; /*!< Signed world-axis components scaled by 1/32 at construction. */
    s32 position[3];       /*!< World origin before conversion to float. */
    s32 size; /*!< Render size converted to float, then scaled by 1/1024 in double precision. */
    u8 unrecovered18;    /*!< Unread byte; 45 in twelve level records, zero in the template. */
    u8 color[3];         /*!< RGB used for the ambient and directional light. */
    u8 unrecovered1c[4]; /*!< Unread word; zero in twelve level records and the template. */
} LitTrackParticleEmitterRecord;

/** Multiplier of the resolved track up vector for smoothed target velocity, 64.
 * @ghidraAddress USA: 0x8009f198
 */
extern const f32 g_flLitParticleTargetVelocityScale;
/** Multiplier of each signed velocity halfword, 1/32 in double precision.
 * @ghidraAddress USA: 0x8009f1a0
 */
extern const f64 g_dLitParticleLaunchVelocityScale;
/** Multiplier applied after converting signed record size to float, 1/1024 in double precision.
 * @ghidraAddress USA: 0x8009f1a8
 */
extern const f64 g_dLitParticleRecordSizeScale;
/** Multiplier of the negated track up vector before signed light-direction truncation, 127.
 * @ghidraAddress USA: 0x8009f1b0
 */
extern const f32 g_flLitParticleLightDirectionScale;

/** Create an eight-particle emitter below the signed three-local-player cutoff.
 * Return without reading the record when suppressed or when allocation fails. Otherwise allocate
 * the full emitter, install update/render callbacks, enable object-level culling bypass, and
 * convert the three signed world coordinates to floats. Find a path node, then copy the current
 * origin into a temporary probe with active sample and progress zero and alternate node minus one.
 * Preserve other probe storage until path resolution writes it. Scale the resolved up vector into
 * the target velocity, the signed record halfwords into launch velocity, and record size into
 * render size. Duplicate three-eighths record RGB into ambient light and full RGB into directional
 * light. Form signed light directions by truncating the negated up vector times 127 before byte
 * narrowing. Initialise emission to zero for any nonzero enable argument, or minus one otherwise.
 * Clear all eight particle ages and set their visibility flags to one. Other particle motion,
 * unfinished common-header bytes, and RSP lighting padding preserve their previous contents.
 * @param record Readable complete 32-byte record whenever allocation succeeds below the cutoff.
 * @param initiallyEnabled Nonzero enables continuous spawning; zero disables new particles.
 * @return Always 32, including suppression and allocation failure.
 * @pre Scene and path services are initialised. Path resolution returns three finite up components
 * whose scaled light directions fit signed 32 bits. Services preserve record and object storage;
 * changed origin and record values are observed after the corresponding helper returns.
 * @ghidraAddress USA: 0x80102a78
 */
s32 CreateLitTrackParticleEmitter(LitTrackParticleEmitterRecord *record, s32 initiallyEnabled);

#endif
