#include "common/memory.h"
#include "common/sceneanimation.h"
#include "n64/frontend/modeselection.h"
#include "n64/frontend/racemodeselection.h"
#include "n64/frontend/trackselection.h"
#include "n64/frontend/trackselectionupdate.h"
#include "n64/resource/resource.h"
#include "n64/text/font.h"

enum {
    MODE_INITIALIZE_SCENE_RESOURCE = 18,
    MODE_INITIALIZE_ITEM_RESOURCE = 31,
    MODE_INITIALIZE_PANEL_RESOURCE = 32,
    MODE_INITIALIZE_DECORATION_RESOURCE = 28,
    MODE_INITIALIZE_HEADING_HEIGHT = 48,
    MODE_INITIALIZE_SCROLL_TEXT = 103,
    MODE_INITIALIZE_SCREEN_WIDTH = 320,
    MODE_INITIALIZE_COLLAPSED_CATEGORY = -1
};

#define MODE_INITIALIZE_TEXT_SCROLL_START (-1.0f)

void InitializeRaceModeSelectionMenu(void *context) {
    s32 index;
    s32 mode;

    SaveHeapCheckpoint();
    LoadMenuSceneAnimation(MODE_INITIALIZE_SCENE_RESOURCE);
    g_wRaceModeSelectionItemSpriteHandle =
        LoadResourceWithMovableHandle(MODE_INITIALIZE_ITEM_RESOURCE);
    g_wRaceModeSelectionPanelSpriteHandle =
        LoadResourceWithMovableHandle(MODE_INITIALIZE_PANEL_RESOURCE);
    g_wRaceModeSelectionDecorationSpriteHandle =
        LoadResourceWithMovableHandle(MODE_INITIALIZE_DECORATION_RESOURCE);
    g_nExpandedModeCategory = MODE_INITIALIZE_COLLAPSED_CATEGORY;
    g_nRaceModeTitleYFixed16 = MODE_SELECTION_TITLE_CLOSED_Y;
    g_nRaceModeSelectionFrame = 0;
    SetFontPixelHeight(MODE_INITIALIZE_HEADING_HEIGHT);
    g_nRaceModeScrollingTextSpan =
        CalculateFontTextWidth(ResolveLocalizedMenuText(MODE_INITIALIZE_SCROLL_TEXT)) +
        MODE_INITIALIZE_SCREEN_WIDTH;
    g_flRaceModeTopTextScrollSpeed = 0;
    g_flRaceModeBottomTextScrollSpeed = 0;
    g_flRaceModeTopTextScroll = MODE_INITIALIZE_TEXT_SCROLL_START;
    g_flRaceModeBottomTextScroll = MODE_INITIALIZE_TEXT_SCROLL_START;
    InitializeMenuSelectionCallbacks(g_adRaceModeSelectionMenuEntries, context);
    if (g_pFrontendScreenBeforeTransition == &g_sGameOptionsScreen) {
        SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries, MODE_SELECTION_OPTIONS_CATEGORY);
    } else if (g_pFrontendScreenBeforeTransition == &g_sTrackSelectionScreen ||
               g_pFrontendScreenBeforeTransition == &g_sTournamentRosterScreen ||
               g_pFrontendScreenBeforeTransition == &g_sVehicleSelectionScreen) {
        if ((u32)(g_sPhysicsRaceConfiguration.mode - GAME_SAVE_FIRST_PROGRESSION_MODE) < 2 ||
            (g_sPhysicsRaceConfiguration.mode == GAME_SAVE_THIRD_PROGRESSION_MODE ||
             g_sPhysicsRaceConfiguration.mode == RACE_CONFIGURATION_SINGLE_RACE)) {
            g_nExpandedModeCategory = RACE_MODE_VIEW_DIFFICULTY;
            SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries,
                                   g_nRaceDifficulty + MODE_SELECTION_FIRST_DIFFICULTY_ENTRY);
        } else {
            mode = g_sPhysicsRaceConfiguration.mode;
            g_nExpandedModeCategory = g_abRaceModeCategories[mode];
            for (index = MODE_SELECTION_FIRST_MODE_ENTRY;
                 index < MODE_SELECTION_FIRST_DIFFICULTY_ENTRY;
                 index++) {
                if (g_adRaceModeSelectionMenuEntries[index].value.index == mode) {
                    SelectMenuEntryByIndex(g_adRaceModeSelectionMenuEntries, index);
                    break;
                }
            }
        }
    }
}
