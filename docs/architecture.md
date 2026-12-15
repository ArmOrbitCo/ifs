# IFS system architecture

## 1. Purpose and status

IFS is intended to become a high-performance native framework for building,
training, and serving large language models, with particular attention to
space-industry workloads and constrained or disconnected deployments. Its
primary implementation languages are C11 for the runtime, x86-64 assembly for
carefully selected low-level kernels, and CUDA for optional GPU acceleration.
C++ is an optional convenience and orchestration layer; the core library must
remain usable from C.

This document describes the intended system boundaries and the architectural
contracts that implementation work should follow. It is not a claim that the
capabilities already exist. The current repository is an early scaffold:
many files contain declarations, placeholders, or return `IFS_ERROR_UNSUPPORTED`.
The roadmap in [`../TODO.md`](../TODO.md) tracks implementation and acceptance
criteria.

### Current implementation versus target design

| Area | Current repository | Intended architecture |
|---|---|---|
| Core API | Small C headers and placeholder structs | Versioned, documented C ABI with explicit ownership |
| Runtime | Minimal allocation and lifecycle stubs | Device-aware execution and resource manager |
| Tensor | Contiguous `float` data only | Typed, strided, owned/view tensors on host and devices |
| Kernels | C/assembly scaffolding | Reference implementations plus runtime-dispatched optimized backends |
| Transformer | Configuration structure and stubs | Validated graph and executable model operators |
| CUDA | One placeholder `.cu` file | Optional device, memory, stream, and kernel backend |
| Training | Trainer/config scaffolding | Backpropagation, optimizers, checkpointing, and parallel strategies |
| Distributed | Minimal rank fields and one collective declaration | Communicators, topology, transports, and failure handling |
| Serving | Prompt/output API shape | Bounded, concurrent inference engine and optional server |
| Tests | Basic tensor smoke test | Unit, backend, integration, distributed, and reliability suites |

Do not treat a directory, header, or TODO comment as a supported feature.

## 2. Architectural goals

### 2.1 Primary goals

1. Provide a small, stable C interface that applications can embed.
2. Keep the CPU implementation and test suite usable without a GPU SDK.
3. Make CUDA, assembly, C++ helpers, distributed transports, and servers
   optional components.
4. Separate model semantics from hardware-specific kernels.
5. Make memory ownership, errors, concurrency, and numerical behavior
   explicit.
6. Scale from a single CPU or GPU to multi-GPU and multi-node execution
   without exposing transport-specific types in the core public ABI.
7. Support offline operation and bounded resources for edge and space-related
   deployments.
8. Enable correctness comparison between a portable reference path and every
   optimized implementation.

### 2.2 Non-goals for the initial architecture

- The framework is not a flight-control system and does not certify model
  outputs as safe or correct.
- The core does not make an LLM's generated text authoritative mission truth.
- The first implementation does not need every transformer architecture,
  numeric format, accelerator, server protocol, or training strategy.
- The portable core does not require a cloud service or network access.
- C++ wrappers, CUDA, and distributed transports are not mandatory runtime
  dependencies for a CPU-only application.

## 3. Design principles

### Explicit boundaries

The public C API owns lifecycle and stable value types. Internal graph
representation, allocator internals, CUDA objects, thread-pool implementation,
and network transports stay behind private interfaces.

### Reference first, optimize second

Each operation should have a portable reference implementation with clear
semantics. SIMD, assembly, CUDA, and fused kernels must be compared against
that reference before they are selected by default.

### Explicit resource ownership

Every object documents whether it owns, borrows, retains, or releases
resources. Device work must not outlive buffers it uses. Partial construction
must be cleaned up on every failure path.

### Optional backends

Backend selection is explicit and observable. Unsupported or unavailable
hardware must produce an actionable error or a policy-approved fallback; it
must not silently change precision or execution semantics.

### Bounded work

