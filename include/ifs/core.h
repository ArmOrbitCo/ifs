#ifndef IFS_CORE_H
#define IFS_CORE_H

#include "ifs/config.h"
#include "ifs/status.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ifs_runtime ifs_runtime;

/*
 * Create a runtime instance.
 * Does not initialize hardware or load models.
 */
ifs_status ifs_runtime_create(ifs_runtime **runtime, const ifs_config *config);

/*
 * Initialize runtime subsystems and compute backends.
 */
ifs_status ifs_runtime_initialize(ifs_runtime *runtime);

/*
 * Shut down runtime subsystems.
 */
ifs_status ifs_runtime_shutdown(ifs_runtime *runtime);

/*
 * Destroy runtime and release all owned resources.
 */
void ifs_runtime_destroy(ifs_runtime *runtime);

/*
 * Check whether the runtime is initialized.
 */
int ifs_runtime_is_initialized(const ifs_runtime *runtime);

#ifdef __cplusplus
}
#endif

#endif
