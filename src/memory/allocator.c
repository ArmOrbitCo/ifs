#include "ifs/memory.h"

#include <stdlib.h>

struct allocator_impl {
    int placeholder;
};

ifs_status ifs_allocator_create(ifs_allocator **allocator) {
    if (allocator == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *allocator = calloc(1, sizeof(**allocator));
    if (*allocator == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    return IFS_OK;
}

void *ifs_allocator_alloc(ifs_allocator *allocator, size_t size) {
    (void)allocator;
    /* //todo: Replace malloc with arena/pool/device allocation. */
    return malloc(size);
}

void ifs_allocator_free(ifs_allocator *allocator, void *ptr) {
    (void)allocator;
    free(ptr);
}

void ifs_allocator_destroy(ifs_allocator *allocator) {
    free(allocator);
}
