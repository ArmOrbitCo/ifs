#ifndef IFS_DISTRIBUTED_H
#define IFS_DISTRIBUTED_H

/* //todo: Add NCCL/RDMA, topology discovery, tensor/pipeline parallelism, and recovery. */

#include <stddef.h>
#include "ifs/status.h"

typedef struct ifs_cluster_config {
    int rank;
    int world_size;
    int local_rank;
} ifs_cluster_config;

ifs_status ifs_distributed_init(const ifs_cluster_config *config);
ifs_status ifs_distributed_all_reduce(void *buffer, size_t bytes);
void ifs_distributed_shutdown(void);

#endif
