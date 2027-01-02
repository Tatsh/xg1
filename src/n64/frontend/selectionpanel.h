#ifndef XG1_N64_SELECTIONPANEL_H
#define XG1_N64_SELECTIONPANEL_H

/**
 * @file
 * Per-player vehicle selection panel update, with its states, control rows, sound and fade
 * constants, and the globals shared by the vehicle selection screen.
 */

#include "io.h"
#include "n64/frontend/menu.h"
#include "n64/frontend/selectionpanellayout.h"
#include "n64/frontend/vehicleselection.h"
#include "n64/race/racerphysics.h"
#include "n64/results/postraceresults.h"
#include "n64/results/resultnameentry.h"

/**
 * Smaller of two values.
 *
 * @param a The first value.
 * @param b The second value.
 */
#define SELECT_MIN(a, b) ((a) < (b) ? (a) : (b))
/**
 * Larger of two values.
 *
 * @param a The first value.
 * @param b The second value.
 */
#define SELECT_MAX(a, b) ((a) > (b) ? (a) : (b))
/**
 * Absolute value of a single-precision value.
 *
 * @param a The value.
 */
#define SELECT_ABS(a) __builtin_fabsf(a)
/**
 * Stereo pan of a panel's horizontal centre, from 0 at the left edge to 127 at the right edge.
 *
 * @param panel The panel whose current left and right edges give the centre in screen pixels.
 */
#define SELECT_SOUND_PAN(panel)                                                                    \
    SELECT_MAX(SELECT_MIN(((s32)(((panel)->left + (panel)->right) * SELECTION_MIDPOINT_SCALE) *    \
                           SELECTION_SOUND_PAN_MAX) /                                              \
                              SELECTION_SCREEN_WIDTH,                                              \
                          SELECTION_SOUND_PAN_MAX),                                                \
               0)
/** Panel states and the rows of the controls page, from top to bottom. */
enum {
    SELECT_PANEL_HIDDEN = 0,            /*!< No player has joined through the panel's port. */
    SELECT_PANEL_BROWSING = 1,          /*!< The player browses vehicles or edits controls. */
    SELECT_PANEL_READY = 2,             /*!< The player has confirmed a vehicle. */
    SELECT_CONTROL_NAME = 0,            /*!< A opens name entry for the player's profile. */
    SELECT_CONTROL_SPEED = 1,           /*!< Rebinds the first button binding. */
    SELECT_CONTROL_FORCED_MOVEMENT = 2, /*!< Rebinds the fourth button binding. */
    SELECT_CONTROL_SECONDARY = 3,       /*!< Rebinds the second button binding. */
    SELECT_CONTROL_BOOST = 4,           /*!< Rebinds the fifth button binding. */
    SELECT_CONTROL_PRIMARY_FIRE = 5,    /*!< Rebinds the sixth button binding. */
    SELECT_CONTROL_WEAPON_FIRE = 6,     /*!< Rebinds the seventh button binding. */
    SELECT_CONTROL_CAMERA = 7,          /*!< Rebinds the third button binding. */
    SELECT_CONTROL_LABELS = 8,          /*!< Rebinds the eighth button binding. */
    SELECT_CONTROL_RESET = 9, /*!< A restores the profile's actions from the reset mapping. */
    SELECT_CONTROL_CLOSE = 10 /*!< A, B, Z, or R closes the controls page. */
};
/** Sound, opacity, statistic, and limit constants of the vehicle selection panel. */
enum {
    SELECTION_ROW_SOUND = 39,    /*!< Sound effect of moving between control rows. */
    SELECTION_ACTION_SOUND = 40, /*!< Sound effect of confirming, cancelling, or opening a page. */
    SELECTION_LAYOUT_SOUND =
        42, /*!< Sound effect of joining or of changing the split-screen layout. */
    SELECTION_VEHICLE_SOUND = 44,         /*!< Sound effect of browsing to another vehicle. */
    SELECTION_MENU_SOUND_VOLUME = 0xa000, /*!< Volume of row and action sounds, in 16.16 units. */
    SELECTION_OPTION_SOUND_VOLUME =
        0xc000, /*!< Volume of layout and controls-page sounds, in 16.16 units. */
    SELECTION_BROWSE_SOUND_BASE =
        0x8000,                       /*!< Browse sound volume when the preview is transparent. */
    SELECTION_BROWSE_SOUND_SHIFT = 6, /*!< Left shift applied to the preview opacity before it is
                                         added to the browse volume. */
    SELECTION_PHYSICAL_BUTTON_MASK =
        0xffff,                     /*!< Highest controller button bit accepted as a new binding. */
    SELECTION_OPACITY_MAX = 255,    /*!< Opaque value of every panel opacity. */
    SELECTION_READY_FADE_STEP = 15, /*!< Per-frame change of the ready prompt opacity. */
    SELECTION_CONTROLS_FADE_STEP = 16, /*!< Per-frame change of the controls page opacity. */
    SELECTION_VEHICLE_FADE_STEP =
        10, /*!< Per-frame change of the preview and statistics opacity while browsing. */
    SELECTION_STATS_FADE_STEP =
        24, /*!< Per-frame decrease of the statistics opacity when the statistics are hidden. */
    SELECTION_READY_PREVIEW_OPACITY =
        192, /*!< Preview opacity approached while the player is ready. */
    SELECTION_READY_PREVIEW_FADE_STEP =
        4, /*!< Per-frame change of the preview opacity while the player is ready. */
    SELECTION_CONTROLS_PREVIEW_FADE_STEP =
        8, /*!< Per-frame decrease of the preview opacity behind the controls page. */
    SELECTION_PANEL_FADE_STEP = 8, /*!< Per-frame increase of the panel opacity after it appears. */
    SELECTION_CONTROLS_PREVIEW_OPACITY =
        128, /*!< Preview opacity floor behind the controls page. */
    SELECTION_CONTROLS_STATS_OPACITY =
        96, /*!< Statistics opacity floor behind the controls page. */
    SELECTION_CONTROLS_STATS_FADE_STEP =
        12, /*!< Per-frame decrease of the statistics opacity behind the controls page. */
    SELECTION_STATISTIC_STEP =
        128, /*!< Per-frame change of one displayed statistic, in 24.8 units. */
    SELECTION_STATISTIC_FRACTION = 8, /*!< Fraction bits of a displayed statistic. */
    SELECTION_FIRST_PROGRESSION_SERIES =
        6, /*!< First race mode in which only later ports may exit. */
    SELECTION_SECOND_PROGRESSION_SERIES =
        7, /*!< Second race mode in which only later ports may exit. */
    SELECTION_THIRD_PROGRESSION_SERIES =
        8, /*!< Third race mode in which only later ports may exit. */
    SELECTION_ASSIGNABLE_CONTROLS =
        8, /*!< Number of button bindings searched for a conflicting assignment. */
    SELECTION_SOUND_PAN_MAX = 127, /*!< Rightmost stereo pan. */
    SELECTION_SCREEN_WIDTH = 320,  /*!< Screen width in pixels. */
    SELECTION_VEHICLE_CAPACITY =
        10, /*!< Number of selectable vehicles when every vehicle is unlocked. */
    SELECTION_STATISTIC_COUNT = 5 /*!< Number of statistic bars of each vehicle. */
};
/** Per-frame change of the pitch or yaw velocity while a C button is down, in degrees per frame.
 * Also the yaw in degrees below which the preview may come to rest. */
