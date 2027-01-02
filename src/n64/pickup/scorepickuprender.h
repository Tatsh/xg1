#ifndef XG1_N64_SCOREPICKUPRENDER_H
#define XG1_N64_SCOREPICKUPRENDER_H

/**
 * @file
 * Rendering of the oriented artwork of score pickups.
 */

#include "n64/pickup/scorepickupstate.h"

/** Score artwork dimensions, primitive colour, and setup packet count. */
enum {
    SCORE_PICKUP_ARTWORK_HALF_WIDTH = 160,  /*!< Half the 320-unit source panel width. */
    SCORE_PICKUP_ARTWORK_HALF_HEIGHT = 120, /*!< Half the 240-unit source panel height. */
    SCORE_PICKUP_WORLD_LIFT = 120,  /*!< Translation along the oriented panel's local Y axis. */
    SCORE_PICKUP_MAX_OPACITY = 192, /*!< Primitive alpha at full phase progress. */
    SCORE_PICKUP_COLOR_WHITE = 255, /*!< White primitive RGB and mesh opacity argument. */
    SCORE_PICKUP_ARTWORK_SETUP_COMMANDS = 26 /*!< Complete display list, including its end. */
};

/** Complete fixed render setup with indexed texture and RGBA16 palette commands.
 * @ghidraAddress USA: 0x801101d8
 */
extern Gfx g_adScorePickupArtworkSetup[SCORE_PICKUP_ARTWORK_SETUP_COMMANDS];
/** Double growth/expiry scale per phase-progress unit, 0.666/256.
 * @ghidraAddress USA: 0x8009f2d8
 */
extern const f64 g_dScorePickupProgressScale;
/** Fixed collected-phase scale, nearest float to 0.666.
 * @ghidraAddress USA: 0x8009f2e0
 */
extern const f32 g_flScorePickupCollectedScale;
/** Fixed available/default-phase scale, nearest float to 0.666.
 * @ghidraAddress USA: 0x8009f2e4
 */
extern const f32 g_flScorePickupAvailableScale;

/** Append oriented score-pickup artwork to the alternate display-list stream.
 * Hidden phase appends only an end command. Other phases append setup and white primitive
 * colour, then centre a 320-by-240 panel, scale with a negative Y axis, lift it by 120 local
 * units, orient it from the pickup's direction/up vectors, and translate by position minus
 * cameraPosition. Growing/expiring phases scale by progress times 0.666/256. Collected phase
 * retains scale 0.666. Those three phases use signed wrapped progress times 192, divided by
 * 256 towards zero, for the primitive alpha byte. Other phases use scale 0.666 and alpha 192.
 * Pack into the selected scene-matrix bank, append its load command, increment the matrix
 * count, and render the cached artwork with opacity 255, depth testing, and alternate output.
 * Matrix count and base are reread after packing. Every path terminates the display list.
 * @param cameraPosition Readable XYZ camera origin, unused while hidden.
 * @param state Readable complete pickup state; artwork is cached before rendering helpers.
 * @param position Readable XYZ world position, unused while hidden.
 * @param bufferIndex Scene-matrix bank, zero or one; mesh vertices use g_nViewportMatrixBank.
 * @pre Nonhidden rendering requires valid artwork, finite matrix arithmetic, representable
 * signed 16.16 output, sufficient command storage, a valid mesh bank, and a free scene-matrix slot.
 * Input objects do not overlap command or matrix output storage. Camera and position vectors
 * may coincide.
 * @ghidraAddress USA: 0x801052ac
 */
void RenderScorePickupArtwork(const f32 cameraPosition[3],
                              ScorePickupState *state,
                              f32 position[3],
                              s32 bufferIndex);

#endif
