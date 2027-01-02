#ifndef XG1_N64_SCENEALLOCATION_H
#define XG1_N64_SCENEALLOCATION_H

/**
 * @file
 * Allocation of scene objects and the rendering prefix that ordinary scene objects share.
 */

#include "n64/libultra/include/gbi.h"
#include "n64/scene/scene.h"

/** Shared 36-byte rendering prefix of allocated ordinary scene objects.
 * Subtype storage follows this prefix; callers must use their subtype's allocation size.
 */
typedef struct {
    SceneObject scene;     /*!< Update and render callbacks with scene-list linkage. */
    f32 position[3];       /*!< World-space position used by scene visibility tests. */
    Gfx *displayListStart; /*!< First display-list command emitted for the object. */
    u32 renderFlags;       /*!< Visibility and deferred-render flags. */
} SceneObjectRenderablePrefix;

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
