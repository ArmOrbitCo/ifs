#include "ifs/training.h"

#include <stdlib.h>

struct ifs_trainer {
    ifs_model *model;
    ifs_training_config config;
};

ifs_status ifs_trainer_create(ifs_trainer **trainer,
                              ifs_model *model,
                              const ifs_training_config *config) {
    if (trainer == NULL || model == NULL || config == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *trainer = calloc(1, sizeof(**trainer));
    if (*trainer == NULL) {
        return IFS_ERROR_OUT_OF_MEMORY;
    }
    (*trainer)->model = model;
    (*trainer)->config = *config;
    return IFS_OK;
}

void ifs_trainer_destroy(ifs_trainer *trainer) {
    free(trainer);
}
