#include "scene.h"

#include "racer.h"

void UpdateSceneObjectList(void) {
    SceneObject *previous;
    SceneObject *object;

    previous = g_pSceneObjectListRoot;
    object = previous->next;
    while (object) {
        object->update(object, previous);
        previous = object;
        object = object->next;
    }
    UpdateActiveCombatEffects();
    UpdatePooledRacerShots();
}

void MoveSceneObjectSuccessors(SceneObject *source, SceneObject *destination) {
    destination->next = source->next;
    source->next = 0;
}
