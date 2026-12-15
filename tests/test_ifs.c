#include "ifs/ifs.h"

#include <assert.h>

int main(void) {
    /* //todo: Add real tensor, network, runtime, and assembly kernel tests. */
    ifs_tensor tensor;
    const size_t shape[] = {2, 3};
    assert(ifs_tensor_zeros(&tensor, shape, 2) == IFS_OK);
    assert(tensor.size == 6);
    assert(tensor.data != NULL);
    ifs_tensor_destroy(&tensor);
    assert(tensor.data == NULL);

    const float left[] = {1.0f, 2.0f, 3.0f, 4.0f};
    const float right[] = {5.0f, 6.0f, 7.0f, 8.0f};
    assert(ifs_dot_f32(left, right, 4) == 70.0f);

    return 0;
}
