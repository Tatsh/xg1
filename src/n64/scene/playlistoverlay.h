#ifndef XG1_N64_PLAYLISTOVERLAY_H
#define XG1_N64_PLAYLISTOVERLAY_H

/**
 * @file
 * Rendering of the depth mask, overlay animation, and foreground sprite of the scene playlist.
 */

/** Render the playlist's depth mask, overlay animation, and foreground sprite.
 * A negative transition pattern clears the full 320-by-240 depth buffer, then restores the
 * colour target and one-cycle rendering. Otherwise set depth-only transition rendering and
 * draw the selected pattern with black RGB. Configure fog from 950 to 1000 with opaque black.
 * Disable the animation background callback while updating and drawing the overlay's slots,
 * then assign RenderScreenTransitionPattern as the callback. Begin sprite rendering, select
 * translucent depth-tested drawing, and use primitive depth 16383. Resolve the overlay sprite
 * handle and draw frame zero at sprite coordinates (1056,192), with 16.16 scale 65536.
 * End sprite rendering and restore pixel depth selection. Other graphics settings remain.
 * @pre Graphics buffers and both framebuffer targets are initialised with sufficient space.
 * The overlay animation is a valid complete slot container for UpdateAndDrawSceneAnimationSlots;
 * its prefix type must not be used to allocate or stride containers. The overlay sprite handle
 * resolves to valid frames. Transition, animation, resource, and sprite services are available.
 * Shared state is used exclusively during rendering. Referenced assets and graphics output
 * storage do not overlap. Required helper arithmetic and allocations satisfy their interfaces.
 * @ghidraAddress USA: 0x800d95c0
 */
void RenderScenePlaylistOverlay(void);

#endif
