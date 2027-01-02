#ifndef XG1_N64_SPATIALSOUNDLIFECYCLE_H
#define XG1_N64_SPATIALSOUNDLIFECYCLE_H

/**
 * @file
 * Shared lifecycle service of the spatial sound callbacks.
 */

#include "n64/audio/sound.h"

/** Maintain a spatial sound slot for one callback event.
 * Start initializes pitch, volume, pan, and effects mix. Update recalculates
 * spatial controls when a position is available or fades the volume otherwise.
 * Release clears the optional request handle. Other events leave state intact.
 * @param event Sound effect callback event identifier.
 * @param slot Writable active sound slot.
 * @param position Optional three-component source position.
 * @param velocity Optional three-component source velocity.
 * @param listenerIndex Explicit listener or nearest-listener selector.
 * @param stopWhenSilent Return minus one after spatial rejection when nonzero.
 * @param requestHandle Optional handle cleared on release.
 * @return Minus one when the sound should stop, otherwise zero.
 * @pre The slot and any supplied vectors or handle point to writable/valid storage.
 * @ghidraAddress USA: 0x8005a764
 */
s32 HandleSpatialSoundLifecycle(u32 event,
                                SoundEffectSlot *slot,
                                const f32 *position,
                                const f32 *velocity,
                                s32 listenerIndex,
                                s32 stopWhenSilent,
                                s32 *requestHandle);

#endif
