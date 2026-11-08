#include "n64/drafts/pakdispatcher.h"

void ControllerPakWorkerThreadMain(void *argument) {
    for (;;) {
        ProcessControllerPakOperations((void *)-1);
    }
}
