#include "n64/pakdispatcher.h"

void ControllerPakWorkerThreadMain(void *argument) {
    for (;;) {
        ProcessControllerPakOperations((void *)-1);
    }
}
