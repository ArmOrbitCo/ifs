#include "ifs/serving.h"

#include <stdlib.h>

struct ifs_engine {
    ifs_model *model;
};

ifs_status ifs_engine_create(ifs_engine **engine, ifs_model *model) {
    if (engine == NULL || model == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *engine = calloc(1, sizeof(**engine));
    if (*engine == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    (*engine)->model = model;
    return IFS_OK;
}

ifs_status ifs_engine_generate(ifs_engine *engine,
                               const char *prompt,
                               char *output,
                               size_t output_capacity) {
    if (engine == NULL || prompt == NULL || output == NULL ||
        output_capacity == 0) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    output[0] = '\0';
    /* //todo: Implement token streaming, KV cache, and sampling. */
    return IFS_ERROR_UNSUPPORTED;
}

void ifs_engine_destroy(ifs_engine *engine) {
    free(engine);
}
