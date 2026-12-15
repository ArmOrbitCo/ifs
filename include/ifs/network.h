#ifndef IFS_NETWORK_H
#define IFS_NETWORK_H

/* //todo: Implement graph serialization and spacecraft-safe network loading. */

#include <stddef.h>
#include "ifs/status.h"
#include "ifs/tensor.h"

typedef enum ifs_op {
    IFS_OP_LINEAR = 1,
    IFS_OP_RELU = 2,
} ifs_op;

typedef struct ifs_layer {
    ifs_op op;
    ifs_tensor weights;
    ifs_tensor bias;
} ifs_layer;

typedef struct ifs_network {
    ifs_layer *layers;
    size_t layer_count;
} ifs_network;

ifs_status ifs_network_create(ifs_network *network, size_t layer_count);
ifs_status ifs_network_forward(ifs_network *network,
                               const ifs_tensor *input,
                               ifs_tensor *output);
void ifs_network_destroy(ifs_network *network);

#endif
