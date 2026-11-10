#include "n64/trackselectioninit.h"

#include "common/sceneanimation.h"
#include "n64/drafts/trackselectionupdate.h"
#include "n64/gamesavestate.h"
#include "n64/resource.h"

enum {
    TRACK_SELECTION_LABELED_ITEM_RESOURCE = 23,
    TRACK_SELECTION_STANDARD_ITEM_RESOURCE = 46,
    TRACK_SELECTION_LABELED_SCENE_RESOURCE = 22,
    TRACK_SELECTION_STANDARD_SCENE_RESOURCE = 20,
    TRACK_SELECTION_PANEL_RESOURCE = 32,
    TRACK_SELECTION_CONTROLS_RESOURCE = 28,
    TRACK_SELECTION_EXTRA_ITEM_RESOURCE = 27,
    TRACK_SELECTION_EXTRA_UNLOCK_LEVEL = 3
};

/* shortcut: Category-restoration registers and scheduling differ; revisit expressions to match. */
void InitializeTrackSelectionMenu(void *context) {
    s32 selected;
    s32 i;
    MenuEntry *tracks;
    MenuEntry *entry;

    if (g_sLiveGameSave.selectedRaceMode == RACE_CONFIGURATION_MULTIPLAYER_LABELS) {
        g_wTrackSelectionItemSpriteHandle =
            LoadResourceWithMovableHandle(TRACK_SELECTION_LABELED_ITEM_RESOURCE);
        LoadMenuSceneAnimation(TRACK_SELECTION_LABELED_SCENE_RESOURCE);
    } else {
        g_wTrackSelectionItemSpriteHandle =
            LoadResourceWithMovableHandle(TRACK_SELECTION_STANDARD_ITEM_RESOURCE);
        LoadMenuSceneAnimation(TRACK_SELECTION_STANDARD_SCENE_RESOURCE);
    }
    g_wTrackSelectionPanelSpriteHandle =
        LoadResourceWithMovableHandle(TRACK_SELECTION_PANEL_RESOURCE);
    g_wTrackSelectionControlsSpriteHandle =
        LoadResourceWithMovableHandle(TRACK_SELECTION_CONTROLS_RESOURCE);
    g_wTrackSelectionExtraTrackItemSpriteHandle =
        LoadResourceWithMovableHandle(TRACK_SELECTION_EXTRA_ITEM_RESOURCE);
    g_nExpandedTrackCategory = TRACK_ITEM_NO_EXPANSION;
    g_nTrackSelectionTitleYFixed16 = TRACK_SELECTION_TITLE_CLOSED_Y;
    g_nTrackSelectionPreviewTrack = MENU_ENTRY_NOT_FOUND;
    g_nTrackSelectionPreviewOpacity = 0;
    g_nTrackSelectionOutgoingPreviewTrack = MENU_ENTRY_NOT_FOUND;
    g_nTrackSelectionOutgoingPreviewOpacity = 0;
    g_nTrackSelectionFrame = 0;
    if (g_sLiveGameSave.unlocks.secretRacerLevel >= TRACK_SELECTION_EXTRA_UNLOCK_LEVEL) {
        g_adTrackSelectionMenuEntries[TRACK_SELECTION_END_TRACK_ENTRY].callback =
            HandleTrackSelectionItem;
    } else {
        g_adTrackSelectionMenuEntries[TRACK_SELECTION_END_TRACK_ENTRY].callback = 0;
    }
    InitializeMenuSelectionCallbacks(g_adTrackSelectionMenuEntries, context);
    if (g_pFrontendScreenBeforeTransition == &g_sVehicleSelectionScreen &&
        g_sLiveGameSave.selectedTrackIndex < TRACK_RECORD_COUNT) {
        selected = GetSelectedMenuEntryIndex(g_adTrackSelectionMenuEntries);
        i = 0;
        if (selected < TRACK_CATEGORY_COUNT) {
            g_nExpandedTrackCategory = g_adTrackSelectionMenuEntries[selected].value.index;
            g_adTrackSelectionMenuEntries[selected].flags &= ~MENU_ENTRY_SELECTED;
            tracks = &g_adTrackSelectionMenuEntries[TRACK_SELECTION_FIRST_TRACK_ENTRY];
            for (; i < TRACK_CATEGORY_TRACKS; i++) {
                entry = &tracks[i + g_nExpandedTrackCategory * TRACK_CATEGORY_TRACKS];
                entry->flags &= ~(MENU_ENTRY_DISABLED | MENU_ENTRY_HIDDEN);
                if (g_sLiveGameSave.selectedTrackIndex == entry->value.index) {
                    entry->flags |= MENU_ENTRY_SELECTED;
                }
            }
        }
    }
}
