#ifndef XG1_N64_TRIPWIRERENDER_H
#define XG1_N64_TRIPWIRERENDER_H

#include "n64/runtime/graphicsmemory.h"
#include "n64/weapon/tripwire.h"
#include "n64/weapon/weaponrender.h"

enum {
    TRIPWIRE_BEAM_VERTICES = 4,
    TRIPWIRE_ENDPOINT_SETUP_COMMANDS = 12,
    TRIPWIRE_BEAM_SETUP_COMMANDS = 21,
    TRIPWIRE_TEXTURE_INSET = 64,
    TRIPWIRE_TEXTURE_FAR_EDGE = 4031
};

#define TRIPWIRE_WOBBLE_SCALE (20.0 / 32768.0)
#define TRIPWIRE_ENDPOINT_WIDTH_SCALE 0.78f

/** @ghidraAddress USA: 0x8010ab80 */
extern Gfx g_adTripwireEndpointSetup[TRIPWIRE_ENDPOINT_SETUP_COMMANDS];
/** @ghidraAddress USA: 0x8010abe0 */
extern Gfx g_adTripwireBeamSetup[TRIPWIRE_BEAM_SETUP_COMMANDS];

#endif
