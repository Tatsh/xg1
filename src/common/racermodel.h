#ifndef XG1_RACERMODEL_H
#define XG1_RACERMODEL_H

#include "lzss.h"

/** @ghidraAddress USA: 0x8004b6e8 */
extern LzssAssetDescriptor g_adRacerModelAssetDescriptors[];

/** @ghidraAddress USA: 0x8004e380 */
void *LoadPrimaryRacerModel_8004E380(u32 index);

/** @ghidraAddress USA: 0x8004e3f0 */
void *LoadPrimaryRacerModel_8004E3F0(u32 index);

#endif
