#ifndef XG1_N64_VEHICLESELECTIONINIT_H
#define XG1_N64_VEHICLESELECTIONINIT_H

/**
 * @file
 * Initialisation of the vehicle-selection screen, its controller panels, and the preview sound.
 */

#include "n64/audio/sound.h"
#include "n64/frontend/vehicleselection.h"
#include "n64/save/saveprofile.h"

/** Vehicle selection resources, unlock thresholds, and preview sound. */
enum {
    VEHICLE_SELECTION_BASE_VEHICLES = 8, /*!< Available vehicles before the secret racer unlock. */
    VEHICLE_SELECTION_FIRST_UNLOCK_VEHICLES = 9, /*!< Available vehicles below secret level two. */
    VEHICLE_SELECTION_FINAL_UNLOCK_LEVEL = 2,    /*!< Level enabling all ten vehicles. */
    VEHICLE_SELECTION_TEXTURE_RESOURCE = 44, /*!< Texture image resource used by panel rendering. */
    VEHICLE_SELECTION_STATS_RESOURCE = 25,   /*!< Sprite resource used by statistics rendering. */
    VEHICLE_SELECTION_PREVIEW_SOUND = 43,    /*!< Callback-controlled vehicle preview sample. */
    VEHICLE_SELECTION_BACKGROUND_PALETTE = 40, /*!< Palette resource for the plasma background. */
    VEHICLE_SELECTION_BACKGROUND_OVERLAY = 39  /*!< Overlay resource for the plasma background. */
};

/**
 * Initialise vehicle models, resources, controller panels, and the menu background.
 * All ten models are loaded regardless of unlock state. Four panels receive their entrant
 * profiles; permitted ports receive preview sound callbacks. Configured local players enter
 * browsing state with cleared preview and statistics opacity. Existing preview sound pointers
 * for disallowed ports are preserved. Cancellation is permitted only from race-mode, track,
 * tournament-roster, or tournament-bracket screens. Allocation failures are not handled.
 *
 * @pre Resource services and ten vehicle parameter pointers are valid. Four entrant profile
 * pointers are readable. Configured local player count is at most four; each activated profile
 * is readable. Resource allocation returns storage for four panels. The screen is not already
 * allocated, and its heap checkpoint can be replaced. Initialisers and callbacks are available.
 * @ghidraAddress USA: 0x800e7144
 */
void InitializeVehicleSelectionScreen(void);

/**
 * Initialise one hidden controller panel and randomise its preview rotation and tick phase.
 * Statistics values and viewport/light storage are not initialised by this helper.
 * @param[out] panel Writable storage for a complete vehicle selection panel.
 * @param profile Entrant profile associated with the controller, stored without dereferencing.
 * @param controller Physical controller port in zero through three.
 * @pre Random-number services are initialised.
 * @ghidraAddress USA: 0x800e24c4
 */
void InitializeVehicleSelectionPanel(VehicleSelectionPanel *panel,
                                     SelectionProfilePrefixCandidate *profile,
                                     s32 controller);

/**
 * Initialise or update the preview sound associated with a controller panel.
 * Creation sets unit pitch, silent volume, centre pan, no effects mix, and priority 127.
 * An associated panel supplies horizontal pan and an opacity-scaled, repeating volume envelope.
 * Ready panels and open control menus target silence. Volume approaches its target by at most
 * 2048 fixed-point units per update. An unassociated sound fades down and reports completion.
 * @param event Sound lifecycle event. Creation initialises controls; update follows panel state
 * or fades an unassociated sound. Other events return without changing controls.
 * @param[in,out] slot Writable sound slot.
 * @param userData1 Unused first callback payload.
 * @param userData2 Physical controller port in zero through three.
 * @return Minus one when an unassociated sound has faded out, otherwise zero.
 * @pre The four-entry panel association array is readable for every event. A non-null associated
 * panel is readable during updates. Coordinates produce a finite, representable pan conversion;
 * volume products and differences fit signed 32-bit arithmetic. Panels and slots do not overlap.
 * @ghidraAddress USA: 0x800e2608
 */
s32 HandleVehicleSelectionPreviewSound(s32 event,
                                       SoundEffectSlot *slot,
                                       u32 userData1,
                                       u32 userData2);

#endif
