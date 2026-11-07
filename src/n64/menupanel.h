#ifndef XG1_N64_MENUPANEL_H
#define XG1_N64_MENUPANEL_H

#include "n64/menuentry.h"

/**
 * Animate a panel towards its position, scale, opacity, and selection targets.
 * @param panel Writable panel with initialised animated coordinates and style fields.
 * @param x Target horizontal coordinate in signed 16.16 pixels.
 * @param y Target vertical coordinate in signed 16.16 pixels.
 * @param scale Target scale in unsigned 16.16 units.
 * @param opacity Target opacity from zero through 255.
 * @param selected Nonzero selects the highlighted appearance.
 * @param snap Nonzero applies the targets immediately; zero advances animation.
 * @ghidraAddress USA: 0x800e0734
 */
void AnimateMenuPanelTransformAndFade(
    MenuEntry *panel, s32 x, s32 y, u32 scale, s32 opacity, s32 selected, s32 snap);

#endif
