#ifndef XG1_N64_VEHICLESELECTIONRENDER_H
#define XG1_N64_VEHICLESELECTIONRENDER_H

/**
 * @file
 * Renderer of the vehicle-selection screen.
 */

/** Render the vehicle-selection background, active panels, and timed instructional hints.
 * Update the procedural texture and draw the opaque black-bordered background. With no local
 * players, draw its overlay at half opacity. A positive unused-panel opacity draws another
 * overlay clipped to the bottom-right quadrant, then restores full-screen scissoring.
 * Reread the panel base for each of four controller records and render every nonzero state.
 * Draw the edge frame, then sample the controls-customisation timer. Its text appears for
 * ticks 31 through 53999, fading in and out at twelve opacity units per tick with a plateau
 * of 192. After that font pass, two or more current players raise the current timer to at
 * least 53984. The layout hint independently appears at ticks 31 through 479 with the same
 * fade profile. Helper changes to counts, panel storage, and timers are observed at later reads.
 * @pre Four complete panel records and their renderer inputs are initialised. Graphics,
 * procedural-background, localisation, font, and menu-frame services run synchronously with
 * sufficient command storage. Timers use the original signed 32-bit interpretation.
 * @ghidraAddress USA: 0x800e7900
 */
void RenderVehicleSelectionScreen(void);

#endif
