#ifndef XG1_N64_DRAFTS_VEHICLESELECTIONUPDATE_H
#define XG1_N64_DRAFTS_VEHICLESELECTIONUPDATE_H

#include "n64/drafts/selectionpanel.h"
#include "n64/drafts/trackselectionupdate.h"

/** Screen update, transition, and banner parameters. */
enum {
    VEHICLE_SELECTION_PROGRESSION_JOIN_PORT = 1,   /*!< Only port permitted to join progression. */
    VEHICLE_SELECTION_LAYOUT_HINT_MIN_PLAYERS = 2, /*!< Player count that starts layout hint 120. */
    VEHICLE_SELECTION_OVERLAY_PLAYERS = 3, /*!< Player count with an unused panel quadrant. */
    VEHICLE_SELECTION_OVERLAY_MAX = 128,   /*!< Three-player background overlay target opacity. */
    VEHICLE_SELECTION_OVERLAY_STEP = 8,    /*!< Overlay opacity change per update. */
    VEHICLE_SELECTION_OPEN_STYLE = 5,      /*!< Opening transition style on cancellation. */
    VEHICLE_SELECTION_OPEN_STEP = 6,       /*!< Opening transition speed on cancellation. */
    VEHICLE_SELECTION_CLOSE_STYLE = 3,     /*!< Closing transition style on cancellation. */
    VEHICLE_SELECTION_CLOSE_STEP = 4,      /*!< Closing transition speed on cancellation. */
    VEHICLE_SELECTION_WHITE = 0xffffff,    /*!< Transition RGB colour. */
    VEHICLE_SELECTION_JOIN_PROMPT = 119,   /*!< Localised banner when no players are present. */
    VEHICLE_SELECTION_BANNER_FROM = 128,   /*!< Initial grey RGB components of the banner. */
    VEHICLE_SELECTION_BANNER_TO = 255,     /*!< Final white RGB components of the banner. */
    VEHICLE_SELECTION_TIMER_DISABLED = 0x7fffffff, /*!< Suppress the associated hint animation. */
    VEHICLE_SELECTION_SOUND_PAN = 64 /*!< Centre pan for join and cancellation sounds. */
};

/** Four contiguous 416-byte panels, refreshed from their movable resource on screen entry.
 * @ghidraAddress USA: 0x8017aa14
 */
extern VehicleSelectionPanel *g_pVehicleSelectionPanels;
/** Nonzero elapsed counter for controls-customisation hint 195; advanced per join and update.
 * @ghidraAddress USA: 0x8017aa30
 */
extern s32 g_nVehicleSelectionControlsHintTicks;
/** Nonzero elapsed counter for layout hint 120; disabled while the first panel edits controls.
 * @ghidraAddress USA: 0x8017aa34
 */
extern s32 g_nVehicleSelectionLayoutHintTicks;
/** Overlay opacity for the unused quadrant in the three-player non-wide layout.
 * @ghidraAddress USA: 0x8017aa44
 */
extern s32 g_nVehicleSelectionUnusedPanelOpacity;

/** Rebuild the local race roster from four controller-presence flags.
 * Mode nine preserves its separately configured tournament roster. Other modes compact active
 * local profiles in port order and fill remaining slots with AI profiles.
 * @param first Nonzero to include controller port zero.
 * @param second Nonzero to include controller port one.
 * @param third Nonzero to include controller port two.
 * @param fourth Nonzero to include controller port three.
 * @ghidraAddress USA: 0x8006916c
 */
void InitializeRaceEntrantRoster(s32 first, s32 second, s32 third, s32 fourth);

/** Insert the animated localised banner unless its screen is already present.
 * @param text Localised text identifier.
 * @param focus Nonzero to focus the banner screen.
 * @param fromRed Initial red component.
 * @param fromGreen Initial green component.
 * @param fromBlue Initial blue component.
 * @param toRed Final red component.
 * @param toGreen Final green component.
 * @param toBlue Final blue component.
 * @pre All colour components are in 0..255.
 * @ghidraAddress USA: 0x80060a48
 */
void StartAnimatedLocalizedTextBanner(
    s32 text, s32 focus, u8 fromRed, u8 fromGreen, u8 fromBlue, u8 toRed, u8 toGreen, u8 toBlue);

/** Update joining, panel input, race confirmation, cancellation, and hint animations.
 * Hidden panels join on A or Start when capacity permits. Progression modes restrict new joins
 * to port one. A panel that consumes active input disables input for later panels in this update.
 * Every joined panel must be ready, and the minimum local-player count must be satisfied, before
 * the roster and race interface are prepared. Preview sound associations clear on either exit.
 * Existing panel callbacks temporarily replace the active frontend port, then restore it.
 * @param input Four readable controller records, indexed by physical port.
 * @param active Nonzero to process input; animations advance regardless of focus.
 * @pre Panel storage and profiles are initialised. The active frontend port is in 0..3.
 * Hint counters and opacity increments remain representable as signed 32-bit integers.
 * @ghidraAddress USA: 0x800e74b0
 */
void UpdateVehicleSelectionScreen(MenuControllerInput *input, s32 active);

#endif