Tensor dimensions, model files, prompt sizes, queues, allocations, retries,
and execution times need documented limits. The framework should fail
explicitly when those limits are exceeded.

### Traceable behavior

Model, tokenizer, configuration, backend, and runtime versions should be
identifiable for each relevant operation without logging sensitive prompt or
mission data by default.

## 4. System context and major components

```text
 Application / mission software
             |
             v
 +---------------------------+
 | Optional C++ facade       |  Convenience, RAII, config helpers
 +-------------+-------------+
               |
               v
 +---------------------------+
 | Public C API              |  Runtime, model, tensor, training, serving
 +-------------+-------------+
               |
               v
 +---------------------------+
 | Runtime and graph engine  |  Validation, execution plan, scheduling
 +------+------+-------------+
        |      |
        |      +--------------------+
        v                           v
 +-------------+             +-------------+
 | Tensor and  |             | Distributed |
 | memory      |             | execution   |
 +------+------+             +------+------+
        |                           |
        +-------------+-------------+
                      v
          +-----------------------+
          | Backend/kernel layer  |
          +----+----------+-------+
               |          |
               v          v
        Portable C    x86-64 ASM / CUDA
```

Training, data loading, tokenization, and serving use the same validated
model/runtime/tensor boundaries. They should not create separate, incompatible
representations of tensors or model parameters.

### 4.1 Major subsystems

| Subsystem | Responsibility | Must not own |
|---|---|---|
| Public API | Stable C types, validation entry points, status results | Backend-specific handles or private graph internals |
| Core runtime | Lifecycle, configuration, capability query, work scheduling | Model-specific numerical semantics |
| Memory | Allocation policy, accounting, host/device storage lifetime | Tensor indexing rules |
| Tensor | Shape, dtype, strides, storage and device metadata | Kernel dispatch policy |
| Graph/model | Operator semantics, parameter registry, graph validation | CUDA stream management |
| Kernels | Implementation of mathematical operations for each backend | Model file parsing or request policy |
| Tokenizer/data | Encoding, manifests, streaming, batching | Model execution details |
| Training | Loss, gradients, optimizer, checkpoint orchestration | Transport-specific collective implementation |
| Distributed | Communicators, rank/topology and collectives | Model-level assumptions about a specific network |
| Serving | Request scheduling, generation policy, cancellation | Direct mission command authority |
| Observability | Logs, metrics, profiles and trace context | Sensitive payload by default |

## 5. Repository layout

The intended layout is:

```text
include/ifs/             Stable public C headers
src/core/                Runtime lifecycle, status, logging, profiling
src/memory/              Host/device allocation and memory accounting
src/tensor/              Tensor storage and metadata
src/graph/               Graph IR, validation, execution planning
src/kernels/             Portable C kernels and backend dispatch
src/model/               Transformer operators and model composition
src/tokenizer/           Vocabulary loading and encode/decode
src/data/                Manifests, dataset streaming, batching
src/training/             Gradients, optimizers, checkpoint coordination
src/distributed/          Communicators, topology and collective adapters
src/backends/cuda/        CUDA runtime, memory and kernels
src/serving/              Generation engine and optional protocol server
cpp/                      Optional C++ facade and utilities
asm/x86_64/                x86-64 assembly kernels
tests/unit/                Isolated API and operation tests
tests/backend/             CPU, assembly, CUDA parity tests
tests/integration/         End-to-end model/data/serving tests
tests/distributed/         Multi-process and failure tests
benchmarks/                Kernel and system performance measurements
examples/                  Minimal native applications
config/                    Example configurations (not secret storage)
docs/                      Design, API, deployment and operational guidance
```

The repository currently has some older root-level implementation files in
addition to this intended layout. Consolidating duplicate paths is tracked in
the roadmap; until then, consult `CMakeLists.txt` to see which sources are
actually built.

## 6. Language and ABI boundaries

### 6.1 C11 core

The core runtime is implemented in C11. Public headers should:

