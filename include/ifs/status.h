#ifndef IFS_STATUS_H
#define IFS_STATUS_H

/* //todo: Add model, mission, memory, and telemetry error categories. */

typedef enum ifs_status {
    IFS_OK = 0,
    IFS_ERROR_INVALID_ARGUMENT = -1,
    IFS_ERROR_OUT_OF_MEMORY = -2,
    IFS_ERROR_UNSUPPORTED = -3,
} ifs_status;

#endif
