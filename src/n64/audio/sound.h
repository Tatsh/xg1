#ifndef XG1_SOUND_H
#define XG1_SOUND_H

/**
 * @file
 * Music requests and volumes, the sound effect slot queues, and the callbacks of spatial and
 * positional sound effects.
 */

#include "n64/audio/audiosnapshot.h"
#include "ultratypes.h"

/** Music sequence request bounds and playback worker phases. */
enum {
    MUSIC_TRACK_NONE = -1,   /*!< Request no sequence, including a stop. */
    MUSIC_TRACK_LAST = 15,   /*!< Highest requestable sequence index. */
    MUSIC_PLAYBACK_IDLE = 0, /*!< Start the requested sequence when its index is nonnegative. */
    MUSIC_PLAYBACK_FADING_IN = 1,  /*!< Increase the fixed-point fade level towards full volume. */
    MUSIC_PLAYBACK_PLAYING = 2,    /*!< Preserve playback and process pending volume refreshes. */
    MUSIC_PLAYBACK_FADING_OUT = 3, /*!< Decrease the fade level, then request an SDK stop. */
    MUSIC_PLAYBACK_WAITING_FOR_STOP = 4 /*!< Poll until the SDK player reports AL_STOPPED. */
};

/** Set fixed-point fade increments for stopping and starting music.
 * Durations of zero or one tick use a full-scale step; longer durations are
 * capped at 65536 ticks before computing the step.
 * @param stopTicks Desired number of updates for fade-out.
 * @param startTicks Desired number of updates for fade-in.
 * @ghidraAddress USA: 0x80059218
 */
void SetMusicFadeDurations(s32 stopTicks, s32 startTicks);

/** Request a music sequence, clamping its index to minus one through fifteen.
 * An active worker begins fading out so it can switch to the new request.
 * @param index Requested sequence index; minus one requests silence.
 * @ghidraAddress USA: 0x80059170
 */
void RequestMusicTrack(s32 index);

/** Sound effect request in the pending or the active slot array. */
typedef struct SoundEffectSlot SoundEffectSlot;

/**
 * Lifecycle callback of a sound effect slot.
 *
 * @param event SOUND_EFFECT_CALLBACK_START, SOUND_EFFECT_CALLBACK_UPDATE, or
 *     SOUND_EFFECT_CALLBACK_RELEASE.
 * @param slot The slot of the request. An update callback may change its pitch, volume, pan,
 *     effects mix, and priority.
 * @param userData1 First payload word of the request.
 * @param userData2 Second payload word of the request.
 * @return Non-zero from an update stops the sound. UpdateSoundEffectSlots ignores the result of
 *     the other events.
 */
typedef s32 SoundEffectSlotCallback(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2);

/** Forward a guided projectile's position and velocity to the spatial sound lifecycle service.
 * A zero payload supplies null vectors; the nearest listener is selected.
 * @param event Sound slot lifecycle event forwarded unchanged.
 * @param slot Sound slot forwarded unchanged.
 * @param userData1 Zero or a projectile-slot pointer encoded as a 32-bit payload.
 * @param userData2 Unused second callback payload.
 * @return Result forwarded from the shared spatial lifecycle service.
 * @pre A nonzero payload provides readable position and velocity vectors.
 * @ghidraAddress USA: 0x8005aa34
 */
s32 HandleTrackGuidedProjectileSound(s32 event,
                                     SoundEffectSlot *slot,
                                     u32 userData1,
                                     u32 userData2);

/** Gain used when a positional sound decays after a successful spatial update.
 * @ghidraAddress USA: 0x8004bdd8
 */
extern const f64 g_dDecayingPositionalSoundVolumeGain;

/** Fixed-point volume amount subtracted after applying the decay gain.
 * @ghidraAddress USA: 0x8004bde0
 */
extern const f64 g_dDecayingPositionalSoundVolumeOffset;

/** Maintain a positional sound and decay its volume after a successful spatial update.
 * A null position forwards a silent update without decay. Return minus one once the decayed
 * fixed-point volume is nonpositive; otherwise preserve the lifecycle result.
 * @param event Sound callback event forwarded to the lifecycle service.
 * @param slot Writable sound slot with a signed 16.16 volume.
 * @param userData1 Optional source-position pointer encoded in a callback word.
 * @param userData2 Optional request-handle pointer encoded in a callback word.
 * @return Zero while playing, or minus one when the sound should stop.
 * @pre Nonzero payload words point to valid storage for their respective uses.
 * @ghidraAddress USA: 0x8005aa7c
 */