- compile as C and be includable from C++;
- use opaque handles for complex mutable objects;
- use fixed-width or size-defined types where the ABI needs them;
- avoid C++ classes, templates, exceptions, and STL types;
- avoid CUDA headers and platform-specific handles;
- document object ownership, error behavior, threading, and buffer sizing.

The initial public umbrella header is `include/ifs/ifs.h`. It currently
includes all component headers; the public surface still needs versioning and
stability rules.

### 6.2 Optional C++ components

C++ may provide RAII wrappers, application configuration, and ergonomic
composition. It must call the C API rather than duplicate runtime behavior.
Applications that only use the C core must not need a C++ runtime.

The current CMake project enables C and C++ at configure time. This does not
yet meet the intended fully optional C++ build and is tracked in `TODO.md`.

### 6.3 Assembly boundary

Assembly is an implementation detail of the kernel layer. It must not expose
new public ABI types. Every assembly routine needs:

- a documented calling convention and symbol format;
- explicit alignment, count, tail, and aliasing behavior;
- a portable C fallback;
- runtime feature selection before executing optional instructions;
- correctness tests against the reference implementation.

The current x86-64 files are scaffolding and are not a validated production
kernel set. An assembly file existing in the tree does not imply the
corresponding operation is safely dispatched.

### 6.4 CUDA boundary

CUDA types remain private to `src/backends/cuda`. The public C API refers to
abstract devices and tensors, not `cudaStream_t` or CUDA-specific allocation
objects. CUDA is optional at configure and runtime.

The CUDA backend should translate CUDA errors into IFS statuses and retain
diagnostic details in logs or queryable error information. CPU-only
applications must be buildable without a CUDA toolkit or device.

## 7. Public API and object model

### 7.1 Object lifecycle

Complex objects should use create/destroy functions and opaque handles.
Typical relationships:

```text
ifs_runtime
  owns backend contexts, allocator instances, execution resources

ifs_model
  owns or retains model parameters and graph metadata

ifs_engine
  borrows or retains a model according to an explicit API contract

ifs_dataset / ifs_tokenizer
  own parser state and any resources opened by their load/open functions
```

These are intended relationships, not yet stable ownership guarantees. They
must be decided in the public API before callers depend on them.

Construction functions should leave output handles in a documented state on
failure. Destruction should be safe for null handles where practical and
should release all resources created by the corresponding object. If a
destructor cannot report failure, cleanup failures should be surfaced through
the runtime's diagnostic channel.

### 7.2 Status and diagnostics

Public functions return `ifs_status` where failure is possible. A status
communicates the stable category; detailed messages are provided through
logging or a future error-detail API. Errors must not be silently swallowed,
converted to an empty successful result, or represented only by a null pointer
when the API can return an explicit status.

Expected status categories include invalid arguments, allocation failure,
unsupported operation/backend, I/O or format error, resource exhaustion,
timeout/cancellation, and internal/backend failure. Exact values and
extensibility rules remain an API decision.

### 7.3 Configuration

Configuration is parsed and validated before expensive resource creation.
Configuration should be versioned and separate:

- common runtime choices (threads, logging, allocator budget);
- model properties (dimensions, dtype, context length);
- backend/device choices;
- distributed launch/rank settings;
- training or serving policy.

The JSON in `config/ifs.json` is illustrative only. It is not currently a
validated schema or a promise of default behavior. Secrets must not be stored
in checked-in configuration.

## 8. Runtime and execution flow

### 8.1 Runtime responsibilities

The runtime is the process-local coordinator for:

- backend discovery and selection;
- memory allocator and budget setup;
- execution resources (threads, streams, events);
- operation dispatch and synchronization boundaries;
- logging/profiling context;
- orderly shutdown and cancellation.

It does not define the mathematical behavior of transformer operations and
should not make hidden decisions about model output.

### 8.2 Intended inference flow

