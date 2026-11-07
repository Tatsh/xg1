#ifndef XG1_N64_SCENEALLOCATION_H
#define XG1_N64_SCENEALLOCATION_H

#include "n64/scene.h"

/**
 * Allocate scene storage and append it to the scene list unless detached allocation is active.
 * Clear the successor pointer at 0x0c and flags at 0x20; other storage remains uninitialised.
 * Publish the result through g_pLastAllocatedSceneObject, including null on allocation failure.
 * @param size Allocation size in bytes, at least 36 for the fields written by the allocator.
 * @return Allocated storage, or null if the main resource arena cannot satisfy the request.
 * @pre Attached allocation requires a valid scene-list root and a terminating successor chain.
 * @ghidraAddress USA: 0x8009fbb8
 */
void *AllocateSceneObject(u32 size);

#endif
