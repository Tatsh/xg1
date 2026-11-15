#ifndef XG1_SOUND_H
#define XG1_SOUND_H

#include "n64/audiosnapshot.h"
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

typedef struct SoundEffectSlot SoundEffectSlot;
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

struct SoundEffectSlot {
    s32 state;
    s32 sample;
    s32 soundId;
    f32 pitchMultiplier;
    s32 volumeFixed16;
    s32 pan;
    s32 effectsMix;
    s32 priority;
    SoundEffectSlotCallback *callback;
    u32 userData1;
    u32 userData2;
    s32 requestToken;
};

enum {
    SOUND_EFFECT_SLOT_COUNT = 16,
    SOUND_EFFECT_SAMPLE_MAX_INDEX = 48, /*!< Highest sample index stored in a queued request. */
    SOUND_EFFECT_SLOT_FREE = 0,
    SOUND_EFFECT_SLOT_PLAYING = 2,
    SOUND_EFFECT_SLOT_STOPPING = 3,
    SOUND_EFFECT_SLOT_PENDING = 4,
    SOUND_EFFECT_SLOT_STOP_REQUESTED = 5,
    SOUND_EFFECT_CALLBACK_START = 1,
    SOUND_EFFECT_CALLBACK_UPDATE = 2,
    SOUND_EFFECT_CALLBACK_RELEASE = 3,
    SOUND_EFFECT_MENU_NAVIGATE = 39,
    SOUND_EFFECT_MENU_ACCEPT = 40
};

/** @ghidraAddress USA: 0x8015b518 */
extern SoundEffectSlot g_adActiveSoundEffectSlots[SOUND_EFFECT_SLOT_COUNT];

/** @ghidraAddress USA: 0x8015b818 */
extern SoundEffectSlot g_adPendingSoundEffectSlots[SOUND_EFFECT_SLOT_COUNT];

/** @ghidraAddress USA: 0x800597e8 */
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

/** @ghidraAddress USA: 0x800596f4 */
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

/** @ghidraAddress USA: 0x80095d24 */
extern s32 g_nMusicPlaybackControllerState;

/** @ghidraAddress USA: 0x80095d2c */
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

/** @ghidraAddress USA: 0x80095d28 */
extern s32 g_nMusicVolumeScale;

/** @ghidraAddress USA: 0x80095d3c */
extern s32 g_nMusicVolumeRefreshRequested;

/** @ghidraAddress USA: 0x80095d40 */
extern s32 g_nGeneralSoundEffectVolumeScale;

/** @ghidraAddress USA: 0x80095d44 */
extern s32 g_nSoundEffectVolumeRefreshRequested;

/** @ghidraAddress USA: 0x80095d48 */
extern s32 g_nStopAllSoundEffects;

/** @ghidraAddress USA: 0x80059884 */
void RequestStopAllSoundEffects(void);

/** @ghidraAddress USA: 0x800591fc */
void SetMusicMasterVolume(s32 volume);

/** @ghidraAddress USA: 0x80059868 */
void SetGeneralSoundEffectVolumeScale(s32 volume);

/** @ghidraAddress USA: 0x80167bf4 */
extern s32 g_nConfiguredSoundEffectVolume;

/** @ghidraAddress USA: 0x80059898 */
void UpdateSoundEffectSlots(void);

/**
 * Request local engine and wind slots and rank nearby nonlocal engines.
 * Finished local racers select nearest-listener search without new sound requests.
 * Strict distance ties favour earlier listeners and racers. Ranking uses a four-engine budget
 * after subtracting local racers. Queue failure preserves the outstanding flag.
 * The original clears only four temporary eligibility entries; unselected indices above three
 * can receive stale stack values. This unfinished draft preserves the partial initialisation.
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
