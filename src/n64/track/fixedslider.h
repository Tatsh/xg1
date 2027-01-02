#ifndef XG1_N64_FIXEDSLIDER_H
#define XG1_N64_FIXEDSLIDER_H

/**
 * @file
 * Fixed-point slider menu items.
 */

#include "n64/audio/sound.h"
#include "n64/frontend/gameoptions.h"
#include "n64/graphics/sprite.h"
#include "n64/libultra/include/io.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"

/** Slider events, fixed-point geometry, control increments, and colour components. */
enum {
    FIXED_SLIDER_RENDER = 4,        /*!< Sprite-layer rendering event after background widgets. */
    FIXED_SLIDER_REPEAT_INPUT = 10, /*!< Repeated directional input from the menu dispatcher. */
    FIXED_SLIDER_HANDLED = 4,       /*!< Consume directional input, including a blocked endpoint. */
    FIXED_SLIDER_ONE = 65536,       /*!< Full slider value and unity sprite scale in 16.16 units. */
    FIXED_SLIDER_STEP = 1024,       /*!< One sixty-fourth of the full slider value per input. */
    FIXED_SLIDER_SOUND_MASK = 4095, /*!< Low bits tested after the setter to select sound steps. */
    FIXED_SLIDER_SOUND_VOLUME = 40960, /*!< Navigation sound volume in 16.16 units. */
    FIXED_SLIDER_SOUND_PAN = 64,       /*!< Centred navigation sound pan. */
    FIXED_SLIDER_PIXEL_SCALE = 4,      /*!< Sprite coordinates use quarter-pixel units. */
    FIXED_SLIDER_TRACK_FRAME = 0,      /*!< Shared sprite frame for the stationary slider track. */
    FIXED_SLIDER_TRACK_OPACITY = 160,  /*!< Translucent track opacity. */
    FIXED_SLIDER_THUMB_OPACITY = 255,  /*!< Fully opaque thumb opacity. */
    FIXED_SLIDER_NORMAL_COMPONENT = 192,  /*!< Unselected grey colour component. */
    FIXED_SLIDER_SELECTED_COMPONENT = 255 /*!< Selected yellow red and green components. */
};

/** Draw a fixed-point slider or apply a repeated horizontal direction.
 * Draw the shared track frame and the entry's thumb frame at unity scale. Selected entries
 * use yellow; other entries use grey. The thumb X uses the incoming value times entry width,
 * with signed division towards zero. Rendering does not clamp the incoming value.
 * Right input has priority when both directions are present. An allowed movement clamps
 * toward zero or one, stores the result, and calls option.applySliderValue with that value.
 * The updated value is reread after the setter; exact multiples of 4096 queue a sound.
 * An endpoint consumes input without invoking the setter or sound service.
 * @param entries Writable menu-entry array with the original 52-byte N64 stride.
 * @param index Valid slider entry index.
 * @param event FIXED_SLIDER_RENDER or FIXED_SLIDER_REPEAT_INPUT; other events return zero.
 * @param buttons Controller and synthetic stick bits; only horizontal directions are used.
 * @param context Unused menu callback context.
 * @return FIXED_SLIDER_HANDLED for any horizontal input during the repeat event; otherwise zero.
 * @pre The entry's slider pointer and setter are valid. The sprite resource is loaded, and
 * rendering has command space for six direct commands plus both sprite submissions. Geometry
 * products and sums fit signed 32 bits; final sprite coordinates narrow to signed sixteen bits.
 * Values normally range from zero through FIXED_SLIDER_ONE. An out-of-range value is not
 * repaired when its selected direction is blocked; a permitted move clamps only that direction.
 * @ghidraAddress USA: 0x80069f60
 */
s32 HandleFixedPointSliderMenuItem(
    MenuEntry *entries, s32 index, s32 event, u32 buttons, void *context);

#endif