```text
request
  -> validate request and limits
  -> tokenize text or validate supplied token IDs
  -> check model/runtime/backend compatibility
  -> prefill prompt through graph execution
  -> update sequence-local KV cache
  -> repeatedly decode next token under cancellation/deadline limits
  -> stop on EOS, stop condition, or token limit
  -> decode tokens to output
  -> report status and non-sensitive telemetry
```

The engine should make prefill and decode distinct internal phases. Their
batching and performance behavior differ. Output must be bounded by caller
capacity or a streaming interface; truncation must never be reported as
success without an explicit truncation contract.

### 8.3 Intended training flow

```text
dataset manifest
  -> validate checksums and tokenizer/model compatibility
  -> stream and batch samples
  -> forward graph
  -> compute loss
  -> backward graph
  -> optional distributed gradient synchronization
  -> optimizer update
  -> emit metrics and checkpoint at configured boundaries
```

Training steps need a defined failure policy. If a step fails before an
optimizer update, parameters should not be left partially updated. Checkpoints
must include enough state to reproduce the documented resume behavior.

## 9. Tensor and memory architecture

### 9.1 Tensor abstraction

A tensor is a typed logical array backed by a storage object. The target model
should distinguish:

- logical shape and rank;
- dtype and element size;
- strides and storage offset;
- storage allocation and capacity;
- device and memory kind;
- ownership or view relationship;
- readiness/synchronization state for asynchronous work.

The current `ifs_tensor` is only a contiguous `float` buffer with fixed-rank
shape and element count. It cannot yet represent the target metadata above.

### 9.2 Storage and views

Owned tensors allocate storage through a runtime allocator. Views refer to
existing storage and must not free it prematurely. The implementation should
choose and document either reference-counted storage or another explicit
lifetime strategy. View operations must validate that the computed address
range lies within the backing storage.

In-place operations must document aliasing support. An optimized kernel must
not assume non-overlap unless the graph validator or API has guaranteed it.

### 9.3 Memory kinds

The architecture anticipates:

- pageable host memory;
- pinned host memory for transfers;
- device-local memory;
- peer-accessible memory when supported;
- temporary workspace memory;
- immutable or mapped model-weight storage where platform support permits.

These are capability-dependent. The API must report unsupported memory kinds
rather than emulate them invisibly.

### 9.4 Allocation budgets

Allocators should support configurable budgets and accounting by runtime and
device. Estimates need to include model weights, intermediate activations,
workspace, KV cache, data prefetch, and distributed communication buffers.
Admission control should reject work with useful diagnostics instead of
allowing uncontrolled allocation growth.

## 10. Model graph and transformer design

### 10.1 Graph representation

The model graph is an internal, versioned representation of operators,
inputs, outputs, parameters, and attributes. It should support:

- static validation before execution;
- shape and dtype inference;
- parameter-name and checkpoint mapping;
- backend capability checks;
- execution planning and temporary-buffer reuse;
- optimization passes with a way to disable them for debugging;
- deterministic serialization or stable export where required.

The graph IR is not currently implemented. Avoid making graph internals part
of the public C ABI until its compatibility needs are understood.

### 10.2 Initial decoder-only model

The initial LLM implementation should declare one concrete target model
family before claiming compatibility. A decoder-only transformer commonly
contains:

1. token embeddings;
2. positional representation;
3. repeated normalization, causal self-attention, residual, normalization,
   and MLP blocks;
4. final normalization;
5. vocabulary projection and logits.

Details such as RoPE variant, GQA/MQA, activation, normalization, tied
embeddings, bias use, and tensor naming differ between model families. They
must be explicit model configuration or model-format metadata, not guessed
inside a kernel.

### 10.3 Operator boundaries

Initial operator interfaces should describe mathematical behavior
independently from execution backend. Candidate operations include:

