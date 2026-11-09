#ifndef XG1_N64_DRAFTS_SCHEDULEDANIMATIONLOAD_H
#define XG1_N64_DRAFTS_SCHEDULEDANIMATIONLOAD_H

#include "n64/drafts/orderedanimation.h"
#include "n64/litparticleupdate.h"

/** Schedule limits, resource selection, playback mode, and initial observation time. */
enum {
    SCHEDULED_ANIMATION_TRACK_COUNT = 12,    /*!< Ordinary tracks accepted by the loader. */
    SCHEDULED_ANIMATION_RESOURCE_OFFSET = 3, /*!< Presentation selection added to the track. */
    SCHEDULED_ANIMATION_TABLE_CAPACITY = 8,  /*!< Pointer and flag storage before the next table. */
    SCHEDULED_ANIMATION_LIMIT = 6, /*!< Maximum loaded sequences, including inactive sequences. */
    SCHEDULED_ANIMATION_EMITTER_COUNT = 2, /*!< First two loaded sequences can create emitters. */
    SCHEDULED_ANIMATION_EMITTER_TRACK = 3, /*!< Track whose scheduled models create emitters. */
    SCHEDULED_ANIMATION_LOOP = 1,          /*!< Looping mode starts playback immediately. */
    SCHEDULED_ANIMATION_UNOBSERVED_TICK = -65536 /*!< Initial visibility and update ticks. */
};

/**
 * Writable 36-byte relocated schedule record. A null data pointer terminates the list.
 * The three bytes following the visibility mask remain unfinished serialized storage.
 */
typedef struct {
    SceneAnimationData *data; /*!< Relocated animation data, or null for the list terminator. */
    s32 maximumViewportCount; /*!< Skip when the active viewport count exceeds this value. */
    f32 origin[3]; /*!< World origin subtracted from animation positions after axis conversion. */
    f32 visibilityDistanceScale; /*!< Multiplier of the camera far distance before squaring. */
    s32 playbackMode;            /*!< Zero stops at the end; one loops; other values do neither. */
    u8 pathSectionMask;  /*!< Bit for the camera path section, clamped to a minimum section of one.
                          */
    u8 unrecovered1d[3]; /*!< Serialized bytes 0x1d..0x1f with no verified consumer. */
    s32 startupDelay;    /*!< Positive delay decremented before playback advances. */
} ScheduledSceneAnimationRecord;

/**
 * Serialized 32-byte kind-13 particle-emitter record. Unread stream parameters are unfinished,
 * not inferred alignment. The constructor returns the complete record length even on failure.
 */
typedef struct {
    u8 kind;               /*!< Scene-stream dispatcher kind, thirteen for this emitter. */
    u8 unrecovered01;      /*!< Unread serialized parameter at byte one. */
    s16 launchVelocity[3]; /*!< Signed world-axis components scaled by 1/32 at construction. */
    s32 position[3];       /*!< World origin before conversion to float. */
    s32 size; /*!< Render size converted to float, then scaled by 1/1024 in double precision. */
    u8 unrecovered18;    /*!< Unread serialized parameter preceding RGB at 0x18. */
    u8 color[3];         /*!< RGB used for the ambient and directional light. */
    u8 unrecovered1c[4]; /*!< Unread final serialized word at 0x1c. */
} LitTrackParticleEmitterRecord;

/** Allocated full states; the loader overwrites only entries below the loaded count.
 * @ghidraAddress USA: 0x8017aec8
 */
extern SceneAnimationRenderState
    *g_apScheduledSceneAnimationStates[SCHEDULED_ANIMATION_TABLE_CAPACITY];
/** Writable records selected from the relocated resource, retaining pointers beyond the count.
 * @ghidraAddress USA: 0x8017aee8
 */
extern ScheduledSceneAnimationRecord
    *g_apScheduledSceneAnimationDescriptors[SCHEDULED_ANIMATION_TABLE_CAPACITY];
/** Nonzero permits sequence updates and rendering; the loader tests playback mode for one.
 * @ghidraAddress USA: 0x8017af08
 */
extern s32 g_anScheduledSceneAnimationPlaybackEnabled[SCHEDULED_ANIMATION_TABLE_CAPACITY];
/** Last visibility ticks, initially far enough in the past to prevent immediate reactivation.
 * @ghidraAddress USA: 0x8017af28
 */
extern s32 g_anScheduledSceneAnimationLastVisibleTick[SCHEDULED_ANIMATION_TABLE_CAPACITY];
/** Last update ticks for the six possible loaded states.
 * @ghidraAddress USA: 0x8017af48
 */
