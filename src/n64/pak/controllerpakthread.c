#include "n64/pak/pakdispatcher.h"

void ControllerPakWorkerThreadMain(void *argument) {
    for (;;) {
        ProcessControllerPakOperations((void *)-1);
    }
}
