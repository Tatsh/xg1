#ifndef XG1_N64_TRACKFLASHRENDER_H
#define XG1_N64_TRACKFLASHRENDER_H

/**
 * @file
 * Layout, constants, and the renderer of intermittent track flashes.
 */

#include "n64/graphics/raceviewportcamera.h"

/** Eighty-byte intermittent flash allocation with an unfinished common interior word. */
typedef struct {
    SceneObject scene;     /*!< Update/render callbacks and scene-list linkage. */
    f32 position[3];       /*!< World-space flash origin. */
    Gfx *displayListStart; /*!< First command of the most recent deferred list. */
    u32 flags;             /*!< Scene flags; constructor enables bits zero and three. */
    u8 unrecovered24[4];   /*!< Unfinished common scene word at 0x24; padding is unproved. */
    f32 upVector[3];       /*!< Negated track resolver output used to orient the flash. */
    s32 identifier;        /*!< Monotonic constructor identifier used by camera selection. */
    s32 remainingPulses;   /*!< Number of pulses remaining in the current sequence. */
    s32 lastVisibleTick;   /*!< Simulation tick of the last in-range, forward-facing render. */
    s32 lastSequenceTick;  /*!< Simulation tick of the last pulse or sequence decision. */
    s32 opacity;   /*!< Signed intensity; positive values draw, low eight bits supply RDP alpha. */
    s32 decayStep; /*!< Per-update intensity decrement, initialised between eight and 39. */
    u8 reverseFacing; /*!< Nonzero reverses the horizontal eye-to-flash orientation. */
    u8 halfWidth;     /*!< Nonzero scales the orientation X/Z axes by one half. */
} IntermittentTrackFlash;

/** Alpha components and the absent selected-flash sentinel. */
enum {
    TRACK_FLASH_RECORD_BYTES = 32,       /*!< Scene-stream advance after a flash placement. */
    TRACK_FLASH_CREATE_PLAYER_LIMIT = 2, /*!< Suppress flashes for two or more local players. */
    TRACK_FLASH_COLOR_MAXIMUM = 255,     /*!< Full primitive RGB and blue environment component. */
    TRACK_FLASH_NONE = -1,               /*!< Camera has no selected intermittent flash. */
    TRACK_FLASH_DISPLAY_COMMANDS = 25 /*!< Original material/quad list including its terminator. */
};

/** Initial timer value before a flash has appeared. */
#define TRACK_FLASH_UNSEEN_TICK (-65536)

/** Sequence assigned to each successfully allocated intermittent flash.
 * @ghidraAddress USA: 0x8010e1d0
 */
extern s32 g_nTrackFlashCreationSequence;

/** Double multiplier applied to the squared single-precision far clip distance.
 * @ghidraAddress USA: 0x8009f0f8
 */
extern const f64 g_dTrackFlashSquaredClipScale;
/** Optional X/Z orientation scale, one half.
 * @ghidraAddress USA: 0x8009f100
 */
#define TRACK_FLASH_HALF_WIDTH_SCALE 0.5f
/** Squared-distance sentinel stored when the selected flash is culled.
 * @ghidraAddress USA: 0x8009f104
 */
extern const f32 g_flTrackFlashNoDistance;
/** Shared textured flash material and quad geometry.
 * @ghidraAddress USA: 0x8010e108
 */
extern Gfx g_adIntermittentTrackFlashDisplayList[TRACK_FLASH_DISPLAY_COMMANDS];

/** Render a nearby forward-facing flash and maintain per-camera flash selection.
 * Always record the list start and append an end marker. Inside the strict squared-distance
 * and negative view-dot tests, draw only positive opacity, update the last-visible tick, and
 * select this flash if already selected or brighter than the current fog-whiteness value.
 * Culling a selected flash clears its identifier and fog whiteness and resets its distance.
 * Drawing builds a horizontal orientation with the stored up vector, optionally reverses
 * facing and halves X/Z scale, adds eye-relative translation, and allocates one scene matrix.
 * @param camera Writable complete camera, including selected flash and fog fields.
 * @param object Writable complete flash allocation with valid finite position and up vector.
 * @param bufferIndex Scene matrix bank, zero or one.
 * @pre Alternate display-list storage has room for five commands and the matrix pool has a
 * free slot when drawing. Matrix results permit signed fixed-point conversion. Camera,
 * object, matrix pool, and command storage do not overlap. Inherited unfinished ranges remain
 * unfinished and are preserved. Rendering and matrix services are initialised.
 * @ghidraAddress USA: 0x80100c4c
 */
void RenderIntermittentTrackFlash(RaceViewportCameraCandidate *camera,
                                  IntermittentTrackFlash *object,
                                  s32 bufferIndex);

#endif
