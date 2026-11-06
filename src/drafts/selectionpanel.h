#ifndef XG1_SELECTIONPANEL_DRAFT_H
#define XG1_SELECTIONPANEL_DRAFT_H
#include "io.h"
#include "menu.h"
#include "postraceresults.h"
#include "racerphysics.h"
#include "vehicleselection.h"

typedef union {
    RacerPhysicsInputMapping actions;
    u32 buttons[9];
} SelectionControlBindings;
/* shortcut: profile fields beyond this prefix remain unfinished; do not stride profiles. */
struct SelectionProfilePrefixCandidate {
    ResultsDriverProfilePrefixCandidate identity;
    SelectionControlBindings bindings;
};

#define SELECT_MIN(a, b) ((a) < (b) ? (a) : (b))
#define SELECT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SELECT_ABS(a) __builtin_fabsf(a)
#define SELECT_SOUND_PAN(panel)                                                                    \
    SELECT_MAX(SELECT_MIN(((s32)(((panel)->left + (panel)->right) * SELECTION_MIDPOINT_SCALE) *    \
                           SELECTION_SOUND_PAN_MAX) /                                              \
                              SELECTION_SCREEN_WIDTH,                                              \
                          SELECTION_SOUND_PAN_MAX),                                                \
               0)
enum {
    MENU_STICK_UP = 0x10000,
    MENU_STICK_DOWN = 0x20000,
    MENU_STICK_LEFT = 0x40000,
    MENU_STICK_RIGHT = 0x80000,
    SELECT_PANEL_HIDDEN = 0,
    SELECT_PANEL_BROWSING = 1,
    SELECT_PANEL_READY = 2,
    SELECT_CONTROL_NAME = 0,
    SELECT_CONTROL_SPEED = 1,
    SELECT_CONTROL_FORCED_MOVEMENT = 2,
    SELECT_CONTROL_SECONDARY = 3,
    SELECT_CONTROL_BOOST = 4,
    SELECT_CONTROL_PRIMARY_FIRE = 5,
    SELECT_CONTROL_WEAPON_FIRE = 6,
    SELECT_CONTROL_CAMERA = 7,
    SELECT_CONTROL_LABELS = 8,
    SELECT_CONTROL_RESET = 9,
    SELECT_CONTROL_CLOSE = 10
};
enum {
    SELECTION_ROW_SOUND = 39,
    SELECTION_ACTION_SOUND = 40,
    SELECTION_LAYOUT_SOUND = 42,
    SELECTION_VEHICLE_SOUND = 44,
    SELECTION_MENU_SOUND_VOLUME = 0xa000,
    SELECTION_OPTION_SOUND_VOLUME = 0xc000,
    SELECTION_BROWSE_SOUND_BASE = 0x8000,
    SELECTION_BROWSE_SOUND_SHIFT = 6,
    SELECTION_PHYSICAL_BUTTON_MASK = 0xffff,
    SELECTION_OPACITY_MAX = 255,
    SELECTION_READY_FADE_STEP = 15,
    SELECTION_CONTROLS_FADE_STEP = 16,
    SELECTION_VEHICLE_FADE_STEP = 10,
    SELECTION_STATS_FADE_STEP = 24,
    SELECTION_READY_PREVIEW_OPACITY = 192,
    SELECTION_READY_PREVIEW_FADE_STEP = 4,
    SELECTION_CONTROLS_PREVIEW_FADE_STEP = 8,
    SELECTION_PANEL_FADE_STEP = 8,
    SELECTION_CONTROLS_PREVIEW_OPACITY = 128,
    SELECTION_CONTROLS_STATS_OPACITY = 96,
    SELECTION_CONTROLS_STATS_FADE_STEP = 12,
    SELECTION_STATISTIC_STEP = 128,
    SELECTION_STATISTIC_FRACTION = 8,
    SELECTION_FIRST_PROGRESSION_SERIES = 6,
    SELECTION_SECOND_PROGRESSION_SERIES = 7,
    SELECTION_THIRD_PROGRESSION_SERIES = 8,
    SELECTION_ASSIGNABLE_CONTROLS = 8,
    SELECTION_SOUND_PAN_MAX = 127,
    SELECTION_SCREEN_WIDTH = 320,
    SELECTION_VEHICLE_CAPACITY = 10,
    SELECTION_STATISTIC_COUNT = 5
};
#define SELECTION_ROTATION_INPUT_STEP 0.1
#define SELECTION_MIDPOINT_SCALE 0.5f
#define SELECTION_YAW_REST_SPEED 0.01
#define SELECTION_FULL_TURN 360.0f
#define SELECTION_HALF_TURN 180.0f
#define SELECTION_PITCH_INERTIA 63.0f
#define SELECTION_PITCH_DAMPING (1.0f / 64.0f)
#define SELECTION_YAW_DAMPING (127.0f / 128.0f)
#define SELECTION_YAW_CENTERING (1.0f / 256.0f)
#define SELECTION_PANEL_SPRING (1.0f / 28.0f)
#define SELECTION_PANEL_DAMPING 0.75

/** @ghidraAddress USA: 0x8017aa38 */
extern s32 g_nVehicleSelectionPlayerCount;
/** @ghidraAddress USA: 0x8017aa3c */
extern s32 g_nVehicleSelectionMinimumPlayers;
/** @ghidraAddress USA: 0x8017aa40 */
extern s32 g_nVehicleSelectionAvailableVehicles;
/** @ghidraAddress USA: 0x801806d8 */
extern s32 g_nVehicleSelectionExitAllowed;
/** @ghidraAddress USA: 0x801802d0 */
extern s32 g_nVehicleSelectionExitRequested;
/** @ghidraAddress USA: 0x80167bfc */
extern s32 g_nMultiplayerVerticalSplit;
/** @ghidraAddress USA: 0x80167c00 */
extern s32 g_nThreePlayerWidePanel;
/** @ghidraAddress USA: 0x80167ebc */
extern RacerPhysicsInputMapping g_sPlayerControlResetMapping;
/** @ghidraAddress USA: 0x8010ce78 */
extern s32 g_aanVehicleSelectionStatistics[SELECTION_VEHICLE_CAPACITY][SELECTION_STATISTIC_COUNT];
/** @ghidraAddress USA: 0x800e21f0 */
void ArrangeVehicleSelectionPanels(s32 changedController, s32 snapToTargets);
/** @ghidraAddress USA: 0x800696b4 */
void OpenResultRecordNameEntry(SelectionProfilePrefixCandidate *profile,
                               char *recordName,
                               const u16 *promptText,
                               s32 recordKind);
/** @ghidraAddress USA: 0x800e289c */
s32 UpdateVehicleSelectionPanel(VehicleSelectionPanel *panel,
                                MenuControllerInput *input,
                                s32 active);
#endif
