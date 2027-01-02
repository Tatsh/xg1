#ifndef XG1_N64_SPATIALSOUND_H
#define XG1_N64_SPATIALSOUND_H

/**
 * @file
 * Audio listener snapshots, spatial sound constants, and the calculation of the pitch, volume,
 * and pan of a sound from its position and velocity.
 */

#include "common/vector.h"
#include "n64/graphics/raceviewport.h"

/** Listener snapshot dimensions established by the writer and adjacent sound-state arrays. */
enum {
    SPATIAL_SOUND_LISTENERS = 4, /*!< Maximum camera/listener slots before the next sound array. */
    SPATIAL_SOUND_BANKS = 2,     /*!< Alternating snapshots per listener. */
    SPATIAL_SOUND_LAYOUTS = 7,   /*!< Screen arrangements represented in the pan-offset table. */
    SPATIAL_SOUND_NEAREST_LISTENER = -1 /*!< Select the closest active listener. */
};

/** Per-frame movement copied as a unit into the inactive audio bank. */
typedef struct {
    f32 values[3]; /*!< World-space displacement along X, Y, and Z. */
} AudioMotionVector;

/** One complete 60-byte camera/listener snapshot, copied before the active bank changes. */
typedef struct {
    f32 eyePosition[3];         /*!< Camera eye, copied from the camera's first vector. */
    f32 targetPosition[3];      /*!< Camera target used as the acoustic distance origin. */
    f32 upVector[3];            /*!< Camera up vector used to construct the stereo axis. */
    AudioMotionVector velocity; /*!< Camera eye displacement copied from camera offset 0xc0. */
    f32 attachedPosition[3]; /*!< Position from camera offset 0xd0's pointer, or zero if absent. */
} AudioListenerSnapshot;

/** Two alternating 60-byte snapshots for one listener, forming a 120-byte listener slot. */
typedef AudioListenerSnapshot AudioListenerSnapshotBanks[SPATIAL_SOUND_BANKS];

/** Active camera/listener count, also used for viewport layout and local-racer sound eligibility.
 * Initialisation derives the count from local players or selects 1, 2, or 4 attract-mode views.
 * @ghidraAddress USA: 0x801771b0
 */
extern s32 g_nActiveRaceViewportCount;
/** Active audio snapshot bank, zero or one; the writer fills the other bank before swapping.
 * @ghidraAddress USA: 0x80095dec
 */
extern s32 g_nAudioSnapshotBank;
/** Four listener slots with two consecutive snapshots each; each listener has a 120-byte stride.
 * @ghidraAddress USA: 0x8015bdd8
 */
extern AudioListenerSnapshotBanks g_adAudioListenerSnapshots[SPATIAL_SOUND_LISTENERS];
/** Signed stereo offsets indexed by screen arrangement and listener, in pan units.
 * @ghidraAddress USA: 0x80095efc
 */
extern s8 g_abAudioListenerPanOffsets[SPATIAL_SOUND_LAYOUTS][SPATIAL_SOUND_LISTENERS];

/** Initial nearest-listener search distance, 28672 world units.
 * @ghidraAddress USA: 0x8004bd6c
 */
extern const f32 g_flSpatialSoundSearchDistance;
/** Manhattan-distance tolerance, 0.01 world units, for an explicit listener's attached position.
 * @ghidraAddress USA: 0x8004bd70
 */
extern const f64 g_dSpatialSoundAttachedTolerance;
/** Distance at or above which a spatialised sound is rejected, 28671 world units.
 * @ghidraAddress USA: 0x8004bd78
 */
extern const f32 g_flSpatialSoundCutoffDistance;
/** Reciprocal distance scale for linear volume falloff, 1/28672 in single precision.
 * @ghidraAddress USA: 0x8004bd7c
 */
extern const f32 g_flSpatialSoundDistanceScale;
/** Unit gain used in volume falloff and Doppler calculation.
 * @ghidraAddress USA: 0x8004bd80
 */
extern const f64 g_dSpatialSoundUnity;
/** Doppler scale applied to relative radial velocity, 1/512.
 * @ghidraAddress USA: 0x8004bd88
 */
extern const f64 g_dSpatialSoundDopplerScale;
/** Maximum Doppler pitch multiplier, 1.5.
 * @ghidraAddress USA: 0x8004bd90
 */
