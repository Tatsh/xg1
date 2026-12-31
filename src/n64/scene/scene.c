#include "n64/scene/scene.h"

#include "n64/race/racer.h"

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