#define SELECTION_ROTATION_INPUT_STEP 0.1
/** Factor that turns the sum of two edges into their midpoint. */
#define SELECTION_MIDPOINT_SCALE 0.5f
/** Yaw speed in degrees per frame below which the preview comes to rest. */
#define SELECTION_YAW_REST_SPEED 0.01
/** One full turn in degrees. */
#define SELECTION_FULL_TURN 360.0f
/** Half a turn in degrees. */
#define SELECTION_HALF_TURN 180.0f
/** Weight of the previous pitch velocity when it relaxes towards one degree per frame. */
#define SELECTION_PITCH_INERTIA 63.0f
/** Divisor applied after the pitch velocity is weighted. */
#define SELECTION_PITCH_DAMPING (1.0f / 64.0f)
/** Per-frame yaw velocity retention factor. */
#define SELECTION_YAW_DAMPING (127.0f / 128.0f)
/** Fraction of the yaw offset from zero removed each frame. */
#define SELECTION_YAW_CENTERING (1.0f / 256.0f)
/** Fraction of the distance to the target edge added to an edge velocity each frame. */
#define SELECTION_PANEL_SPRING (1.0f / 28.0f)
/** Per-frame edge velocity retention factor. */
#define SELECTION_PANEL_DAMPING 0.75

/**
 * Players joined when the screen opened; panels cannot drop below this count.
 *
 * @ghidraAddress USA: 0x8017aa3c
 */
extern s32 g_nVehicleSelectionMinimumPlayers;
/**
 * Number of unlocked vehicles the panels cycle through.
 *
 * @ghidraAddress USA: 0x8017aa40
 */
extern s32 g_nVehicleSelectionAvailableVehicles;
/**
 * Non-zero when the screen was entered from a screen that B may return to.
 *
 * @ghidraAddress USA: 0x801806d8
 */
extern s32 g_nVehicleSelectionExitAllowed;
/**
 * Non-zero once a panel has requested a return to the previous screen.
 *
 * @ghidraAddress USA: 0x801802d0
 */
extern s32 g_nVehicleSelectionExitRequested;
/**
 * Action mapping copied into a profile by the reset row of the controls page.
 *
 * @ghidraAddress USA: 0x80167ebc
 */
extern RacerPhysicsInputMapping g_sPlayerControlResetMapping;
/**
 * Statistic bar levels of each vehicle, in whole units.
 *
 * @ghidraAddress USA: 0x8010ce78
 */
extern s32 g_aanVehicleSelectionStatistics[SELECTION_VEHICLE_CAPACITY][SELECTION_STATISTIC_COUNT];
/**
 * Handle one player's input on the vehicle selection screen and advance the panel animations.
 *
 * Browsing cycles vehicles, joins the ready state, opens the controls page, changes the layout,
 * or exits the screen. The controls page rebinds buttons, resets the actions, or opens name
 * entry. Each call then fades the opacities, steps the statistic bars, spins the preview, and
 * springs the edges towards their targets.
 *
 * @param panel The panel of the controller port in g_nFrontendActiveControllerPort.
 * @param input Controller input indexed by controller port.
 * @param active Non-zero when the panel accepts input.
 * @return Zero when name entry was opened or the panel was inactive, otherwise non-zero.
 * @ghidraAddress USA: 0x800e289c
 */
s32 UpdateVehicleSelectionPanel(VehicleSelectionPanel *panel,
                                MenuControllerInput *input,
                                s32 active);
#endif
