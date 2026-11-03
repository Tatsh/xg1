#include "racermodel.h"

void *LoadPrimaryRacerModel_8004E380(u32 index) {
    return LoadRelocatedLzssAsset(&g_adRacerModelAssetDescriptors[index])->root;
}

void *LoadPrimaryRacerModel_8004E3F0(u32 index) {
    return LoadRelocatedLzssAsset(&g_adRacerModelAssetDescriptors[index])->root;
}
