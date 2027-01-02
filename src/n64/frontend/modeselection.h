#ifndef XG1_N64_MODESELECTION_H
#define XG1_N64_MODESELECTION_H

/**
 * @file
 * Input handling and animation of the race mode selection menu, with its scrolling difficulty help
 * text and sliding title.
 */

#include "common/random.h"
#include "io.h"
#include "n64/frontend/modecategory.h"
#include "n64/frontend/modecategoryitem.h"
#include "n64/frontend/racemodeselection.h"
#include "n64/frontend/textentry.h"
#include "n64/results/resultsupdate.h"

/** Entry layout, transition parameters, sounds, and title motion of the mode selection menu. */
enum {
    MODE_SELECTION_INPUT_DELAY = 16,            /*!< Frames before menu input is accepted. */
    MODE_SELECTION_OPTIONS_CATEGORY = 3,        /*!< Category entry that opens game options. */
    MODE_SELECTION_DIFFICULTY_CATEGORY = 4,     /*!< Expanded category of the difficulty entries. */
    MODE_SELECTION_FIRST_MODE_ENTRY = 4,        /*!< Index of the first race mode entry. */
    MODE_SELECTION_FIRST_DIFFICULTY_ENTRY = 16, /*!< Index of the first difficulty entry. */
    MODE_SELECTION_OPEN_STYLE = 5,              /*!< Opening style of the next screen transition. */
    MODE_SELECTION_OPEN_STEP = 6,               /*!< Opening step of the next screen transition. */
    MODE_SELECTION_CLOSE_STYLE = 2,             /*!< Closing style when a selection is accepted. */
    MODE_SELECTION_CANCEL_CLOSE_STYLE = 3,      /*!< Closing style when the screen is cancelled. */
    MODE_SELECTION_CLOSE_STEP = 4,              /*!< Closing step of the next screen transition. */
    MODE_SELECTION_TRANSITION_WHITE = 0xffffff, /*!< White RGB colour of the transition. */
    MODE_SELECTION_PASSWORD_PROMPT = 140,       /*!< Localised text identifier of the prompt. */
    MODE_SELECTION_PASSWORD_LENGTH = 8,         /*!< Password characters accepted by the dialog. */
    MODE_SELECTION_SOUND_VOLUME = 0xa000,       /*!< Volume of menu sound effects. */
    MODE_SELECTION_SOUND_PAN_CENTER = 64,       /*!< Centre pan of menu sound effects. */
    MODE_SELECTION_SCROLL_START_CHANCE = 10,    /*!< Random values below which a scroll starts. */
    MODE_SELECTION_SCROLL_CHANCE_RANGE = 100,   /*!< Range of the scroll start random value. */
    MODE_SELECTION_TOP_SCROLL_SPEED_VARIANTS = 10,   /*!< Random speed steps of the top text. */
    MODE_SELECTION_BOTTOM_SCROLL_SPEED_VARIANTS = 5, /*!< Random speed steps of the bottom text. */
    MODE_SELECTION_TITLE_EXPANDED_Y = 184 << 16,     /*!< Title Y with a category open, in 16.16. */
    MODE_SELECTION_TITLE_CLOSED_Y = 210 << 16,       /*!< Title Y with every category closed. */
    MODE_SELECTION_TITLE_SMOOTHING_WEIGHT = 11,      /*!< Weight of the current title position. */
    MODE_SELECTION_TITLE_SMOOTHING_DIVISOR = 12,     /*!< Divisor of the weighted title position. */
    MODE_SELECTION_TITLE_SNAP_DISTANCE = 256         /*!< Distance in 16.16 below which Y snaps. */
};

/** Target title Y in signed 16.16 pixels for the expanded category. */
#define MODE_SELECTION_TITLE_TARGET_Y                                                              \
    (g_nExpandedModeCategory >= 0 ? MODE_SELECTION_TITLE_EXPANDED_Y : MODE_SELECTION_TITLE_CLOSED_Y)
