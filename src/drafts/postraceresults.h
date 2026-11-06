#ifndef XG1_POSTRACERESULTS_DRAFT_H
#define XG1_POSTRACERESULTS_DRAFT_H

#include "font.h"
#include "graphicsmemory.h"
#include "localization.h"
#include "math.h"
#include "raceresults.h"
#include "racerphysics.h"
#include "resource.h"
#include "sceneanimation.h"
#include "sound.h"
#include "sprite.h"
#include "widestring.h"

/* shortcut: incomplete profile prefix, extend before allocating or traversing profiles. */
typedef struct {
    s32 points;
    s32 controllerIndex;
    s32 portraitIndex;
    u8 finishPlaceCounts[8];
    u8 resultRating;
    char name[11];
    u8 unrecovered20[4]; /* +0x20 */
    s32 humanControlled;
} ResultsDriverProfilePrefixCandidate;

typedef struct {
    s32 racerIndex;
    ResultsDriverProfilePrefixCandidate *profile;
    RacerPhysicsStateCandidate *racer;
    s32 finishTicks;
    s32 gapTicks;
    s32 awardedPoints;
    s32 animatedAwardedPoints;
    s32 initialPlace;
    s32 highlightedLapIndex;
} PostRaceResultCandidate;

/** @ghidraAddress USA: 0x8017aa84 */
extern PostRaceResultCandidate *g_pPostRaceResults;
/** @ghidraAddress USA: 0x8017aa90 */
extern PostRaceResultCandidate *g_adRankedPostRaceResults[8];
/** @ghidraAddress USA: 0x8017aab0 */
extern s32 g_nPostRaceResultCount;
/** @ghidraAddress USA: 0x8017aad8 */
extern s32 g_nPostRaceResultsTick;
/** @ghidraAddress USA: 0x8017aab8 */
extern void *g_pPostRaceResultsModel;
/** @ghidraAddress USA: 0x8017ab2c */
extern s32 g_nPostRaceCanContinue;
/** @ghidraAddress USA: 0x8017aaf0 */
extern s16 g_adPostRaceResultRowStyles[8];
/** @ghidraAddress USA: 0x8017ab10 */
extern s16 g_nPostRaceResultsHeaderAngle;
/** @ghidraAddress USA: 0x8017aadc */
extern s32 g_nPostRacePointsNextTick;
/** @ghidraAddress USA: 0x8017aae0 */
extern s32 g_nPostRaceLapHighlightStartTick;
/** @ghidraAddress USA: 0x8017ab8c */
extern s32 g_nPostRaceResultsX;
/** @ghidraAddress USA: 0x8017ab90 */
extern s32 g_nPostRaceResultsY;
/** @ghidraAddress USA: 0x8017ab94 */
extern s32 g_nPostRaceResultsWidth;
/** @ghidraAddress USA: 0x8017ab98 */
extern s32 g_nPostRaceResultsHeight;
/** @ghidraAddress USA: 0x8017ab9c */
extern s32 g_nPostRaceResultsRowHeight;
/** @ghidraAddress USA: 0x8017ab44 */
extern s32 g_nPostRaceMenuOpacity;
/** @ghidraAddress USA: 0x8017ab40 */
extern s32 g_nPostRaceSpriteOpacity;
/** @ghidraAddress USA: 0x8017ab48 */
extern s32 g_nPostRaceSessionSavePending;
/** @ghidraAddress USA: 0x8017ab4c */
extern s32 g_nPostRaceTournamentSavePending;
/** @ghidraAddress USA: 0x8017ab50 */
extern s32 g_nPostRaceProgressSavePending;
/** @ghidraAddress USA: 0x8017aad4 */
extern s32 g_nPostRacePasswordVisible;
/** @ghidraAddress USA: 0x8017aad0 */
extern s32 g_nPostRaceTargetPoints;
/** @ghidraAddress USA: 0x8017aac0 */
extern s32 g_nPostRaceProgressionResult;
/** @ghidraAddress USA: 0x80095f44 */
extern s32 g_nMenuWorkerFrameCounter;
/** @ghidraAddress USA: 0x8016a138 */
extern Mtx g_sMenuOrthographicProjection;
/** @ghidraAddress USA: 0x801630e8 */
extern Mtx g_sMenuIdentityMatrix;
/** @ghidraAddress USA: 0x8016a500 */
extern u32 g_dwMenuWidgetDefaultTextColorRgb;
/** @ghidraAddress USA: 0x80175390 */
extern u32 g_dwMenuWidgetSecondaryTextColorRgb;
/** @ghidraAddress USA: 0x80168980 */
extern s32 g_nMenuWidgetFontPixelHeight;
/** @ghidraAddress USA: 0x8016a1b8 */
extern s32 g_nMenuWidgetTextOpacity;
/** @ghidraAddress USA: 0x80171388 */
extern s32 g_nPauseTransitionOpacity;
/** @ghidraAddress USA: 0x80169cc8 */
extern char g_szProgressPasswordEntryBuffer[];
/** @ghidraAddress USA: 0x8009e694 */
extern const char g_szResultsFinishTimeFormat[];
/** @ghidraAddress USA: 0x8009e748 */
extern const char g_szResultsColorFormat[];

