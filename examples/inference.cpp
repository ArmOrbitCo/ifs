#include "ifs/ifs.h"
#include "../cpp/ifs_app.hpp"

int main() {
    // //todo: Load model weights and run a real token generation loop.
    ifs_runtime *runtime = nullptr;
    if (ifs_runtime_create(&runtime) != IFS_OK) {
        return 1;
    }
    ifs_runtime_destroy(runtime);
    return 0;
}
