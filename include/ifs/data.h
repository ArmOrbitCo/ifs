#ifndef IFS_DATA_H
#define IFS_DATA_H

/* //todo: Add streaming sharded datasets, batching, augmentation, and checkpoints. */

#include <stddef.h>
#include "ifs/status.h"

typedef struct ifs_dataset ifs_dataset;

ifs_status ifs_dataset_open(ifs_dataset **dataset,
                            const char *path,
                            size_t batch_size);
ifs_status ifs_dataset_next(ifs_dataset *dataset);
void ifs_dataset_close(ifs_dataset *dataset);

#endif
