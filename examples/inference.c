#include "ifs/ifs.h"

int main(void) {
    /* //todo: Load a mission model and execute an onboard inference cycle. */
    ifs_runtime runtime;
    if (ifs_runtime_init(&runtime) != IFS_OK) {
        return 1;
    }

    ifs_runtime_shutdown(&runtime);
    return 0;
}
