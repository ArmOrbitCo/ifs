#include "ifs/model.h"

#include <stdlib.h>

struct ifs_model {
    ifs_transformer_config config;
};

ifs_status ifs_model_create(ifs_model **model,
                            const ifs_transformer_config *config) {
    if (model == NULL || config == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *model = calloc(1, sizeof(**model));
    if (*model == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    (*model)->config = *config;
    return IFS_OK;
}

void ifs_model_destroy(ifs_model *model) {
    free(model);
}
