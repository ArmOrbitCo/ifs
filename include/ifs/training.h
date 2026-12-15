#ifndef IFS_TRAINING_H
#define IFS_TRAINING_H

/* //todo: Implement gradients, optimizers, checkpointing, mixed precision, and parallel strategies. */

#include "ifs/status.h"
#include "ifs/model.h"

typedef struct ifs_training_config {
    float learning_rate;
    size_t micro_batch_size;
    size_t gradient_accumulation;
} ifs_training_config;

typedef struct ifs_trainer ifs_trainer;

ifs_status ifs_trainer_create(ifs_trainer **trainer,
                              ifs_model *model,
                              const ifs_training_config *config);
void ifs_trainer_destroy(ifs_trainer *trainer);

#endif
