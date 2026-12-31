#include "n64/scene/orderedanimation.h"

/** Signed byte conversion multiplier for animation light directions. */
#define ANIMATION_LIGHT_DIRECTION_SCALE 128.0
/** Largest direction value representable in the intermediate light. */
#define ANIMATION_LIGHT_DIRECTION_MAXIMUM 127.0
/** Smallest direction value representable in the intermediate light. */
#define ANIMATION_LIGHT_DIRECTION_MINIMUM -128.0

void UpdateSceneAnimationLight(SceneAnimationSlot *slot) {
    SceneAnimationRenderLight *light;
    s8 *direction;
    f64 scaled;
    s8 component;

    light = &g_adSceneAnimationRenderLights[slot->kind - ORDERED_ANIMATION_FIRST_LIGHT];
    scaled = slot->forward[0] * ANIMATION_LIGHT_DIRECTION_SCALE;
    if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
        scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
    }
    if (scaled <= ANIMATION_LIGHT_DIRECTION_MINIMUM) {
        component = ANIMATION_LIGHT_DIRECTION_MINIMUM;
    } else {
        scaled = slot->forward[0] * ANIMATION_LIGHT_DIRECTION_SCALE;
        if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
            scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
        }
        component = (s8)scaled;
    }
    light->direction[0] = component;

    direction = &light->direction[1];
    scaled = slot->forward[1] * ANIMATION_LIGHT_DIRECTION_SCALE;
    if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
        scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
    }
    if (scaled <= ANIMATION_LIGHT_DIRECTION_MINIMUM) {
        component = ANIMATION_LIGHT_DIRECTION_MINIMUM;
    } else {
        scaled = slot->forward[1] * ANIMATION_LIGHT_DIRECTION_SCALE;
        if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
            scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
        }
        component = (s8)scaled;
    }
    *direction = component;

    direction = &light->direction[2];
    scaled = slot->forward[2] * ANIMATION_LIGHT_DIRECTION_SCALE;
    if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
        scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
    }
    if (scaled <= ANIMATION_LIGHT_DIRECTION_MINIMUM) {
        component = ANIMATION_LIGHT_DIRECTION_MINIMUM;
    } else {
        scaled = slot->forward[2] * ANIMATION_LIGHT_DIRECTION_SCALE;
        if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
            scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
        }
        component = (s8)scaled;
    }
    *direction = component;

    light->color[0] = slot->color[0];
    light->color[1] = slot->color[1];
    light->color[2] = slot->color[2];
}
