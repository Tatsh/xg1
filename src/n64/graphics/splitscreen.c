#include "n64/graphics/raceviewport.h"

enum {
    SPLIT_SCREEN_WIDTH = 320,
    SPLIT_SCREEN_HEIGHT = 240,
    SPLIT_SCREEN_HALF_WIDTH = 160,
    SPLIT_SCREEN_HALF_HEIGHT = 120
};

#define SPLIT_SCREEN_FULL_SCALE_X 160.0f
#define SPLIT_SCREEN_FULL_SCALE_Y 120.0f
#define SPLIT_SCREEN_QUARTER_SCALE_X 120.0f
#define SPLIT_SCREEN_QUARTER_SCALE_Y 90.0f
#define SPLIT_SCREEN_HALF_LEFT_CENTER 80.0f
#define SPLIT_SCREEN_HALF_RIGHT_CENTER 240.0f
#define SPLIT_SCREEN_HALF_TOP_CENTER 60.0f
#define SPLIT_SCREEN_HALF_BOTTOM_CENTER 180.0f

void ConfigureSplitScreenViewports(void) {
    switch (g_nSplitScreenLayout) {
    case RACE_VIEWPORT_SINGLE:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        break;
    case RACE_VIEWPORT_TWO_HORIZONTAL:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[1].left = 0;
        g_adRaceViewportRectangles[1].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[1].width = SPLIT_SCREEN_WIDTH;
        g_adRaceViewportRectangles[1].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[1].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[1].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionOffset[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[1].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        break;
    case RACE_VIEWPORT_TWO_VERTICAL:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HEIGHT;
        g_adRaceViewportRectangles[1].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].top = 0;
        g_adRaceViewportRectangles[1].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].height = SPLIT_SCREEN_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[1].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[1].projectionOffset[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        break;
    case RACE_VIEWPORT_FOUR:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[1].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].top = 0;
        g_adRaceViewportRectangles[1].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].left = 0;
        g_adRaceViewportRectangles[2].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[2].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[3].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[3].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[3].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[3].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[1].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[1].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[1].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[2].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[2].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[2].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[2].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        g_adRaceViewportRectangles[3].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[3].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[3].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[3].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        break;
    case RACE_VIEWPORT_THREE_QUADRANTS:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[1].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].top = 0;
        g_adRaceViewportRectangles[1].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].left = 0;
        g_adRaceViewportRectangles[2].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[2].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[1].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[1].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[1].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[2].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[2].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[2].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[2].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        break;
    case RACE_VIEWPORT_THREE_TOP_WIDE:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[1].left = 0;
        g_adRaceViewportRectangles[1].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[1].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[2].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[2].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[1].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[1].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[1].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        g_adRaceViewportRectangles[2].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[2].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[2].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[2].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        break;
    case RACE_VIEWPORT_THREE_LEFT_TALL:
        g_adRaceViewportRectangles[0].left = 0;
        g_adRaceViewportRectangles[0].top = 0;
        g_adRaceViewportRectangles[0].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[0].height = SPLIT_SCREEN_HEIGHT;
        g_adRaceViewportRectangles[1].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].top = 0;
        g_adRaceViewportRectangles[1].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[1].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].left = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[2].top = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[2].width = SPLIT_SCREEN_HALF_WIDTH;
        g_adRaceViewportRectangles[2].height = SPLIT_SCREEN_HALF_HEIGHT;
        g_adRaceViewportRectangles[0].projectionScale[0] = SPLIT_SCREEN_FULL_SCALE_X;
        g_adRaceViewportRectangles[0].projectionScale[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[0].projectionOffset[0] = SPLIT_SCREEN_HALF_LEFT_CENTER;
        g_adRaceViewportRectangles[0].projectionOffset[1] = SPLIT_SCREEN_FULL_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[1].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[1].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[1].projectionOffset[1] = SPLIT_SCREEN_HALF_TOP_CENTER;
        g_adRaceViewportRectangles[2].projectionScale[0] = SPLIT_SCREEN_QUARTER_SCALE_X;
        g_adRaceViewportRectangles[2].projectionScale[1] = SPLIT_SCREEN_QUARTER_SCALE_Y;
        g_adRaceViewportRectangles[2].projectionOffset[0] = SPLIT_SCREEN_HALF_RIGHT_CENTER;
        g_adRaceViewportRectangles[2].projectionOffset[1] = SPLIT_SCREEN_HALF_BOTTOM_CENTER;
        break;
    }
}
