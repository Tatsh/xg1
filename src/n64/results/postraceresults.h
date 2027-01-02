#ifndef XG1_N64_POSTRACERESULTS_H
#define XG1_N64_POSTRACERESULTS_H

/**
 * @file
 * Rows, state, and rendering of the post-race results screen, with the menu-widget text state
 * that the screen sets before drawing its menu.
 */

#include "common/sceneanimation.h"
#include "common/widestring.h"
#include "math.h"
#include "n64/audio/sound.h"
#include "n64/frontend/menuquad.h"
#include "n64/frontend/pausemenu.h"
#include "n64/graphics/sprite.h"
#include "n64/race/racerphysics.h"
#include "n64/resource/localization.h"
#include "n64/resource/resource.h"
#include "n64/results/raceresults.h"
#include "n64/results/resultsborder.h"
#include "n64/results/resultscascade.h"
#include "n64/results/resultsrow.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/save/saveprofile.h"
#include "n64/text/font.h"

/** One results row, built from a finish record when the results screen opens. */
typedef struct {
    s32 racerIndex;                               /*!< Index of the racer in the racer array. */
    ResultsDriverProfilePrefixCandidate *profile; /*!< Entrant profile of the racer. */
    RacerPhysicsStateCandidate *racer;            /*!< Physics state of the racer. */
    s32 finishTicks;   /*!< Finish time in 60 Hz ticks, capped at 35999, or negative for none. */
    s32 gapTicks;      /*!< Finish time minus the finish time of the first row. */
    s32 awardedPoints; /*!< Championship points earned by the race. */
    s32 animatedAwardedPoints; /*!< Points counted up on the points row towards awardedPoints. */
    s32 initialPlace;          /*!< Finishing place, the tie-break of the ranking sorts. */
    s32 highlightedLapIndex;   /*!< Lap whose time is highlighted as a record, or -1 for none. */
} PostRaceResultCandidate;

/**
 * Results rows, allocated through a movable resource handle and first filled in finishing order.
 *
 * @ghidraAddress USA: 0x8017aa84
 */
extern PostRaceResultCandidate *g_pPostRaceResults;
/**
 * Pointers to the results rows, sorted by championship points for the points row style.
 *
 * @ghidraAddress USA: 0x8017aa90
 */
extern PostRaceResultCandidate *g_adRankedPostRaceResults[8];
/**
 * Number of results rows.
 *
 * @ghidraAddress USA: 0x8017aab0
 */
extern s32 g_nPostRaceResultCount;
/**
 * Vehicle model of the first row when it is human and fewer than five rows exist, or null.
 *
 * @ghidraAddress USA: 0x8017aab8
 */
extern RacerPhysicsModelCandidate *g_pPostRaceResultsModel;
/**
 * Nonzero when the continue choice is offered.
 *
 * @ghidraAddress USA: 0x8017ab2c
 */
extern s32 g_nPostRaceCanContinue;
/**
 * Menu-worker frame at which the next point is counted up, or -1 before counting starts.
 *
 * @ghidraAddress USA: 0x8017aadc
 */
extern s32 g_nPostRacePointsNextTick;
/**
 * Menu-worker frame at which the record-lap highlight starts fading in, or -1 before it is
 * scheduled.
 *
 * @ghidraAddress USA: 0x8017aae0
 */
extern s32 g_nPostRaceLapHighlightStartTick;
/**
 * Opacity of the results menu, the save prompt, and the password.
 *
 * @ghidraAddress USA: 0x8017ab44
 */
extern s32 g_nPostRaceMenuOpacity;
/**
 * Opacity of the save sprites shown during the save sequence.
 *
 * @ghidraAddress USA: 0x8017ab40
 */
extern s32 g_nPostRaceSpriteOpacity;
/**
 * Nonzero when the race completed a progression stage after which the game is saved.
 *
 * @ghidraAddress USA: 0x8017ab48
 */
extern s32 g_nPostRaceSessionSavePending;
/**
 * Nonzero after a tournament race that can continue.
 *
 * @ghidraAddress USA: 0x8017ab4c
 */
extern s32 g_nPostRaceTournamentSavePending;
/**
 * Nonzero when a progression outcome outside tournament mode awaits saving.
 *
 * @ghidraAddress USA: 0x8017ab50
 */
extern s32 g_nPostRaceProgressSavePending;
/**
 * Nonzero when the progression password is drawn below the results.
 *
 * @ghidraAddress USA: 0x8017aad4
 */
extern s32 g_nPostRacePasswordVisible;
/**
 * Championship points needed to continue the progression, or -1 when no target applies.
 *
 * @ghidraAddress USA: 0x8017aad0
 */
extern s32 g_nPostRaceTargetPoints;
/**
 * Progression outcome. -1 is none, zero a missed points target, one a podium finish of the
 * final stage, and two a win of the final stage or a completed tournament.
 *
 * @ghidraAddress USA: 0x8017aac0
 */
extern s32 g_nPostRaceProgressionResult;
/**
 * Frame counter of the menu worker, seeded from the simulation tick.
 *
 * @ghidraAddress USA: 0x80095f44
 */
extern s32 g_nMenuWorkerFrameCounter;
/**
 * RGB colour of unselected menu-widget text.
 *
 * @ghidraAddress USA: 0x8016a500
 */
