#include "ifs/kernels.h"

/* //todo: Replace C fallbacks with architecture-optimized kernels. */

#ifndef IFS_HAS_ASM
float ifs_dot_f32(const float *a, const float *b, size_t count) {
    float sum = 0.0f;
    if (a == NULL || b == NULL) {
        return 0.0f;
    }
    for (size_t i = 0; i < count; ++i) {
        sum += a[i] * b[i];
    }
    return sum;
}
#endif

void ifs_relu_f32(float *values, size_t count) {
    if (values == NULL) {
        return;
    }
    for (size_t i = 0; i < count; ++i) {
        if (values[i] < 0.0f) {
            values[i] = 0.0f;
        }
    }
}
