#include "ifs/tensor.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static ifs_status validate_shape(const size_t *shape, size_t ndim, size_t *size) {
    if (shape == NULL || ndim == 0 || ndim > IFS_MAX_DIMS) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }

    size_t total = 1;
    for (size_t i = 0; i < ndim; ++i) {
        if (shape[i] == 0 || total > (SIZE_MAX / shape[i])) {
            return IFS_ERROR_INVALID_ARGUMENT;
        }
        total *= shape[i];
    }
    *size = total;
    return IFS_OK;
}

ifs_status ifs_tensor_zeros(ifs_tensor *tensor,
                            const size_t *shape,
                            size_t ndim) {
    if (tensor == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }

    memset(tensor, 0, sizeof(*tensor));
    size_t size;
    ifs_status status = validate_shape(shape, ndim, &size);
    if (status != IFS_OK) {
        return status;
    }

    tensor->data = calloc(size, sizeof(*tensor->data));
    if (tensor->data == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    tensor->ndim = ndim;
    tensor->size = size;
    memcpy(tensor->shape, shape, ndim * sizeof(*shape));
    return IFS_OK;
}

ifs_status ifs_tensor_from_data(ifs_tensor *tensor,
                                const float *data,
                                const size_t *shape,
                                size_t ndim) {
    if (data == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    ifs_status status = ifs_tensor_zeros(tensor, shape, ndim);
    if (status != IFS_OK) {
        return status;
    }
    memcpy(tensor->data, data, tensor->size * sizeof(*data));
    return IFS_OK;
}

void ifs_tensor_destroy(ifs_tensor *tensor) {
    if (tensor == NULL) {
        return;
    }
    free(tensor->data);
    memset(tensor, 0, sizeof(*tensor));
}