- embedding lookup and vocabulary projection;
- matrix multiplication and bias addition;
- normalization;
- causal attention and attention mask application;
- activation and gated MLP operations;
- residual addition and elementwise scaling;
- reductions, softmax, and sampling support.

Fused operations may combine these internally for performance, but they must
match the reference graph semantics within the documented numeric tolerance.

### 10.4 Numerical behavior

Each operation must specify accumulation precision, supported dtypes, NaN and
infinity behavior where relevant, and expected error tolerance. Parallel
reduction ordering can change floating-point results; deterministic mode may
use a slower fixed order. The framework must report which mode is active.

## 11. Kernel dispatch and backends

### 11.1 Reference backend

Portable C kernels define the initial correctness contract and enable a
CPU-only build. They should favor clarity, input validation at boundaries,
and testability rather than premature optimization.

### 11.2 CPU optimized backend

CPU dispatch checks available instruction sets at runtime and selects an
implementation only when supported. A build may include multiple variants,
but the library must remain loadable and functional on the baseline CPU
supported by the build.

### 11.3 CUDA backend

CUDA backend responsibilities include:

- device discovery and capability reporting;
- allocations, streams, events, and async copies;
- kernel implementations and launch validation;
- synchronization and error translation;
- peer-access discovery and transfers;
- device loss and partial initialization handling.

The runtime should avoid unnecessary synchronization. Synchronization points
must nevertheless be explicit enough that tensor lifetimes and error reporting
are correct.

### 11.4 Dispatch policy

Dispatch decisions can depend on operation, dtype, shape, device
capabilities, and configuration. The selected path should be queryable or
visible in profiling. Backend fallback must be policy-driven and observable.
It must not silently change dtype, determinism, or safety guarantees.

## 12. Tokenizer and data pipeline

### 12.1 Tokenizer

Tokenizer behavior is part of model compatibility. The tokenizer subsystem
owns vocabulary loading, token-to-ID and ID-to-token mapping, special-token
rules, text normalization where specified, and incremental encoding/decoding.
The model artifact and tokenizer artifact should be linked by metadata or
validated hashes.

Parser inputs are untrusted data. File sizes, vocabulary counts, string
lengths, token IDs, and nested metadata must be bounded and checked.

### 12.2 Dataset

The dataset layer should stream from versioned manifests and shards instead
of requiring complete datasets in memory. Manifests should identify format,
sample/token counts, tokenizer/model compatibility, and integrity checks.
Readers should provide deterministic iteration when configured and support a
bounded prefetch queue.

For distributed training, sample assignment and shuffle state must be
checkpointable. A resume must not silently duplicate or skip data unless the
selected policy explicitly permits it.

## 13. Training architecture

Training is built on the same tensor, graph, kernel, and runtime components as
inference. It adds:

- gradient representation and accumulation;
- loss functions;
- optimizer state and parameter groups;
- gradient clipping and optional mixed precision;
- distributed synchronization;
- checkpoint save/restore;
- data cursor and random-state tracking;
- progress, throughput, and numerical telemetry.

The first training milestone must select a scope: inference-only, fine-tuning,
or small-model pretraining. Full-scale LLM pretraining requires substantially
more capability and operational validation than the current scaffold
provides.

Optimizer updates should occur at a well-defined step boundary. Checkpoint
artifacts should use a manifest and checksums, and writes should be atomic
where the target filesystem supports it. Restore must validate versions and
shapes before mutating live model state.

## 14. Distributed and multi-device architecture

### 14.1 Abstraction

The distributed subsystem owns process rank, communicator membership,
topology, transport adapters, collective operations, timeout, and abort
behavior. Model and training layers request collectives through an IFS
abstraction instead of directly depending on NCCL, MPI, sockets, or RDMA.

The current `ifs_distributed_all_reduce` declaration has no communicator
argument; this is only a placeholder and is not sufficient for multiple
groups, concurrent jobs, or robust multi-node execution.

### 14.2 Scaling stages

