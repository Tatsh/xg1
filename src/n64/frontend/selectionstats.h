#ifndef XG1_N64_SELECTIONSTATS_H
#define XG1_N64_SELECTIONSTATS_H

/**
 * @file
 * Vehicle names, class labels, and the statistic bars drawn on the vehicle-selection screen.
 */

#include "n64/frontend/selectionpanel.h"
#include "n64/graphics/sprite.h"
#include "n64/resource/resource.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/text/font.h"

/** Selection-statistic layout, fixed-point values, font sizes, and sprite frames. */
enum {
    SELECTION_STATS_INSET_NUMERATOR = 15, /*!< Extent multiplier before division by sixteen. */
    SELECTION_STATS_INSET_BIAS = 160,     /*!< Bias added before the signed inset division. */
    SELECTION_STATS_INSET_DIVISOR = 16,   /*!< Signed inset division, truncated towards zero. */
    SELECTION_STATS_RIGHT_OFFSET = 142,   /*!< Pixels subtracted from the inset right coordinate. */
    SELECTION_STATS_LEFT_OFFSET = 24,     /*!< Pixels added to the inset left coordinate. */
    SELECTION_STATS_CLASS_TEXT_BASE = 205, /*!< Localised Laser, Pulse, and Excel identifiers. */
    SELECTION_STATS_CLASS_HEIGHT = 5,      /*!< Class-label font height in pixels. */
    SELECTION_STATS_CLASS_Y_OFFSET = 6,    /*!< Class label displacement above the statistic row. */
    SELECTION_STATS_CLASS_REGION_WIDTH = 128, /*!< Class text-region width in pixels. */
    SELECTION_STATS_REGION_HEIGHT = 1,        /*!< Text-region height used for both labels. */
    SELECTION_STATS_NAME_HEIGHT = 16,         /*!< Single-player name font height in pixels. */
    SELECTION_STATS_NAME_REGION_WIDTH = 1,    /*!< Single-player name text-region width. */
    SELECTION_STATS_SINGLE_PLAYER = 1,     /*!< Player count and minimum enabling the name label. */
    SELECTION_STATS_FIRST_LEVEL_FRAME = 5, /*!< Sprite frame for the minimum statistic level. */
    SELECTION_STATS_MAXIMUM_LEVEL = 9,     /*!< Upper limit of the displayed statistic level. */
    SELECTION_STATS_VALUE_SCALE = 256,     /*!< Fractional scale of each signed statistic value. */
    SELECTION_STATS_PIXEL_SCALE = 4,       /*!< Quarter-pixel sprite coordinate multiplier. */
    SELECTION_STATS_LEVEL_X_OFFSET = 3,    /*!< Pixels subtracted for each level sprite. */
    SELECTION_STATS_COLUMN_STEP = 27,      /*!< Horizontal advance between statistic columns. */
    SELECTION_STATS_UNITY_SCALE = 65536,   /*!< Unity sprite scale in 16.16 units. */
    SELECTION_STATS_WHITE_COMPONENT = 255  /*!< Primitive white colour component. */
};

/** Class-label RGB colour before opacity is supplied separately. */
#define SELECTION_STATS_CLASS_COLOR 0x00c0c0c0U

/** Relative localised class identifiers indexed by selected vehicle, zero through nine.
 * Values zero, one, and two select Laser, Pulse, and Excel from the USA text resource.
 * @ghidraAddress USA: 0x8010cf40
 */
extern const s32 g_anSelectionStatisticsClassTextOffsets[SELECTION_VEHICLE_CAPACITY];
/** Label sprite frames in the five displayed statistic columns, in display order.
 * @ghidraAddress USA: 0x8010d180
 */
extern const u8 g_abSelectionStatisticsLabelFrames[SELECTION_STATISTIC_COUNT];
/** Terminated ASCII names indexed by selected vehicle, zero through nine.
 * @ghidraAddress USA: 0x8010d188
 */
extern const char *g_apSelectionStatisticsVehicleNames[SELECTION_VEHICLE_CAPACITY];
/** Shadow-enabled right-aligned class-label format with height, colour, opacity, and region.
 * @ghidraAddress USA: 0x8009e560
 */
extern const char g_szSelectionStatisticsClassFormat[8];
/** Left-aligned ASCII name format with height and region; class-label colour and opacity persist.
 * @ghidraAddress USA: 0x8009e568
 */
extern const char g_szSelectionStatisticsNameFormat[5];
/** Double-precision bottom-coordinate multiplier, 0.92. @ghidraAddress USA: 0x8009e570 */
extern const f64 g_dSelectionStatisticsBottomScale;
/** Vertical offset subtracted before truncating statistic-row Y, 30 pixels.
 * @ghidraAddress USA: 0x8009e578
 */
extern const f64 g_dSelectionStatisticsRowOffset;
/** Vertical offset subtracted before truncating the name-label Y, 12 pixels.
 * @ghidraAddress USA: 0x8009e580
 */
extern const f64 g_dSelectionStatisticsNameOffset;

/** Draw the selected vehicle's class/name labels and five statistic sprite pairs.
 * Coordinates use signed, truncating inset divisions and double-precision bottom scaling.
 * Only one current player with minimum one displays the ASCII name. Each statistic is divided
 * by 256 towards zero, clamped to zero through nine, and added to sprite frame five. The label
 * frame follows it at a three-pixel X displacement. Reload the sprite resource for each draw.
 * Text receives the incoming opacity; sprite primitive alpha uses only its low byte.
 * @param vehicle Unused displayed-vehicle identifier retained by the menu callback interface.
 * @param statistics Readable five-element signed fixed-eight statistic array.
 * @param left Left extent used to position the optional name label.
 * @param right Right extent used to position the class label and first statistic column.
 * @param top Unused top extent retained by the menu callback interface.
 * @param bottom Bottom extent used to position the statistic row and name label.
 * @param opacity Label opacity, normally zero through 255; sprite alpha narrows to eight bits.
 * @param selectedVehicle Selected profile vehicle index, zero through nine.
 * @pre Selection tables, localisation, font state, and the statistic sprite resource are valid.
 * Graphics storage accommodates text, renderer setup, three direct commands, and ten sprite
 * submissions. Coordinate arithmetic fits signed 32 bits and double-to-integer conversions
 * are representable. Sprite coordinates narrow to signed sixteen bits after multiplication.
 * @ghidraAddress USA: 0x800e5d68
 */
void DrawVehicleSelectionStatistics(s32 vehicle,
                                    const s32 *statistics,
                                    s32 left,
                                    s32 right,
                                    s32 top,
                                    s32 bottom,
                                    s32 opacity,
                                    s32 selectedVehicle);

#endif
