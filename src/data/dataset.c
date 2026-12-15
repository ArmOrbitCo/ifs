#include "ifs/data.h"

#include <stdlib.h>

struct ifs_dataset {
    size_t batch_size;
};

ifs_status ifs_dataset_open(ifs_dataset **dataset,
                            const char *path,
                            size_t batch_size) {
    if (dataset == NULL || path == NULL || batch_size == 0) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *dataset = calloc(1, sizeof(**dataset));
    if (*dataset == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    (*dataset)->batch_size = batch_size;
    /* //todo: Open sharded token streams and data manifests. */
    return IFS_OK;
}

ifs_status ifs_dataset_next(ifs_dataset *dataset) {
    if (dataset == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    /* //todo: Fill device batches and support distributed sample boundaries. */
    return IFS_ERROR_UNSUPPORTED;
}

void ifs_dataset_close(ifs_dataset *dataset) {
    free(dataset);
}