s32 HandleDecayingPositionalSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2);

/** Sound effect request of 0x30 bytes, copied whole from a pending slot to an active slot. */
struct SoundEffectSlot {
    s32 state;           /*!< A SOUND_EFFECT_SLOT_* state, at 0x0. */
    s32 sample;          /*!< Sound index in the sound effect instrument, 0 through 48, at 0x4. */
    s32 soundId;         /*!< Sound player identifier from alSndpAllocate, at 0x8. */
    f32 pitchMultiplier; /*!< Multiplier of the sample rate of the sound, at 0xc. */
    s32 volumeFixed16;   /*!< Signed 16.16 volume before the master scale, at 0x10. */
    s32 pan;             /*!< Stereo pan, clamped to 0 through 127 and centred at 64, at 0x14. */
    s32 effectsMix;      /*!< Effects mix, clamped to 0 through 127, at 0x18. */
    s32 priority;        /*!< Sound player priority, clamped to 0 through 127, at 0x1c. */
    SoundEffectSlotCallback *callback; /*!< Lifecycle callback, or null, at 0x20. */
    u32 userData1;                     /*!< First callback payload word, at 0x24. */
    u32 userData2;                     /*!< Second callback payload word, at 0x28. */
    s32 requestToken; /*!< Token returned to the caller that queued the request, at 0x2c. */
};

/** Slot counts, slot states, callback events, and menu sample indices of sound effects. */
enum {
    SOUND_EFFECT_SLOT_COUNT = 16, /*!< Number of slots in each of the pending and active arrays. */
    SOUND_EFFECT_SAMPLE_MAX_INDEX = 48, /*!< Highest sample index stored in a queued request. */
    SOUND_EFFECT_SLOT_FREE = 0,         /*!< The slot is unused. */
    SOUND_EFFECT_SLOT_PLAYING = 2,      /*!< The active slot plays and receives updates. */
    SOUND_EFFECT_SLOT_STOPPING = 3, /*!< The active slot was stopped and waits for AL_STOPPED. */
    SOUND_EFFECT_SLOT_PENDING = 4,  /*!< The pending slot waits for a free active slot. */
    SOUND_EFFECT_SLOT_STOP_REQUESTED = 5, /*!< The next update stops the active slot. */
    SOUND_EFFECT_CALLBACK_START = 1,      /*!< The request moved to an active slot. */
    SOUND_EFFECT_CALLBACK_UPDATE = 2,     /*!< Per-update event of a playing slot. */
    SOUND_EFFECT_CALLBACK_RELEASE = 3,    /*!< The sound finished or could not be allocated. */
    /** Menu navigation sample, scaled by the configured volume. */
    SOUND_EFFECT_MENU_NAVIGATE = 39,
    SOUND_EFFECT_MENU_ACCEPT = 40 /*!< Menu accept sample, scaled by the configured volume. */
};

/** Slots of the sounds that play or stop, moved from the pending slots each update.
 * @ghidraAddress USA: 0x8015b518 */
extern SoundEffectSlot g_adActiveSoundEffectSlots[SOUND_EFFECT_SLOT_COUNT];

/** Slots of queued requests, moved to free active slots by UpdateSoundEffectSlots.
 * @ghidraAddress USA: 0x8015b818 */
extern SoundEffectSlot g_adPendingSoundEffectSlots[SOUND_EFFECT_SLOT_COUNT];

/** Stop a request by its token.
 * A playing active slot with the token is marked for a stop on the next update. Otherwise the
 * first live pending slot with the token is freed without a callback.
 * @param identifier Request token to find.
 * @ghidraAddress USA: 0x800597e8 */
void StopSoundEffectRequest(s32 identifier);

/** Unit sound volume in signed 16.16 fixed point. */
enum { SOUND_VOLUME_UNITY_FIXED16 = 1 << 16 /*!< Full-scale signed 16.16 volume. */ };

/** Submit a spatial sound with unit initial volume.
 * @param x Source X position in world units.
 * @param y Source Y position in world units.
 * @param z Source Z position in world units.
 * @param velocityX Source X velocity in snapshot units.
 * @param velocityY Source Y velocity in snapshot units.
 * @param velocityZ Source Z velocity in snapshot units.
 * @param sample Sound sample index.
 * @param listenerIndex Explicit listener index, or invalid index for nearest-listener search.
 * @pre The sound system and listener snapshots are initialized.
 * @ghidraAddress USA: 0x8005a4e8
 */
