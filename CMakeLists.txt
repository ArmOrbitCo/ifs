cmake_minimum_required(VERSION 3.20)

project(ifs
    VERSION 0.1.0
    DESCRIPTION "High-performance native neural network runtime for space systems"
    LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(IFS_ENABLE_ASSEMBLY "Build x86-64 assembly kernels" ON)
option(IFS_ENABLE_CUDA "Build the optional CUDA backend" OFF)
option(IFS_ENABLE_BENCHMARKS "Build benchmark targets" ON)
option(IFS_ENABLE_TESTS "Build unit tests" ON)

# //todo: Replace with the supported toolchains and embedded cross-compilation files.

include(GNUInstallDirs)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(IFS_CORE_SOURCES
    src/core/runtime.c
    src/core/logging.c
    src/core/profiling.c
    src/core/status.c
    src/memory/allocator.c
    src/tensor/tensor.c
    src/kernels/cpu_kernels.c
    src/model/embedding.c
    src/model/attention.c
    src/model/mlp.c
    src/model/normalization.c
    src/model/transformer.c
    src/tokenizer/tokenizer.c
    src/data/dataset.c
    src/distributed/collectives.c
    src/distributed/cluster.c
    src/training/trainer.c
    src/training/optimizer.c
    src/serving/inference.c
    src/serving/server.c
)

if(IFS_ENABLE_ASSEMBLY AND CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    enable_language(ASM)
    list(APPEND IFS_CORE_SOURCES asm/x86_64/dot.S asm/x86_64/matmul.S)
    add_compile_definitions(IFS_HAS_X86_ASM)
endif()

add_library(ifs STATIC ${IFS_CORE_SOURCES})
target_include_directories(ifs
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_options(ifs PRIVATE -Wall -Wextra -Wpedantic)

if(IFS_ENABLE_CUDA)
    include(CheckLanguage)
    check_language(CUDA)
    if(CMAKE_CUDA_COMPILER)
        enable_language(CUDA)
        add_library(ifs_cuda STATIC src/backends/cuda/cuda_backend.cu)
        set_target_properties(ifs_cuda PROPERTIES
            CUDA_SEPARABLE_COMPILATION ON
            CUDA_ARCHITECTURES "70;80;90"
        )
        target_include_directories(ifs_cuda PUBLIC include)
        target_link_libraries(ifs PUBLIC CUDA::cudart ifs_cuda)
        target_compile_definitions(ifs PUBLIC IFS_HAS_CUDA)
    else()
        message(WARNING "IFS_ENABLE_CUDA=ON but no CUDA compiler was found")
    endif()
endif()

add_library(ifs::ifs ALIAS ifs)

add_executable(ifs_example examples/inference.cpp)
target_link_libraries(ifs_example PRIVATE ifs)

if(IFS_ENABLE_TESTS)
    enable_testing()
    add_executable(test_ifs tests/unit/test_tensor.c)
    target_link_libraries(test_ifs PRIVATE ifs)
    add_test(NAME tensor_unit COMMAND test_ifs)
endif()

if(IFS_ENABLE_BENCHMARKS)
    add_executable(bench_tensor benchmarks/bench_tensor.c)
    target_link_libraries(bench_tensor PRIVATE ifs)
endif()
