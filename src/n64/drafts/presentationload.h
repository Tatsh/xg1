#ifndef XG1_N64_DRAFTS_PRESENTATIONLOAD_H
#define XG1_N64_DRAFTS_PRESENTATIONLOAD_H

#include "n64/drafts/scheduledanimationload.h"
#include "n64/lzss.h"
#include "n64/scene.h"
#include "n64/sprite.h"

/** Presentation selections, asset-root extents, and shared image resources. */
enum {
    SCENE_PRESENTATION_SHARED_IMAGES = 0, /*!< Shared models, heat, and layered-image atlas. */
    SCENE_PRESENTATION_PLAYLIST = 1,      /*!< Playlist shared models and heat without the atlas. */
    SCENE_PRESENTATION_RESULTS = 2, /*!< Result shared models, heat, and layered-image atlas. */
    SCENE_PRESENTATION_SPINNING_SCHEDULE = 6,  /*!< Two models including the spinning-up kind. */
    SCENE_PRESENTATION_EXPANDED_SCHEDULE = 12, /*!< Four models and their animation schedule. */
    SCENE_PRESENTATION_SWAY_MODELS_ONLY = 13,  /*!< Sway model pair without returning a schedule. */
    SCENE_PRESENTATION_SWAY_SCHEDULE = 14,     /*!< Sway model pair with its schedule. */
    SCENE_PRESENTATION_STANDALONE = 15,   /*!< Standalone caller clears bindings before its load. */
    SCENE_PRESENTATION_COMMON_MODELS = 7, /*!< Verified model pointers in the shared root. */
    SCENE_PRESENTATION_EXPANDED_MODELS =
        4,                                /*!< Verified model pointers before expanded schedule. */
    SCENE_PRESENTATION_PAIRED_MODELS = 2, /*!< Verified model pointers before paired schedule. */
    SCENE_PRESENTATION_HEAT_WARMUP = 60,  /*!< Direct heat updates during common resource setup. */
    SCENE_PRESENTATION_SCROLLING_TEXTURE_RESOURCE = 44, /*!< Images used by scrolling meshes. */
    SCENE_PRESENTATION_LAYERED_ATLAS_RESOURCE = 27 /*!< Atlas used by layered-image rendering. */
};

/** Verified 28-byte shared root prefix; no allocation or full asset extent is implied. */
typedef struct {
    Gfx *models[SCENE_PRESENTATION_COMMON_MODELS]; /*!< Models bound to slots 0,1,6,9,12,13,14. */
} ScenePresentationCommonRoot;

/** Verified 20-byte expanded root prefix; do not allocate or stride assets through this view. */
typedef struct {
    Gfx *models[SCENE_PRESENTATION_EXPANDED_MODELS]; /*!< Models bound to slots 2,3,7,8. */
    ScheduledSceneAnimationRecord
        *schedule; /*!< Relocated schedule after the four model pointers. */
} ScenePresentationExpandedRoot;

/** Verified 12-byte paired root prefix; do not allocate or stride assets through this view. */
typedef struct {
    Gfx *models[SCENE_PRESENTATION_PAIRED_MODELS]; /*!< Models bound to slots 4/5 or 10/11. */
    ScheduledSceneAnimationRecord *schedule; /*!< Relocated schedule, unused for selection 13. */
} ScenePresentationPairedRoot;

/** Shared seven-model compressed asset for selections zero through two.
 * @ghidraAddress USA: 0x8004b6a8
 */
extern RomAssetDescriptor g_adScenePresentationCommonAsset[1];
/** Expanded four-model and schedule asset selected by the expanded presentation.
 * @ghidraAddress USA: 0x8004b6b8
 */
extern RomAssetDescriptor g_adScenePresentationExpandedAsset[1];
/** Two-model and schedule asset whose second model uses spinning-up rendering.
 * @ghidraAddress USA: 0x8004b6c8
 */
extern RomAssetDescriptor g_adScenePresentationSpinningAsset[1];
/** Two-model and schedule asset shared by both sway presentations.
 * @ghidraAddress USA: 0x8004b6d8
 */
extern RomAssetDescriptor g_adScenePresentationSwayAsset[1];
/** Detached heat simulation, or null when the selection does not load shared resources.
 * @ghidraAddress USA: 0x8017ae44
 */
extern SceneObject *g_pSceneAnimationHeatSimulation;
/** Post-initialisation simulation tick captured before the sixty warm-up callbacks.
 * @ghidraAddress USA: 0x8017ae48
 */
extern s32 g_nSceneAnimationHeatUpdateTick;
/** Decoded scrolling-mesh image bytes, or null for selections without shared resources.
 * @ghidraAddress USA: 0x8017ac40
 */
extern u8 *g_pSceneAnimationScrollingImages;
/** Decoded layered-image atlas; selections other than zero and two preserve its previous value.
 * @ghidraAddress USA: 0x8017ac44
 */
extern SpriteFrame *g_pSceneAnimationLayeredAtlas;

#endif
