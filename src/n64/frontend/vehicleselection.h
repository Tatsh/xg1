#ifndef XG1_VEHICLESELECTION_H
#define XG1_VEHICLESELECTION_H

/**
 * @file
 * Panel storage of the vehicle selection screen, its resource handles, and its release routine.
 */

#include "gbi.h"

/** Per-controller panel state, placement, and preview rendering storage. */
typedef struct VehicleSelectionPanel VehicleSelectionPanel;
/** Entrant profile prefix selected for a controller. */
typedef struct SelectionProfilePrefixCandidate SelectionProfilePrefixCandidate;

/** One controller's panel and its double-buffered vehicle preview state. */
struct VehicleSelectionPanel {
    s32 controllerIndex; /*!< Physical controller port assigned to the panel. */
    s32 state;           /*!< Hidden, browsing, or ready panel state. */
    SelectionProfilePrefixCandidate *profile; /*!< Entrant profile associated with this port. */
    s32 opacity;                              /*!< Main panel opacity. */
    f32 left;                                 /*!< Current left edge in screen pixels. */
    f32 right;                                /*!< Current right edge in screen pixels. */
    f32 top;                                  /*!< Current top edge in screen pixels. */
    f32 bottom;                               /*!< Current bottom edge in screen pixels. */
    f32 targetLeft;                           /*!< Destination left edge in screen pixels. */
    f32 targetRight;                          /*!< Destination right edge in screen pixels. */
    f32 targetTop;                            /*!< Destination top edge in screen pixels. */
    f32 targetBottom;                         /*!< Destination bottom edge in screen pixels. */
    f32 leftVelocity;                         /*!< Left-edge layout velocity. */
    f32 rightVelocity;                        /*!< Right-edge layout velocity. */
    f32 topVelocity;                          /*!< Top-edge layout velocity. */
    f32 bottomVelocity;                       /*!< Bottom-edge layout velocity. */
    s32 readyOpacity;                         /*!< Ready-banner opacity. */
    s32 displayedVehicle;  /*!< Preview vehicle index, or minus one before selection. */
    s32 previewOpacity;    /*!< Vehicle preview opacity. */
    s32 statisticsOpacity; /*!< Vehicle statistics opacity. */
    s32 statistics[5];     /*!< Five displayed vehicle statistic values. */
    f32 roll;              /*!< Vehicle preview roll angle in degrees. */
    f32 pitch;             /*!< Vehicle preview pitch angle in degrees. */
    f32 yaw;               /*!< Vehicle preview yaw angle in degrees. */
    f32 rollVelocity;      /*!< Per-update roll change. */
    f32 pitchVelocity;     /*!< Per-update pitch change. */
    f32 yawVelocity;       /*!< Per-update yaw change. */
    s32 previewTicks;      /*!< Randomised initial preview animation phase. */
    Vp viewports[2];       /*!< Alternating preview viewport records. */
    Lights7 lights[2];     /*!< Alternating preview light records. */
    s32 controlsOpen;      /*!< Whether the controller-settings overlay is open. */
    s32 controlsOpacity;   /*!< Controller-settings overlay opacity. */
    s32 controlsRow;       /*!< Selected controller-settings row. */
};

/** Number of panels, one for each controller port. */
#define VEHICLE_SELECTION_PLAYER_COUNT 4

/** Four contiguous 416-byte panels refreshed from their movable resource on screen entry.
 * @ghidraAddress USA: 0x8017aa14
 */
extern VehicleSelectionPanel *g_pVehicleSelectionPanels;
/**
 * Panel of each port whose centre pans the preview sound, or null when the port has no sound.
 *
 * @ghidraAddress USA: 0x8017aa20
 */
extern VehicleSelectionPanel
    *g_apVehicleSelectionPreviewSoundPanels[VEHICLE_SELECTION_PLAYER_COUNT];

/**
 * Movable resource handle of the four panels.
 *
 * @ghidraAddress USA: 0x8017aa10
 */
extern u16 g_wVehicleSelectionPanelsHandle;

/**
 * Movable resource handle of the scan texture of the vehicle preview.
 *
 * @ghidraAddress USA: 0x8017aa78
 */
extern u16 g_wVehicleSelectionTextureHandle;

/**
 * Movable resource handle of the statistic bar sprites.
 *
 * @ghidraAddress USA: 0x8017aa7a
 */
extern u16 g_wVehicleSelectionStatsSpriteHandle;

/**
 * Detach the preview sounds, free the panels, the scan texture, and the statistic sprites, release
 * the menu background, and restore the heap checkpoint.
 *
 * @ghidraAddress USA: 0x800e743c
 */
void ReleaseVehicleSelectionScreen(void);

#endif
