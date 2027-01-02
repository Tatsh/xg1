#ifndef XG1_N64_ARTWORKPANEL_H
#define XG1_N64_ARTWORKPANEL_H

/**
 * @file
 * Rendering of an animated menu artwork panel with its gradient backdrop, sprite, label, border,
 * drop shadow, overlay sprite, and scrolling marquee.
 */

#include "gu.h"
#include "n64/frontend/menuentry.h"
#include "n64/frontend/menuquad.h"
#include "n64/graphics/sprite.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

/** Colours, opacities, and geometry of the artwork panel. */
enum {
    ARTWORK_OPACITY_MAX = 255,            /*!< Full opacity and the overlay shade. */
    ARTWORK_BACKGROUND_FADE_START = 128,  /*!< Opacity above which the backdrop is drawn. */
    ARTWORK_MIN_TEXT_OPACITY = 9,         /*!< Lowest opacity at which the label is drawn. */
    ARTWORK_SPRITE_BASE_BRIGHTNESS = 170, /*!< Sprite shade before a third of the highlight. */
    ARTWORK_TEXT_BASE_BRIGHTNESS = 191,   /*!< Label green and blue before the highlight. */
    ARTWORK_TEXT_BASE_RED = 192,          /*!< Label red before the highlight is subtracted. */
    ARTWORK_TEXT_Y = 3,                   /*!< Label and marquee vertical offset in pixels. */
    ARTWORK_TEXT_HEIGHT = 16,             /*!< Label height for the styled text renderer. */
    ARTWORK_TEXT_REGION_SIZE = 1,         /*!< Width and height of the text region. */
    ARTWORK_SHADOW_OFFSET = 4,            /*!< Shadow offset in quarter pixels. */
    ARTWORK_SHADOW_EXTENT = 8,            /*!< Far shadow edge in quarter pixels. */
    ARTWORK_BORDER_THICKNESS = 4,         /*!< Highlight border thickness in quarter pixels. */
    ARTWORK_SHADOW_OPACITY_DIVISOR = 512, /*!< Divisor of opacity times highlight for shadow. */
    ARTWORK_BORDER_BLUE_NUMERATOR = 7,    /*!< Numerator of the blue share of the border. */
    ARTWORK_BORDER_BLUE_DIVISOR = 8,      /*!< Divisor of the blue share of the border. */
    ARTWORK_ANIMATING = 8,                /*!< Entry flag that suppresses the drop shadow. */
    ARTWORK_SCALE_ONE = 0x10000,          /*!< Unit scale in unsigned 16.16 units. */
    ARTWORK_MARQUEE_TEXT = 141,           /*!< Localised text identifier of the marquee. */
    ARTWORK_MARQUEE_HEIGHT = 5,           /*!< Marquee height for the styled text renderer. */
    ARTWORK_MARQUEE_FADE_CENTER = 512,    /*!< Marquee opacity before distance falloff. */
    ARTWORK_MARQUEE_FADE_STEP = 13,       /*!< Opacity falloff per pixel from the centre. */
    ARTWORK_MARQUEE_ALPHA_DIVISOR = 65025 /*!< Divisor of the marquee opacity, 255 squared. */
};

/** Scale converting signed 16.16 fixed-point values to floating point. */
#define ARTWORK_FIXED_TO_FLOAT (1.0 / 65536.0)
/** Subpixels per pixel in texture rectangle coordinates. */
#define ARTWORK_SUBPIXELS 4.0f
/** Backdrop RGB at the top-left corner, combined with the computed alpha. */
#define ARTWORK_GRADIENT_TOP_LEFT 0x202020U
/** Backdrop RGB at the top-right corner, combined with the computed alpha. */
#define ARTWORK_GRADIENT_TOP_RIGHT 0x606060U
/** Backdrop RGB at the bottom-right corner, combined with the computed alpha. */
#define ARTWORK_GRADIENT_BOTTOM_RIGHT 0xc0c0c0U
/** Backdrop RGB at the bottom-left corner, combined with the computed alpha. */
#define ARTWORK_GRADIENT_BOTTOM_LEFT 0x404040U

/**
 * Draw an artwork panel entry at its animated position and scale.
 *
 * The backdrop is drawn when requested and the opacity exceeds ARTWORK_BACKGROUND_FADE_START.
 * The artwork sprite is drawn for a nonnegative sprite index, the label for a nonzero panel text
 * identifier, and the highlight border with its drop shadow unless the entry is disabled. The
 * overlay sprite is drawn at half opacity, followed by the marquee when requested and the entry is
 * highlighted.
 *
 * @param panel The entry supplying position, scale, opacity, highlight, sprite, label, and flags.
 * @param width The unscaled panel width in pixels.
 * @param height The unscaled panel height in pixels.
 * @param overlaySprite The overlay sprite frame, or a negative value for no overlay or marquee.
 * @param artworkHandle The resource handle of the sprite bank of the artwork sprite.
 * @param overlayHandle The resource handle of the sprite bank of the overlay sprite.
 * @param drawBackground Non-zero to draw the gradient backdrop.
 * @param drawMarquee Non-zero to scroll the marquee text across the overlay.
 * @param scrollPosition The marquee scroll position in pixels, taken modulo the panel width plus
 *     the text width.
 * @pre The menu graphics frame has a free matrix slot and the command list has room.
 * @ghidraAddress USA: 0x800e0b3c
 */
void RenderAnimatedMenuArtworkPanel(MenuEntry *panel,
                                    s32 width,
                                    s32 height,
                                    s32 overlaySprite,
                                    u32 artworkHandle,
                                    u32 overlayHandle,
                                    s32 drawBackground,
                                    s32 drawMarquee,
                                    s32 scrollPosition);

#endif
