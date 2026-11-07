#include "vehicleselection.h"

#include "common/memory.h"
#include "menubackground.h"
#include "resource.h"

void ReleaseVehicleSelectionScreen(void) {
    s32 index;

    for (index = VEHICLE_SELECTION_PLAYER_COUNT - 1; index >= 0; --index) {
        g_apVehicleSelectionPreviewSoundPanels[index] = 0;
    }
    FreeMovableResourceHandle(g_wVehicleSelectionPanelsHandle);
    FreeMovableResourceHandle(g_wVehicleSelectionTextureHandle);
    FreeMovableResourceHandle(g_wVehicleSelectionStatsSpriteHandle);
    ReleaseProceduralMenuBackground();
    RestoreHeapCheckpoint();
}
