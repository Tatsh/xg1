#include "n64/drafts/orderedanimation.h"

/** Signed byte conversion multiplier for animation light directions. */
#define ANIMATION_LIGHT_DIRECTION_SCALE 128.0
/** Largest direction value representable in the intermediate light. */
#define ANIMATION_LIGHT_DIRECTION_MAXIMUM 127.0
/** Smallest direction value representable in the intermediate light. */
#define ANIMATION_LIGHT_DIRECTION_MINIMUM -128.0

void UpdateSceneAnimationLight(SceneAnimationSlot *slot) {
    SceneAnimationRenderLight *light;
    f64 scaled;

    light = &g_adSceneAnimationRenderLights[slot->kind - ORDERED_ANIMATION_FIRST_LIGHT];
    scaled = slot->forward[0] * ANIMATION_LIGHT_DIRECTION_SCALE;
    if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
        scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
    }
    if (scaled <= ANIMATION_LIGHT_DIRECTION_MINIMUM) {
        light->direction[0] = ANIMATION_LIGHT_DIRECTION_MINIMUM;
    } else {
        scaled = slot->forward[0] * ANIMATION_LIGHT_DIRECTION_SCALE;
        if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
            scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
        }
        light->direction[0] = (s8)scaled;
    }
    scaled = slot->forward[1] * ANIMATION_LIGHT_DIRECTION_SCALE;
    if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
        scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
    }
    if (scaled <= ANIMATION_LIGHT_DIRECTION_MINIMUM) {
        light->direction[1] = ANIMATION_LIGHT_DIRECTION_MINIMUM;
    } else {
        scaled = slot->forward[1] * ANIMATION_LIGHT_DIRECTION_SCALE;
        if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
            scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
        }
        light->direction[1] = (s8)scaled;
    }
    scaled = slot->forward[2] * ANIMATION_LIGHT_DIRECTION_SCALE;
    if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
        scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
    }
    if (scaled <= ANIMATION_LIGHT_DIRECTION_MINIMUM) {
        light->direction[2] = ANIMATION_LIGHT_DIRECTION_MINIMUM;
    } else {
        scaled = slot->forward[2] * ANIMATION_LIGHT_DIRECTION_SCALE;
        if (!(scaled <= ANIMATION_LIGHT_DIRECTION_MAXIMUM)) {
            scaled = ANIMATION_LIGHT_DIRECTION_MAXIMUM;
        }
        light->direction[2] = (s8)scaled;
    }
    light->color[0] = slot->color[0];
    light->color[1] = slot->color[1];
    light->color[2] = slot->color[2];
}
