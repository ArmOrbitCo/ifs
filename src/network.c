#include "ifs/network.h"

#include <stdlib.h>
#include <string.h>

ifs_status ifs_network_create(ifs_network *network, size_t layer_count) {
    if (network == NULL || layer_count == 0) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    memset(network, 0, sizeof(*network));
    network->layers = calloc(layer_count, sizeof(*network->layers));
    if (network->layers == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    network->layer_count = layer_count;
    return IFS_OK;
}

ifs_status ifs_network_forward(ifs_network *network,
                               const ifs_tensor *input,
                               ifs_tensor *output) {
    /* //todo: Execute graph nodes and preserve mission-critical determinism. */
    if (network == NULL || input == NULL || output == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    return IFS_ERROR_UNSUPPORTED;
}

void ifs_network_destroy(ifs_network *network) {
    if (network == NULL) {
        return;
    }
    for (size_t i = 0; i < network->layer_count; ++i) {
        ifs_tensor_destroy(&network->layers[i].weights);
        ifs_tensor_destroy(&network->layers[i].bias);
    }
    free(network->layers);
    memset(network, 0, sizeof(*network));
}
