#ifndef IFS_SERVING_H
#define IFS_SERVING_H

/* //todo: Add batching, scheduling, KV cache, sampling, streaming, and HTTP/gRPC serving. */

#include "ifs/status.h"
#include "ifs/model.h"

typedef struct ifs_engine ifs_engine;

ifs_status ifs_engine_create(ifs_engine **engine, ifs_model *model);
ifs_status ifs_engine_generate(ifs_engine *engine,
                               const char *prompt,
                               char *output,
                               size_t output_capacity);
void ifs_engine_destroy(ifs_engine *engine);

#endif
