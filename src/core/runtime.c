#include "ifs/core.h"

#include <stdlib.h>

struct ifs_runtime {
    int placeholder;
};

ifs_status ifs_runtime_create(ifs_runtime **runtime) {
    if (runtime == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *runtime = calloc(1, sizeof(**runtime));
    return *runtime == NULL ? IFS_ERROR_OUT_OF_MEMORY : IFS_OK;
}

void ifs_runtime_destroy(ifs_runtime *runtime) {
    free(runtime);
}
