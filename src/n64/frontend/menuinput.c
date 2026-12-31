#include "n64/frontend/menuinput.h"

#include "n64/pak/pakdispatcher.h"
#include "n64/pak/pakport.h"
#include "n64/race/followcamera.h"

#define MENU_INPUT_ABS(value) ((value) >= 0 ? (value) : -(value))

void UpdateMenuControllerInput(void) {
    u32 port;
    MenuControllerInput *input;
    s32 magnitude;

    for (port = 0; port < MAXCONTROLLERS; port++) {
        input = &g_adFrontendControllerInputs[port];
        if (g_adRacerControlInputs[port].error) {
            input->connected = 0;
            input->heldButtons = 0;
            input->stickX = 0;
            input->stickY = 0;
        } else {
            input->connected = 1;
            input->heldButtons = g_adRacerControlInputs[port].button;
            input->stickY = -(s32)g_adRacerControlInputs[port].stickY * MENU_INPUT_STICK_SCALE /
                            MENU_INPUT_STICK_DIVISOR;
            if (MENU_INPUT_ABS(input->stickY) < MENU_INPUT_STICK_DEAD_ZONE) {
                input->stickY = 0;
            }
            input->stickX = (s32)g_adRacerControlInputs[port].stickX * MENU_INPUT_STICK_SCALE /
                            MENU_INPUT_STICK_DIVISOR;
            if (MENU_INPUT_ABS(input->stickX) < MENU_INPUT_STICK_DEAD_ZONE) {
                input->stickX = 0;
            }
            magnitude = MENU_INPUT_ABS(input->stickY);
            if (input->stickX < -magnitude / MENU_INPUT_DIRECTION_SLOPE_DIVISOR) {
                input->heldButtons |= MENU_STICK_LEFT;
            } else if (input->stickX > magnitude / MENU_INPUT_DIRECTION_SLOPE_DIVISOR) {
                input->heldButtons |= MENU_STICK_RIGHT;
            }
            magnitude = MENU_INPUT_ABS(input->stickX);
            if (input->stickY < -magnitude / MENU_INPUT_DIRECTION_SLOPE_DIVISOR) {
                input->heldButtons |= MENU_STICK_UP;
            } else if (input->stickY > magnitude / MENU_INPUT_DIRECTION_SLOPE_DIVISOR) {
                input->heldButtons |= MENU_STICK_DOWN;
            }
        }
        input->pressedButtons = input->heldButtons ^ (input->heldButtons & input->previousButtons);
        input->previousButtons = input->heldButtons;
        if (input->stickRepeatTicks > 0) {
            input->pressedButtons &= ~MENU_INPUT_STICK_BUTTONS;
            input->stickRepeatTicks--;
        } else if (input->pressedButtons & MENU_INPUT_STICK_BUTTONS) {
            input->stickRepeatTicks = MENU_INPUT_STICK_EDGE_DELAY;
        }
        if (input->pressedButtons) {
            input->repeatTicks = MENU_INPUT_REPEAT_INITIAL_DELAY;
            input->repeatedButtons = input->heldButtons;
        } else if (input->heldButtons) {
            input->repeatTicks = (s32)((u32)input->repeatTicks - 1);
            if (input->repeatTicks <= 0) {
                input->repeatTicks = MENU_INPUT_REPEAT_INTERVAL;
                input->repeatedButtons = input->heldButtons;
            } else {
                input->repeatedButtons = 0;
            }
        } else {
            input->repeatedButtons = 0;
            input->repeatTicks = 0;
        }
    }
    if (g_nFrontendControllerPortOverride >= 0) {
        g_nFrontendActiveControllerPort = g_nFrontendControllerPortOverride;
    } else {
        g_nFrontendActiveControllerPort = 0;
        for (port = 0; port < MAXCONTROLLERS; port++) {
            if (g_adFrontendControllerInputs[port].heldButtons) {
                g_nFrontendActiveControllerPort = port;
                break;
            }
        }
    }
    g_nFrontendInputUpdateCount = (s32)((u32)g_nFrontendInputUpdateCount + 1);
    if (g_nFrontendInputUpdateCount == MENU_INPUT_PAK_REQUEST_CAPTURE_UPDATE) {
        for (port = 0; port < MAXCONTROLLERS; port++) {
            g_abPakFileManagerRequests[port] =
                (g_adFrontendControllerInputs[port].heldButtons & CONT_START) != 0;
        }
    }
}