1. One process and one CPU.
2. One process and one GPU.
3. One process and multiple GPUs, including topology discovery and local
   collectives.
4. Multiple processes on one host.
5. Multiple hosts with rendezvous, transport, timeout, and failure handling.
6. Tensor, pipeline, and data parallel model/training strategies.

Do not treat the presence of a rank/world-size struct as evidence of any of
these stages being implemented.

### 14.3 Collectives and failure behavior

Collectives need agreed buffer shape/type, ordering, timeout, and error
semantics. A rank failure must not leave other ranks blocked forever.
Collective correctness and failure tests should run independently from model
tests. Topology-aware algorithm selection is an optimization after the
transport and correctness contract are established.

## 15. Inference and serving

### 15.1 Inference engine

The inference engine combines a model, runtime, tokenizer, request limits,
generation configuration, and per-sequence state. The API should distinguish
single-shot generation from incremental streaming. It must support caller
deadlines and cancellation and define the lifetime of model and engine
handles.

### 15.2 Generation

Generation policy includes sampling, random seed, EOS and stop conditions,
maximum output length, and output buffer or stream behavior. Fixed seeds should
provide reproducible behavior to the extent allowed by the selected kernels
and distributed mode.

### 15.3 KV cache

KV cache is sequence state, not model-global mutable state. It needs explicit
capacity, allocation, reset, cancellation cleanup, and concurrency semantics.
Cache capacity should be considered during request admission. Cached and
uncached execution should be compared for equivalent outputs.

### 15.4 Server boundary

The server is an optional adapter around the inference engine. It owns
protocol parsing, request validation, admission control, queueing, response
streaming, health/readiness endpoints, and graceful shutdown. The inference
engine remains usable without an HTTP or RPC server.

Input size, token count, concurrency, queue depth, execution deadline, and
output size must be bounded. Server logs should not include prompts or
generated content by default.

## 16. Space-domain safety and operational boundaries

IFS is an AI software framework, not a flight-qualified control system.
Generated output is model output and may be incorrect, incomplete, stale, or
inconsistent with telemetry. It must not be treated as an authoritative
command or safety decision.

The architecture keeps the inference core separate from command execution.
Any future integration with mission tools or spacecraft/ground operations must
be a distinct, explicitly authorized subsystem with:

- authenticated and least-privilege access;
- allowlisted, typed operations rather than arbitrary generated commands;
- independent input and output validation;
- operator approval where required by the system hazard analysis;
- audit records with model/configuration provenance;
- simulation and fault-injection validation;
- an independent safety interlock and a defined safe failure state.

The framework itself cannot establish mission safety, radiation tolerance, or
flight qualification. Those require system-level requirements, hazard
analysis, hardware assumptions, verification evidence, and approval by the
responsible mission authority.

Disconnected/offline operation should be supported as a deployment profile:
all required model files, tokenizer files, configuration, and runtime
dependencies are available locally, and the inference path does not require a
cloud control plane.

## 17. Logging, metrics, tracing, and profiling

### Logging

Logging is library-controlled but application-configurable. The default
should be useful and quiet. Log records may include severity, subsystem,
status, request/run identifier, rank, backend, and timestamp. Prompts, mission
payloads, credentials, and full model outputs are excluded by default.

### Metrics

Useful metrics include allocated bytes and peaks, kernel time, transfer time,
tokens per second, prefill/decode latency, queue depth, rejected requests,
collective time, training loss, and backend failures. Metric dimensions must
be bounded to avoid unbounded cardinality.

### Profiling

Profiling may include named CPU scopes and asynchronous device events. It
should be disabled or low-overhead by default and have a configurable capture
scope. Trace correlation must propagate through asynchronous work without
mixing data between requests.

## 18. Error handling, concurrency, and cancellation

### Errors

- Validate dimensions, file metadata, request limits, and backend capability
  before expensive execution.
