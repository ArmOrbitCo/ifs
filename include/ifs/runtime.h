#ifndef IFS_RUNTIME_H
#define IFS_RUNTIME_H

/* //todo: Add arena allocators, jobs, telemetry, and deterministic scheduling. */

#include "ifs/status.h"
#include "ifs/network.h"

typedef struct ifs_runtime {
    unsigned int device_id;
} ifs_runtime;

ifs_status ifs_runtime_init(ifs_runtime *runtime);
ifs_status ifs_runtime_infer(ifs_runtime *runtime,
                             ifs_network *network,
                             const ifs_tensor *input,
                             ifs_tensor *output);
void ifs_runtime_shutdown(ifs_runtime *runtime);

#endif