void PlaySpatialSound(f32 x,
                      f32 y,
                      f32 z,
                      f32 velocityX,
                      f32 velocityY,
                      f32 velocityZ,
                      s32 sample,
                      s32 listenerIndex);

/** Spatialise and queue one sound request with the supplied initial volume.
 * Initial pitch is one, pan is centred at 64, and effects mix starts at zero.
 * Rejected sounds are not queued. The queue's request token is discarded.
 * @param x Source X position in world units.
 * @param y Source Y position in world units.
 * @param z Source Z position in world units.
 * @param velocityX Source X velocity in snapshot units.
 * @param velocityY Source Y velocity in snapshot units.
 * @param velocityZ Source Z velocity in snapshot units.
 * @param sample Sound sample index.
 * @param listenerIndex Explicit listener index, or invalid index for nearest-listener search.
 * @param volumeFixed16 Initial signed volume in 16.16 fixed point.
 * @pre The sound system and listener snapshots are initialized. The sample indexes
 * a readable priority entry if spatial calculation accepts the sound.
 * @ghidraAddress USA: 0x8005a52c
 */
void PlaySpatialSoundWithParameters(f32 x,
                                    f32 y,
                                    f32 z,
                                    f32 velocityX,
                                    f32 velocityY,
                                    f32 velocityZ,
                                    s32 sample,
                                    s32 listenerIndex,
                                    s32 volumeFixed16);

/** Request silence and fade out an active music sequence.
 * @ghidraAddress USA: 0x800591c0
 */
void RequestMusicStop(void);

/** Detach the callback payload of a request by its token.
 * The first live active slot with the token has both payload words cleared. Otherwise the first
 * live pending slot with the token is freed.
 * @param identifier Request token to find.
 * @ghidraAddress USA: 0x800596f4 */
void ClearSoundEffectUserData(s32 identifier);

/** Replace payload words on the first active or pending request with a matching token.
 * Active slots are searched first; free slots with a matching token are skipped. No change
 * occurs if neither array has a live matching request.
 * @param identifier Request token to find.
 * @param userData1 New first callback payload word.
 * @param userData2 New second callback payload word.
 * @ghidraAddress USA: 0x80059770
 */
void SetSoundEffectUserData(s32 identifier, u32 userData1, u32 userData2);

/** Combat projectile carrying the sound position and request handle. */
struct RacerWeaponProjectileCandidate;

/** Request a projectile's spatial sound when a listener enters range.
 * Checks every fifth simulation tick until a sound request succeeds.
 * @param object Projectile with a current position and sound request handle.
 * @ghidraAddress USA: 0x8005ac6c
 */
void UpdateObjectEngineSfx(struct RacerWeaponProjectileCandidate *object);

/** Maintain the sound attached to a combat object.
 * A null object passes no position, velocity, or request handle. Otherwise the
 * projectile supplies its current position, velocity, and request handle. Spatial
 * rejection leaves the sound active.
 * @param event Sound lifecycle event.
 * @param slot Active sound effect slot.
 * @param userData1 Combat object pointer encoded as a callback word.
 * @param userData2 Unused callback payload.
 * @return Sound lifecycle result.
 * @pre The slot is writable and any nonnull combat object is valid.
 * @ghidraAddress USA: 0x8005a9d8
 */
s32 HandleCombatObjectSpatialSound(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2);

/** Request a stationary object's sound while it is near a listener.
 * Checks every fourth simulation tick until a sound request succeeds.
 * @param sample Sound effect sample to request.
 * @param position Readable three-component world position retained by the callback.
 * @param soundHandle Writable request token, negative before a request succeeds.
 * @ghidraAddress USA: 0x8005abe4
 */
void UpdateObjectProxSfx(s32 sample, f32 position[3], s32 *soundHandle);

/** MUSIC_PLAYBACK_* phase of the music playback worker.
 * @ghidraAddress USA: 0x80095d24 */
extern s32 g_nMusicPlaybackControllerState;

/** Sequence index that the worker starts next, or MUSIC_TRACK_NONE.
 * @ghidraAddress USA: 0x80095d2c */
extern s32 g_nRequestedMusicSequenceIndex;

/** Queue a controlled sound effect in the first free pending slot.
 * The sample priority is read before clamping the stored sample index. A newly assigned request
 * token wraps to one after signed overflow; an exhausted queue returns minus one.
 * @param sample Sample index used for priority lookup, then clamped for storage.
 * @param pitchMultiplier Initial playback pitch.
 * @param volumeFixed16 Initial signed 16.16 volume.
 * @param pan Initial stereo pan.
 * @param effectsMix Initial effects mix.
 * @return Request token, or minus one when all pending slots are occupied.
 * @pre Sample indexes a readable priority entry; the pending queue has exclusive access.
 * @ghidraAddress USA: 0x80059584
 */
