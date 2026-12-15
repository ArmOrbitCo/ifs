#ifndef IFS_MODEL_H
#define IFS_MODEL_H

/* //todo: Implement embedding, attention, MLP, normalization, and transformer graphs. */

#include "ifs/status.h"
#include "ifs/tensor.h"

typedef struct ifs_transformer_config {
    size_t vocab_size;
    size_t hidden_size;
    size_t intermediate_size;
    size_t head_count;
    size_t kv_head_count;
    size_t layer_count;
    size_t context_length;
} ifs_transformer_config;

typedef struct ifs_model ifs_model;

ifs_status ifs_model_create(ifs_model **model,
                            const ifs_transformer_config *config);
void ifs_model_destroy(ifs_model *model);

#endif
