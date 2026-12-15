#include "ifs/ifs.h"

#include <assert.h>

int main(void) {
    /* //todo: Add tensor shape, stride, dtype, allocation, and failure tests. */
    ifs_tensor tensor;
    const size_t shape[] = {2, 3};
    assert(ifs_tensor_zeros(&tensor, shape, 2) == IFS_OK);
    assert(tensor.size == 6);
    ifs_tensor_destroy(&tensor);
    return 0;
}