s32 QueueSoundEffectWithControls(
    s32 sample, f32 pitchMultiplier, s32 volumeFixed16, s32 pan, s32 effectsMix);

/** Monotonic sound request token, reset to one after signed wrap.
 * @ghidraAddress USA: 0x80095d4c
 */
extern s32 g_nNextSoundEffectRequestToken;

/** Per-sample priority copied into newly queued pending slots.
 * @ghidraAddress USA: 0x80095d51
 */
extern const u8 g_abSoundEffectDefaultPriorities[SOUND_EFFECT_SAMPLE_MAX_INDEX + 1];

/** Master music volume in 16.16 fixed point, multiplied with the fade level.
 * @ghidraAddress USA: 0x80095d28 */
extern s32 g_nMusicVolumeScale;

/** Non-zero when the worker must send the music volume to the sequence player.
 * @ghidraAddress USA: 0x80095d3c */
extern s32 g_nMusicVolumeRefreshRequested;

/** Master volume in 16.16 fixed point of every sample except the menu samples.
 * @ghidraAddress USA: 0x80095d40 */
extern s32 g_nGeneralSoundEffectVolumeScale;

/** Non-zero when the next slot update sends the volume of every playing slot.
 * @ghidraAddress USA: 0x80095d44 */
extern s32 g_nSoundEffectVolumeRefreshRequested;

/** Non-zero when the next slot update stops every playing slot, cleared by the update.
 * @ghidraAddress USA: 0x80095d48 */
extern s32 g_nStopAllSoundEffects;

/** Stop every playing sound effect on the next slot update.
 * @ghidraAddress USA: 0x80059884 */
void RequestStopAllSoundEffects(void);

/** Set the master music volume and request a volume refresh.
 * @param volume Master volume in 16.16 fixed point.
 * @ghidraAddress USA: 0x800591fc */
void SetMusicMasterVolume(s32 volume);

/** Set the master volume of the non-menu samples and request a volume refresh.
 * @param volume Master volume in 16.16 fixed point.
 * @ghidraAddress USA: 0x80059868 */
void SetGeneralSoundEffectVolumeScale(s32 volume);

/** Sound effect volume of the live game save in 16.16 fixed point, at the address of its
 * soundEffectVolume field. The menu samples use it as their master volume.
 * @ghidraAddress USA: 0x80167bf4 */
extern s32 g_nConfiguredSoundEffectVolume;

/** Advance the sound effect slots by one update.
 * Finished sounds are released, pending requests move to free active slots, and callbacks update
 * the controls of playing slots. Pitch moves towards its target by at most 0.1, and volume by at
 * most 4096, per update. Changed controls are sent to the sound player.
 * @ghidraAddress USA: 0x80059898 */
void UpdateSoundEffectSlots(void);

/**
 * Request local engine and wind slots and rank nearby nonlocal engines.
 * Finished local racers select nearest-listener search without new sound requests.
 * Strict distance ties favour earlier listeners and racers. Ranking uses a four-engine budget
 * after subtracting local racers. Queue failure preserves the outstanding flag.
 * The original clears only four temporary eligibility entries; unselected indices above three
 * can receive stale stack values.
 * @pre Racer count is zero through eight, listener count is zero through four and does not
 * exceed racer count, and the active audio bank is zero or one. Local profiles select valid
 * engine sample entries. Snapshots, racers, sound arrays, and request services are initialised.
 * Distance arithmetic is finite and squared lengths do not overflow.
 * @ghidraAddress USA: 0x8005b3ac
 */
void UpdateRacerContinuousSounds(void);

/** Queue a sound with lifecycle callback and two unchanged payload words.
 * The first free pending slot receives default controls and a clamped sample index, zero through
 * 48. The callback is dispatched later. Queue failure does not invoke the callback.
 * @param sample Requested sound effect sample, clamped to the supported range.
 * @param callback Slot lifecycle callback forwarded to the pending request.
 * @param userData1 First unchanged callback payload word.
 * @param userData2 Second unchanged callback payload word.
 * @return Allocated request token, or -1 when all sixteen pending slots are occupied.
 * @pre Pending slot storage and the request-token counter are initialised.
 * @ghidraAddress USA: 0x8005963c
 */
s32 QueueCallbackSoundEffect(s32 sample,
                             SoundEffectSlotCallback *callback,
                             u32 userData1,
                             u32 userData2);

#endif
