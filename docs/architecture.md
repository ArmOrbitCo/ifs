# Architecture

//todo: Define the tensor ABI, graph IR, execution plans, distributed topology,
fault handling, and initial supported hardware targets.

The native stack is organized into these boundaries:

- **Core**: C11 lifecycle, logging, profiling, and status handling.
- **Memory**: arenas and pools for host, pinned, GPU, and peer allocation.
- **Tensor**: dtype, shape, strides, storage, and device ownership.
- **Kernels**: portable C dispatch with x86-64 assembly and CUDA implementations.
- **Model**: embeddings, attention, MLP, normalization, transformer graph.
- **Training**: optimizer, gradient, checkpoint, mixed precision, and parallel strategies.
- **Distributed**: rank/topology state plus collectives for tensor/pipeline parallelism.
- **Data**: streamed sharded datasets and deterministic batching.
- **Serving**: inference engine, KV cache, sampling, streaming, and server protocols.
