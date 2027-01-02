#ifndef XG1_N64_PLAYLISTINIT_H
#define XG1_N64_PLAYLISTINIT_H

/**
 * @file
 * Projection constants and initialisation of the scene playlist and its sound channels.
 */

#include "n64/audio/sound.h"

/** Full-screen playlist viewport horizontal projection scale and offset, 160 pixels.
 * @ghidraAddress USA: 0x8009df28
 */
extern const f32 g_flScenePlaylistProjectionX;
/** Full-screen playlist viewport vertical projection scale and offset, 120 pixels.
 * @ghidraAddress USA: 0x8009df2c
 */
extern const f32 g_flScenePlaylistProjectionY;
/** Initial base, Doppler, and applied pitch multipliers, all unity.
 * @ghidraAddress USA: 0x8009df30
 */
extern const f32 g_flScenePlaylistInitialPitch;

/** Initialise playlist resources, animation allocations, viewport, playback, and sound channels.
 * Save a heap checkpoint and load the two sprite resources and shared scene resources, then
 * reset the flare registry. Configure viewport zero for 320 by 240 pixels. Allocate seven complete
 * animation states, load their resource data, and initialise each state. Repeat for an overlay
 * animation. Select sequence entry zero, clear current and outgoing overlay flags, disable the
 * outgoing entry and transition pattern, complete the fade, and disable the text clock. Install the
 * screen transition renderer, disable framebuffer clearing before menu draws, and clear the update
 * counter. Allocate eight 28-byte sound channels. Initialise pitch multipliers to unity, volumes
 * and pan to zero, then queue each lifecycle callback with that channel as its first payload. Store
 * each returned token through a fresh channel-base read. Initialise current and outgoing
 * channel-bank offsets to zero and four. Allocation and resource errors are not checked by the
 * original routine. A failed sound request stores its minus-one token and initialisation continues.
 * @pre Heap checkpoints, resources, animations, and sound requests are initialised. All allocations
 * and loaded animation roots are valid. Callbacks preserve valid table and pool storage; changes
 * to record handles, state pointers, sequence data, and channel bases affect subsequent reads.
 * @ghidraAddress USA: 0x800d77c8
 */
void InitializeScenePlaylistPresentation(void);

/** Apply playlist channel controls during sound-slot lifecycle events.
 * Event one initialises slot controls with unit pitch, zero volume, and centred pan. Event two
 * copies channel pitch and pan and clamps volume to zero through 65536 before truncation. Without
 * a channel payload, event two fades slot volume by 1024 and stops once volume is nonpositive.
 * Event three marks a nonnull channel's token inactive. Other events do not change controls.
 * @param event Lifecycle event, normally one through three.
 * @param slot Writable sound slot required by events one and two.
 * @param userData1 Channel address as an unchanged 32-bit payload; zero selects detached fading.
 * @param userData2 Unused second payload.
 * @return Minus one when detached fading finishes; zero otherwise.
 * @pre A nonzero first payload addresses a complete writable playlist sound channel. Channel
 * volume is finite and its clamped value fits signed 32 bits. Slot fade arithmetic fits signed
 * 32 bits. Slot controls and payload storage remain valid for the selected event.
 * @ghidraAddress USA: 0x800daef8
 */
s32 HandleScenePlaylistSoundChannel(s32 event, SoundEffectSlot *slot, u32 userData1, u32 userData2);

#endif
