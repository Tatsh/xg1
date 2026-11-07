#include "controllerpak.h"

void ControllerPakWorkerThreadMain(void *argument) {
    for (;;) {
        ProcessControllerPakOperations((void *)-1);
    }
}
