#ifndef XG1_N64_LIBULTRA_PFSISPLUG_H
#define XG1_N64_LIBULTRA_PFSISPLUG_H

/**
 * @file
 * The SDK routine that reports which controller ports have a Controller Pak inserted.
 */

#include "n64/libultra/include/os.h"

/** Query Controller Pak presence through serial-interface status transfers.
 * Acquire SI access, retry transient status responses, then release access before writing
 * the output byte. A port bit requires an error-free controller status with accessory-present
 * set. The mask can be written even when the returned DMA status is nonzero.
 * @param queue Initialised SI completion queue used for blocking DMA notifications.
 * @param plugged Writable byte receiving one accessory-present bit per controller port.
 * @return The final serial DMA status; zero indicates a successful transfer.
 * @pre SI event routing and controller status storage are initialised. Queue and output storage
 * are disjoint from internal controller I/O buffers. Serial DMA eventually completes.
 * @ghidraAddress USA: 0x8008da90
 */
s32 osPfsIsPlug(OSMesgQueue *queue, u8 *plugged);

#endif