/**
 * Absolute value of an integer expression.
 *
 * @param value The expression, evaluated twice.
 */
#define MODE_SELECTION_ABS(value) ((value) >= 0 ? (value) : -(value))

/**
 * Game options screen descriptor, the destination of the options category entry.
 *
 * @ghidraAddress USA: 0x80096824
 */
extern MenuScreenDescriptor g_sGameOptionsScreen;
/**
 * Vertical title position in signed 16.16 pixels, eased towards MODE_SELECTION_TITLE_TARGET_Y.
 *
 * @ghidraAddress USA: 0x8017a9cc
 */
extern s32 g_nRaceModeTitleYFixed16;
/**
 * Frames since the mode selection screen was initialised.
 *
 * @ghidraAddress USA: 0x8017a9d0
 */
extern s32 g_nRaceModeSelectionFrame;
/**
 * Distance in pixels that the help text scrolls, the text width plus the screen width.
 *
 * @ghidraAddress USA: 0x8017a9d4
 */
extern s32 g_nRaceModeScrollingTextSpan;
/**
 * Scroll distance of the top help text in pixels; a negative value hides the text.
 *
 * @ghidraAddress USA: 0x8017a9d8
 */
extern f32 g_flRaceModeTopTextScroll;
/**
 * Scroll distance of the bottom help text in pixels; a negative value hides the text.
 *
 * @ghidraAddress USA: 0x8017a9dc
 */
extern f32 g_flRaceModeBottomTextScroll;
/**
 * Pixels per frame added to the top help text scroll, or zero while the text is idle.
 *
 * @ghidraAddress USA: 0x8017a9e0
 */
extern f32 g_flRaceModeTopTextScrollSpeed;
/**
 * Pixels per frame added to the bottom help text scroll, or zero while the text is idle.
 *
 * @ghidraAddress USA: 0x8017a9e4
 */
extern f32 g_flRaceModeBottomTextScrollSpeed;

/**
 * Top help text scroll stored when its scroll passes the text span.
 *
 * @ghidraAddress USA: 0x8009e1ac
 */
extern const f32 g_flRaceModeTopTextHiddenOffset;
/**
 * Top help text speed added per random step, in pixels per frame.
 *
 * @ghidraAddress USA: 0x8009e1b0
 */
extern const f64 g_dRaceModeTopTextScrollSpeedStep;
/**
 * Lowest top help text speed in pixels per frame.
 *
 * @ghidraAddress USA: 0x8009e1b8
 */
extern const f64 g_dRaceModeTopTextScrollBaseSpeed;
/**
 * Bottom help text scroll stored when its scroll passes the text span.
 *
 * @ghidraAddress USA: 0x8009e1c0
 */
extern const f32 g_flRaceModeBottomTextHiddenOffset;
/**
 * Bottom help text speed added per random step, in pixels per frame.
 *
 * @ghidraAddress USA: 0x8009e1c8
 */
extern const f64 g_dRaceModeBottomTextScrollSpeedStep;
/**
 * Lowest bottom help text speed in pixels per frame.
 *
 * @ghidraAddress USA: 0x8009e1d0
 */
extern const f64 g_dRaceModeBottomTextScrollBaseSpeed;
/**
 * Scroll of both help texts while the difficulty category is closed.
 *
 * @ghidraAddress USA: 0x8009e1d8
 */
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

/**
 * Advance the mode selection menu by one frame.
 *
 * An accepted category entry opens game options or expands the category. An accepted locked
 * progression mode opens the password dialog, an accepted progression or single race mode opens
 * difficulty selection, and any other mode or an accepted difficulty configures the race. CONT_B or
 * CONT_G collapses the open category or returns to the scene playlist screen. The routine then
 * advances the help text scrolls, eases the title, and advances the scene animation.
 *
 * @param input The controller states, indexed by the active frontend controller port.
 * @param active Non-zero to accept input and navigation.
 * @ghidraAddress USA: 0x800dd368
 */
void UpdateRaceModeSelectionMenu(MenuControllerInput *input, s32 active);

#endif
