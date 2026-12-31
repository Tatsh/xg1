#include "n64/audio/sound.h"
#include "n64/frontend/menuinput.h"
#include "n64/frontend/menuworker.h"
#include "n64/libultra/include/gu.h"
#include "n64/pak/pakdispatcher.h"
#include "n64/runtime/graphicsmemory.h"
#include "n64/runtime/raceworker.h"
#include "n64/transition/framebuffertiles.h"

enum { MENU_SCENE_CONTROLLER_COUNT = 4, MENU_SCENE_MUSIC_STOP_TICKS = 40 };

#define MENU_SCENE_LEFT 0.0f
#define MENU_SCENE_RIGHT 320.0f
#define MENU_SCENE_BOTTOM 240.0f
#define MENU_SCENE_TOP 0.0f
#define MENU_SCENE_ORTHO_NEAR -1000.0f
#define MENU_SCENE_ORTHO_FAR 1000.0f
#define MENU_SCENE_PROJECTION_SCALE 1.0f
#define MENU_SCENE_FIELD_OF_VIEW 33.0f
#define MENU_SCENE_ASPECT (4.0f / 3.0f)
#define MENU_SCENE_PERSPECTIVE_NEAR 1.0f
#define MENU_SCENE_PERSPECTIVE_FAR 4000.0f
#define MENU_SCENE_EYE_X 160.0f
#define MENU_SCENE_EYE_Y 120.0f
#define MENU_SCENE_EYE_Z -406.0f
#define MENU_SCENE_UP_Y -1.0f

void InitializeMenuSceneState(void) {
    Mtx perspective;
    Mtx view;
    s32 port;

    if (!g_nFrontendRaceSettingsOverride) {
        SetMusicFadeDurations(MENU_SCENE_MUSIC_STOP_TICKS, 0);
        RequestMusicStop();
    }
    for (port = 0; port < MENU_SCENE_CONTROLLER_COUNT; port++) {
        g_adFrontendControllerInputs[port].connected = 0;
        g_adFrontendControllerInputs[port].heldButtons = 0;
        g_adFrontendControllerInputs[port].pressedButtons = 0;
        g_adFrontendControllerInputs[port].previousButtons = 0;
        g_adFrontendControllerInputs[port].repeatedButtons = 0;
        g_adFrontendControllerInputs[port].stickX = 0;
        g_adFrontendControllerInputs[port].stickY = 0;
        g_adFrontendControllerInputs[port].repeatTicks = 0;
        g_adFrontendControllerInputs[port].stickRepeatTicks = 0;
    }
    UpdateMenuControllerInput();
    guMtxIdent((u32 *)&g_sMenuIdentityMatrix);
    guOrtho((u32 *)&g_adMenuOrthographicProjection,
            MENU_SCENE_LEFT,
            MENU_SCENE_RIGHT,
            MENU_SCENE_BOTTOM,
            MENU_SCENE_TOP,
            MENU_SCENE_ORTHO_NEAR,
            MENU_SCENE_ORTHO_FAR,
            MENU_SCENE_PROJECTION_SCALE);
    guPerspective((u32 *)&perspective,
                  &g_wMenuPerspectiveNormalization,
                  MENU_SCENE_FIELD_OF_VIEW,
                  MENU_SCENE_ASPECT,
                  MENU_SCENE_PERSPECTIVE_NEAR,
                  MENU_SCENE_PERSPECTIVE_FAR,
                  MENU_SCENE_PROJECTION_SCALE);
    guLookAt((u32 *)&view,
             MENU_SCENE_EYE_X,
             MENU_SCENE_EYE_Y,
             MENU_SCENE_EYE_Z,
             MENU_SCENE_EYE_X,
             MENU_SCENE_EYE_Y,
             0.0f,
             0.0f,
             MENU_SCENE_UP_Y,
             0.0f);
    guMtxCatL((u32 *)&view, (u32 *)&perspective, (u32 *)&g_sMenuPerspectiveViewProjection);
    g_nFrontendExitVisualState = 0;
    g_nFrontendExitVisualProgressFixed16 = 0;
    g_nFrontendControllerPortOverride = -1;
    g_nRumbleSuppressed = 0;
}
