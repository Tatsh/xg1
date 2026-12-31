#ifndef XG1_RACERMODEL_H
#define XG1_RACERMODEL_H

#include "n64/race/racer.h"
#include "n64/resource/lzss.h"

enum { RACER_MODEL_ASSET_COUNT = 18, RACER_MODEL_SEGMENT = 5 };

/** @ghidraAddress USA: 0x8004b6e8 */
extern RomAssetDescriptor g_adRacerModelAssetDescriptors[RACER_MODEL_ASSET_COUNT];

/** @ghidraAddress USA: 0x8004e340 */
void AttachPrimaryRacerModel_8004E340(s32 index, RacerState *racer);

/** @ghidraAddress USA: 0x8004e3b0 */
void AttachPrimaryRacerModel_8004E3B0(s32 index, RacerState *racer);

/** @ghidraAddress USA: 0x8004e380 */
void *LoadPrimaryRacerModel_8004E380(u32 index);

/** @ghidraAddress USA: 0x8004e3f0 */
void *LoadPrimaryRacerModel_8004E3F0(u32 index);

#endif
