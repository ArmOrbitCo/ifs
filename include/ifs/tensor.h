#ifndef IFS_TENSOR_H
#define IFS_TENSOR_H

/* //todo: Add strided, quantized, and on-device tensor storage. */

#include <stddef.h>
#include "ifs/status.h"

#define IFS_MAX_DIMS 8

typedef struct ifs_tensor {
    float *data;
    size_t shape[IFS_MAX_DIMS];
    size_t ndim;
    size_t size;
} ifs_tensor;

ifs_status ifs_tensor_zeros(ifs_tensor *tensor,
                            const size_t *shape,
                            size_t ndim);
ifs_status ifs_tensor_from_data(ifs_tensor *tensor,
                                const float *data,
                                const size_t *shape,
                                size_t ndim);
void ifs_tensor_destroy(ifs_tensor *tensor);

#endif
