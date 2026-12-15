# IFS

**Intelligent Framework for Space**

IFS is a modular C11/C++ neural-network runtime for training and serving large
language models, initially targeting AI for space systems. The repository is
currently a buildable architectural skeleton; model algorithms are not
implemented.

## Initial capabilities

- C11 core runtime and custom tensor/memory engine
- Optional C++ high-level components
- x86-64 assembly hooks
- Optional CUDA backend
- Transformer, tokenizer, dataset, distributed, and serving interfaces
- Unit tests, benchmarks, logging, and profiling scaffolding

## Build

```sh
cmake -S . -B build -DIFS_ENABLE_TESTS=ON -DIFS_ENABLE_BENCHMARKS=ON
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/ifs_example
./build/bench_tensor
```

Enable CUDA with `-DIFS_ENABLE_CUDA=ON` when a CUDA 12-compatible toolchain is
available.

## Layout

```text
include/ifs/       Public C headers
src/core/          Runtime, status, logging, profiling
src/memory/        Allocators and arena management
src/tensor/        Tensor metadata and storage
src/kernels/       CPU kernel dispatch
src/model/         Transformer components
src/tokenizer/     Tokenization interfaces
src/data/          Dataset and batching pipelines
src/distributed/   Collectives and cluster topology
src/backends/cuda/ Optional CUDA implementation
src/serving/       Inference and model server
cpp/               Optional C++ orchestration
asm/x86_64/        Low-level x86-64 kernels
tests/unit/        Unit tests
benchmarks/        Microbenchmarks
examples/          Integration examples
docs/              Architecture and API design
config/            Default runtime configuration
```
