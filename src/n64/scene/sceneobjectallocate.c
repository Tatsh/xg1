#include "common/memory.h"
#include "n64/scene/sceneallocation.h"

void *AllocateSceneObject(u32 size) {
    SceneObjectRenderablePrefix *object;
    SceneObject *last;

    object = AllocateMainResourceArena(size);
    if (object == 0) {
        g_pLastAllocatedSceneObject = 0;
        return 0;
    }
    if (g_nSceneObjectDetachedAllocation == 0) {
        last = g_pSceneObjectListRoot;
        while (last->next != 0) {
            last = last->next;
        }
        last->next = &object->scene;
    }
    object->scene.next = 0;
    object->renderFlags = 0;
    g_pLastAllocatedSceneObject = &object->scene;
    return object;
}
