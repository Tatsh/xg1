#include "n64/drafts/visiblescene.h"

void RenderVisibleSceneObjects(RaceViewportCameraCandidate *camera, s32 bank) {
    SceneObject *root = g_pSceneObjectListRoot;
    VisibleSceneDeferredEntry deferred[VISIBLE_SCENE_DEFERRED_CAPACITY];
    f32 relative[3], forward[3];
    RenderableSceneObjectCandidate *object;
    AreaExplosion *effect;
    s32 count, range, hidden, x, y, z, pass, i, distance;
    Gfx *displayList;

    object = (RenderableSceneObjectCandidate *)root->next;
    range = camera->farClipDistance + VISIBLE_SCENE_CULL_MARGIN;
    forward[0] = camera->view.targetPosition[0] - camera->view.eyePosition[0];
    forward[1] = camera->view.targetPosition[1] - camera->view.eyePosition[1];
    forward[2] = camera->view.targetPosition[2] - camera->view.eyePosition[2];
    count = 0;
    while (object) {
        if (object->flags & VISIBLE_SCENE_HIDDEN) {
            object = (RenderableSceneObjectCandidate *)object->scene.next;
            continue;
        }
        hidden = 0;
        if (!(object->flags & VISIBLE_SCENE_IGNORE_CULLING)) {
            relative[0] = camera->view.eyePosition[0] - object->position[0];
            relative[1] = camera->view.eyePosition[1] - object->position[1];
            relative[2] = camera->view.eyePosition[2] - object->position[2];
            if (relative[0] > range || relative[0] < -range) {
                hidden = 1;
            }
            if (relative[1] > range || relative[1] < -range) {
                hidden = 1;
            }
            if (relative[2] > range || relative[2] < -range) {
                hidden = 1;
            }
            if (!(object->flags & VISIBLE_SCENE_IGNORE_FACING)) {
                if (DotProduct3(relative, forward) >= 0.0) {
                    hidden = 1;
                }
            }
        }
        if (!hidden) {
            object->scene.render(&camera->view, &object->scene, bank);
            if (object->flags & VISIBLE_SCENE_DEFERRED) {
                deferred[count].displayList = object->displayListStart;
                x = object->position[0] - camera->view.eyePosition[0];
                y = object->position[1] - camera->view.eyePosition[1];
                z = object->position[2] - camera->view.eyePosition[2];
                deferred[count].squaredDistance = x * x + y * y + z * z;
                count++;
            }
        }
        object = (RenderableSceneObjectCandidate *)object->scene.next;
        if (g_nSceneMatrixCount >= VISIBLE_SCENE_MATRIX_STOP) {
            break;
        }
    }
    effect = g_pActiveCombatEffects;
    while (effect) {
        hidden = 0;
        if (!(effect->renderFlags & VISIBLE_SCENE_HIDDEN)) {
            relative[0] = camera->view.eyePosition[0] - effect->position[0];
            relative[1] = camera->view.eyePosition[1] - effect->position[1];
            relative[2] = camera->view.eyePosition[2] - effect->position[2];
            if (relative[0] > range || relative[0] < -range) {
                hidden = 1;
            }
            if (relative[1] > range || relative[1] < -range) {
                hidden = 1;
            }
            if (relative[2] > range || relative[2] < -range) {
                hidden = 1;
            }
            if (!hidden) {
                if (!(effect->renderFlags & VISIBLE_SCENE_IGNORE_FACING)) {
                    if (DotProduct3(relative, forward) >= 0.0) {
                        hidden = 1;
                    }
                }
                if (!hidden) {
                    effect->render(&camera->view, effect, bank);
                    if (effect->renderFlags & VISIBLE_SCENE_DEFERRED) {
                        deferred[count].displayList = effect->displayListStart;
                        x = effect->position[0] - camera->view.eyePosition[0];
                        y = effect->position[1] - camera->view.eyePosition[1];
                        z = effect->position[2] - camera->view.eyePosition[2];
                        deferred[count].squaredDistance = x * x + y * y + z * z;
                        count++;
                    }
                }
            }
        }
        effect = effect->next;
    }
    if (g_nSceneMatrixCount < VISIBLE_SCENE_MATRIX_STOP) {
        RenderPooledRacerShots((WeaponRenderCameraCandidate *)camera, bank);
    }
    if (count) {
        for (pass = count - 1; pass > 0; pass--) {
            for (i = 0; i < pass; i++) {
                if (deferred[i].squaredDistance < deferred[i + 1].squaredDistance) {
                    distance = deferred[i + 1].squaredDistance;
                    deferred[i + 1].squaredDistance = deferred[i].squaredDistance;
                    deferred[i].squaredDistance = distance;
                    displayList = deferred[i + 1].displayList;
                    deferred[i + 1].displayList = deferred[i].displayList;
                    deferred[i].displayList = displayList;
                }
            }
        }
        for (i = 0; i < count; i++) {
            gSPDisplayList(g_pGraphicsCommandWriteCursor++, deferred[i].displayList);
        }
    }
}
