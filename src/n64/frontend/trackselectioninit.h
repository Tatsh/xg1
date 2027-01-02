#ifndef XG1_N64_TRACKSELECTIONINIT_H
#define XG1_N64_TRACKSELECTIONINIT_H

/**
 * @file
 * Initialisation of the track-selection screen.
 */

/**
 * Load track-menu artwork and scene playback, reset previews, and initialise menu entries.
 * Labelled multiplayer uses alternate item artwork and scene resources; the initial mode selects
 * both resources even when loading changes configuration. Panel, control, and extra-track artwork
 * are always loaded. The extra entry receives its callback only at secret-racer level three or
 * above, sampled after resource loading. Other levels terminate the entry list at that slot.
 * Reset expansion and both preview indices to negative one, all preview opacities and the frame
 * counter to zero, and title Y to 210 pixels in signed 16.16 units before initialising callbacks.
 * On return from vehicle selection with a configured track below thirteen, a selected category
 * expands its three track rows. Clear the category selection and each row's hidden/disabled flags;
 * set selection on matching track values without clearing other rows' existing selection bits.
 * Configuration and origin changes during entry initialisation are visible to restoration.
 * @param context Opaque context forwarded unchanged to InitializeMenuSelectionCallbacks.
 * @pre Resource, scene, and menu services are initialised and have sufficient storage.
 * The eighteen-entry array includes four categories, twelve normal tracks, the optional extra
 * entry, and its terminator. Restoration requires a nonnegative selected entry; the original
 * signed upper-bound check does not reject negative lookup results. Selected category values
 * are zero through three. Helpers preserve valid storage; identifiers and indices are unchecked.
 * @ghidraAddress USA: 0x800df730
 */
void InitializeTrackSelectionMenu(void *context);

#endif
