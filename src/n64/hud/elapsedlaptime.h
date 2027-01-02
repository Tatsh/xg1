#ifndef XG1_N64_ELAPSEDLAPTIME_H
#define XG1_N64_ELAPSEDLAPTIME_H

/**
 * @file
 * The lap clock of the graphical race HUDs and the constants of its digit layout.
 */

#include "n64/race/racerphysics.h"

/** Lap clock tick conversion, atlas descriptors, and horizontal pixel offsets. */
enum {
    LAP_CLOCK_UNSTARTED = -1,          /*!< Start-tick sentinel displayed as zero elapsed time. */
    LAP_CLOCK_TICKS_PER_SECOND = 60,   /*!< Simulation ticks represented by one displayed second. */
    LAP_CLOCK_TICKS_PER_MINUTE = 3600, /*!< Simulation ticks represented by one displayed minute. */
    LAP_CLOCK_MAX_TICKS = 35999, /*!< Upper clamp, displaying nine minutes and 59.98 seconds. */
    LAP_CLOCK_DECIMAL_BASE = 10, /*!< Divisor and remainder base for each pair of digits. */
    LAP_CLOCK_HUNDREDTHS_PER_SECOND = 100, /*!< Scale of the displayed fractional second. */
    LAP_CLOCK_DIGIT_TEXTURE = 6, /*!< Atlas index of zero; following nine entries are digits. */
    LAP_CLOCK_SEPARATOR_TEXTURE = 16, /*!< Atlas descriptor between displayed digit groups. */
    LAP_CLOCK_MINUTE_X = 8,           /*!< Single minute digit offset from the origin, in pixels. */
    LAP_CLOCK_FIRST_SEPARATOR_X = 14, /*!< Separator after the minute digit, in pixels. */
    LAP_CLOCK_SECONDS_TENS_X = 20,    /*!< Seconds tens offset from the origin, in pixels. */
    LAP_CLOCK_SECONDS_ONES_X = 28,    /*!< Seconds ones offset from the origin, in pixels. */
    LAP_CLOCK_SECOND_SEPARATOR_X = 34, /*!< Separator after the seconds pair, in pixels. */
    LAP_CLOCK_HUNDREDTHS_TENS_X = 40,  /*!< Fractional tens offset from the origin, in pixels. */
    LAP_CLOCK_HUNDREDTHS_ONES_X = 48,  /*!< Fractional ones offset from the origin, in pixels. */
    LAP_CLOCK_OPAQUE_COMPONENT = 255   /*!< White primitive colour and opacity components. */
};

/**
 * Draw the current lap clock, or the frozen final-lap clock after finishing.
 * A nonzero finish-detection disable flag suppresses all reads and graphics work.
 * An unstarted racer displays zero even if its finish state is nonzero. Otherwise,
 * subtract lastLapStartTick from the current simulation tick while racing, or use
 * finishLapTicks after finishing. Clamp only above 35,999 ticks (9:59.98).
 * Draw one minute digit, two seconds digits, two separators, and two hundredths
 * digits. Fractional seconds truncate from the 60 Hz simulation tick remainder.
 * Each rectangle call reads the current HUD atlas pointer again. The racer is unchanged.
 * @param racer Readable racer state; unused while finish detection is disabled.
 * @param x Horizontal origin in screen pixels; the last digit starts at x plus 48.
 * @param y Vertical origin in screen pixels, forwarded unchanged to all seven draws.
 * @pre HUD textures, palette data, and the graphics cursor are initialised. Command
 * storage fits two direct commands and seven rectangle calls. Tick subtraction and
 * pixel offsets fit s32. Derived atlas indices are valid; negative elapsed ticks are
 * not clamped. Nonnegative elapsed ticks select only digit and separator descriptors.
 * @ghidraAddress USA: 0x800bb47c
 */
void DrawRacerElapsedLapTime(RacerPhysicsStateCandidate *racer, s32 x, s32 y);

#endif
