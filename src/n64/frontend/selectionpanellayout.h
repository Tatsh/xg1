#ifndef XG1_N64_DRAFTS_SELECTIONPANELLAYOUT_H
#define XG1_N64_DRAFTS_SELECTIONPANELLAYOUT_H

/**
 * @file
 * Screen rectangles of the vehicle selection panels for each player count and layout, and the
 * routine that assigns them.
 */

#include "n64/frontend/vehicleselection.h"

/** Rectangle coordinate count, donor qualification limit, and donor opacity cap. */
enum {
    SELECTION_LAYOUT_COORDINATES = 4, /*!< Left, right, top, and bottom values per rectangle. */
    SELECTION_LAYOUT_DONOR_DISTANCE_LIMIT = 65535, /*!< Exclusive truncated midpoint distance. */
    SELECTION_LAYOUT_DONOR_OPACITY = 64 /*!< Maximum donor opacity after copying its motion. */
};

/** Full-screen rectangle for one active panel, in left/right/top/bottom pixel order.
 * @ghidraAddress USA: 0x8010cf68
 */
extern s32 g_anVehicleSelectionSingleLayout[SELECTION_LAYOUT_COORDINATES];
/** Two full-width rectangles arranged from top to bottom.
 * @ghidraAddress USA: 0x8010cf78
 */
extern s32 g_anVehicleSelectionHorizontalLayout[2 * SELECTION_LAYOUT_COORDINATES];
/** Two full-height rectangles arranged from left to right.
 * @ghidraAddress USA: 0x8010cf98
 */
extern s32 g_anVehicleSelectionVerticalLayout[2 * SELECTION_LAYOUT_COORDINATES];
/** Three quadrants in top-left, top-right, and bottom-left order.
 * @ghidraAddress USA: 0x8010cfb8
 */
extern s32 g_anVehicleSelectionThreeQuadrantsLayout[3 * SELECTION_LAYOUT_COORDINATES];
/** Full-height left panel followed by top-right and bottom-right panels.
 * @ghidraAddress USA: 0x8010cfe8
 */
extern s32 g_anVehicleSelectionThreeVerticalLayout[3 * SELECTION_LAYOUT_COORDINATES];
/** Full-width top panel followed by bottom-left and bottom-right panels.
 * @ghidraAddress USA: 0x8010d018
 */
extern s32 g_anVehicleSelectionThreeHorizontalLayout[3 * SELECTION_LAYOUT_COORDINATES];
/** Four quadrants in row order, starting at the top-left.
 * @ghidraAddress USA: 0x8010d048
 */
extern s32
    g_anVehicleSelectionFourLayout[VEHICLE_SELECTION_PLAYER_COUNT * SELECTION_LAYOUT_COORDINATES];
/**
 * Non-zero when two panels are placed side by side. With three panels in the wide layout, it
 * selects the full-height left panel.
 *
 * @ghidraAddress USA: 0x80167bfc
 */
extern s32 g_nMultiplayerVerticalSplit;
/**
 * Non-zero when three panels use a wide panel instead of three quadrants.
 *
 * @ghidraAddress USA: 0x80167c00
 */
extern s32 g_nThreePlayerWidePanel;
/**
 * Number of panels that players have joined, from zero to four.
 *
 * @ghidraAddress USA: 0x8017aa38
 */
extern s32 g_nVehicleSelectionPlayerCount;

/**
 * Assign packed layout targets and optionally initialise panel position and velocity.
 * Player counts outside one through four return before panel access. Two-player layouts use
 * the vertical-split setting; three-player layouts use quadrants unless the wide-panel setting
 * is nonzero, then select a full-height left or full-width top rectangle by the split setting.
 * Visit controller slots in order and advance the layout cursor only for nonzero panel states.
 * Nonzero snap copies targets to current bounds and clears all four velocities for every slot,
 * including inactive slots. Without snap, a negative changed controller performs only targets.
 * Otherwise start with the changed panel as donor, then select the last other active panel whose
 * truncated Manhattan distance from its current midpoint to the changed target midpoint is
 * below 65535. The limit never decreases; this is not a nearest-panel search. Copy donor bounds
 * and velocity component by component, clear changed opacity, then cap donor opacity at 64.
 * When donor and changed panel are identical, the cap test observes the newly cleared opacity.
 * @param changedController Controller slot zero through three, or negative to skip motion setup.
 * Ignored when snap is nonzero or player count is unsupported.
 * @param snapToTargets Nonzero snaps all four slots; zero permits join-animation setup.
 * @pre A supported player count provides four complete writable panels, separate from layout
 * tables and configuration globals. Active panel count does not exceed selected layout length.
 * Motion-setup bounds and intermediate distances are finite, and each distance converts to s32.
 * @ghidraAddress USA: 0x800e21f0
 */
void ArrangeVehicleSelectionPanels(s32 changedController, s32 snapToTargets);

#endif
