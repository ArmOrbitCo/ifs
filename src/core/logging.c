#include "ifs/logging.h"

static ifs_log_level active_level = IFS_LOG_INFO;

void ifs_log_set_level(ifs_log_level level) {
    active_level = level;
}

void ifs_log_write(ifs_log_level level, const char *message) {
    /* //todo: Add thread-safe sinks and structured JSON output. */
    (void)level;
    (void)message;
    (void)active_level;
}
