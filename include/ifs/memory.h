#ifndef IFS_MEMORY_H
#define IFS_MEMORY_H

/* //todo: Add arenas, pools, pinned host memory, peer memory, and telemetry. */

#include <stddef.h>
#include "ifs/status.h"

typedef struct ifs_allocator {
    void *context;
} ifs_allocator;

ifs_status ifs_allocator_create(ifs_allocator **allocator);
void *ifs_allocator_alloc(ifs_allocator *allocator, size_t size);
void ifs_allocator_free(ifs_allocator *allocator, void *ptr);
void ifs_allocator_destroy(ifs_allocator *allocator);

#endif
