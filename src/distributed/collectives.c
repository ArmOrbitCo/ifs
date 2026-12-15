#include "ifs/distributed.h"

ifs_status ifs_distributed_all_reduce(void *buffer, size_t bytes) {
    if (buffer == NULL || bytes == 0) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    /* //todo: Implement NCCL and transport-neutral collective dispatch. */
    return IFS_ERROR_UNSUPPORTED;
}