extern s32 g_anScheduledSceneAnimationLastUpdateTick[SCHEDULED_ANIMATION_LIMIT];
/** Last allocated scene pointers after the first two special-track emitter creation calls.
 * @ghidraAddress USA: 0x8017af60
 */
extern LitTrackParticleEmitter
    *g_apScheduledSceneAnimationEmitters[SCHEDULED_ANIMATION_EMITTER_COUNT];
/** Number of successfully visited eligible schedule records, from zero through six.
 * @ghidraAddress USA: 0x8017af68
 */
extern s32 g_nScheduledSceneAnimationCount;
/** Complete kind-13 record copied before its velocity and position are replaced.
 * @ghidraAddress USA: 0x8009edf0
 */
extern const LitTrackParticleEmitterRecord g_adScheduledAnimationEmitterTemplate;
/** Scale from model forward direction to signed emitter-record velocity, equal to 96.
 * @ghidraAddress USA: 0x8009ee10
 */
extern const f64 g_dScheduledAnimationEmitterVelocityScale;
/** Forward displacement from the converted integer origin in world units, equal to 24.
 * @ghidraAddress USA: 0x8009ee18
 */
extern const f64 g_dScheduledAnimationEmitterForwardOffset;

/**
 * Load at most six viewport-compatible schedules and optionally create two linked emitters.
 * Always clear the loaded count and both emitter pointers, even for an invalid track index.
 * @param trackIndex Track index zero through eleven; other unsigned values load nothing.
 * @pre The presentation resource has a readable null-terminated record list. Arena allocation
 * succeeds and animation data is valid. On track three, each of the first two loaded states
 * has an active spinning-up slot, and the descriptor table at that slot index is readable.
 * The ROM uses the slot index for the descriptor, even when it differs from the sequence index.
 * Converted coordinates and velocities fit signed 32-bit integers before velocity narrowing.
 * Emitter creation updates the last-allocated scene pointer; allocation failure can retain a
 * previous pointer. The loader does not inspect the constructor result or add failure guards.
 * @ghidraAddress USA: 0x800fb668
 */
void LoadScheduledSceneAnimationSequences(s32 trackIndex);

/**
 * Load presentation resources and return the selected relocated animation schedule.
 * Clear fifteen model display-list pointers while preserving their flags. Selections zero,
 * one, and two clear the local-player count, load ten racer models and seven shared models,
 * create a detached heat pool, capture its published object and tick, and perform sixty
 * direct updates. Each update rereads the current heat pointer and callback. Decode scrolling
 * images while detached, then clear detached mode without restoring its previous value.
 * Other selections clear heat and scrolling-image pointers but preserve their tick, racer
 * models, local-player count, and detached mode. Only selections zero and two replace the
 * layered-image atlas; other selections preserve it. Selections twelve, six, and thirteen or
 * fourteen load their corresponding model roots in that order. Thirteen does not read or
 * return its schedule. Always publish current model-slot eleven as the swaying-prop geometry.
 * @param selection Presentation selector, or scheduled track index plus three.
 * @return Relocated schedule for selections six, twelve, or fourteen; null otherwise.
 * @pre Resource and scene services are initialised, allocations succeed, and relocated asset
 * roots provide their verified model/schedule prefixes. Heat initialisation publishes a valid
 * object, and each of its sixty callbacks is callable. Decoding destinations provide the
 * requested sizes. Services may mutate globals; reads follow the original call order.
 * @ghidraAddress USA: 0x800f7ca8
 */
ScheduledSceneAnimationRecord *LoadScenePresentationResources(s32 selection);
/**
 * Clear the animation header and selected fields of all twenty-four slots.
 * @param state Writable header of a complete animation allocation with all slots.
 * @ghidraAddress USA: 0x800f5e60
 */
void ResetSceneAnimationState(SceneAnimationState *state);
/**
 * Attach animation data, reset counters, clear active flags, and assign its object records.
 * @param data Readable relocated animation data, or null for no changes.
 * @param state Writable header of a complete animation allocation with all slots.
 * @pre Nonnull data has valid object records and frame/key references.
 * @ghidraAddress USA: 0x800f62c4
 */
void InitializeSceneAnimationState(SceneAnimationData *data, SceneAnimationState *state);
/**
 * Create an eight-particle emitter, unless the scene player limit or allocation prevents it.
 * @param record Readable complete serialized emitter record with representable coordinates.
 * @param initiallyEnabled Nonzero initialises emission as continuous; zero disables spawning.
 * @return Record length, 32, including the paths without allocation.
 * @pre Scene allocation, track collision, and lighting dependencies are initialised.
 * @ghidraAddress USA: 0x80102a78
 */
s32 CreateLitTrackParticleEmitter(LitTrackParticleEmitterRecord *record, s32 initiallyEnabled);

#endif
