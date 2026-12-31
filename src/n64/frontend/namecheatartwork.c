#include "n64/frontend/namecheatartwork.h"

#include "common/stringutil.h"
#include "n64/resource/resource.h"
#include "n64/save/gamesavestate.h"

#define XG1_MEMORY_MOVE_DEFINITION extern __inline__
#include "common/memorymove.c"
#undef XG1_MEMORY_MOVE_DEFINITION

void LoadNameCheatBillboardArtwork(void) {
    s32 artwork = NAME_CHEAT_BILLBOARD_NO_RACER;
    s32 player;
    u32 name;
    u16 handle;
    u8 *resource;

    g_nNameCheatBillboardRacerIndex = NAME_CHEAT_BILLBOARD_NO_RACER;
    if (g_dwRacerInputOptions & NAME_CHEAT_BILLBOARD_MATCH_NAMES) {
        for (player = 0; player < g_sLiveGameSave.raceSetupLocalPlayerCount; player++) {
            for (name = 0; name < NAME_CHEAT_BILLBOARD_NAMES; name++) {
                if (!CompareAsciiStringsIgnoringCase(
                        (const u8 *)g_sLiveGameSave.activeEntrantProfiles[player]->identity.name,
                        g_apNameCheatBillboardNames[name])) {
                    g_nNameCheatBillboardRacerIndex = player;
                    artwork = name;
                    goto loadArtwork;
                }
            }
        }
    }
    if (g_dwRacerInputOptions & NAME_CHEAT_BILLBOARD_DEFAULT_FRAME) {
        artwork = 0;
    }
loadArtwork:
    if (artwork >= 0) {
        handle = LoadResourceWithMovableHandle(NAME_CHEAT_BILLBOARD_RESOURCE);
        resource = GetResourceHandlePointer(handle);
        MoveOverlappingMemory(g_abNameCheatBillboardTexture,
                              resource + artwork * NAME_CHEAT_BILLBOARD_FRAME_BYTES,
                              NAME_CHEAT_BILLBOARD_FRAME_BYTES);
        MoveOverlappingMemory((u8 *)g_awNameCheatBillboardPalette,
                              resource +
                                  NAME_CHEAT_BILLBOARD_NAMES * NAME_CHEAT_BILLBOARD_FRAME_BYTES,
                              sizeof(g_awNameCheatBillboardPalette));
        FreeMovableResourceHandle(handle);
    }
}
