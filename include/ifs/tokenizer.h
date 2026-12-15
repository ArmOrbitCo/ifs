#ifndef IFS_TOKENIZER_H
#define IFS_TOKENIZER_H

/* //todo: Add vocabulary loading, BPE/SentencePiece-style encoding, and streams. */

#include <stddef.h>
#include <stdint.h>
#include "ifs/status.h"

typedef struct ifs_tokenizer ifs_tokenizer;

ifs_status ifs_tokenizer_load(ifs_tokenizer **tokenizer, const char *path);
ifs_status ifs_tokenizer_encode(ifs_tokenizer *tokenizer,
                                const char *text,
                                int32_t *tokens,
                                size_t capacity,
                                size_t *token_count);
void ifs_tokenizer_destroy(ifs_tokenizer *tokenizer);

#endif
