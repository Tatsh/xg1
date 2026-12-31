#ifndef XG1_FULLRACEHUD_H
#define XG1_FULLRACEHUD_H

#include "n64/hud/elapsedlaptime.h"
#include "n64/hud/energygauge.h"
#include "n64/hud/healthgauge.h"
#include "n64/hud/raceprogressstrip.h"
#include "n64/hud/speedometer.h"
#include "n64/hud/textracehud.h"
#include "n64/hud/turnindicator.h"
#include "n64/race/raceconfiguration.h"
#include "n64/race/racegraphicsbegin.h"

enum {
    FULL_HUD_FRAMEBUFFER_WIDTH = 320,
    FULL_HUD_MODE_PAIR_COUNT = 2,
    FULL_HUD_OFFSCREEN_MARKER_MODE = 0,
    FULL_HUD_HORIZONTAL_PROGRESS = 0,
    FULL_HUD_PICKUP_X = 28,
    FULL_HUD_PICKUP_Y = 37,
    FULL_HUD_COMPACT_PICKUP_Y = 18,
    FULL_HUD_WEAPON_X = 268,
    FULL_HUD_WEAPON_Y = 120,
    FULL_HUD_TURN_X = 52,
    FULL_HUD_TURN_Y = 120,
    FULL_HUD_PROGRESS_X = 160,
    FULL_HUD_PROGRESS_Y = 30,
    FULL_HUD_CLOCK_X = 238,
    FULL_HUD_CLOCK_Y = 18,
    FULL_HUD_LAP_X = 244,
    FULL_HUD_LAP_Y = 34,
    FULL_HUD_LAP_TEXTURE_BASE = 2,
    FULL_HUD_POSITION_X = 28,
    FULL_HUD_POSITION_Y = 18,
    FULL_HUD_POSITION_TEXTURE_BASE = 6,
    FULL_HUD_FIRST_SUFFIX_TEXTURE = 17,
    FULL_HUD_SECOND_SUFFIX_TEXTURE = 20,
    FULL_HUD_THIRD_SUFFIX_TEXTURE = 18,
    FULL_HUD_OTHER_SUFFIX_TEXTURE = 19,
    FULL_HUD_SUFFIX_X = 8,
    FULL_HUD_SUFFIX_Y = 4,
    FULL_HUD_SPEED_X = 230,
    FULL_HUD_GAUGE_Y = 195,
    FULL_HUD_HEALTH_X = 28,
    FULL_HUD_ENERGY_Y = 211,
    FULL_HUD_RADAR_X = 160,
    FULL_HUD_RADAR_Y = 180,
    FULL_HUD_RADAR_HALF_WIDTH = 96, /*!< Horizontal radar limit from its centre, in pixels. */
    FULL_HUD_RADAR_TEXTURE = 25,    /*!< HUD atlas descriptor index for full-size radar markers. */
    FULL_HUD_RECORD_X = 160,
    FULL_HUD_RECORD_Y = 203,
    FULL_HUD_POPUP_X = 160,
    FULL_HUD_POPUP_Y = 223,
    FULL_HUD_FONT_HEIGHT = 16,
    FULL_HUD_COLOR_MAXIMUM = 255
};

/** Draw the racer's ordinal race position and its suffix in the race HUD.
 * Solo lap and time-trial modes and disabled finish detection suppress both textures.
 * A finished racer uses its final position; other racers use live race position.
 * @param racer Readable racer with valid live and finish positions.
 * @param x Horizontal location of the position glyph in screen pixels.
 * @param y Vertical location of the position glyph in screen pixels.
 * @pre The HUD texture table and display-list cursor are initialised.
 * @ghidraAddress USA: 0x800bb80c
 */
void DrawRacerPositionIndicator(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

/** Draw the current lap indicator from the signed upper half of path progress.
 * A nonzero finish-detection disable flag skips all graphics work. Any nonzero
 * lap is decremented, then the index is capped at the configured last lap.
 * @param racer Readable racer with a valid path-progress word.
 * @param x Horizontal HUD location in screen pixels.
 * @param y Vertical HUD location in screen pixels.
 * @pre The HUD atlas and display-list cursor are initialised, the configured
 * lap count is positive, and the resulting descriptor index is valid.
 * @ghidraAddress USA: 0x800bb76c
 */
void DrawRacerLapIndicator(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#define FULL_HUD_FIELD_OF_VIEW 60.0f
#define FULL_HUD_ASPECT_RATIO (4.0f / 3.0f)
#define FULL_HUD_NEAR_PLANE 160.0f
#define FULL_HUD_PROJECTION_SCALE 0.2f
#define FULL_HUD_WORLD_SCALE 1.0f
#define FULL_HUD_WEAPON_SCALE 0.25f
#define FULL_HUD_TURN_SCALE 0.25f

/** @ghidraAddress USA: 0x80109670 */
extern u32 g_dwFullViewportHudDrawCount;
/** @ghidraAddress USA: 0x8017a7b0 */
extern Mtx g_adFullHudProjectionMatrix;
/** @ghidraAddress USA: 0x8017a770 */
extern Mtx g_adFullHudScaleMatrix;

/** @ghidraAddress USA: 0x800ba4f8 */
void DrawRacerPickupQueue(RacerPhysicsStateCandidate *racer, s32 x, s32 y);
/** Draw three signed decimal score digits over the race HUD.
 * Multiplayer score mode first draws the waving score artwork. The routine
 * then selects the hundreds, tens, and ones descriptors from the HUD atlas,
 * without clamping negative scores or values above three digits.
 * @param racer Readable racer with its current score at offset 0x484.
 * @param x Horizontal HUD origin; digits begin at x plus 32, 40, and 48.
 * @param y Vertical HUD origin for the artwork and all three digits.
 * @pre HUD textures and graphics command storage are initialised. Derived
 * atlas indices are valid for the racer's score.
 * @ghidraAddress USA: 0x800bb310
 */
void DrawRacerScoreDigits(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

/** Clear the depth buffer for a full-screen viewport and draw the single-player race HUD.
 * Steering disruption shakes every HUD element by a random offset scaled from its strength.
 * Score modes draw score digits instead of the lap clock and omit the record notification.
 * @param racer Racer whose state the HUD reports; its record notification counter decrements.
 * @param viewport Screen rectangle of the viewport in pixels.
 * @param camera Camera that supplies the far clip distance for the HUD projection.
 * @param scale Multiplier applied to the camera far clip distance.
 * @pre The display-list cursor, depth and colour buffers, and HUD textures are initialised.
 * @ghidraAddress USA: 0x800bfea0
 */
void RenderFullViewportRaceHud(RacerPhysicsStateCandidate *racer,
                               RaceViewportRectangleCandidate *viewport,
                               RaceViewportCameraCandidate *camera,
                               f32 scale);

#endif
