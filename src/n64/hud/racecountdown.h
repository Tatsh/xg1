#ifndef XG1_N64_RACECOUNTDOWN_H
#define XG1_N64_RACECOUNTDOWN_H

/**
 * @file
 * The race-start countdown, the attract-mode label, and the qualification message drawn over
 * the race viewports.
 */

#include "common/libultra/include/ultratypes.h"

/** Countdown image indices, animation times, and overlay layout. */
enum {
    RACE_COUNTDOWN_THREE_TEXTURE = 21,     /*!< First countdown image in the HUD CI8 table. */
    RACE_COUNTDOWN_TWO_TEXTURE = 22,       /*!< Second countdown image in the HUD CI8 table. */
    RACE_COUNTDOWN_ONE_TEXTURE = 23,       /*!< Third countdown image in the HUD CI8 table. */
    RACE_COUNTDOWN_GO_TEXTURE = 24,        /*!< Final countdown image in the HUD CI8 table. */
    RACE_COUNTDOWN_THREE_TICK = 180,       /*!< Zero animation offset for the first image. */
    RACE_COUNTDOWN_TWO_TICK = 240,         /*!< Zero animation offset for the second image. */
    RACE_COUNTDOWN_ONE_TICK = 300,         /*!< Zero animation offset for the third image. */
    RACE_COUNTDOWN_GO_TICK = 360,          /*!< Zero animation offset for the final image. */
    RACE_COUNTDOWN_LAST_TICK = 480,        /*!< Last simulation tick permitting countdown draws. */
    RACE_COUNTDOWN_MESSAGE_FADE_STEP = 12, /*!< Opacity decrement per tick before the GO time. */
    RACE_COUNTDOWN_ALPHA_MAXIMUM = 255,    /*!< Largest message opacity. */
    RACE_COUNTDOWN_FONT_HEIGHT = 16,       /*!< Pixel height for both text overlays. */
    RACE_COUNTDOWN_DEMO_SPACING = -1,      /*!< Additional DEMO glyph spacing, in pixels. */
    RACE_COUNTDOWN_SCREEN_WIDTH = 320,     /*!< Width of each text region, in pixels. */
    RACE_COUNTDOWN_SCREEN_HEIGHT = 240,    /*!< Height of the qualification text region. */
    RACE_COUNTDOWN_REGION_EXTENT = 1,      /*!< Height of the single-line DEMO region. */
    RACE_COUNTDOWN_TEXT_Y = 220,           /*!< DEMO and single-line qualification text origin Y. */
    RACE_COUNTDOWN_MULTILINE_Y = 196,      /*!< Qualification origin Y when CR or LF is present. */
    RACE_COUNTDOWN_MESSAGE_X = 4           /*!< Qualification text region origin X. */
};

/** Grey DEMO RGB in the font's low-byte-red representation. */
#define RACE_COUNTDOWN_DEMO_COLOR 0x00c0c0c0U
/** White qualification-message RGB before applying computed opacity. */
#define RACE_COUNTDOWN_MESSAGE_COLOR 0x00ffffffU

/**
 * Null-terminated wide qualification message prepared for a single local player.
 * Preparation clears the first code unit, then copies Final Race or a localised placement
 * substitution for applicable race modes. The complete storage capacity remains unverified;
 * this declaration does not establish an allocation or array stride.
 * @ghidraAddress USA: 0x80176000
 */
extern u16 g_awRaceStagePlacementMessage[];
/** Shadow, alignment, font height, spacing, colour, region, and byte-string commands.
 * @ghidraAddress USA: 0x8009c994
 */
extern const char g_szRaceDemoTextFormat[];
/** Original zero-terminated DEMO label.
 * @ghidraAddress USA: 0x8009c99c
 */
extern const char g_szRaceDemoLabel[];

/**
 * Emit race HUD setup, an attract label or qualification overlay, and timed countdown images.
 * Attract mode draws DEMO independently of simulation tick and suppresses every image. Other
 * modes draw images only through tick 480 inclusive. Single-player qualification text fades
 * as clamp((360 minus tick) times 12, zero, 255); a nonempty message with positive opacity
 * uses Y 196 if CR or LF occurs before its terminator, otherwise Y 220. Font drawing disables
 * batching without restoring its previous value. A drawn qualification message reissues HUD
 * setup and enables the second render-mode blender cycle. The no-text path does not reissue it.
 * The first image is called only before tick 240, the second only before tick 300; the final
 * two are always called within the countdown interval. Image helpers apply their culling.
 * @param x Horizontal image centre in screen pixels; text uses its fixed screen regions.
 * @param y Vertical image centre in screen pixels.
 * @pre Tick subtraction and fade multiplication fit signed 32-bit arithmetic. Qualification
 * text is readable through its terminator when selected. HUD image descriptors and graphics
 * storage satisfy DrawAnimatedCountdownSprite's requirements. Graphics, font, and text services
 * run synchronously; their output storage does not overlap configuration or timing globals.
 * @ghidraAddress USA: 0x800bcd5c
 */
void DrawRaceStartCountdown(s32 x, s32 y);

#endif
