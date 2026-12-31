#include "n64/scene/sceneallocation.h"
#include "n64/scene/sceneobjectload.h"
#include "n64/scene/scrollingdecoration.h"

enum {
    SCROLLING_DECORATION_RECORD_BYTES = 32,
    SCROLLING_DECORATION_OBJECT_BYTES = 144,
    SCROLLING_DECORATION_SCENE_FLAGS = 3,
    SCROLLING_DECORATION_GREEN = 128,
    SCROLLING_DECORATION_BLUE = 255
};

s32 CreateTwoLayerScrollingDecoration(const void *recordData) {
    RaceMarkerSceneRecordCandidate *record = (RaceMarkerSceneRecordCandidate *)recordData;
    DecorationScroll *object = AllocateSceneObject(SCROLLING_DECORATION_OBJECT_BYTES);

    if (object) {
        object->renderable.scene.update = (SceneObjectUpdate *)AdvanceTwoLayerDecorationScroll;
        object->renderable.scene.render = (SceneObjectRender *)RenderTwoLayerScrollingDecoration;
        object->renderable.flags |= SCROLLING_DECORATION_SCENE_FLAGS;
        object->renderable.position[0] = (f32)record->position.values[0];
        object->renderable.position[1] = (f32)record->position.values[1];
        object->renderable.position[2] = (f32)record->position.values[2];
        object->color[1] = SCROLLING_DECORATION_GREEN;
        object->color[0] = 0;
        object->color[2] = SCROLLING_DECORATION_BLUE;
        object->firstPhase = 0;
        object->secondPhase = 0;
        return SCROLLING_DECORATION_RECORD_BYTES;
    }
    return SCROLLING_DECORATION_RECORD_BYTES;
}
