#ifndef XG1_N64_PICKUPQUEUE_H
#define XG1_N64_PICKUPQUEUE_H

/**
 * @file
 * Drawing of the queued boost charges of a racer in the race HUD.
 */

#include "n64/hud/racehud.h"
#include "n64/hud/raceprogressstrip.h"
#include "n64/hud/speedometer.h"
#include "n64/scene/scene.h"

/** HUD atlas positions, animation intervals, and palette limits for queued boost charges. */
enum {
    PICKUP_QUEUE_ICON_TEXTURE = 29,   /*!< Sixteen-pixel rotating charge icon. */
    PICKUP_QUEUE_FRAME_TEXTURE = 30,  /*!< First of eight animation frames drawn over the icon. */
    PICKUP_QUEUE_FRAME_COUNT = 8,     /*!< Animation frames indexed by the simulation tick. */
    PICKUP_QUEUE_TICKS_PER_FRAME = 5, /*!< Simulation ticks per frame of the outer animation. */
    PICKUP_QUEUE_ICON_CENTER =
        8, /*!< Half-width and half-height of the rotating icon, in pixels. */
    PICKUP_QUEUE_ICON_SPACING = 18, /*!< Horizontal distance between queued charge icons. */
    PICKUP_QUEUE_READY_TIMER = -1,  /*!< Unused charge; active charges instead store a countdown. */
    PICKUP_QUEUE_PALETTE_COLORS = 16, /*!< RGBA5551 colours generated for an active charge. */
    PICKUP_QUEUE_PALETTE_BANK = 7,    /*!< TLUT bank replaced by each generated charge palette. */
    PICKUP_QUEUE_COLOR_MAX = 255,     /*!< Opaque white component before palette interpolation. */
    PICKUP_QUEUE_WEIGHT_ONE = 4096,   /*!< Unit weight for fixed-twelve interpolation. */
    PICKUP_QUEUE_ALPHA_TARGET = 1024, /*!< Extrapolated fade target, clamped above to 255. */
    PICKUP_QUEUE_ANGLE_PER_TICK = 16, /*!< Degrees per tick of an active charge's timer. */
    PICKUP_QUEUE_COMPONENT_STEP = 8,  /*!< Eight-bit RGB values per RGBA5551 component step. */
    PICKUP_QUEUE_COMPONENT_MASK = 31, /*!< Five-bit colour component mask. */
    PICKUP_QUEUE_RED_SHIFT = 11,      /*!< RGBA5551 bit position of the red component. */
    PICKUP_QUEUE_GREEN_SHIFT = 6,     /*!< RGBA5551 bit position of the green component. */
    PICKUP_QUEUE_BLUE_SHIFT = 1,      /*!< RGBA5551 bit position of the blue component. */
    PICKUP_QUEUE_OPAQUE_BIT = 1,      /*!< RGBA5551 coverage bit set on every generated colour. */
    PICKUP_QUEUE_NO_TARGET = -1 /*!< Apply the angle instead of orienting towards a target point. */
};

/** Opaque edge mode with coverage from texture alpha, used for an unused charge. */
#define PICKUP_QUEUE_READY_RENDER_MODE (G_RM_OPA_SURF | AA_EN | CVG_X_ALPHA | ALPHA_CVG_SEL)

/** Sixteen RGBA5551 colours per graphics bank, with two banks per viewport. */
typedef u16 PickupQueuePaletteBanks[SCENE_MATRIX_BANK_COUNT][PICKUP_QUEUE_PALETTE_COLORS];

/**
 * Sixteen four-byte source colours; RGB occupies the first three bytes, and the fourth is ignored.
 * @ghidraAddress USA: 0x80109100
 */
extern const u8 g_aabPickupQueuePaletteColors[PICKUP_QUEUE_PALETTE_COLORS][4];
/**
 * Palette storage indexed by HUD viewport and graphics bank; the viewport bound is unrecovered.
 * Each active icon overwrites the current viewport/bank palette before uploading it to TLUT bank 7.
 * @ghidraAddress USA: 0x801801d0
 */
extern PickupQueuePaletteBanks g_aawPickupQueuePaletteBuffers[];
/**
 * Countdown-to-fixed-twelve palette/fade weight, equal to 4096 / 360 in double precision.
 * @ghidraAddress USA: 0x8009c8d0
 */
extern const f64 g_dPickupQueueCountdownWeightScale;

/**
 * Draw queued boost charges using the current HUD atlas, viewport, graphics bank, and command
 * cursor. The shared palette is uploaded even for an empty queue. An unused charge spins with
 * simulation time and receives an animated outer frame. An active charge uses its countdown for
 * colour, alpha, and angle; only the upper colour weight and alpha bounds are clamped. The loop
 * rereads the queue count after drawing each icon, and timer reads after callbacks observe current
 * racer storage.
 * @param racer Readable racer with zero to six valid queue entries; helpers may update queue state.
 * @param x Left edge of the first icon, in pixels; subsequent icons advance eighteen pixels.
 * @param y Top edge of each icon, in pixels.
 * @pre The HUD atlas includes descriptors 29 through 37. Command storage has sufficient capacity,
 * current viewport and bank indices address allocated palette storage, and timer values permit
 * signed fixed-point arithmetic. Shared racer layout remains partially reconstructed.
 * @ghidraAddress USA: 0x800ba4f8
 */
void DrawRacerPickupQueue(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
