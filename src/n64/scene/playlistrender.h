#ifndef XG1_PLAYLISTRENDER_H
#define XG1_PLAYLISTRENDER_H

/**
 * @file
 * Playback state, text timing, and rendering of the scene playlist entries and timed text.
 */

#include "n64/audio/playlistsound.h"
#include "n64/resource/localization.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

/** Text clock arithmetic, line selection, text layout and colours, and the empty transition. */
enum {
    PLAYLIST_TEXT_FIXED_ONE = 65536,          /*!< One text-clock unit or complete fade, 16.16. */
    PLAYLIST_TEXT_HALF_PHASE = 32768,         /*!< Phase at which a line stops fading in. */
    PLAYLIST_TEXT_FRACTION_MASK = 65535,      /*!< Fractional phase bits of the text clock. */
    PLAYLIST_TEXT_SLIDING_COUNT = 18,         /*!< Sliding line pairs, one per clock unit. */
    PLAYLIST_TEXT_END = 26,                   /*!< Clock units at which the text ends. */
    PLAYLIST_TEXT_SKIPPED_PAIR = 21,          /*!< Static line pair replaced by the next pair. */
    PLAYLIST_TEXT_FIRST_LINE_ID = 41,         /*!< Localised text of pair zero's first line. */
    PLAYLIST_TEXT_SECOND_LINE_ID = 42,        /*!< Localised text of pair zero's second line. */
    PLAYLIST_TEXT_ALPHA_DIVISOR = 32,         /*!< Divisor converting the fade phase to alpha. */
    PLAYLIST_TEXT_OPAQUE = 255,               /*!< Largest text alpha. */
    PLAYLIST_TEXT_SLIDE_RATE_NUMERATOR = 9,   /*!< Numerator of the slide phase rate. */
    PLAYLIST_TEXT_SLIDE_RATE_DENOMINATOR = 8, /*!< Divisor of the slide phase rate. */
    PLAYLIST_TEXT_SECOND_LINE_DELAY = 8192,   /*!< Slide phase delay of the second line. */
    PLAYLIST_TEXT_LARGE_FONT = 16,            /*!< Font height of the large lines. */
    PLAYLIST_TEXT_SMALL_FONT = 13,            /*!< Font height of the small static line. */
    PLAYLIST_TEXT_SLIDING_FIRST_Y = 190,      /*!< Screen Y of the first sliding line. */
    PLAYLIST_TEXT_SLIDING_SECOND_Y = 214,     /*!< Screen Y of the second sliding line. */
    PLAYLIST_TEXT_STATIC_FIRST_Y = 48,        /*!< Screen Y of the first static line. */
    PLAYLIST_TEXT_STATIC_SECOND_Y = 80,       /*!< Screen Y of the second static line. */
    PLAYLIST_TEXT_WIDTH = 320,                /*!< Text box and screen width in pixels. */
    PLAYLIST_TEXT_HEIGHT = 240,               /*!< Text box height in pixels. */
    PLAYLIST_TEXT_WHITE = 0xffffff,           /*!< Text RGB. */
    PLAYLIST_TEXT_LIGHT_SHADOW = 0xc0c0c0,    /*!< Shadow RGB of the sliding lines. */
    PLAYLIST_TEXT_DARK_SHADOW = 0x808080,     /*!< Shadow RGB of the static lines. */
    PLAYLIST_TRANSITION_NONE = -1 /*!< No outgoing entry, no transition, or a stopped clock. */
};

/**
 * Slide offset lost per unit of slide phase.
 * @ghidraAddress USA: 0x8009df8c
 */
#define PLAYLIST_TEXT_SLIDE_SCALE (1.0f / 64.0f)
/**
 * Slide distance before cubing, at slide phase zero.
 * @ghidraAddress USA: 0x8009df90
 */
#define PLAYLIST_TEXT_SLIDE_DISTANCE 256.0f
/**
 * Scale of the cubed slide distance, giving a horizontal offset of 256 pixels at the start.
 * @ghidraAddress USA: 0x8009df94
 */
#define PLAYLIST_TEXT_CUBIC_SCALE (1.0f / 65536.0f)

/**
 * Animation record index of the current playlist entry.
 * @ghidraAddress USA: 0x8017a8f4
 */
extern s32 g_nScenePlaylistCurrentEntry;
/**
 * Non-zero when the current entry draws the playlist overlay.
 * @ghidraAddress USA: 0x8017a8f8
 */
extern s32 g_nScenePlaylistCurrentOverlayEnabled;
/**
 * Animation record index of the entry fading out, or PLAYLIST_TRANSITION_NONE.
 * @ghidraAddress USA: 0x8017a8fc
 */
extern s32 g_nScenePlaylistOutgoingEntry;
/**
 * Progress of the outgoing fade in units of 1/65536, 65536 when complete.
 * @ghidraAddress USA: 0x8017a900
 */
extern s32 g_nScenePlaylistTransitionProgressFixed16;
/**
 * Screen transition pattern of the outgoing entry, or PLAYLIST_TRANSITION_NONE.
 * @ghidraAddress USA: 0x8017a908
 */
extern s32 g_nScenePlaylistOutgoingTransitionPattern;
/**
 * Overlay flag of the outgoing entry, copied from the current flag when the fade starts.
 * @ghidraAddress USA: 0x8017a90c
 */
extern s32 g_nScenePlaylistOutgoingOverlayEnabled;
/**
 * Text clock in 16.16 line-pair units, or negative while stopped.
 * @ghidraAddress USA: 0x8017a914
 */
extern s32 g_nScenePlaylistTextClockFixed16;
/**
 * First sound channel of the current entry, zero or four.
 * @ghidraAddress USA: 0x8017a92c
 */
extern s32 g_nScenePlaylistCurrentSoundChannelOffset;
/**
 * First sound channel of the outgoing entry, zero or four.
 * @ghidraAddress USA: 0x8017a930
 */
extern s32 g_nScenePlaylistOutgoingSoundChannelOffset;

/**
 * Draw one playlist entry with its titles, lens flares, and optional overlay.
 * Publish the transition progress and pattern to the screen transition, set the fog, and update
 * and draw the animation slots. Animation record zero draws the trademark and fades in the first
 * title one glyph per frame after frame 90. Record six fades in the entry sprite and the second
 * title after frame 138. While the progress is at most 0xdfff, draw the lens flare of each active
 * oriented kind-42 slot in view zero.
 * @param animation Animation state of the entry.
 * @param progressFixed16 Fade progress in units of 1/65536, zero for the current entry.
 * @param transitionPattern Screen transition pattern, or PLAYLIST_TRANSITION_NONE.
 * @param overlayEnabled Non-zero draws the playlist overlay after the entry.
 * @ghidraAddress USA: 0x800d982c
 */
void RenderScenePlaylistEntry(SceneAnimationState *animation,
                              s32 progressFixed16,
                              s32 transitionPattern,
                              s32 overlayEnabled);

/**
 * Render the playlist transition and its timed text lines.
 * @ghidraAddress USA: 0x800d9f30
 */
void RenderScenePlaylistPresentation(void);

#endif
