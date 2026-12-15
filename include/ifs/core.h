#ifndef IFS_CORE_H
#define IFS_CORE_H

/* //todo: Define runtime lifecycle, device discovery, and configuration. */

#include "ifs/status.h"

typedef struct ifs_runtime ifs_runtime;

ifs_status ifs_runtime_create(ifs_runtime **runtime);
void ifs_runtime_destroy(ifs_runtime *runtime);

#endif