- Return explicit errors and preserve useful diagnostic context.
- Clean up partial allocations and backend resources on all exits.
- Do not return an empty result as success when a backend operation failed.

### Concurrency

Concurrency guarantees must be documented per object. Immutable model
parameters may be shared; request-local state such as token history and KV
cache must be isolated. Global mutable state should be minimized. If shared
runtime resources need locks or queues, their ordering and shutdown behavior
must be testable.

### Cancellation and deadlines

Cancellation is cooperative at documented safe points. A cancelled operation
must release temporary resources and leave model parameters and other
requests in a valid state. Distributed cancellation must also unblock peers
within a configured timeout.

## 19. Model and dataset formats

The framework should define and version its own validated runtime formats
unless an external format can be consumed without compromising safety,
performance, or dependency goals. A format should specify:

- magic bytes and format version;
- byte order and numeric representation;
- model architecture and operator metadata;
- tensor names, shapes, dtypes, offsets, and checksums;
- tokenizer identity and special tokens;
- provenance and optional signature information;
- size limits and parser error behavior.

Training checkpoints may additionally contain optimizer, scheduler, random
state, data cursor, rank layout, and training configuration. Inference-only
weights and resumable training checkpoints should be distinguishable.

All serialized inputs are untrusted. Parsers must validate offsets and sizes
before allocation, reject overlap or out-of-range references, and avoid
unbounded recursion or resource use.

## 20. Build and dependency strategy

### Build options

The expected feature boundaries are:

- core C library: required;
- C++ helpers: optional;
- assembly kernels: optional and architecture-specific;
- CUDA backend: optional and toolkit-dependent;
- tests and benchmarks: development features;
- distributed transport and network server libraries: optional additions,
  selected only after dependency review.

The current CMake file is the source of build target truth, but it does not
yet satisfy every intended option boundary. In particular, CXX is currently
enabled unconditionally, CUDA runtime package discovery needs completion, and
assembly selection is only partially implemented. Track corrections in
`TODO.md`.

### Dependency policy

Keep the core dependency-light. Each proposed dependency should have a clear
capability justification, supported version range, license review, security
update plan, and CPU-only behavior. Do not make optional dependencies
transitive requirements for consumers that do not use their feature.

### Build artifacts

Build outputs, downloaded model files, local credentials, and profiling data
must not be committed by default. Configuration examples must contain only
safe, non-secret defaults.

## 21. Verification strategy

Verification is layered; each layer answers a different question.

1. **Compile checks:** C and C++ headers compile in their intended modes;
   optional feature combinations configure and link.
2. **Unit tests:** API validation, tensor invariants, allocator behavior,
   operator semantics, tokenizer behavior, and error paths.
3. **Backend parity:** optimized CPU and CUDA kernels compared to portable
   reference results for aligned, unaligned, tail, and boundary cases.
4. **Model integration:** a tiny deterministic model runs through load,
   tokenize, forward, generation, and decode.
5. **Training integration:** a small batch performs forward/backward/update
   and checkpoint/resume.
6. **Distributed tests:** rank agreement, collectives, timeouts, process
   failure, and output parity.
7. **Reliability tests:** sanitizers, fuzzing, fault injection, long-running
   requests, and memory-pressure behavior.
8. **Benchmarks:** separate allocation, compute, transfer, prefill, decode,
   and distributed communication; always verify correctness before timing.

Passing one level does not imply that later levels are verified.

## 22. Performance methodology

Performance work should begin with a reproducible baseline and a correctness
check. Record compiler and flags, hardware, device driver/runtime, model,
shape, dtype, batch, context length, warmup count, repetitions, and backend.
Separate:

- startup and model loading;
- allocation and transfer;
- prompt prefill;
- token decode;
- training forward/backward/update;
- synchronization and communication.

Do not use a single microbenchmark as evidence of end-to-end LLM performance.
Performance regression thresholds should run only on sufficiently stable
hardware and should not make ordinary builds depend on accelerators.