extern u32 g_dwMenuWidgetDefaultTextColorRgb;
/**
 * RGB colour of selected menu-widget text.
 *
 * @ghidraAddress USA: 0x80175390
 */
extern u32 g_dwMenuWidgetSecondaryTextColorRgb;
/**
 * Font height in pixels of menu-widget text.
 *
 * @ghidraAddress USA: 0x80168980
 */
extern s32 g_nMenuWidgetFontPixelHeight;
/**
 * Opacity that scales menu-widget text.
 *
 * @ghidraAddress USA: 0x8016a1b8
 */
extern s32 g_nMenuWidgetTextOpacity;
/**
 * Opacity of the pause panel and the results exit confirmation.
 *
 * @ghidraAddress USA: 0x80171388
 */
extern s32 g_nPauseTransitionOpacity;
/**
 * Byte string of the progression password, encoded for the results screen and decoded from
 * password entry.
 *
 * @ghidraAddress USA: 0x80169cc8
 */
extern char g_szProgressPasswordEntryBuffer[];
/**
 * Byte format of a time in minutes, seconds, and hundredths.
 *
 * The format is `%%d:%%i.%%i`.
 *
 * @ghidraAddress USA: 0x8009e694
 */
extern const char g_szResultsFinishTimeFormat[];
/**
 * Draw the next cell of the current results row and begin its text. The cell is a shaded
 * gradient quad with an optional sprite. Cells in the reveal columns, or with an opacity
 * override, fade and zoom in. Cells from the flip start column turn with the row flip.
 *
 * @param width Cell width in pixels, or a nonpositive value to extend to the panel edge.
 * @param handle Resource handle of the sprite sheet, or zero for no sprite.
 * @param spriteIndex Sprite drawn from the sheet.
 * @param spriteOffsetX Sprite offset from the left edge, or from the right edge when negative.
 * @param textInset Text inset from the left edge; a negative value limits only the width.
 * @param alignment Styled-text layout flags of the cell text.
 * @param opacityOverride Nonzero opacity that replaces the column reveal.
 * @return Nonzero when the cell text has begun, or zero when the cell is still hidden.
 * @pre A results row has begun and menu quad batching and font state are initialised.
 * @ghidraAddress USA: 0x800eb0e0
 */
s32 DrawAnimatedResultsCell(s32 width,
                            u16 handle,
                            s32 spriteIndex,
                            s32 spriteOffsetX,
                            s32 textInset,
                            s32 alignment,
                            s32 opacityOverride);
/** Close the current results row after any active cell text.
 * A nonzero signed slide distance draws one white-to-transparent edge quad,
 * flushes its batch, and restores the identity modelview matrix. If the slide
 * distance is zero, only text closure and matrix restoration run.
 * @pre Results panel geometry, graphics command storage, and menu quad batching
 * are initialised. Queued edge geometry has room for one quad and its commands.
 * @ghidraAddress USA: 0x800eaf44
 */
void EndAnimatedResultsRow(void);

/**
 * Select the smaller value, preferring the first argument when equal.
 *
 * @param a First value, evaluated up to twice.
 * @param b Second value, evaluated up to twice.
 * @return The smaller argument.
 */
#define RESULTS_MIN(a, b) ((a) <= (b) ? (a) : (b))
/**
 * Select the larger value, preferring the first argument when equal.
 *
 * @param a First value, evaluated up to twice.
 * @param b Second value, evaluated up to twice.
 * @return The larger argument.
 */
#define RESULTS_MAX(a, b) ((a) >= (b) ? (a) : (b))
/**
 * Clamp a value to zero through 255.
 *
 * @param v Value, evaluated more than once.
 * @return The clamped value.
 */
#define RESULTS_CLAMP(v) RESULTS_MAX(0, RESULTS_MIN((v), 255))
/**
 * Pack clamped red, green, and blue components with full alpha, red in the low byte.
 *
 * @param r Red component.
 * @param g Green component.
 * @param b Blue component.
 * @return The packed opaque colour.
 */
#define RESULTS_COLOR(r, g, b)                                                                     \
    ((u32)RESULTS_CLAMP(r) | (RESULTS_CLAMP(g) << 8) | (RESULTS_CLAMP(b) << 16) | 0xff000000U)
/**
 * Opacity of the results header. The opacity rises by four per results tick to 255 and is
 * scaled by the visible fraction of the first row flip.
 */
#define RESULTS_HEADER_OPACITY                                                                     \
    (RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) *                                                \
     (180 - g_anPostRaceRowFlipAngles[0] >= 0 ? 90 - g_anPostRaceRowFlipAngles[0] :                \
                                                g_anPostRaceRowFlipAngles[0] - 270) /              \
     90)

/** Row styles of the results screen. */
enum {
    POST_RACE_ROW_FINISH_TIMES, /*!< Finish times and gaps. */
    POST_RACE_ROW_LAP_TIMES,    /*!< Times of each lap. */
    POST_RACE_ROW_POINTS        /*!< Championship points. */
};

/**
 * Draw the results screen: the scene animation, the winner model, the rows in their current
 * style, the header, the points target, the save prompt, the password, the menu, and the save
 * sprites. Drawing the rows also counts up awarded points and schedules the lap highlight.
 *
 * @param context Menu context passed to the menu-entry renderer.
 * @pre The results screen is initialised.
 * @ghidraAddress USA: 0x800ec31c
 */
void RenderPostRaceResultsScreen(void *context);

#endif