extern const f64 g_dSpatialSoundDopplerMaximum;
/** Minimum Doppler pitch multiplier, 0.5, used in the double-precision comparison.
 * @ghidraAddress USA: 0x8004bd98
 */
extern const f64 g_dSpatialSoundDopplerMinimum;
/** Single-precision minimum Doppler multiplier returned by the lower clamp branch.
 * @ghidraAddress USA: 0x8004bda0
 */
extern const f32 g_flSpatialSoundDopplerMinimum;
/** Maximum final pitch multiplier, 2.0.
 * @ghidraAddress USA: 0x8004bda8
 */
extern const f64 g_dSpatialSoundPitchMaximum;
/** Minimum final pitch multiplier, 0.1, used in the double-precision comparison.
 * @ghidraAddress USA: 0x8004bdb0
 */
extern const f64 g_dSpatialSoundPitchMinimum;
/** Single-precision final pitch multiplier stored by the lower clamp branch.
 * @ghidraAddress USA: 0x8004bdb8
 */
extern const f32 g_flSpatialSoundPitchMinimum;
/** Stereo displacement scale applied to the normalised sound direction's right-axis projection.
 * @ghidraAddress USA: 0x8004bdbc
 */
extern const f32 g_flSpatialSoundPanScale;
/** Maximum pan value, 127, applied before the lower zero clamp and integer truncation.
 * @ghidraAddress USA: 0x8004bdc0
 */
extern const f32 g_flSpatialSoundPanMaximum;

/** Smaller value using <=; arguments may be evaluated more than once.
 * @param a First value.
 * @param b Second value, returned when it is smaller than the first.
 */
#define SPATIAL_SOUND_MIN(a, b) ((a) <= (b) ? (a) : (b))
/** Larger value using <=; arguments may be evaluated more than once.
 * @param a First value, returned when it is larger than the second.
 * @param b Second value.
 */
#define SPATIAL_SOUND_MAX(a, b) ((a) <= (b) ? (b) : (a))

/** Test whether a point is strictly within radius of any active audio listener target.
 * Compares squared distances using the current snapshot bank; an empty listener set returns zero.
 * @param position Readable three-component world position.
 * @param radius Search radius in world units.
 * @return One if any listener target is closer than radius, otherwise zero.
 * @pre The active listener count and snapshot bank identify valid entries.
 * @ghidraAddress USA: 0x8005ab24
 */
s32 IsPointWithinAudioListenerRange(const f32 *position, f32 radius);

/** Apply listener selection, falloff, Doppler pitch, and stereo pan to a sound request.
 * An invalid listener index selects the nearest camera target, with strict ties favouring the
 * earlier listener. A valid explicit listener bypasses spatial processing when the source is
 * within the attached-position tolerance. Rejected sounds clear only volume and return zero.
 * Successful requests clear effects mix; pan includes the current layout's signed listener offset.
 * @param x Source X position in world units.
 * @param y Source Y position in world units.
 * @param z Source Z position in world units.
 * @param velocityX Source X velocity in the listener snapshot's units.
 * @param velocityY Source Y velocity in the listener snapshot's units.
 * @param velocityZ Source Z velocity in the listener snapshot's units.
 * @param pitchMultiplier Writable incoming pitch multiplier, modified only when spatialised.
 * @param volumeFixed16 Writable incoming signed volume in 16.16 units.
 * @param pan Writable incoming pan, normally centred at 64; output is clamped to 0..127.
 * @param effectsMix Writable effects mix, cleared only on success.
 * @param listenerIndex Explicit listener index, or an invalid index for nearest-listener search.
 * @return One for a successful request, or zero if no listener is selected or distance is too
 * large.
 * @pre Snapshot bank, listener count, and screen arrangement index valid initialised storage.
 * Pointers are nonnull, nonoverlapping, and do not overlap snapshot state. Arithmetic and float
 * conversions remain finite and representable. Listener count is at most four.
 * @ghidraAddress USA: 0x8005a038
 */
s32 CalculateSpatialSoundParameters(f32 x,
                                    f32 y,
                                    f32 z,
                                    f32 velocityX,
                                    f32 velocityY,
                                    f32 velocityZ,
                                    f32 *pitchMultiplier,
                                    s32 *volumeFixed16,
                                    s32 *pan,
                                    s32 *effectsMix,
                                    s32 listenerIndex);

#endif
