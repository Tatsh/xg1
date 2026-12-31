#ifndef XG1_N64_MODESELECTION_H
#define XG1_N64_MODESELECTION_H

#include "common/random.h"
#include "io.h"
#include "n64/frontend/modecategory.h"
#include "n64/frontend/modecategoryitem.h"
#include "n64/frontend/racemodeselection.h"
#include "n64/frontend/textentry.h"
#include "n64/results/resultsupdate.h"

enum {
    MODE_SELECTION_INPUT_DELAY = 16,
    MODE_SELECTION_OPTIONS_CATEGORY = 3,
    MODE_SELECTION_DIFFICULTY_CATEGORY = 4,
    MODE_SELECTION_FIRST_MODE_ENTRY = 4,
    MODE_SELECTION_FIRST_DIFFICULTY_ENTRY = 16,
    MODE_SELECTION_OPEN_STYLE = 5,
    MODE_SELECTION_OPEN_STEP = 6,
    MODE_SELECTION_CLOSE_STYLE = 2,
    MODE_SELECTION_CANCEL_CLOSE_STYLE = 3,
    MODE_SELECTION_CLOSE_STEP = 4,
    MODE_SELECTION_TRANSITION_WHITE = 0xffffff,
    MODE_SELECTION_PASSWORD_PROMPT = 140,
    MODE_SELECTION_PASSWORD_LENGTH = 8,
    MODE_SELECTION_SOUND_VOLUME = 0xa000,
    MODE_SELECTION_SOUND_PAN_CENTER = 64,
    MODE_SELECTION_SCROLL_START_CHANCE = 10,
    MODE_SELECTION_SCROLL_CHANCE_RANGE = 100,
    MODE_SELECTION_TOP_SCROLL_SPEED_VARIANTS = 10,
    MODE_SELECTION_BOTTOM_SCROLL_SPEED_VARIANTS = 5,
    MODE_SELECTION_TITLE_EXPANDED_Y = 184 << 16,
    MODE_SELECTION_TITLE_CLOSED_Y = 210 << 16,
    MODE_SELECTION_TITLE_SMOOTHING_WEIGHT = 11,
    MODE_SELECTION_TITLE_SMOOTHING_DIVISOR = 12,
    MODE_SELECTION_TITLE_SNAP_DISTANCE = 256
};

#define MODE_SELECTION_TITLE_TARGET_Y                                                              \
    (g_nExpandedModeCategory >= 0 ? MODE_SELECTION_TITLE_EXPANDED_Y : MODE_SELECTION_TITLE_CLOSED_Y)
#define MODE_SELECTION_ABS(value) ((value) >= 0 ? (value) : -(value))

/** @ghidraAddress USA: 0x80096824 */
extern MenuScreenDescriptor g_sGameOptionsScreen;
/** @ghidraAddress USA: 0x8017a9cc */
extern s32 g_nRaceModeTitleYFixed16;
/** @ghidraAddress USA: 0x8017a9d0 */
extern s32 g_nRaceModeSelectionFrame;
/** @ghidraAddress USA: 0x8017a9d4 */
extern s32 g_nRaceModeScrollingTextSpan;
/** @ghidraAddress USA: 0x8017a9d8 */
extern f32 g_flRaceModeTopTextScroll;
/** @ghidraAddress USA: 0x8017a9dc */
extern f32 g_flRaceModeBottomTextScroll;
/** @ghidraAddress USA: 0x8017a9e0 */
extern f32 g_flRaceModeTopTextScrollSpeed;
/** @ghidraAddress USA: 0x8017a9e4 */
extern f32 g_flRaceModeBottomTextScrollSpeed;

/** @ghidraAddress USA: 0x8009e1ac */
extern const f32 g_flRaceModeTopTextHiddenOffset;
/** @ghidraAddress USA: 0x8009e1b0 */
extern const f64 g_dRaceModeTopTextScrollSpeedStep;
/** @ghidraAddress USA: 0x8009e1b8 */
extern const f64 g_dRaceModeTopTextScrollBaseSpeed;
/** @ghidraAddress USA: 0x8009e1c0 */
extern const f32 g_flRaceModeBottomTextHiddenOffset;
/** @ghidraAddress USA: 0x8009e1c8 */
extern const f64 g_dRaceModeBottomTextScrollSpeedStep;
/** @ghidraAddress USA: 0x8009e1d0 */
extern const f64 g_dRaceModeBottomTextScrollBaseSpeed;
/** @ghidraAddress USA: 0x8009e1d8 */
extern const f32 g_flRaceModeInactiveTextScroll;

/**
 * Accept a password dialog result for a locked progression mode.
 * A valid password that unlocks the requested series opens difficulty selection;
 * an accepted but invalid result plays rejection feedback and displays a banner.
 * @param accepted Nonzero when the player submitted the password dialog.
 * @param context Requested progression mode, passed as an integer-valued pointer.
 * @pre The password buffer and mode-selection menu are initialised.
 * @ghidraAddress USA: 0x800df650
 */
void HandleLockedRaceModePasswordResult(s32 accepted, void *context);

/** @ghidraAddress USA: 0x800dd368 */
void UpdateRaceModeSelectionMenu(MenuControllerInput *input, s32 active);

#endif
