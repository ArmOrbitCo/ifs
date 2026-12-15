#ifndef IFS_CONFIG_H
#define IFS_CONFIG_H

#include <stddef.h>

typedef enum ifs_backend {
  IFS_BACKEND_AUTO = 0,
  IFS_BACKEND_CPU,
  IFS_BACKEND_CUDA,
  IFS_BACKEND_VULKAN,
} ifs_backend;

typedef enum ifs_log_level {
  IFS_LOG_ERROR = 0,
  IFS_LOG_WARN,
  IFS_LOG_INFO,
  IFS_LOG_DEBUG,
} ifs_log_level;

typedef struct ifs_config {
  /* Compute configuration */
  ifs_backend backend;
  unsigned int cpu_threads;

  /* Memory configuration */
  size_t memory_limit;

  /* Runtime configuration */
  ifs_log_level log_level;

  /* Feature flags */
  int enable_gpu;
} ifs_config;

/* Initialize sensible defaults */
void ifs_config_default(ifs_config *config);

#endif