/** @ghidraAddress USA: 0x800eb970 */
void RenderRotatingResultsModelPreview(void);
/** @ghidraAddress USA: 0x8005c858 */
void QueueMenuTexturedQuadXY(Gfx **displayList,
                             s32 x,
                             s32 y,
                             s32 width,
                             s32 height,
                             s32 textureX,
                             s32 textureY,
                             s32 texture,
                             u32 topLeft,
                             u32 topRight,
                             u32 bottomRight,
                             u32 bottomLeft);
/** @ghidraAddress USA: 0x8005d12c */
void FlushMenuQuadBatch(Gfx **displayList);
/** @ghidraAddress USA: 0x800eace0 */
s32 BeginAnimatedResultsRow(s32 row, s32 firstColumn, s32 lastColumn, s32 mode, u32 color);
/** @ghidraAddress USA: 0x800eb0e0 */
s32 DrawAnimatedResultsCell(s32 width,
                            u16 handle,
                            s32 spriteIndex,
                            s32 imageHeight,
                            s32 spriteOffsetX,
                            s32 alignment,
                            s32 highlightOpacity);
/** @ghidraAddress USA: 0x800eaf44 */
void EndAnimatedResultsRow(void);
/** @ghidraAddress USA: 0x800eaa80 */
void DrawResultsPanelBorder(void);
/** @ghidraAddress USA: 0x800bd038 */
void DrawFadingRaceStatusPanel(s32 x, s32 y, s32 first, s32 second);

#define RESULTS_MIN(a, b) ((a) < (b) ? (a) : (b))
#define RESULTS_MAX(a, b) ((a) > (b) ? (a) : (b))
#define RESULTS_CLAMP(v) RESULTS_MAX(0, RESULTS_MIN((v), 255))
#define RESULTS_COLOR(r, g, b)                                                                     \
    (0xff000000U | RESULTS_CLAMP(r) | (RESULTS_CLAMP(g) << 8) | (RESULTS_CLAMP(b) << 16))
#define RESULTS_HEADER_OPACITY                                                                     \
    (RESULTS_MIN(g_nPostRaceResultsTick * 4, 255) *                                                \
     (g_nPostRaceResultsHeaderAngle <= 180 ? 90 - g_nPostRaceResultsHeaderAngle :                  \
                                             g_nPostRaceResultsHeaderAngle - 270) /                \
     90)

enum { POST_RACE_ROW_FINISH_TIMES, POST_RACE_ROW_LAP_TIMES, POST_RACE_ROW_POINTS };

/**
 * @stub
 * @ghidraAddress USA: 0x800ec31c
 */
void RenderPostRaceResultsScreen(void *context);

#endif
