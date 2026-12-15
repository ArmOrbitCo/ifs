#include "ifs/runtime.h"

ifs_status ifs_runtime_init(ifs_runtime *runtime) {
    if (runtime == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    runtime->device_id = 0;
    /* //todo: Initialize the selected accelerator or deterministic CPU path. */
    return IFS_OK;
}

ifs_status ifs_runtime_infer(ifs_runtime *runtime,
                             ifs_network *network,
                             const ifs_tensor *input,
                             ifs_tensor *output) {
    if (runtime == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    return ifs_network_forward(network, input, output);
}

void ifs_runtime_shutdown(ifs_runtime *runtime) {
    if (runtime != NULL) {
        runtime->device_id = 0;
    }
}