## 23. Security and privacy

The runtime may process prompts, telemetry, mission plans, or proprietary
model data. The default architecture should:

- avoid sending data to external services;
- avoid logging raw prompts or outputs;
- validate all model, tokenizer, dataset, and configuration inputs;
- bound CPU, memory, recursion, and execution time;
- keep secrets out of source, logs, model metadata, and sample configs;
- identify artifact provenance and checksums where applicable;
- expose no model tools or command execution unless explicitly configured.

Threat modeling should be updated if remote serving, plugin loading, model
download, or tool execution is introduced.

## 24. Observability and provenance flow

Each inference or training run should be diagnosable using identifiers and
metadata that do not require storing user payloads:

```text
run/request ID
  -> runtime version and build features
  -> model and tokenizer identifiers/digests
  -> configuration version and non-secret settings
  -> backend/device and execution mode
  -> timings, allocation metrics, status, and cancellation reason
```

The exact record format and persistence policy remain to be designed.
Applications decide where records are stored and how long they are retained.

## 25. Open architecture decisions

These decisions should be resolved through small design records before they
become embedded in public APIs or serialized formats.

| Decision | Options to evaluate | Required evidence |
|---|---|---|
| Initial model family | One concrete decoder-only architecture vs. a narrow family | Reference weights/config, operators, conversion effort |
| Tensor storage ownership | Reference-counted storage vs. explicit shared owner | C ABI simplicity, async safety, view needs |
| Graph scope | Static graph first vs. dynamic shape support | Target models, cache behavior, compiler complexity |
| C++ baseline | Keep C++ facade on C++17 or another supported standard | Toolchain matrix and consumer needs |
| CPU SIMD baseline | Portable C only vs. minimum x86 SIMD baseline | Supported hardware and deployment compatibility |
| CUDA toolkit range | Minimum CUDA/compiler and GPU architecture set | Available hardware, build CI, binary distribution |
| Distributed API | Native transport abstraction and initial adapter | Target cluster environments and dependency policy |
| First training scope | Inference, fine-tuning, or small-model pretraining | Team capacity, hardware, data, validation criteria |
| Model artifact format | Native format vs. direct external format support | Security, conversion, performance, ecosystem |
| Server protocol | No server, HTTP, gRPC, or application callback API | Deployment integration and dependency footprint |
| Deterministic mode | Strict fixed-order execution vs. backend-specific guarantees | Performance impact and mission use cases |
| Embedded/space targets | Target processors, OS, memory, and assurance scope | Mission/system engineering requirements |

Decisions should state context, selected option, alternatives, consequences,
and reconsideration triggers.

## 26. Implementation sequence

The recommended dependency order is:

1. Consolidate sources and make the CPU-only build correct.
2. Define public API, ownership, errors, thread safety, and tensor metadata.
3. Implement allocators, tensors, reference kernels, and robust tests.
4. Define the graph and select one model family.
5. Implement a small CPU model path and validated model/tokenizer loading.
6. Add generation and memory-bounded serving behavior.
7. Add CUDA memory/stream support and kernel parity.
8. Add training primitives, checkpointing, and data pipeline as the selected
   training scope requires.
9. Add single-node multi-GPU, then multi-node collectives and parallelism.
10. Add deployment hardening and mission-specific assurance work based on
    actual targets.

Do not start with distributed scale or hand-optimized assembly before the
reference semantics, tests, and build boundaries are stable.

## 27. Documentation map

- [`../README.md`](../README.md): project overview, build commands, and
  directory guide.
- [`../TODO.md`](../TODO.md): prioritized engineering backlog with rationale,
  acceptance criteria, and milestones.
- This document: architecture boundaries, intended flows, constraints, and
  unresolved decisions.

When an architecture decision changes a public contract, build option, model
format, or deployment assumption, update this document and the relevant
roadmap items in the same change.
