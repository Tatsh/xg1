#ifndef XG1_RACERMODEL_H
#define XG1_RACERMODEL_H

/**
 * @file
 * ROM descriptors of the racer vehicle models and the routines that decompress and relocate a
 * model by vehicle index.
 */

#include "n64/race/racer.h"
#include "n64/resource/lzss.h"

/** Size of the racer model table and the RSP segment of its relocated display lists. */
enum {
    RACER_MODEL_ASSET_COUNT = 18, /*!< Number of vehicle models, one per vehicle index. */
    RACER_MODEL_SEGMENT = 5 /*!< Segment selector written into regenerated segment commands. */
};

/**
 * Compressed vehicle models in ROM, indexed by vehicle index.
 *
 * @ghidraAddress USA: 0x8004b6e8
 */
extern RomAssetDescriptor g_adRacerModelAssetDescriptors[RACER_MODEL_ASSET_COUNT];

/**
 * Decompress and relocate the model of a vehicle and store its root in a racer.
 *
 * @param index The vehicle index, from 0 to RACER_MODEL_ASSET_COUNT - 1.
 * @param racer The racer whose pModelRoot receives the relocated model root.
 * @ghidraAddress USA: 0x8004e340
 */
void AttachPrimaryRacerModel_8004E340(s32 index, RacerState *racer);

/**
 * Decompress and relocate the model of a vehicle and store its root in a racer.
 *
 * @param index The vehicle index, from 0 to RACER_MODEL_ASSET_COUNT - 1.
 * @param racer The racer whose pModelRoot receives the relocated model root.
 * @ghidraAddress USA: 0x8004e3b0
 */
void AttachPrimaryRacerModel_8004E3B0(s32 index, RacerState *racer);

/**
 * Decompress and relocate the model of a vehicle.
 *
 * @param index The vehicle index, from 0 to RACER_MODEL_ASSET_COUNT - 1.
 * @return The relocated model root.
 * @ghidraAddress USA: 0x8004e380
 */
void *LoadPrimaryRacerModel_8004E380(u32 index);

/**
 * Decompress and relocate the model of a vehicle.
 *
 * @param index The vehicle index, from 0 to RACER_MODEL_ASSET_COUNT - 1.
 * @return The relocated model root.
 * @ghidraAddress USA: 0x8004e3f0
 */
void *LoadPrimaryRacerModel_8004E3F0(u32 index);

#endif
