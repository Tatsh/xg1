#include "n64/input/controllersettings.h"

void DrawVehicleSelectionControllerSettings(VehicleSelectionPanel *panel,
                                            s32 x,
                                            s32 y,
                                            s32 opacity) {
    Gfx **displayList;
    s32 row;
    s32 rowOffset;

    x = (x * CONTROLS_X_POSITION_WEIGHT + CONTROLS_CENTER_X) / CONTROLS_X_POSITION_DIVISOR;
    y = (y * CONTROLS_Y_POSITION_WEIGHT + CONTROLS_CENTER_Y) / CONTROLS_Y_POSITION_DIVISOR;
    if (panel->controllerIndex < CONTROLS_ALTERNATE_LIST_CONTROLLERS) {
        gSPDisplayList(g_pGraphicsCommandWriteCursor++, g_pAlternateDisplayListCursor);
        displayList = &g_pAlternateDisplayListCursor;
    } else {
        displayList = &g_pGraphicsCommandWriteCursor;
    }
    gDPPipeSync((*displayList)++);
    gDPSetRenderMode((*displayList)++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    gDPSetCombineMode((*displayList)++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
    gDPSetTexturePersp((*displayList)++, G_TP_NONE);
    gDPSetColorDither((*displayList)++, G_CD_DISABLE);
    gDPSetPrimColor((*displayList)++,
                    0,
                    0,
                    CONTROLS_BACKGROUND_GRAY,
                    CONTROLS_BACKGROUND_GRAY,
                    CONTROLS_BACKGROUND_GRAY,
                    opacity * 2 / 3);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH,
                  y - CONTROLS_HALF_HEIGHT,
                  x + CONTROLS_HALF_WIDTH,
                  y + CONTROLS_HALF_HEIGHT);
    gDPPipeSync((*displayList)++);
    gDPSetPrimColor(
        (*displayList)++, 0, 0, CONTROLS_WHITE, CONTROLS_WHITE, CONTROLS_WHITE, opacity * 3 / 4);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH - CONTROLS_BEVEL_WIDTH,
                  y - CONTROLS_HALF_HEIGHT - CONTROLS_BEVEL_WIDTH,
                  x + CONTROLS_HALF_WIDTH,
                  y - CONTROLS_HALF_HEIGHT);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH - CONTROLS_BEVEL_WIDTH,
                  y - CONTROLS_HALF_HEIGHT,
                  x - CONTROLS_HALF_WIDTH,
                  y + CONTROLS_HALF_HEIGHT);
    gDPPipeSync((*displayList)++);
    gDPSetPrimColor((*displayList)++, 0, 0, 0, 0, 0, opacity);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH,
                  y + CONTROLS_HALF_HEIGHT,
                  x + CONTROLS_HALF_WIDTH + CONTROLS_BEVEL_WIDTH,
                  y + CONTROLS_HALF_HEIGHT + CONTROLS_BEVEL_WIDTH);
    CONTROLS_RECT(x + CONTROLS_HALF_WIDTH,
                  y - CONTROLS_HALF_HEIGHT,
                  x + CONTROLS_HALF_WIDTH + CONTROLS_BEVEL_WIDTH,
                  y + CONTROLS_HALF_HEIGHT + CONTROLS_BEVEL_WIDTH);
    gDPPipeSync((*displayList)++);
    gDPSetPrimColor((*displayList)++, 0, 0, 0, 0, 0, 0);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH - CONTROLS_OUTER_BEVEL_WIDTH,
                  y - CONTROLS_HALF_HEIGHT - CONTROLS_OUTER_BEVEL_WIDTH,
                  x + CONTROLS_HALF_WIDTH,
                  y - CONTROLS_HALF_HEIGHT);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH - CONTROLS_OUTER_BEVEL_WIDTH,
                  y - CONTROLS_HALF_HEIGHT,
                  x - CONTROLS_HALF_WIDTH,
                  y + CONTROLS_HALF_HEIGHT);
    CONTROLS_RECT(x - CONTROLS_HALF_WIDTH,
                  y + CONTROLS_HALF_HEIGHT,
                  x + CONTROLS_HALF_WIDTH + CONTROLS_OUTER_BEVEL_WIDTH,
                  y + CONTROLS_HALF_HEIGHT + CONTROLS_OUTER_BEVEL_WIDTH);
    CONTROLS_RECT(x + CONTROLS_HALF_WIDTH,
                  y - CONTROLS_HALF_HEIGHT,
                  x + CONTROLS_HALF_WIDTH + CONTROLS_OUTER_BEVEL_WIDTH,
                  y + CONTROLS_HALF_HEIGHT + CONTROLS_OUTER_BEVEL_WIDTH);
    BeginFontRendering(displayList);
    for (row = 0; row < CONTROLS_ROW_COUNT; ++row) {
        s32 button;
        const char *binding;

        rowOffset = CONTROLS_ROW_HEIGHT * row;
        switch (row) {
        case SELECT_CONTROL_NAME:
            button = 0;
            break;
        case SELECT_CONTROL_SPEED:
            button = panel->profile->bindings.actions.speedControlMask;
            break;
        case SELECT_CONTROL_FORCED_MOVEMENT:
            button = panel->profile->bindings.actions.forcedMovementButtonMask;
            break;
        case SELECT_CONTROL_SECONDARY:
            button = panel->profile->bindings.actions.secondaryActionMask;
            break;
        case SELECT_CONTROL_BOOST:
            button = panel->profile->bindings.actions.boostButtonMask;
            break;
        case SELECT_CONTROL_PRIMARY_FIRE:
            button = panel->profile->bindings.actions.primaryFireMask;
            break;
        case SELECT_CONTROL_WEAPON_FIRE:
            button = panel->profile->bindings.actions.weaponFireMask;
            break;
        case SELECT_CONTROL_CAMERA:
            button = panel->profile->bindings.actions.cameraCycleMask;
            break;
        case SELECT_CONTROL_LABELS:
            button = panel->profile->bindings.actions.racerLabelDisplayMask;
            break;
        default:
            button = CONTROLS_NO_BINDING;
            break;
        }
        switch (button) {
        case 0:
            binding = panel->profile->identity.name;
            break;
        case CONT_F:
            binding = "RIGHT C";
            break;
        case CONT_C:
            binding = "LEFT C";
            break;
        case CONT_D:
            binding = "DOWN C";
            break;
        case CONT_E:
            binding = "UP C";
            break;
        case CONT_R:
            binding = "R BUTTON";
            break;
        case CONT_L:
            binding = "L BUTTON";
            break;
        case CONT_RIGHT:
            binding = "RIGHT DPAD";
            break;
        case CONT_LEFT:
            binding = "LEFT DPAD";
            break;
        case CONT_DOWN:
            binding = "DOWN DPAD";
            break;
        case CONT_UP:
            binding = "UP DPAD";
            break;
        case CONT_START:
            binding = "START";
            break;
        case CONT_G:
            binding = "Z";
            break;
        case CONT_B:
            binding = "B";
            break;
        case CONT_A:
            binding = "A";
            break;
        default:
            binding = 0;
            break;
        }
        RenderFormattedStyledText(displayList,
                                  "/zcl",
                                  CONTROLS_FONT_HEIGHT,
                                  row == panel->controlsRow ? CONTROLS_SELECTED_ROW_COLOR :
                                                              CONTROLS_ROW_COLOR,
                                  opacity);
        if (binding != 0) {
            RenderFormattedStyledText(displayList,
                                      "mrsa",
                                      FONT_ALIGN_RIGHT,
                                      x - CONTROLS_LABEL_GAP,
                                      y + CONTROLS_FIRST_ROW_OFFSET + rowOffset,
                                      CONTROLS_TEXT_REGION_WIDTH,
                                      CONTROLS_TEXT_REGION_HEIGHT,
                                      ResolveLocalizedMenuText(g_adControllerSettingsTextIds[row]),
                                      ":");
            RenderFormattedStyledText(displayList,
                                      "mra",
                                      FONT_ALIGN_LEFT,
                                      x,
                                      y + CONTROLS_FIRST_ROW_OFFSET + rowOffset,
                                      CONTROLS_TEXT_REGION_WIDTH,
                                      CONTROLS_TEXT_REGION_HEIGHT,
                                      binding);
        } else {
            RenderFormattedStyledText(displayList,
                                      "mrs",
                                      FONT_ALIGN_CENTER,
                                      x,
                                      y + CONTROLS_FIRST_ROW_OFFSET + rowOffset,
                                      CONTROLS_TEXT_REGION_WIDTH,
                                      CONTROLS_TEXT_REGION_HEIGHT,
                                      ResolveLocalizedMenuText(g_adControllerSettingsTextIds[row]));
        }
    }
    EndFontRendering(displayList);
    if (displayList == &g_pAlternateDisplayListCursor) {
        gSPEndDisplayList((*displayList)++);
    }
}
