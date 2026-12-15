#include "ifs/tokenizer.h"

#include <stdlib.h>

struct ifs_tokenizer {
    int placeholder;
};

ifs_status ifs_tokenizer_load(ifs_tokenizer **tokenizer, const char *path) {
    if (tokenizer == NULL || path == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *tokenizer = calloc(1, sizeof(**tokenizer));
    return *tokenizer == NULL ? IFS_ERROR_OUT_OF_MEMORY : IFS_OK;
}

ifs_status ifs_tokenizer_encode(ifs_tokenizer *tokenizer,
                                const char *text,
                                int32_t *tokens,
                                size_t capacity,
                                size_t *token_count) {
    (void)text;
    (void)tokens;
    (void)capacity;
    if (tokenizer == NULL || token_count == NULL) {
        return IFS_ERROR_INVALID_ARGUMENT;
    }
    *token_count = 0;
    /* //todo: Implement tokenization and add-special-token behavior. */
    return IFS_ERROR_UNSUPPORTED;
}

void ifs_tokenizer_destroy(ifs_tokenizer *tokenizer) {
    free(tokenizer);
}
