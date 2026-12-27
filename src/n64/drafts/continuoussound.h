#ifndef XG1_N64_DRAFTS_CONTINUOUSSOUND_H
#define XG1_N64_DRAFTS_CONTINUOUSSOUND_H

#include "n64/sound.h"
#include "n64/spatialsound.h"

/** Racer audio dimensions and sample selectors verified from snapshot and callback code. */
enum {
    CONTINUOUS_SOUND_RACERS = 8,    /*!< Eight double-buffered sources before listener storage. */
    CONTINUOUS_SOUND_VEHICLES = 10, /*!< Maximum vehicle selection count and engine table length. */
    CONTINUOUS_SOUND_REMOTE_ENGINE_SAMPLE = 4, /*!< Generic engine sample for nonlocal racers. */
    CONTINUOUS_SOUND_WIND_SAMPLE = 5, /*!< Wind sample queued for unfinished local racers. */
    CONTINUOUS_SOUND_NO_LISTENER = -1 /*!< Select the nearest listener in the spatial callback. */
};

/** Complete 44-byte racer audio snapshot, written before the active bank changes. */
typedef struct {
    f32 position[3];                /*!< World position copied from the racer origin. */
    AudioMotionVector displacement; /*!< Per-update movement copied from racer offset 0x53c. */
    f32 forwardSpeed;               /*!< Signed speed used for engine volume and pitch. */
    s32 cameraMode;                 /*!< Camera mode used by wind-sound response selection. */
    s32 soundRacerIndex;            /*!< Racer index copied from offset 0x6c4. */
    s32 frontContactFrames;         /*!< Contact updates used to suppress airborne wind. */
    s32 frontContactKind; /*!< Front movement contact kind copied from racer offset 0x33c. */
} AudioRacerSnapshot;

/** Two consecutive snapshots per racer, with an 88-byte racer stride. */
typedef AudioRacerSnapshot AudioRacerSnapshotBanks[SPATIAL_SOUND_BANKS];

/** Eight racer slots with alternating snapshots. @ghidraAddress USA: 0x8015bb18 */
extern AudioRacerSnapshotBanks g_adAudioRacerSnapshots[CONTINUOUS_SOUND_RACERS];
/** Explicit listener indices, or -1 for nearest-listener search.
 * @ghidraAddress USA: 0x8015bfb8
 */
extern s32 g_anRacerSoundListeners[CONTINUOUS_SOUND_RACERS];
/** Nonzero after requesting an engine slot, cleared by the release callback.
 * Queue failure does not clear the request flag. @ghidraAddress USA: 0x8015bfd8
 */
extern s32 g_anRacerEngineSoundRequested[CONTINUOUS_SOUND_RACERS];
/** Engine eligibility values read by the engine callback, normally zero or one.
 * @ghidraAddress USA: 0x8015bff8
 */
extern s32 g_anRacerEngineSoundEnabled[CONTINUOUS_SOUND_RACERS];
/** Nonzero after requesting a wind slot, cleared by its release callback.
 * @ghidraAddress USA: 0x8015c018
 */
extern s32 g_anRacerWindSoundRequested[CONTINUOUS_SOUND_RACERS];
/** Engine sample selectors indexed by the local entrant's vehicle index.
 * @pre The vehicle index is zero through nine.
 * @ghidraAddress USA: 0x80095f18
 */
extern const s32 g_anVehicleEngineSoundSamples[CONTINUOUS_SOUND_VEHICLES];
/** Initial four-entry ranking distance, in world units. @ghidraAddress USA: 0x8004be78 */
extern const f32 g_flContinuousSoundRankingDistance;
/** Initial nearest-listener distance, in world units. @ghidraAddress USA: 0x8004be7c */
extern const f32 g_flContinuousSoundListenerDistance;

/** Engine-slot lifecycle callback for a racer audio snapshot.
 * Start sets pitch 1, zero volume and mix, centre pan, and priority 127. Release clears only
 * the request flag. Update spatialises eligible engines using speed-derived volume and pitch,
 * reducing local first-person volume to three-quarters before spatialisation. Ineligible
 * engines reduce volume by 2048 in 16.16 units, floored at zero. Eligible engines limit
 * increases to 2048 per update and apply decreases immediately. A silent nonlocal engine
 * clears eligibility and requests removal.
 * @param event Slot lifecycle event from the sound dispatcher.
 * @param slot Writable, initialised sound slot; start supplies initial controls.
 * @param userData1 Unused callback payload.
 * @param userData2 Racer index from zero through seven.
 * @return Zero to retain the slot, or -1 for a silent nonlocal engine.
 * @pre Audio snapshots, listener mapping, and spatial services are initialised. The active bank
 * is zero or one; viewport count is zero through four. Speed and floating-point intermediates
 * are finite and integer volume arithmetic does not overflow. Slot storage does not overlap
 * snapshots, listener mapping, or callback flags.
 * @ghidraAddress USA: 0x8005acf8
 */
SoundEffectSlotCallback HandleRacerEngineSound;

/** Wind-slot lifecycle callback for a local racer audio snapshot.
 * Start sets pitch 2, zero volume and mix, centre pan, and priority 127. Update derives
 * pitch and volume targets from displacement length after six front-contact updates.
 * Contact kinds zero, one, and the velocity-contact kind select the two response curves;
 * other kinds retain the current pitch target and fade volume. First-person mode scales
 * target volume by four-thirds. Controls use seven previous parts and one target part.
 * Update clears effects mix and adds the current layout's signed offset to centre pan.
 * Release clears the request flag and then performs the same update.
 * @param event Slot lifecycle event; release clears the outstanding request flag.
 * @param slot Writable sound slot with controls initialised on start.
 * @param userData1 Unused callback payload.
 * @param userData2 Local racer and listener index, zero through three.
 * @return Zero for all recognised lifecycle events and other event values.
 * @pre The audio bank and local racer index address initialised snapshot and pan tables.
 * Floating-point arithmetic is finite and signed volume smoothing does not overflow.
 * @ghidraAddress USA: 0x8005aff8
 */
SoundEffectSlotCallback HandleRacerWindSound;

#endif
