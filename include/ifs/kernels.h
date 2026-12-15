#ifndef IFS_KERNELS_H
#define IFS_KERNELS_H

/* //todo: Add fused inference kernels and quantized space-grade kernels. */

#include <stddef.h>

float ifs_dot_f32(const float *a, const float *b, size_t count);
void ifs_relu_f32(float *values, size_t count);

#endif
