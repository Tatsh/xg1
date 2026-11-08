#ifndef XG1_LIGHTING_H
#define XG1_LIGHTING_H

#include "n64/libultra/include/gbi.h"

/** Ambient-colour record with a verified 28-byte stride and an uninterpreted final byte. */
typedef struct {
    s32 origin[3];         /*!< Integer world-space point on the plane. */
    f32 normal[3];         /*!< Normal used for the signed position-to-plane dot product. */
    u8 color[3];           /*!< Ambient red, green, and blue at this sample. */
    u8 unrecoveredTail[1]; /*!< Uninterpreted byte at 0x1b; stored data or padding is unproved. */
} TrackAmbientColorPlane;

/** Fog sample with a verified 32-byte stride and an uninterpreted final byte. */
typedef struct {
    s32 origin[3];       /*!< Integer world-space point on the sample plane. */
    f32 normal[3];       /*!< Normal used for signed camera-to-plane distances. */
    s16 farClipDistance; /*!< Signed far clipping distance in world units. */
    s16 fogStart; /*!< Signed RSP fog-onset parameter; the rendering pass uses an end of 1000. */
    u8 color[3];  /*!< Fog red, green, and blue at this sample. */
    u8 unrecoveredTail[1]; /*!< Uninterpreted byte at 0x1f; padding is not established. */
} TrackFogPlane;

/** Two RSP light banks and persistent sampling and directional-light counters. */
typedef struct PairedLightingState PairedLightingState;

/** Complete 256-byte lighting state with seven directional slots per bank. */
struct PairedLightingState {
    Lights7 lightSets[2];  /*!< Two 120-byte ambient and directional-light blocks. */
    s32 ambientPlaneIndex; /*!< Persistent ambient-plane cursor; zero when the table is absent. */
    s32 frameParity;       /*!< Per-racer parity word toggled after HUD rendering. */
    s32 lightCounts[2];    /*!< Active directional-light counts for the two banks. */
};

/** Clear ambient and directional RGB and approximate the unit diagonal in all seven directions.
 * Hardware padding is preserved. Each signed direction component receives 73.
 * @param lights Writable complete RSP Lights7 block.
 * @ghidraAddress USA: 0x8004e420
 */
void InitializeSevenDirectionalLights(Lights7 *lights);

/** Initialise both RSP light banks and their sampling and update counters.
 * The ambient cursor becomes one, frame parity becomes zero, and both light counts become seven.
 * @param state Writable complete paired lighting state.
 * @ghidraAddress USA: 0x8004e2d8
 */
void InitializePairedLightSets(PairedLightingState *state);

/**
 * Bracket a world position with cyclic ambient-colour planes and update the current light bank.
 * Forward traversal records the last nonnegative plane; reverse traversal records each preceding
 * candidate before testing it. Indices wrap through one to the signed final plane index.
 * RGB interpolation uses the ratio of the first signed distance to the distance difference;
 * an exactly zero difference selects the first colour. Conversion truncates to signed integers
 * before narrowing to bytes. Both ambient colour copies change; padding and directional slots
 * remain untouched. A missing table resets the cursor and supplies neutral grey 128.
 * @param lighting Writable complete paired lighting state with a valid initial plane cursor.
 * @param x World-space X coordinate.
 * @param y World-space Y coordinate.
 * @param z World-space Z coordinate.
 * @param unusedRacer Ignored racer pointer, or null; the callee does not read this argument.
 * @pre Current level metadata and selected light bank are valid. A present table has readable
 * records and traversal eventually brackets the position. Arithmetic and comparisons are finite,
 * and colour conversion fits signed 32 bits. Output does not overlap level or plane storage.
 * @ghidraAddress USA: 0x800a1d9c
 */
void InterpolateTrackAmbientColorAtPosition(
    PairedLightingState *lighting, f32 x, f32 y, f32 z, void *unusedRacer);

/**
 * Select local point lights for a world position and update directional slots in one light bank.
 * @param lighting Writable complete paired lighting state.
 * @param x World-space X coordinate.
 * @param y World-space Y coordinate.
 * @param z World-space Z coordinate.
 * @ghidraAddress USA: 0x800a13e8
 */
void SelectStrongestLocalPointLights(PairedLightingState *lighting, f32 x, f32 y, f32 z);

#endif
