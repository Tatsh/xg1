#ifndef XG1_N64_PLAYLISTUPDATE_H
#define XG1_N64_PLAYLISTUPDATE_H

/**
 * @file
 * Presentation sequence, transition constants, and the per-frame update of the scene playlist.
 */

#include "n64/frontend/menu.h"
#include "n64/scene/lensflarerender.h"
#include "n64/scene/playlistrender.h"

/** Sequence bounds, fixed-point thresholds, flare handling, and menu exit parameters. */
enum {
    PLAYLIST_UPDATE_SEQUENCE_COUNT = 14, /*!< Entries in the ordered presentation sequence. */
    PLAYLIST_UPDATE_REPEAT_FIRST =
        4, /*!< First repeated sequence entry during frontend playback. */
    PLAYLIST_UPDATE_REPEAT_LIMIT = 13,  /*!< Next sequence index that triggers the repeat test. */
    PLAYLIST_UPDATE_FIXED_ONE = 65536,  /*!< Complete transition in units of 1/65536. */
    PLAYLIST_UPDATE_FIXED_LAST = 65535, /*!< Largest incomplete transition value. */
    PLAYLIST_UPDATE_HALF_FADE = 32768,  /*!< Flare occlusion starts strictly above this value. */
    PLAYLIST_UPDATE_TEXT_START_SEQUENCE = 4, /*!< Sequence active when the text clock starts. */
    PLAYLIST_UPDATE_TEXT_START = 16 * 65536, /*!< First clock value suppressing a new overlay. */
    PLAYLIST_UPDATE_TEXT_SPAN = 10 * 65536,  /*!< Clock interval suppressing new overlays. */
    PLAYLIST_UPDATE_TEXT_END = 26 * 65536,   /*!< Exclusive end of the full text presentation. */
    PLAYLIST_UPDATE_TEXT_STEP = 364, /*!< Text-clock increment per update, in units of 1/65536. */
    PLAYLIST_UPDATE_FLARE_KIND = 42, /*!< Slot kind bound to a lens-flare source. */
    PLAYLIST_UPDATE_OCCLUDED = 1,    /*!< Occlusion byte assigned to outgoing view zero. */
    PLAYLIST_UPDATE_EXIT_SOUND = 40, /*!< Frontend exit sound identifier. */
    PLAYLIST_UPDATE_EXIT_VOLUME = 0xa000, /*!< Exit sound volume in units of 1/65536. */
    PLAYLIST_UPDATE_EXIT_PAN = 64,        /*!< Centred exit sound pan. */
    PLAYLIST_UPDATE_OPEN_STYLE = 5,       /*!< Opening transition style for the mode screen. */
    PLAYLIST_UPDATE_OPEN_STEP = 6,        /*!< Opening transition increment. */
    PLAYLIST_UPDATE_CLOSE_STYLE = 2,      /*!< Closing transition style. */
    PLAYLIST_UPDATE_CLOSE_STEP = 4,       /*!< Closing transition increment. */
    PLAYLIST_UPDATE_TRANSITION_COLOR = 0xffffff /*!< White transition RGB. */
};

/** Half an animation frame advanced per presentation update. */
#define PLAYLIST_UPDATE_FRAME_STEP 0.5f
/** Pitch multiplier for the frontend exit sound. */
#define PLAYLIST_UPDATE_EXIT_PITCH 1.0f

/** Sixteen-byte sequence entry selecting animation, transition, and overlay behaviour. */
typedef struct {
    s32 animationIndex;        /*!< Index in the seven loaded animation records. */
    s32 transitionPattern;     /*!< Wipe pattern used for the outgoing animation. */
    s32 transitionStepFixed16; /*!< Positive fade increment in units of 1/65536. */
    s32 overlayEnabled;        /*!< Overlay flag used outside the text suppression interval. */
} ScenePlaylistSequenceEntry;

/** Ordered presentation sequence, including the intro and repeated animation entries.
 * @ghidraAddress USA: 0x8010b720
 */
extern ScenePlaylistSequenceEntry g_adScenePlaylistSequence[PLAYLIST_UPDATE_SEQUENCE_COUNT];
/** Current sequence position, distinct from the loaded animation index.
 * @ghidraAddress USA: 0x8017a8f0
 */
extern s32 g_nScenePlaylistSequenceIndex;
/** Current outgoing fade increment, in units of 1/65536.
 * @ghidraAddress USA: 0x8017a904
 */
extern s32 g_nScenePlaylistTransitionStepFixed16;
/** Number of presentation updates since initialisation.
 * @ghidraAddress USA: 0x8017a910
 */
extern s32 g_nScenePlaylistUpdateCount;

/**
 * Advance current, outgoing, and overlay animations and manage sequence transitions.
 * Recheck the outgoing index after its animation callback. Fade progress increases by the
 * lesser of its step and remaining distance to one; no lower clamp is applied. After half
 * fade, occlude outgoing flare view zero. At completion also clear visibility/projected-visible,
 * discard the outgoing index, and optionally start the text clock at sequence four.
 * Begin the next sequence near the current animation's end, using integer half-fade duration
 * plus one frame. Swap the sound-channel offsets, preserve outgoing settings, select the next
 * animation, and seek frame zero with slot rebuilding. Frontend playback may repeat at index
 * four until the text clock finishes. Completed standalone playback can start an attract race.
 * Overlay animation always advances and loops. When exits are enabled, A or Start on the active
 * controller requests the mode screen. Finally increment counters and copy the menu worker tick.
 * @param inputs Readable controller-input array; may be null when allowExit is zero.
 * @param allowExit Nonzero permits controller exits and an attract race at sequence completion.
 * @pre Current and outgoing animation indices are valid whenever used. Animation pointers and
 * kind-42 bound flare pointers are valid throughout callbacks. Sequence fade divisors are nonzero;
 * counter arithmetic fits signed 32 bits. Callback changes preserve valid state and storage.
 * @ghidraAddress USA: 0x800d7b4c
 */
void UpdateScenePlaylistPresentation(MenuControllerInput *inputs, s32 allowExit);

#endif
