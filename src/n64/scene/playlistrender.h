#ifndef XG1_PLAYLISTRENDER_H
#define XG1_PLAYLISTRENDER_H

#include "n64/audio/playlistsound.h"
#include "n64/resource/localization.h"
#include "n64/results/presentation.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

enum {
    PLAYLIST_TEXT_FIXED_ONE = 65536,
    PLAYLIST_TEXT_HALF_PHASE = 32768,
    PLAYLIST_TEXT_FRACTION_MASK = 65535,
    PLAYLIST_TEXT_SLIDING_COUNT = 18,
    PLAYLIST_TEXT_END = 26,
    PLAYLIST_TEXT_SKIPPED_PAIR = 21,
    PLAYLIST_TEXT_FIRST_LINE_ID = 41,
    PLAYLIST_TEXT_SECOND_LINE_ID = 42,
    PLAYLIST_TEXT_ALPHA_DIVISOR = 32,
    PLAYLIST_TEXT_OPAQUE = 255,
    PLAYLIST_TEXT_SLIDE_RATE_NUMERATOR = 9,
    PLAYLIST_TEXT_SLIDE_RATE_DENOMINATOR = 8,
    PLAYLIST_TEXT_SECOND_LINE_DELAY = 8192,
    PLAYLIST_TEXT_LARGE_FONT = 16,
    PLAYLIST_TEXT_SMALL_FONT = 13,
    PLAYLIST_TEXT_SLIDING_FIRST_Y = 190,
    PLAYLIST_TEXT_SLIDING_SECOND_Y = 214,
    PLAYLIST_TEXT_STATIC_FIRST_Y = 48,
    PLAYLIST_TEXT_STATIC_SECOND_Y = 80,
    PLAYLIST_TEXT_WIDTH = 320,
    PLAYLIST_TEXT_HEIGHT = 240,
    PLAYLIST_TEXT_WHITE = 0xffffff,
    PLAYLIST_TEXT_LIGHT_SHADOW = 0xc0c0c0,
    PLAYLIST_TEXT_DARK_SHADOW = 0x808080,
    PLAYLIST_TRANSITION_NONE = -1
};

/** @ghidraAddress USA: 0x8009df8c */
#define PLAYLIST_TEXT_SLIDE_SCALE (1.0f / 64.0f)
/** @ghidraAddress USA: 0x8009df90 */
#define PLAYLIST_TEXT_SLIDE_DISTANCE 256.0f
/** @ghidraAddress USA: 0x8009df94 */
#define PLAYLIST_TEXT_CUBIC_SCALE (1.0f / 65536.0f)

/** @ghidraAddress USA: 0x8017a8f4 */
extern s32 g_nScenePlaylistCurrentEntry;
/** @ghidraAddress USA: 0x8017a8f8 */
extern s32 g_nScenePlaylistCurrentOverlayEnabled;
/** @ghidraAddress USA: 0x8017a8fc */
extern s32 g_nScenePlaylistOutgoingEntry;
/** @ghidraAddress USA: 0x8017a900 */
extern s32 g_nScenePlaylistTransitionProgressFixed16;
/** @ghidraAddress USA: 0x8017a908 */
extern s32 g_nScenePlaylistOutgoingTransitionPattern;
/** @ghidraAddress USA: 0x8017a90c */
extern s32 g_nScenePlaylistOutgoingOverlayEnabled;
/** @ghidraAddress USA: 0x8017a914 */
extern s32 g_nScenePlaylistTextClockFixed16;
/** @ghidraAddress USA: 0x8017a92c */
extern s32 g_nScenePlaylistCurrentSoundChannelOffset;
/** @ghidraAddress USA: 0x8017a930 */
extern s32 g_nScenePlaylistOutgoingSoundChannelOffset;

/** @ghidraAddress USA: 0x800d982c */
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
