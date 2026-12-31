#include "n64/race/racermodel.h"

void AttachPrimaryRacerModel_8004E340(s32 index, RacerState *racer) {
    racer->pModelRoot = LoadRelocatedLzssAsset(&g_adRacerModelAssetDescriptors[index])->root;
}

void *LoadPrimaryRacerModel_8004E380(u32 index) {
    return LoadRelocatedLzssAsset(&g_adRacerModelAssetDescriptors[index])->root;
}

void AttachPrimaryRacerModel_8004E3B0(s32 index, RacerState *racer) {
    racer->pModelRoot = LoadRelocatedLzssAsset(&g_adRacerModelAssetDescriptors[index])->root;
}

void *LoadPrimaryRacerModel_8004E3F0(u32 index) {
    return LoadRelocatedLzssAsset(&g_adRacerModelAssetDescriptors[index])->root;
}
