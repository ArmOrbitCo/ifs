#ifndef IFS_LOGGING_H
#define IFS_LOGGING_H

/* //todo: Add structured logs, levels, sinks, and rank-aware output. */

typedef enum ifs_log_level {
    IFS_LOG_DEBUG,
    IFS_LOG_INFO,
    IFS_LOG_WARN,
    IFS_LOG_ERROR,
} ifs_log_level;

void ifs_log_set_level(ifs_log_level level);
void ifs_log_write(ifs_log_level level, const char *message);

#endif
