#ifndef XG1_N64_LIBULTRA_PFSIDENTIFY_H
#define XG1_N64_LIBULTRA_PFSIDENTIFY_H

#include "n64/libultra/include/pfsrepairpackid.h"

/** Accessory-identification status codes used by game recovery. */
enum {
    PFS_ERR_NOPACK = 1, /*!< No Controller Pak is connected to the selected port. */
    PFS_ERR_DEVICE = 11 /*!< The attached device is not a usable Controller Pak. */
};

/** Identify a Controller Pak and initialise its SDK connection and filesystem metadata.
 * @param queue Initialised SI completion queue with exclusive transaction access.
 * @param pfs Writable complete SDK handle for the selected controller port.
 * @param channel Controller port, zero through three.
 * @return Zero on successful identification, or an SDK accessory/filesystem status.
 * @pre Queue and controller services are initialised. Failure may partially update the handle.
 * @ghidraAddress USA: 0x8008eac0
 */
s32 osPfsInitPak(OSMesgQueue *queue, OSPfs *pfs, s32 channel);

/** Repair a Controller Pak identity when necessary and reload its filesystem metadata.
 * Validate redundant identity checksums, repair fatal identity failures or missing memory-device
 * flags, copy the selected identity into the handle, derive table locations, and read its label.
 * Repair may overwrite identity blocks and probe data; errors do not roll back prior writes.
 * @param pfs Writable complete SDK handle with a valid queue and controller channel.
 * @return Zero after metadata and label loading, or the first SDK status from identification,
 * repair, bank selection, or label reading. PFS_ERR_DEVICE rejects a nonmemory device.
 * @pre Caller serialises access to the selected Controller Pak.
 * @ghidraAddress USA: 0x8008f790
 */
s32 osPfsRepairId(OSPfs *pfs);

#endif
