#ifndef XG1_N64_TRIPWIRERENDER_H
#define XG1_N64_TRIPWIRERENDER_H

/**
 * @file
 * Display lists and drawing constants of the tripwire trap endpoints and beam.
 */

#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/tripwire.h"
#include "n64/weapon/weaponrender.h"

/** Sizes of the tripwire display lists and beam, and the beam texture coordinates. */
enum {
    TRIPWIRE_BEAM_VERTICES = 4,            /*!< Vertices of the beam quad. */
    TRIPWIRE_ENDPOINT_SETUP_COMMANDS = 12, /*!< Commands in g_adTripwireEndpointSetup. */
    TRIPWIRE_BEAM_SETUP_COMMANDS = 21,     /*!< Commands in g_adTripwireBeamSetup. */
    TRIPWIRE_TEXTURE_INSET = 64,     /*!< Near-edge beam texture coordinate in S10.5 format. */
    TRIPWIRE_TEXTURE_FAR_EDGE = 4031 /*!< Far-edge beam texture coordinate in S10.5 format. */
};

/** Factor that converts a sine from sins into an endpoint wobble offset of at most 20 units. */
#define TRIPWIRE_WOBBLE_SCALE (20.0 / 32768.0)
/** Scale of each endpoint model on its X and Z axes. */
#define TRIPWIRE_ENDPOINT_WIDTH_SCALE 0.78f

/**
 * Render state set before the two tripwire endpoint models.
 *
 * @ghidraAddress USA: 0x8010ab80
 */
extern Gfx g_adTripwireEndpointSetup[TRIPWIRE_ENDPOINT_SETUP_COMMANDS];
/**
 * Render state set before the tripwire beam quad.
 *
 * @ghidraAddress USA: 0x8010abe0
 */
extern Gfx g_adTripwireBeamSetup[TRIPWIRE_BEAM_SETUP_COMMANDS];

#endif
