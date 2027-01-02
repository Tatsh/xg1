#ifndef XG1_N64_TRACKSELECTIONUPDATE_H
#define XG1_N64_TRACKSELECTIONUPDATE_H

/**
 * @file
 * Per-frame input and animation of the track selection screen and its locked track password
 * handler.
 */

#include "common/sceneanimation.h"
#include "n64/audio/sound.h"
#include "n64/frontend/textentry.h"
#include "n64/frontend/trackitem.h"
#include "n64/libultra/include/io.h"
#include "n64/race/raceconfiguration.h"
#include "n64/results/postraceresults.h"
#include "n64/tournament/tournamentroster.h"

/** Track-menu input, transitions, and fixed-point animation parameters. */
enum {
    TRACK_SELECTION_INPUT_DELAY = 16,      /*!< Updates before menu-entry input begins. */
    TRACK_SELECTION_FIRST_TRACK_ENTRY = 4, /*!< First normal track entry after categories. */
    TRACK_SELECTION_END_TRACK_ENTRY = 16,  /*!< Exclusive end of normal track entries. */
    TRACK_SELECTION_OPEN_STYLE = 5,   /*!< Opening transition style passed to the menu system. */
    TRACK_SELECTION_OPEN_STEP = 6,    /*!< Opening transition speed. */
    TRACK_SELECTION_CLOSE_STYLE = 2,  /*!< Forward transition closing style. */
    TRACK_SELECTION_CANCEL_STYLE = 3, /*!< Backward transition closing style. */
    TRACK_SELECTION_CLOSE_STEP = 4,   /*!< Closing transition speed. */
    TRACK_SELECTION_TRANSITION_WHITE = 0xffffff, /*!< White transition RGB colour. */
    TRACK_SELECTION_PASSWORD_PROMPT = 140, /*!< Localised progress-password prompt identifier. */
    TRACK_SELECTION_PASSWORD_LENGTH = 8,   /*!< Maximum password characters before termination. */
    TRACK_SELECTION_SOUND_VOLUME = 0xa000, /*!< Menu sound gain in 16.16 units. */
    TRACK_SELECTION_SOUND_PAN = 64,        /*!< Centred sound pan. */
    TRACK_SELECTION_PASSWORD_FAILURE_SOUND = 41,       /*!< Rejected password feedback sample. */
    TRACK_SELECTION_PASSWORD_FAILURE_VOLUME = 0x10000, /*!< Full 16.16 sound gain. */
    TRACK_SELECTION_PASSWORD_FAILURE_BANNER = 142,     /*!< Localised rejection message. */
    TRACK_SELECTION_PASSWORD_BANNER_RED = 255,         /*!< Initial red banner colour. */
    TRACK_SELECTION_OPACITY_ONE = 65536,               /*!< Full preview opacity in 16.16 units. */
    TRACK_SELECTION_FADE_STEP = 4096, /*!< Incoming and outgoing preview opacity step. */
    TRACK_SELECTION_EMPTY_FADE_STEP =
        6144, /*!< Opacity reduction while the current track is absent. */
    TRACK_SELECTION_TITLE_EXPANDED_Y = 184 << 16, /*!< Title position with an expanded category. */
    TRACK_SELECTION_TITLE_CLOSED_Y = 210 << 16,   /*!< Title position with collapsed categories. */
    TRACK_SELECTION_SMOOTH_WEIGHT = 11,  /*!< Previous position weight in title smoothing. */
    TRACK_SELECTION_SMOOTH_DIVISOR = 12, /*!< Divisor for weighted title position. */
    TRACK_SELECTION_SNAP_DISTANCE = 256 /*!< Distance below which title position snaps to target. */
};

/** Target title Y in 16.16 units; expansion state is read on every evaluation. */
#define TRACK_SELECTION_TITLE_TARGET_Y                                                             \
    (g_nExpandedTrackCategory >= 0 ? TRACK_SELECTION_TITLE_EXPANDED_Y :                            \
                                     TRACK_SELECTION_TITLE_CLOSED_Y)
/**
 * Absolute value using the original nonnegative comparison; argument may be evaluated twice.
 *
 * @param value The value.
 */
#define TRACK_SELECTION_ABS(value) ((value) >= 0 ? (value) : -(value))

/** Vehicle selection menu descriptor, used after track confirmation.
 * @ghidraAddress USA: 0x8010d1dc
 */
extern MenuScreenDescriptor g_sVehicleSelectionScreen;
/** Post-race results descriptor, recognised as a cancellable track-menu origin.
 * @ghidraAddress USA: 0x8010d1f0
 */
extern MenuScreenDescriptor g_sPostRaceResultsScreen;
/** Screen active before the menu transition; controls track-menu cancellation.
 * @ghidraAddress USA: 0x8009619c
 */
extern MenuScreenDescriptor *g_pFrontendScreenBeforeTransition;
/** Previous fully visible preview track, or -1 when its fade has completed.
 * @ghidraAddress USA: 0x8017a9e8
 */
extern s32 g_nTrackSelectionOutgoingPreviewTrack;
/** Animated title Y coordinate in 16.16 units.
 * @ghidraAddress USA: 0x8017a9f8
 */
extern s32 g_nTrackSelectionTitleYFixed16;
/** Number of completed track-menu updates, initialised to zero on entry.
 * @ghidraAddress USA: 0x8017a9fc
 */
extern s32 g_nTrackSelectionFrame;
/** Current normal-track preview index, or -1 outside normal track entries.
 * @ghidraAddress USA: 0x8017aa00
 */
extern s32 g_nTrackSelectionPreviewTrack;
/** Current preview opacity, normally 0..65536 in 16.16 units.
 * @ghidraAddress USA: 0x8017aa04
 */
extern s32 g_nTrackSelectionPreviewOpacity;
/** Previous preview opacity, normally 0..65536 in 16.16 units.
 * @ghidraAddress USA: 0x8017aa08
 */
extern s32 g_nTrackSelectionOutgoingPreviewOpacity;

/** Apply an accepted password to the track index encoded in context.
 * Rejected passwords trigger the original error feedback; cancellation does not change selection.
 * @param accepted Nonzero when text entry was confirmed.
 * @param context Track index encoded as an N64 pointer-sized integer.
 * @ghidraAddress USA: 0x800e20ec
 */
void HandleLockedTrackPasswordResult(s32 accepted, void *context);

/** Process track confirmation or cancellation and advance title and preview animations.
 * Input processing starts after sixteen updates, including updates without focus. Confirmation
 * changes the selected track only when unlocked or in mode five. Locked normal tracks open an
 * eight-character password dialog. Only normal entries 4..15 supply record previews. A fully
 * visible outgoing preview fades independently after selection changes.
 * @param input Controller input array, including the active controller port.
 * @param active Nonzero when the screen may process confirmation or cancellation.
 * @pre Menu entries, track records, scene playback, and menu descriptors are initialised.
 * Selected entry values index valid records. Animation arithmetic remains representable.
 * @ghidraAddress USA: 0x800df9bc
 */
void UpdateTrackSelectionMenu(MenuControllerInput *input, s32 active);

#endif
