#ifndef XG1_N64_REARRADAR_H
#define XG1_N64_REARRADAR_H

/**
 * @file
 * The HUD radar that marks racers behind the observer, with its timing, range, and texture
 * constants.
 */

#include "n64/hud/raceprogressstrip.h"
#include "n64/scene/scene.h"

/** Simulation tick before the radar visibility step can become nonzero. */
#define REAR_RADAR_START_TICK 360
/** Integer tick divisor used before converting radar visibility to floating point. */
#define REAR_RADAR_FADE_TICKS 30
/** Maximum visibility multiplier. */
#define REAR_RADAR_MAXIMUM_VISIBILITY 1.0f
/** Maximum camera depth and world-space distance accepted by the radar. */
#define REAR_RADAR_RANGE 3000.0f
/** Maximum channel and opacity value used by the radar's primitive colour. */
#define REAR_RADAR_COLOR_MAXIMUM 255.0f
/** Scale converting the depth-adjusted horizontal separation to screen pixels. */
#define REAR_RADAR_HORIZONTAL_SCALE 0.2f
/** Double-precision angular response, in degrees per pixel beyond a horizontal edge. */
#define REAR_RADAR_EDGE_ANGLE_SCALE 0.5
/** Minimum edge angle, in degrees. */
#define REAR_RADAR_MINIMUM_ANGLE -90.0f
/** Maximum edge angle, in degrees. */
#define REAR_RADAR_MAXIMUM_ANGLE 90.0f
/** Double-precision multiplier converting remaining world distance to opacity. */
#define REAR_RADAR_DISTANCE_ALPHA_SCALE 0.085
/** Projectile-launch highlighting interval, in simulation ticks. */
#define REAR_RADAR_LAUNCH_TICKS 90.0
/** Double-precision reduction in launch highlight per elapsed simulation tick. */
#define REAR_RADAR_LAUNCH_FADE (1.0 / 90.0)
/** Maximum projectile-launch highlight multiplier. */
#define REAR_RADAR_LAUNCH_MAXIMUM 1.0
/** Sentinel indicating that a racer has not launched a projectile. */
#define REAR_RADAR_NO_LAUNCH -1
/** Vertical texture origin offset, in pixels. */
#define REAR_RADAR_TEXTURE_ORIGIN 32
/** Floating-point vertical texture origin offset, in pixels. */
#define REAR_RADAR_TEXTURE_ORIGIN_FLOAT 32.0f
/** Texture scale used for both axes of the radar draw state. */
#define REAR_RADAR_TEXTURE_SCALE 0x8000
/** Quad target-coordinate sentinel selecting the texture helper's default extent. */
#define REAR_RADAR_DEFAULT_EXTENT -1

/**
 * Draw rearward racers in a horizontally bounded HUD radar.
 *
 * Traverse lap-progress order backward from the observing racer. Skip transparent racers
 * and nonpositive relative depth. Stop at the first excessive depth or world distance.
 * Marker colour and opacity depend on distance and recent projectile launches. Visibility
 * uses integer tick division, producing a step after the initial delay.
 *
 * @param racer Valid observing racer with a valid lap-progress order index.
 * @param viewport Retained caller argument; the original routine does not read it.
 * @param camera Valid camera providing eye, target, and up vectors for the view matrix.
 * @param x Horizontal radar centre, in screen pixels.
 * @param y Vertical marker baseline, in screen pixels.
 * @param halfWidth Nonnegative horizontal limit on either side of x, in pixels.
 * @param textureIndex Valid descriptor index in the current HUD texture atlas.
 * @pre The racer count is positive and the order array contains valid racer indices.
 * @pre Camera vectors form a valid view and all projected values used in conversions are finite.
 * @pre Colour conversions fit u32 and screen-coordinate conversions fit s32.
 * @pre The graphics cursor has space for setup, palette, and marker commands.
 * @ghidraAddress USA: 0x800bde7c
 */
void DrawRearRacerRadar(RacerPhysicsStateCandidate *racer,
                        RaceViewportRectangleCandidate *viewport,
                        RaceViewportCameraCandidate *camera,
                        f32 x,
                        f32 y,
                        s32 halfWidth,
                        s32 textureIndex);

#endif
