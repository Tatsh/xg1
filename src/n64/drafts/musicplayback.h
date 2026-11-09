#ifndef XG1_N64_DRAFTS_MUSICPLAYBACK_H
#define XG1_N64_DRAFTS_MUSICPLAYBACK_H

#include "n64/libultra/include/audio.h"
#include "n64/libultra/include/os.h"

/** Music worker phases, independent of the SDK player's playback state. */
enum {
    MUSIC_PLAYBACK_IDLE = 0, /*!< Start the requested sequence when its index is nonnegative. */
    MUSIC_PLAYBACK_FADING_IN = 1,  /*!< Increase the fixed-point fade level towards full volume. */
    MUSIC_PLAYBACK_PLAYING = 2,    /*!< Preserve playback and process pending volume refreshes. */
    MUSIC_PLAYBACK_FADING_OUT = 3, /*!< Decrease the fade level, then request an SDK stop. */
    MUSIC_PLAYBACK_WAITING_FOR_STOP = 4 /*!< Poll until the SDK player reports AL_STOPPED. */
};

/** Current compressed-sequence state, initially the preallocated 248-byte record at 0x8015b398.
 * @ghidraAddress USA: 0x80095d10
 */
extern ALCSeq *g_pMusicCompressedSequence;
/** Fade level in units of 1/65536, normally zero through 65536.
 * Update additions and subtractions wrap at 32 bits before signed threshold tests.
 * @ghidraAddress USA: 0x80095d30
 */
extern s32 g_nMusicFadeLevelFixed16;
/** Fade-out decrement per worker call in units of 1/65536.
 * SetMusicFadeDurations normally configures a positive value from one through 65536.
 * @ghidraAddress USA: 0x80095d34
 */
extern s32 g_nMusicFadeOutStepFixed16;
/** Fade-in increment per worker call in units of 1/65536.
 * SetMusicFadeDurations normally configures a positive value from one through 65536.
 * @ghidraAddress USA: 0x80095d38
 */
extern s32 g_nMusicFadeInStepFixed16;
/** PI request reused by synchronous music sequence transfers.
 * @ghidraAddress USA: 0x80159f58
 */
extern OSIoMesg g_sMusicSequenceDmaMessage;
/** Music headroom multiplier, 0.75 in double precision.
 * @ghidraAddress USA: 0x8004bd08
 */
extern const f64 g_dMusicVolumeAttenuation;
/** Native double coefficient converting two fixed-point volume factors into SDK amplitude.
 * Its value is 7.629161700606345e-06, one ULP below 32767 divided by 2^32.
 * @ghidraAddress USA: 0x8004bd10
 */
extern const f64 g_dMusicVolumeNormalization;
/** Maximum signed SDK sequence volume, 32767 in double precision.
 * @ghidraAddress USA: 0x8004bd18
 */
extern const f64 g_dMusicMaximumVolume;

/** Load requested compressed music, advance fades, wait for stops, and apply volume changes.
 * Idle playback with a nonnegative request captures its sequence address and rounded length.
 * Length rounds up to eight bytes and masks to sixteen bits. Invalidate the current buffer,
 * start PI DMA into the freshly read buffer, and wait for its completion message. Reinitialise
 * the current sequence state, attach it to the current player, start playback, and begin a fade
 * from zero. DMA, message, and SDK errors are not checked by the original routine.
 * Fade-in adds its step and completes above 65535. Fade-out subtracts its step and requests an
 * SDK stop at nonpositive level, then clears the level and waits. Arithmetic wraps at 32 bits.
 * A stopped SDK player returns the worker to idle for the next call. Other worker states do not
 * advance playback. Fade work and sequence start request a volume refresh.
 * A pending refresh multiplies the signed fade level by the native attenuation, then the signed
 * master scale, then the native normalisation. Clamp to zero through 32767, truncate, and pass
 * a signed halfword to the current SDK player. Clear the refresh flag after that call, including
 * changes made by the volume callback itself. Other service changes affect later global reads.
 * @pre Player, sequence, DMA message, queue, directory, and buffers are valid whenever used.
 * A nonnegative request indexes a complete sequence-directory entry. Source and destination
 * cover the masked DMA length. SDK and PI services complete synchronously as expected by the
 * worker, and callback changes preserve valid pointers and directory storage.
 * @ghidraAddress USA: 0x800592e8
 */
void UpdateMusicPlaybackAndFade(void);

#endif
