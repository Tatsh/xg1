#include "n64/scene/scene.h"

void MoveSceneObjectSuccessors(SceneObject *source, SceneObject *destination) {
    destination->next = source->next;
    source->next = 0;
}
