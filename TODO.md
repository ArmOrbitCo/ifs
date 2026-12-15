# IFS engineering roadmap

This is the working implementation backlog for the native IFS LLM framework.
The repository is currently a scaffold: placeholder interfaces are not
implemented features, and passing a smoke test is not evidence of production
readiness. Items below are ordered by dependency and risk, not by estimated
effort. Keep items actionable; split work that is too large to review or
validate in one change.

## Priority definitions

- **P0 — Foundation/blocker:** Resolve before relying on the build, public API,
  memory safety, or any model functionality.
- **P1 — First usable system:** Required for a small end-to-end inference or
  training prototype on a documented target.
- **P2 — Scale/performance:** Required to reach useful throughput, model size,
  or multi-device operation.
- **P3 — Production/space readiness:** Hardening, operational readiness,
  specialized deployment, and long-term maintainability.

Priority does not replace engineering review. Revisit estimates, scope, and
priority as hardware and mission requirements become known. No item implies a
specific model/provider is selected.

## 0. Repository baseline and build

- [ ] **IFS-001 · P0 · Establish a single source layout**
  - **Why:** The starter repository contains older top-level `src/tensor.c`,
    `src/runtime.c`, `src/network.c`, and `src/kernels.c` files alongside the
    newer `src/tensor/`, `src/core/`, and `src/kernels/` layout. Multiple
    implementations of the same concepts cause ambiguity and can hide broken
    code from the build.
  - **Done when:** Each component has one canonical implementation; obsolete
    files and duplicate tests are removed or intentionally wired into the
    build; README, CMake, and directory tree agree.

- [ ] **IFS-002 · P0 · Make CMake targets configure and link cleanly**
  - **Why:** The CMake file is the authoritative build, but the optional CUDA
    path currently refers to `CUDA::cudart` without explicitly finding the
    CUDAToolkit package. Build options and sources must work predictably on
    machines without CUDA as well as CUDA hosts.
  - **Done when:** Configure, build, and test succeed in a clean CPU-only
    build; CUDA-off does not probe or link CUDA; CUDA-on either configures a
    complete backend or fails with a clear actionable diagnostic.

- [ ] **IFS-003 · P0 · Remove generated artifacts from the repository**
  - **Why:** Build outputs are machine-specific and obscure the meaningful
    source diff.
  - **Done when:** Ignore rules cover build directories, object/library
    outputs, compile databases, and local generated files; only source and
    intentional fixtures are tracked.

- [ ] **IFS-004 · P0 · Define supported compiler and platform matrix**
  - **Why:** C11, C++, GNU-style assembly, and CUDA support vary by compiler,
    OS, and processor. The current scaffold does not define its supported
    combinations.
  - **Done when:** Documentation lists tested compiler versions, OS/CPU
    combinations, optional toolchains, and known unsupported targets; CI
    covers at least one supported CPU configuration.

- [ ] **IFS-005 · P0 · Make optional components truly optional**
  - **Why:** Users should be able to build a portable C core without CUDA,
    assembly, C++ application helpers, tests, or benchmarks.
  - **Done when:** Each feature option controls all dependent sources,
    definitions, libraries, and targets; the minimum CPU-only configuration
    builds with the C compiler and no GPU SDK.

- [ ] **IFS-006 · P0 · Add compiler feature and warning policy**
  - **Why:** Compiler flags currently assume GCC/Clang, while warning flags
    and assembly syntax are not portable across toolchains.
  - **Done when:** CMake applies compiler-specific warnings conditionally,
    enables useful warnings for C/C++/CUDA separately, and treats agreed
    warnings as errors in CI without breaking supported compilers.

- [ ] **IFS-007 · P1 · Add install and package-export rules**
  - **Why:** Downstream applications need a stable way to consume IFS without
    copying build internals.
  - **Done when:** Install exports public headers, library targets, and a
    package config that supports `find_package(ifs CONFIG)`; an install-tree
    consumer example builds.

- [ ] **IFS-008 · P1 · Keep Makefile and CMake behavior consistent**
  - **Why:** A secondary Makefile that builds a different subset or stale
    sources is misleading.
  - **Done when:** The Makefile delegates to documented CMake targets or is
    removed; documented commands produce equivalent testable builds.

## 1. Architecture and public contracts

- [ ] **IFS-010 · P0 · Write the architecture decision record**
  - **Why:** Runtime, graph, tensor, device, model, and training boundaries
    must be agreed before these placeholder APIs become difficult to change.
  - **Done when:** `docs/architecture.md` describes ownership and dependency
    direction between core, memory, tensors, kernels, model, data, training,
    distributed execution, and serving; decisions and open questions are
    recorded.

- [ ] **IFS-011 · P0 · Define ABI and API stability policy**
  - **Why:** Public C headers are intended to be usable by C and optional
    C++ components; struct layout changes can break consumers.
  - **Done when:** Versioning, symbol visibility, opaque versus public
    structs, compatibility guarantees, deprecation, and release rules are
    documented and enforced by build configuration.

- [ ] **IFS-012 · P0 · Define status and error handling contract**
  - **Why:** Placeholder functions use status values, but callers need to know
    how errors propagate and whether output parameters are changed on failure.
  - **Done when:** Every public API documents argument, ownership, failure,
    and output-state behavior; status-to-string conversion and tests exist;
    no error is silently converted into success.

- [ ] **IFS-013 · P0 · Define thread-safety and concurrency contract**
  - **Why:** Training, serving, and distributed workloads may invoke shared
    objects concurrently.
  - **Done when:** Per-object and global thread-safety guarantees are
    documented; mutable global state is eliminated or explicitly
    synchronized; concurrency tests cover supported usage.

- [ ] **IFS-014 · P0 · Define numeric and determinism policy**
  - **Why:** Floating-point reductions, GPU kernels, and distributed
    collectives can vary by hardware and execution order, which matters for
    reproducibility and safety analysis.
  - **Done when:** Supported determinism modes, tolerated numeric error,
    random seed behavior, reduction ordering, and reproducibility scope are
    documented and tested.

- [ ] **IFS-015 · P1 · Define model graph representation**
  - **Why:** Layers and a forward function are not enough for optimization,
    checkpointing, training, and graph partitioning.
  - **Done when:** An internal graph IR specifies operations, inputs/outputs,
    shape/dtype constraints, attributes, graph validation, serialization
    boundaries, and versioning.

- [ ] **IFS-016 · P1 · Define model and checkpoint formats**
  - **Why:** Weight loading is essential for inference and training
    continuation, and binary formats need explicit compatibility and
    validation.
  - **Done when:** File layout, tensor names, dtypes, dimensions, endianness,
    checksums, metadata, versioning, and failure handling are documented;
    untrusted inputs are bounds-checked.

- [ ] **IFS-017 · P1 · Define configuration schema**
  - **Why:** `config/ifs.json` is illustrative and contains zero-valued
    placeholders, not validated usable defaults.
  - **Done when:** Configuration has a versioned schema, required/optional
    fields, environment override rules, validation diagnostics, and at least
    one valid CPU inference configuration.

## 2. Core runtime and memory safety

- [ ] **IFS-020 · P0 · Implement runtime lifecycle and device abstraction**
  - **Why:** Current runtime creation only allocates a placeholder. Real
    inference needs consistent initialization, device selection, resource
    ownership, and shutdown.
  - **Done when:** Runtime create/destroy handles repeated use and all partial
    initialization failures; CPU is a supported backend; backend selection
    and capabilities are queryable.

- [ ] **IFS-021 · P0 · Specify allocator ownership and alignment**
  - **Why:** The current allocator wrapper delegates to `malloc`; tensors,
    kernels, CUDA buffers, and model weights need explicit ownership,
    alignment, and device semantics.
  - **Done when:** Allocator interfaces specify alignment, zero-size behavior,
    overflow behavior, host/device location, deallocation pairing, and
    thread-safety; invalid frees are detectable in debug builds.

- [ ] **IFS-022 · P0 · Implement checked allocation and size arithmetic**
  - **Why:** Tensor and model dimensions come from files/configuration and can
    overflow byte counts or allocation sizes.
  - **Done when:** Multiplication/addition used for sizes is overflow-checked;
    allocation failures are returned explicitly; tests cover zero, huge,
    invalid, and boundary dimensions.

- [ ] **IFS-023 · P0 · Implement allocator instrumentation**
  - **Why:** Memory leaks and fragmentation block long-running model serving
    and training jobs.
  - **Done when:** Debug mode can report live bytes, allocation counts, peak
    usage, and leaks by allocator; release builds can disable instrumentation.

- [ ] **IFS-024 · P1 · Add arenas and reusable pools**
  - **Why:** Repeated temporary allocations degrade throughput and create
    unpredictable latency.
  - **Done when:** Host arenas/pools support aligned allocations, reset or
    reuse semantics, bounded memory, and tests for exhaustion and cleanup.

- [ ] **IFS-025 · P1 · Add memory budgets and backpressure**
  - **Why:** A runtime must fail predictably rather than exhausting host or GPU
    memory.
  - **Done when:** Configurable per-runtime and per-device budgets are
    enforced; allocation failures report requested/current/limit sizes;
    serving can reject or queue work under pressure.

- [ ] **IFS-026 · P2 · Add pinned and device memory allocators**
  - **Why:** CUDA transfer throughput and multi-GPU operations require
    appropriate memory kinds.
  - **Done when:** Pinned host, device-local, and peer-accessible allocations
    have explicit APIs, capability checks, cleanup tests, and allocation
    telemetry.

## 3. Tensor engine

- [ ] **IFS-030 · P0 · Define tensor dtype and layout metadata**
  - **Why:** Current tensor representation only stores `float *`, shape, and
    size; it cannot represent views, low precision, strides, or device data.
  - **Done when:** Tensor metadata includes dtype, device, shape, strides,
    storage offset, ownership, and layout; invariants are documented.

- [ ] **IFS-031 · P0 · Implement tensor creation, views, and destruction**
  - **Why:** Tensor code is the base of every model operation and must have
    reliable lifetime behavior.
  - **Done when:** Owned tensors, non-owning views, reshape/transpose views,
    retain/release or equivalent ownership, and safe destruction are
    implemented with tests.

- [ ] **IFS-032 · P0 · Add comprehensive tensor validation**
  - **Why:** Invalid rank, dimensions, strides, or storage can cause
    out-of-bounds access in optimized kernels.
  - **Done when:** Constructors and operation boundaries validate shapes,
    strides, byte extents, dtype, device, and aliasing assumptions; sanitizer
    runs pass across invalid-input and boundary tests.

- [ ] **IFS-033 · P0 · Add tensor unit and property tests**
  - **Why:** The current smoke test only checks a small allocation and cannot
    establish tensor correctness.
  - **Done when:** Tests cover rank limits, zero dimensions, overflow,
    allocation failure, views, copy semantics, destruction, and random shape
    invariants; run under ASan/UBSan where supported.

- [ ] **IFS-034 · P1 · Implement tensor copying and conversion**
  - **Why:** Data ingestion, model loading, mixed precision, and CPU/GPU
    transfers need defined copy/conversion semantics.
  - **Done when:** Copy, cast, and device transfer operations handle overlap,
    non-contiguous views, and errors; CPU reference tests cover numeric
    tolerances.

- [ ] **IFS-035 · P1 · Add tensor serialization**
  - **Why:** Checkpoints and model weights require a consistent tensor
    representation.
  - **Done when:** Serialization is versioned, bounds-checked, endian-aware,
    and has round-trip and corruption tests.

## 4. Kernel and hardware backends

- [ ] **IFS-040 · P0 · Establish portable C reference kernels**
  - **Why:** Optimized assembly and CUDA need a correctness oracle and a
    backend-independent behavior contract.
  - **Done when:** Reference kernels cover copy, elementwise arithmetic,
    reductions, activation, normalization, and matrix multiplication with
    defined shape/dtype rules.

- [ ] **IFS-041 · P0 · Add kernel dispatch and capability detection**
  - **Why:** The current assembly compile definition is global and can select
    symbols without checking actual CPU features or correct implementation
    availability.
  - **Done when:** Dispatch checks backend and CPU ISA at runtime; unsupported
    features fall back safely; users can inspect selected kernels; tests force
    reference and optimized paths.

- [ ] **IFS-042 · P0 · Fix and test x86-64 assembly ABI contracts**
  - **Why:** Low-level kernels must follow platform calling conventions and
    preserve required registers. Existing assembly files are placeholders or
    unchecked initial drafts.
  - **Done when:** Each routine has a documented ABI, alignment/tail
    behavior, supported ISA, and tests against the C reference for empty,
    short, unaligned, and non-multiple input sizes on supported OSes.

- [ ] **IFS-043 · P1 · Add baseline x86-64 SIMD kernels**
  - **Why:** A high-performance CPU backend needs measured SIMD rather than
    placeholder assembly.
  - **Done when:** AVX2 baseline kernels exist for selected bottlenecks,
    dispatch is feature-safe, and benchmarks demonstrate correctness and
    repeatable speedups over C.

- [ ] **IFS-044 · P2 · Add AVX-512 and CPU microarchitecture variants**
  - **Why:** Large CPU deployments benefit from wider instructions, but
    binary compatibility and frequency effects must be measured.
  - **Done when:** AVX-512 variants are optional, guarded by runtime feature
    checks, benchmarked on named processors, and never required to load the
    library.

- [ ] **IFS-045 · P1 · Define CUDA backend interface and error model**
  - **Why:** CUDA is optional but must integrate with runtime, tensors,
    allocators, and status reporting without leaking CUDA-specific types into
    the C ABI.
  - **Done when:** Backend operations cover device discovery, allocation,
    copies, synchronization, error translation, and capability query; CPU
    builds remain independent.

- [ ] **IFS-046 · P1 · Implement CUDA memory and stream management**
  - **Why:** CUDA placeholder currently has no device resources. Async work
    requires explicit stream and lifetime semantics.
  - **Done when:** Device allocations, streams, events, async copies,
    synchronization, and cleanup are implemented with CUDA tests and failure
    handling.

- [ ] **IFS-047 · P1 · Implement foundational CUDA kernels**
  - **Why:** The first GPU path should support basic tensor operations before
    advanced transformer kernels.
  - **Done when:** Copy, elementwise, reductions, matmul, and normalization
    have correctness tests against CPU references and basic performance
    measurements.

- [ ] **IFS-048 · P2 · Add architecture and build support for additional CPUs**
  - **Why:** x86-64 is only one possible ground or onboard deployment target.
  - **Done when:** ARM64/NEON is implemented or explicitly scoped out; build
    selection, ABI, runtime detection, and tests are documented. Do not claim
    AArch64 support solely because an assembly file exists.

## 5. Transformer and model execution

- [ ] **IFS-050 · P0 · Validate transformer configuration**
  - **Why:** Current config records fields without checking relationships such
    as hidden size, attention heads, KV heads, or context length.
  - **Done when:** Model construction rejects incompatible, overflowing, or
    unsupported configurations with precise diagnostics and tests.

- [ ] **IFS-051 · P1 · Implement embedding and positional encoding**
  - **Why:** Embeddings are the input/output foundation of a language model.
  - **Done when:** Token embeddings and selected positional scheme have
    defined weight layout, dtype support, reference tests, and model loading.

- [ ] **IFS-052 · P1 · Implement normalization**
  - **Why:** Transformer blocks depend on normalization for stable behavior.
  - **Done when:** RMSNorm and/or LayerNorm forward paths have CPU reference
    implementation, numeric tests, and selected optimized backend coverage.

- [ ] **IFS-053 · P1 · Implement MLP block**
  - **Why:** The transformer feed-forward block is a major compute component.
  - **Done when:** Supported activation/gating and projection shapes are
    specified and forward results match reference tests.

- [ ] **IFS-054 · P1 · Implement baseline causal self-attention**
  - **Why:** Attention is required for language-model inference and training.
  - **Done when:** Causal masking, shape validation, numerics, supported
    head layouts, and reference tests are implemented; edge cases include
    sequence length one and varying masks.

- [ ] **IFS-055 · P1 · Implement a transformer block and model forward**
  - **Why:** Independent component stubs do not make an executable model.
  - **Done when:** A configured decoder-only model can run token embeddings
    through all blocks and produce logits on CPU; a tiny deterministic model
    has end-to-end golden tests.

- [ ] **IFS-056 · P1 · Load and validate model weights**
  - **Why:** Inference is not useful without loading real compatible weights.
  - **Done when:** Loader validates file and tensor metadata before allocating,
    maps expected names to parameters, handles errors without leaks, and
    supports a documented tiny test fixture.

- [ ] **IFS-057 · P1 · Add token-by-token generation**
  - **Why:** Model forward alone does not provide an inference experience.
  - **Done when:** Greedy generation supports prompt tokens, stop conditions,
    maximum tokens, deterministic output, and a small CLI example.

- [ ] **IFS-058 · P2 · Add KV cache**
  - **Why:** Recomputing previous attention keys/values makes autoregressive
    serving prohibitively expensive.
  - **Done when:** Cache allocation, growth/capacity, sequence isolation,
    reset, paging strategy, and cached-vs-uncached output equivalence are
    tested.

- [ ] **IFS-059 · P2 · Add fused and memory-efficient attention**
  - **Why:** Attention memory traffic limits long-context and large-batch
    throughput.
  - **Done when:** Fused/tiling implementation is numerically checked against
    the reference across supported shapes and benchmarked for memory and
    latency.

- [ ] **IFS-060 · P2 · Add quantized inference formats**
  - **Why:** Space and edge deployments often have constrained memory,
    bandwidth, and compute.
  - **Done when:** At least one documented weight quantization format has
    packing, dequantization/kernel support, accuracy measurement, and explicit
    compatibility checks.

- [ ] **IFS-061 · P3 · Add model adapters and conversion tools**
  - **Why:** Teams need to bring models from external training ecosystems
    without making those ecosystems runtime dependencies.
  - **Done when:** Offline conversion validates architecture and tensors,
    writes the IFS format, records provenance, and includes a conversion
    compatibility matrix.

## 6. Tokenizer and datasets

- [ ] **IFS-070 · P1 · Select tokenizer formats and behavior**
  - **Why:** Token IDs, special tokens, normalization, and byte handling must
    match the model exactly.
  - **Done when:** Supported tokenizer algorithms and file formats are
    decided; behavior for Unicode, invalid input, special tokens, and
    encode/decode is specified.

- [ ] **IFS-071 · P1 · Implement tokenizer loading and encode/decode**
  - **Why:** Current API accepts a path but always returns unsupported.
  - **Done when:** Real vocabulary files can be loaded with bounds checks;
    encode/decode match a known reference fixture and report capacity errors
    without truncation.

- [ ] **IFS-072 · P1 · Add tokenizer interoperability tests**
  - **Why:** A small tokenization discrepancy changes model behavior.
  - **Done when:** Golden tests cover ASCII, multi-byte Unicode, whitespace,
    special tokens, empty strings, and malformed inputs against an agreed
    reference implementation.

- [ ] **IFS-073 · P1 · Define dataset manifest and shard format**
  - **Why:** Large training data cannot be loaded as one in-memory file.
  - **Done when:** Manifest includes shard checksums, tokenization metadata,
    sample boundaries, format version, and optional source provenance.

- [ ] **IFS-074 · P1 · Implement streaming dataset reader**
  - **Why:** Current dataset API stores only batch size and returns
    unsupported for iteration.
  - **Done when:** Reader streams bounded batches, detects truncation and
    corruption, supports deterministic ordering, and closes resources on
    every error path.

- [ ] **IFS-075 · P2 · Add distributed sharding and resumable cursors**
  - **Why:** Data-parallel training requires distinct sample assignment and
    reproducible restart.
  - **Done when:** Rank/worker sharding avoids duplicate samples by default,
    cursor state can be checkpointed, and multi-worker tests verify exact
    coverage.

## 7. Training

- [ ] **IFS-080 · P0 · Decide initial training scope**
  - **Why:** Full LLM pretraining is a substantially larger undertaking than
    inference; gradients, optimizer, data, checkpointing, and distributed
    execution all need a coordinated design.
  - **Done when:** The first milestone explicitly chooses inference-only,
    fine-tuning, or small-model pretraining and records target hardware,
    dataset scale, and success metrics.

- [ ] **IFS-081 · P1 · Implement backward pass/autodiff**
  - **Why:** The current model components only describe forward structure;
    training requires gradients and their accumulation.
  - **Done when:** The chosen graph supports gradients for every included
    operation, checks gradient shapes, and passes finite-difference tests on
    small tensors.

- [ ] **IFS-082 · P1 · Implement loss and optimizer baseline**
  - **Why:** Trainer and optimizer files are placeholders and no training step
    can currently update model weights.
  - **Done when:** Cross-entropy and a selected optimizer (such as AdamW)
    complete a deterministic small training step with tests for gradients,
    parameter updates, and invalid inputs.

- [ ] **IFS-083 · P1 · Add gradient accumulation and clipping**
  - **Why:** Small devices may require micro-batching; unstable gradients can
    prevent useful training.
  - **Done when:** Accumulation matches a full-batch reference within defined
    tolerance; clipping is measurable and tested.

- [ ] **IFS-084 · P1 · Implement checkpoint save and restore**
  - **Why:** Training must survive failures and resume with optimizer and
    data progress intact.
  - **Done when:** Checkpoints atomically capture model, optimizer, RNG,
    scheduler, and data cursor state; corruption and interrupted-save tests
    exist.

- [ ] **IFS-085 · P2 · Add mixed precision**
  - **Why:** Low-precision arithmetic can improve speed and reduce memory,
    but needs scaling and stability controls.
  - **Done when:** Supported dtypes, accumulation behavior, loss scaling,
    overflow handling, and convergence checks are documented and tested.

- [ ] **IFS-086 · P2 · Add learning-rate schedules and training telemetry**
  - **Why:** Useful training requires reproducible schedules and visibility
    into convergence.
  - **Done when:** Schedule state is checkpointed; loss, learning rate,
    gradient norms, throughput, and memory are logged at configurable
    intervals.

## 8. Multi-GPU and multi-node distributed execution

- [ ] **IFS-090 · P0 · Define distributed backend abstraction**
  - **Why:** The current `all_reduce` has no communicator/context argument and
    does not identify a transport. That shape cannot safely support multiple
    independent jobs or groups.
  - **Done when:** Communicator lifecycle, rank identity, collective ordering,
    timeouts, error propagation, and transport capabilities have explicit
    APIs and documentation.

- [ ] **IFS-091 · P1 · Implement single-process multi-GPU discovery**
  - **Why:** Multi-GPU operation begins with correct device enumeration,
    affinity, and peer-access knowledge.
  - **Done when:** Runtime reports devices and capabilities, respects device
    selection, handles missing devices, and tests mock/discovery failure.

- [ ] **IFS-092 · P1 · Implement single-node collective backend**
  - **Why:** Multi-GPU training needs validated collectives before
    multi-node orchestration.
  - **Done when:** All-reduce and broadcast work across local devices,
    correctly handle non-contiguous buffers or reject them explicitly, and
    have timeout/error tests.

- [ ] **IFS-093 · P2 · Add tensor parallel execution**
  - **Why:** Large models may not fit on one accelerator.
  - **Done when:** A documented model partition plan runs a small model across
    multiple GPUs and matches single-device outputs within tolerance.

- [ ] **IFS-094 · P2 · Add pipeline parallel execution**
  - **Why:** Layer partitioning enables model scaling beyond one device.
  - **Done when:** Stage assignment, transfer, microbatch scheduling, failure
    handling, and multi-GPU correctness are tested.

- [ ] **IFS-095 · P2 · Add multi-node transport**
  - **Why:** Multi-node scaling requires network transport, rendezvous, and
    failure detection, not just an all-reduce function.
  - **Done when:** A supported transport is chosen and documented; ranks
    initialize, exchange collectives, time out cleanly, and fail without
    hanging when a peer is unavailable.

- [ ] **IFS-096 · P2 · Add data parallel training**
  - **Why:** Data parallelism is a baseline way to increase training
    throughput across devices/nodes.
  - **Done when:** Gradients synchronize correctly, global batch semantics
    are explicit, optimizer updates stay consistent, and multi-rank tests
    cover uneven final batches.

- [ ] **IFS-097 · P3 · Add elastic recovery and distributed checkpointing**
  - **Why:** Long-running jobs need recovery from process/node failures.
  - **Done when:** Restart semantics, rank membership, checkpoint consistency,
    and loss of a worker are explicitly supported or explicitly out of scope.

## 9. Inference and model serving

- [ ] **IFS-100 · P1 · Specify serving API and ownership**
  - **Why:** Current engine holds a model pointer but does not state ownership,
    concurrency, cancellation, or streaming semantics.
  - **Done when:** API defines model lifetime, request lifecycle, output
    buffers, errors, concurrency, and cancellation behavior.

- [ ] **IFS-101 · P1 · Implement an inference engine request path**
  - **Why:** The engine currently returns unsupported and does not connect
    tokenizer, model, sampler, or runtime.
  - **Done when:** A prompt can be tokenized, evaluated, sampled, decoded, and
    returned for a small local model; errors are surfaced and resources
    cleaned up.

- [ ] **IFS-102 · P1 · Implement sampling and stop conditions**
  - **Why:** Generation needs explicit decoding behavior and bounded execution.
  - **Done when:** Greedy and temperature/top-k or another declared baseline
    are deterministic with fixed seeds; EOS, stop strings, token limits, and
    cancellation are tested.

- [ ] **IFS-103 · P2 · Add continuous batching and scheduling**
  - **Why:** Concurrent requests otherwise waste device capacity or block
    each other unpredictably.
  - **Done when:** Scheduler supports configurable queue limits, fairness,
    prefill/decode phases, cancellation, and latency/throughput measurements.

- [ ] **IFS-104 · P2 · Add protocol server**
  - **Why:** A serving engine needs a stable interface for clients and
    operational integration.
  - **Done when:** One documented protocol exposes health/readiness and
    generation APIs, bounds request size, streams responses when configured,
    and has integration tests.

- [ ] **IFS-105 · P2 · Add API limits and model isolation**
  - **Why:** Serving may process untrusted prompts and concurrent workloads.
  - **Done when:** Request/token limits, deadlines, cancellation, admission
    control, and model/resource isolation are enforced with clear errors.

- [ ] **IFS-106 · P3 · Add edge/offline serving profile**
  - **Why:** Space systems may have intermittent connectivity and fixed
    compute/memory budgets.
  - **Done when:** A deployment profile supports offline model and config
    loading, bounded memory, deterministic operation, and no required network
    services at runtime.

## 10. C++ layer, logging, metrics, and profiling

- [ ] **IFS-110 · P1 · Keep C++ an optional wrapper over the C ABI**
  - **Why:** The C++ layer should add convenience without making the C core
    depend on C++ runtime semantics.
  - **Done when:** C++ components are in separate targets, headers compile
    with supported standard versions, and a C-only build has no C++ link
    dependency.

- [ ] **IFS-111 · P1 · Implement structured logging**
  - **Why:** Current logging discards all messages; operations need useful
    diagnostics without mandatory external dependencies.
  - **Done when:** Levels, sinks, formatting, thread-safety, timestamps, and
    error paths are defined; default behavior is quiet enough for libraries
    and configurable by applications.

- [ ] **IFS-112 · P1 · Add runtime metrics**
  - **Why:** Throughput, memory, queue depth, and device utilization are
    required to diagnose both model and service behavior.
  - **Done when:** Core counters and histograms can be collected without
    mandatory network export; labels avoid unbounded cardinality and sensitive
    prompt content.

- [ ] **IFS-113 · P1 · Implement CPU and CUDA profiling hooks**
  - **Why:** The profiling interface currently discards begin/end events.
  - **Done when:** Named scopes measure CPU and GPU work, async GPU timings
    are associated with the right operation, and tracing can be disabled at
    build or runtime.

- [ ] **IFS-114 · P1 · Add benchmark methodology**
  - **Why:** An empty benchmark executable cannot substantiate the
    high-performance goal.
  - **Done when:** Benchmarks warm up, repeat, report units and environment,
    separate allocation/compute/transfer, and avoid flaky performance gates
    in general CI.

- [ ] **IFS-115 · P2 · Add end-to-end model benchmarks**
  - **Why:** Microbenchmarks alone do not measure real generation behavior.
  - **Done when:** Prefill/decode latency, tokens per second, memory, batch
    size, model, precision, and device are reported reproducibly.

## 11. Space-domain safety, security, and reliability

- [ ] **IFS-120 · P0 · Define operational boundaries and intended use**
  - **Why:** "Space AI" can range from offline analysis to control-adjacent
    workloads. Safety requirements depend on the intended operational
    boundary.
  - **Done when:** Documentation states that model output is not inherently
    flight-certified or safe for direct actuation; intended use, prohibited
    assumptions, human/independent-system oversight, and review owners are
    identified.

- [ ] **IFS-121 · P0 · Separate inference from command execution**
  - **Why:** A language model must not implicitly gain authority to control
    spacecraft or ground systems.
  - **Done when:** Core inference APIs produce data only; any future tool or
    command interface has explicit authorization, validation, audit, and
    independent safety interlocks designed before implementation.

- [ ] **IFS-122 · P0 · Establish secure model and data loading**
  - **Why:** Model files, tokenizers, datasets, and configs may be corrupted
    or supplied by external teams.
  - **Done when:** Parsers are bounds-checked; checksums/signatures and
    provenance policy are defined; malformed input tests cover oversized,
    truncated, and inconsistent files.

- [ ] **IFS-123 · P1 · Add fault containment and watchdog strategy**
  - **Why:** Onboard or remote systems need bounded behavior under hangs,
    memory exhaustion, and hardware errors.
  - **Done when:** Fault classes, timeout behavior, restart boundaries,
    watchdog integration points, and safe fallback behavior are documented
    and exercised in simulation.

- [ ] **IFS-124 · P1 · Add audit and provenance metadata**
  - **Why:** Operators need to know which model, tokenizer, config, and
    runtime produced a result.
  - **Done when:** Responses or logs can record hashes/version identifiers,
    configuration, device/backend, and timing without recording sensitive
    prompt data by default.

- [ ] **IFS-125 · P2 · Define radiation and hardware-fault assumptions**
  - **Why:** Space deployment introduces fault modes not represented by
    terrestrial GPU assumptions.
  - **Done when:** Target hardware, ECC assumptions, memory corruption
    detection, restart behavior, redundancy, and limits of the software are
    documented with system engineering input.

- [ ] **IFS-126 · P3 · Build verification evidence for flight use**
  - **Why:** A repository scaffold or test suite does not establish
    flightworthiness or certification.
  - **Done when:** Mission-specific assurance plan, traceability, requirements,
    hazard analysis, verification artifacts, and approval authorities are
    established before any flight-critical claim.

## 12. Quality engineering and delivery

- [ ] **IFS-130 · P0 · Add CI for CPU-only builds**
  - **Why:** Every change should prove the default project configures and
    builds on a clean worker.
  - **Done when:** CI runs configure, compile, unit tests, and formatting or
    static checks on at least one supported compiler/OS; failures block merge.

- [ ] **IFS-131 · P1 · Add sanitizer and static-analysis jobs**
  - **Why:** C/C++ memory safety bugs can invalidate model results or crash
    long-running services.
  - **Done when:** ASan/UBSan are run where supported, static analysis is
    configured, and findings are triaged with documented suppressions only.

- [ ] **IFS-132 · P1 · Add CUDA CI or documented manual validation**
  - **Why:** Optional CUDA code can silently rot if no GPU path is exercised.
  - **Done when:** GPU CI covers device initialization and backend tests, or
    a reproducible documented hardware validation checklist is maintained.

- [ ] **IFS-133 · P1 · Add test taxonomy and coverage policy**
  - **Why:** The repository currently has two overlapping smoke tests and no
    clear distinction between unit and integration tests.
  - **Done when:** Unit, backend, integration, distributed, and benchmark
    suites are separated; tests use common helpers and coverage reports guide
    risk-based gaps rather than serving as an arbitrary target.

- [ ] **IFS-134 · P1 · Add formatting and documentation checks**
  - **Why:** Consistent C/C++ formatting and verified examples lower review
    cost.
  - **Done when:** Formatting rules are checked in CI; public headers and
    documented build commands compile in a clean checkout.

- [ ] **IFS-135 · P1 · Add release and versioning process**
  - **Why:** Consumers need reproducible versions and upgrade guidance.
  - **Done when:** Version policy, release notes, ABI/API compatibility
    checks, and source/package artifact process are documented.

- [ ] **IFS-136 · P2 · Add performance regression tracking**
  - **Why:** Optimization work can regress latency, throughput, or memory
    without functional tests noticing.
  - **Done when:** Stable benchmark hardware has recorded baselines,
    comparisons include tolerances and environment metadata, and noisy
    measurements do not block unrelated developer builds.

- [ ] **IFS-137 · P2 · Add dependency and license inventory**
  - **Why:** Minimal dependencies reduce operational and supply-chain risk,
    but chosen libraries still need review.
  - **Done when:** Direct and optional dependencies, versions, licenses,
    update owners, and CUDA/NCCL requirements are documented and scanned in
    CI.

- [ ] **IFS-138 · P3 · Publish target deployment guides**
  - **Why:** Ground servers, edge systems, and spacecraft-class hardware have
    different build and operational constraints.
  - **Done when:** Each supported deployment target has a maintained guide
    covering toolchain, hardware, configuration, validation, monitoring, and
    known limitations.

## Suggested milestone gates

Use these as review gates; a milestone is complete only when its acceptance
criteria and tests are met.

1. **Foundation:** IFS-001 through IFS-014, IFS-020 through IFS-023,
   IFS-030 through IFS-033, and IFS-130.
2. **CPU inference prototype:** IFS-040 through IFS-042, IFS-050 through
   IFS-057, IFS-070 through IFS-072, IFS-100 through IFS-102, and
   IFS-111/113/114.
3. **Single-node accelerator:** IFS-045 through IFS-047, IFS-058, IFS-091,
   IFS-092, and IFS-132.
4. **Training prototype:** IFS-073/074, IFS-081 through IFS-086, and the
   applicable portions of IFS-090/096.
5. **Scaled service:** IFS-093 through IFS-105, IFS-112, IFS-115, and
   IFS-136.
6. **Mission deployment readiness:** IFS-120 through IFS-126 and
   IFS-138, with mission-specific engineering approval.

## Backlog maintenance

- Link implementation pull requests/issues to the relevant IFS item.
- Replace an item with a more precise one if requirements change; do not mark
  work complete because a placeholder or API declaration exists.
- Add owners and estimates in the project tracker when work is scheduled.
- Reassess P0/P1 ordering after target hardware, model family, training scope,
  and deployment environment are selected.

## Expanded implementation checklist

The items below decompose the larger roadmap into review-sized engineering
work. They are intentionally still open: no implementation should be inferred
from the presence of a header or stub. A child item may be closed separately,
but its parent capability stays incomplete until the parent acceptance criteria
are met.

### Build, toolchains, and repository hygiene

- [ ] **EXP-001 · P0 · Use target-scoped include directories**
  - **Why:** Global include paths leak project headers into unrelated targets
    and make dependency boundaries unclear.
  - **Done when:** Each library and executable declares only the include paths
    it requires; an unrelated target cannot accidentally compile against
    private headers.

- [ ] **EXP-002 · P0 · Make C-only configuration possible**
  - **Why:** C++ is optional, but the current top-level project enables CXX
    unconditionally.
  - **Done when:** A core-only configuration does not require a C++ compiler;
    enabling C++ adds the wrapper target explicitly and does not change the C
    ABI.

- [ ] **EXP-003 · P0 · Declare assembly sources by platform**
  - **Why:** GNU and Mach-O assembly symbol conventions differ, and the
    current x86 source contains platform conditionals but build support is
    not validated.
  - **Done when:** CMake selects the correct source/flags per OS and
    architecture; unsupported assembler formats fall back to C.

- [ ] **EXP-004 · P0 · Make assembly opt-out complete**
  - **Why:** Disabling assembly must not leave unresolved symbols or a compile
    definition that changes the C fallback behavior.
  - **Done when:** Assembly-off builds compile, link, and pass the same
    correctness tests as assembly-on builds.

- [ ] **EXP-005 · P0 · Add developer build presets**
  - **Why:** Repeatable default, debug, sanitizer, and CUDA builds reduce
    configuration mistakes.
  - **Done when:** Presets cover the supported local workflows, use portable
    generators or clearly document generator requirements, and have been
    tested from a clean build directory.

- [ ] **EXP-006 · P0 · Add clean-checkout build instructions**
  - **Why:** The README should be executable as written on a supported host.
  - **Done when:** Every documented command works in a clean checkout and
    optional requirements are listed next to the commands that need them.

- [ ] **EXP-007 · P1 · Separate public and private headers**
  - **Why:** Internal implementation headers should not accidentally become
    supported API.
  - **Done when:** Public headers are installed under `include/ifs`, private
    headers live under an internal path, and install tests verify only
    intended headers are exported.

- [ ] **EXP-008 · P1 · Add symbol visibility policy**
  - **Why:** Shared-library builds need a deliberate exported symbol surface.
  - **Done when:** Export macros and hidden-by-default visibility work on
    supported platforms; a symbol-list test catches accidental API exposure.

- [ ] **EXP-009 · P1 · Add shared-library build option**
  - **Why:** Some downstream applications require dynamic linking while
    embedded or static deployments may prefer static linking.
  - **Done when:** Static and shared builds both pass tests, and public
    symbols and runtime dependencies are documented.

- [ ] **EXP-010 · P1 · Add cross-compilation toolchain templates**
  - **Why:** Host builds do not prove compatibility with target CPUs or
    embedded environments.
  - **Done when:** A documented generic cross toolchain template builds the
    C-only library without executing target binaries on the host.

- [ ] **EXP-011 · P2 · Add reproducible build metadata**
  - **Why:** Operational deployments need to identify the exact compiler,
    flags, source revision, and enabled backends.
  - **Done when:** Build metadata is queryable at runtime or in an artifact
    manifest without embedding nondeterministic local paths.

- [ ] **EXP-012 · P2 · Validate clean and incremental build behavior**
  - **Why:** Stale generated files can hide missing source dependencies.
  - **Done when:** CI runs both clean and incremental builds and verifies
    changing a public header rebuilds affected targets.

### Core runtime and API details

- [ ] **EXP-020 · P0 · Document opaque-handle ownership**
  - **Why:** Several public interfaces use pointers to opaque objects, but
    current declarations do not say who owns or frees each object.
  - **Done when:** Every create/destroy pair documents ownership transfer,
    nullable arguments, failure-state outputs, and whether borrowed pointers
    remain valid after calls.

- [ ] **EXP-021 · P0 · Define initialization ordering**
  - **Why:** CUDA, logging, allocators, and distributed backends may have
    dependencies on runtime initialization.
  - **Done when:** The required init/shutdown order is documented and invalid
    orderings return explicit statuses rather than relying on global state.

- [ ] **EXP-022 · P0 · Define status-code extensibility**
  - **Why:** Backend-specific errors need to map to a stable public contract.
  - **Done when:** Status values are stable, reserved ranges are documented,
    and backend detail can be queried without leaking implementation headers.

- [ ] **EXP-023 · P0 · Add status-name and status-description helpers**
  - **Why:** Numeric error codes alone are difficult to diagnose in
    applications and logs.
  - **Done when:** Every public status has a stable short name and readable
    description; unknown values are handled safely and tests cover all values.

- [ ] **EXP-024 · P0 · Define allocator callback behavior**
  - **Why:** Custom allocators need to integrate with application memory
    management without undefined fallback behavior.
  - **Done when:** Alignment, zero-byte requests, reallocation, deallocation,
    callback failure, and allocator context lifetime are specified and tested.

- [ ] **EXP-025 · P1 · Add runtime capability query**
  - **Why:** Applications need to select model variants based on CPU, GPU,
    memory, dtype, and backend features.
  - **Done when:** Capability structures have version/size fields for
    forward compatibility and report only capabilities actually available.

- [ ] **EXP-026 · P1 · Add runtime configuration validation API**
  - **Why:** Invalid settings should be diagnosed before device resources or
    model weights are allocated.
  - **Done when:** A validation call reports the first or all configuration
    errors with field paths and does not mutate runtime state.

- [ ] **EXP-027 · P1 · Define callback and logging reentrancy**
  - **Why:** Application callbacks can call back into IFS and deadlock if
    invocation rules are unclear.
  - **Done when:** Callback threading, reentrancy, lifetime, and error
    propagation are documented and tested with a reentrant client.

- [ ] **EXP-028 · P2 · Add runtime cancellation primitive**
  - **Why:** Long inference and training work must be interruptible without
    corrupting shared state.
  - **Done when:** Cancellation can be requested safely, observed at defined
    boundaries, and returns a distinct status while releasing temporary
    resources.

### Tensor and memory implementation details

- [ ] **EXP-030 · P0 · Define scalar dtype enumeration**
  - **Why:** Model parameters and activations need explicit supported numeric
    representations.
  - **Done when:** Dtypes include names, byte widths, alignment requirements,
    and capability rules; unsupported dtypes fail before dispatch.

- [ ] **EXP-031 · P0 · Define tensor shape and stride invariants**
  - **Why:** Kernel correctness depends on consistent interpretation of
    logical and physical dimensions.
  - **Done when:** Contiguous and non-contiguous indexing, scalar tensors,
    empty tensors, rank limits, and overflow behavior are specified with
    examples.

- [ ] **EXP-032 · P0 · Add checked tensor byte-size calculation**
  - **Why:** Element count alone is insufficient once dtype and strides are
    supported.
  - **Done when:** A shared helper checks shape products, byte counts, storage
    offsets, and maximum addressable extent before allocation or access.

- [ ] **EXP-033 · P0 · Define tensor aliasing rules**
  - **Why:** In-place operations and views can overlap in ways optimized
    kernels may not support.
  - **Done when:** Each operation states whether input/output aliasing is
    allowed; disallowed overlap is detected or documented as a precondition.

- [ ] **EXP-034 · P0 · Add tensor error-path tests**
  - **Why:** Happy-path tests do not cover allocator failures or malformed
    metadata.
  - **Done when:** Fault-injected allocation failures and invalid shape,
    stride, device, and dtype inputs leave outputs in a documented safe state.

- [ ] **EXP-035 · P1 · Add tensor contiguity and view helpers**
  - **Why:** Model operators need common shape operations without copying
    large arrays.
  - **Done when:** Contiguous checks, reshape, permute, slice, and view
    operations preserve correct lifetime and extent semantics.

- [ ] **EXP-036 · P1 · Add tensor clone and copy APIs**
  - **Why:** Callers need an explicit way to request independent storage.
  - **Done when:** Clone and copy distinguish metadata-only views from data
    copies and define cross-device behavior.

- [ ] **EXP-037 · P1 · Add tensor debug inspection**
  - **Why:** Diagnosing graph shape errors is difficult without a stable
    metadata printer.
  - **Done when:** Debug formatting reports shape, strides, dtype, device,
    storage state, and optionally bounded values without reading invalid
    pointers.

- [ ] **EXP-038 · P1 · Add tensor memory accounting**
  - **Why:** Model admission and memory planning require bytes per tensor and
    per device.
  - **Done when:** Accounting separates logical size, allocated capacity,
    shared storage, and device-specific bytes without double-counting views.

- [ ] **EXP-039 · P2 · Add tensor operation metadata**
  - **Why:** Planners and profilers need to associate operations with
    allocated tensors and execution devices.
  - **Done when:** Optional debug metadata can track provenance and lifetime
    while remaining disabled or low-overhead in production.

### CPU kernels and assembly

- [ ] **EXP-040 · P0 · Specify kernel reference behavior**
  - **Why:** Optimized variants need exact edge-case semantics to compare
    against.
  - **Done when:** NaN, infinity, signed zero, rounding, overflow, and
    reduction-order behavior are covered for each reference operation.

- [ ] **EXP-041 · P0 · Add kernel test data generators**
  - **Why:** Hand-picked cases miss irregular shapes and numeric edge cases.
  - **Done when:** Seeded generators produce bounded random shapes, strides,
    alignments, and data with reproducible failure cases.

- [ ] **EXP-042 · P0 · Test all reduction tails**
  - **Why:** Vector kernels often fail when element counts are not multiples
    of the SIMD width.
  - **Done when:** Every vector operation is tested for lengths from zero
    through at least twice the vector width plus irregular larger sizes.

- [ ] **EXP-043 · P0 · Add unaligned pointer tests**
  - **Why:** User-provided buffers are not guaranteed to have preferred SIMD
    alignment.
  - **Done when:** Supported kernels correctly handle documented alignment
    cases or reject unsupported ones before accessing memory.

- [ ] **EXP-044 · P1 · Add matrix multiplication reference contract**
  - **Why:** The assembly file is currently a symbol placeholder and there is
    no matrix kernel contract.
  - **Done when:** Matmul documents dimensions, transpose flags, leading
    dimensions, accumulation precision, aliasing, and failure cases.

- [ ] **EXP-045 · P1 · Add blocked CPU matrix multiplication**
  - **Why:** Naive matmul is too slow for projection-heavy transformer
    workloads.
  - **Done when:** A blocked C baseline is correct for arbitrary supported
    dimensions and has benchmark coverage before assembly optimization.

- [ ] **EXP-046 · P1 · Add dispatch tests for unsupported CPU features**
  - **Why:** A binary must not execute instructions unsupported by the
    processor or virtual machine.
  - **Done when:** Tests can override detected capabilities and prove the
    dispatcher selects a safe fallback.

- [ ] **EXP-047 · P1 · Add CPU thread-pool policy**
  - **Why:** Concurrent request serving and intra-op parallelism can
    oversubscribe cores.
  - **Done when:** Thread count, affinity behavior, nested parallelism, and
    shutdown are configurable and benchmarked under concurrent requests.

- [ ] **EXP-048 · P2 · Add kernel autotuning cache**
  - **Why:** Best tile sizes depend on shape and device.
  - **Done when:** Tuning is bounded, deterministic when requested, keyed by
    hardware/backend and shape class, and never required to run inference.

### CUDA and heterogeneous execution

- [ ] **EXP-050 · P0 · Add explicit CUDA package discovery**
  - **Why:** CUDA runtime symbols and headers must be found through a
    supported toolchain configuration rather than assumed.
  - **Done when:** CMake finds the toolkit when enabled, links correct targets,
    validates compiler/runtime compatibility, and reports toolkit versions.

- [ ] **EXP-051 · P0 · Define CUDA architecture policy**
  - **Why:** Hard-coding GPU architecture numbers can prevent builds on
    current or older devices.
  - **Done when:** Supported architectures are configurable, defaults are
    documented, and compiler/toolkit support is validated at configure time.

- [ ] **EXP-052 · P0 · Add CUDA-disabled link test**
  - **Why:** Optional CUDA must not leak unresolved CUDA symbols into the
    portable library.
  - **Done when:** A clean machine with no CUDA toolkit builds and links the
    public C example and tests with CUDA disabled.

- [ ] **EXP-053 · P1 · Define asynchronous tensor lifetime**
  - **Why:** Buffers used by queued GPU work cannot be freed before the work
    completes.
  - **Done when:** Event/fence or stream ownership rules prevent early free,
    and tests cover asynchronous copy/inference completion.

- [ ] **EXP-054 · P1 · Add CUDA error translation**
  - **Why:** Raw CUDA status codes should not leak into public C callers.
  - **Done when:** Runtime errors map to stable IFS statuses and retain
    diagnostic details in logs or query APIs.

- [ ] **EXP-055 · P1 · Add device reset and loss handling**
  - **Why:** GPU failures can invalidate allocations and streams.
  - **Done when:** Device failure marks affected runtime objects unusable,
    returns explicit errors, and does not reuse stale handles.

- [ ] **EXP-056 · P1 · Add GPU memory-pressure tests**
  - **Why:** Inference and training must fail safely when model or cache
    allocations exceed available device memory.
  - **Done when:** Controlled allocation pressure produces actionable errors,
    releases partial allocations, and preserves unrelated runtimes.

- [ ] **EXP-057 · P2 · Add peer-to-peer transfer capability checks**
  - **Why:** Multi-GPU systems vary in topology and peer access.
  - **Done when:** Transfers select direct peer or staged copy based on
    verified capability, with correctness tests for both paths.

- [ ] **EXP-058 · P2 · Add CUDA graph capture evaluation**
  - **Why:** Repeated launch overhead can dominate token-by-token inference.
  - **Done when:** A benchmark determines where graph capture helps; any
    implementation handles dynamic shapes and cache addresses safely.

### Model graph and transformer components

- [ ] **EXP-060 · P0 · Record initial model-family requirements**
  - **Why:** Generic transformer labels do not specify positional encoding,
    attention, normalization, activation, or tied-weight behavior.
  - **Done when:** A first model family and required operators are documented
    without implying broad compatibility.

- [ ] **EXP-061 · P0 · Add operator schema registry**
  - **Why:** Graph validation and serialization need stable operator names,
    versions, attributes, and input/output counts.
  - **Done when:** Each operator has a versioned schema and invalid graph
    construction reports the offending node and constraint.

- [ ] **EXP-062 · P1 · Add graph shape inference**
  - **Why:** Shape errors should be caught before allocation or kernel
    execution.
  - **Done when:** Supported operators infer output shapes and validate
    broadcasting, head dimensions, and symbolic sequence lengths.

- [ ] **EXP-063 · P1 · Add graph execution plan**
  - **Why:** Executing a graph requires ordered operations, temporary storage,
    backend selection, and dependency tracking.
  - **Done when:** A static graph can be validated and executed with reusable
    buffers, and failures identify the node that failed.

- [ ] **EXP-064 · P1 · Add embedding lookup test vectors**
  - **Why:** Vocabulary indexing errors can silently produce plausible but
    incorrect model output.
  - **Done when:** Tests cover first/last IDs, invalid IDs, padding, tied
    weights, and supported dtype behavior.

- [ ] **EXP-065 · P1 · Add attention mask contract**
  - **Why:** Causal, padding, and request-specific masks affect information
    flow and output correctness.
  - **Done when:** Mask representation, broadcast rules, polarity, and
    all-masked row behavior are defined and tested.

- [ ] **EXP-066 · P1 · Add grouped-query attention validation**
  - **Why:** KV head counts may differ from query head counts in targeted
    model architectures.
  - **Done when:** Valid divisibility constraints and layouts are documented
    and tested on reference tensors.

- [ ] **EXP-067 · P1 · Add model parameter registry**
  - **Why:** Checkpoint loading, optimizer state, tied weights, and summaries
    need canonical parameter identity.
  - **Done when:** Parameters have stable names, shapes, trainability,
    ownership, and alias relationships.

- [ ] **EXP-068 · P1 · Add model summary and memory estimate**
  - **Why:** Operators need to estimate whether a model fits before loading
    weights or launching requests.
  - **Done when:** Summary reports parameter count and estimated weight,
    activation, and cache memory by dtype and device.

- [ ] **EXP-069 · P2 · Add graph optimization passes**
  - **Why:** Fusion and constant folding reduce runtime overhead and memory.
  - **Done when:** Each pass has equivalence tests, can be disabled for
    debugging, and records the graph version or transformation trace.

- [ ] **EXP-070 · P2 · Add model output comparison utility**
  - **Why:** Backend parity and model conversion need numerical comparison
    beyond a pass/fail unit test.
  - **Done when:** Tool reports max/mean absolute and relative error, top-token
    agreement, and context for mismatches without exposing prompts by default.

### Tokenizer and data pipeline

- [ ] **EXP-080 · P0 · Define tokenizer API buffer semantics**
  - **Why:** The current API accepts a token buffer and capacity but does not
    state whether partial output is allowed.
  - **Done when:** Required-size reporting, insufficient-capacity behavior,
    empty input, and error output state are specified and tested.

- [ ] **EXP-081 · P1 · Add tokenizer decode API**
  - **Why:** Serving needs to convert generated token IDs back to text.
  - **Done when:** Decode handles invalid IDs, special tokens, incomplete
    byte sequences, and caller buffer sizing.

- [ ] **EXP-082 · P1 · Add tokenizer streaming interface**
  - **Why:** Large input and streaming request bodies should not require a
    single oversized temporary allocation.
  - **Done when:** Incremental encode/decode preserves tokenization behavior
    across arbitrary chunk boundaries.

- [ ] **EXP-083 · P1 · Add tokenizer file fuzzing**
  - **Why:** Vocabulary files are external inputs with complex metadata.
  - **Done when:** Fuzz targets exercise parsers under sanitizers, cap memory
    and CPU use, and have a seed corpus of valid and malformed files.

- [ ] **EXP-084 · P1 · Add dataset checksums and manifest validation**
  - **Why:** Silent data corruption can invalidate training results.
  - **Done when:** Manifest version, shard size, checksum, record count, and
    tokenizer identity are verified before a shard is accepted.

- [ ] **EXP-085 · P1 · Define data ordering and randomization**
  - **Why:** Training reproducibility and distributed sharding depend on
    stable sample order and seed rules.
  - **Done when:** Shuffle algorithm, seed scope, epoch semantics, and worker
    partitioning are documented and checkpointable.

- [ ] **EXP-086 · P1 · Add dataset backpressure**
  - **Why:** Prefetching can otherwise consume unbounded host/GPU memory.
  - **Done when:** Prefetch depth and byte budget are bounded, producer
    blocking/cancellation are safe, and metrics expose queue pressure.

- [ ] **EXP-087 · P2 · Add asynchronous data prefetch**
  - **Why:** Data preparation and transfer can overlap model computation.
  - **Done when:** Prefetch is optional, preserves deterministic ordering when
    configured, and has shutdown and failure-propagation tests.

- [ ] **EXP-088 · P2 · Add dataset inspection tool**
  - **Why:** Operators need to inspect manifests and data quality without
    starting training.
  - **Done when:** CLI reports shard integrity, token counts, length
    statistics, and format compatibility without dumping sensitive content.

### Training and checkpointing

- [ ] **EXP-090 · P0 · Define gradient ownership and accumulation**
  - **Why:** Parameter gradients may be shared across graph nodes and ranks.
  - **Done when:** Zeroing, accumulation, synchronization, optimizer
    consumption, and lifetime rules are explicit and tested.

- [ ] **EXP-091 · P1 · Add training-step state machine**
  - **Why:** A training iteration has ordered phases and must not partially
    update parameters after an earlier failure.
  - **Done when:** Forward, loss, backward, synchronization, optimizer, and
    metrics phases have explicit status transitions and failure cleanup.

- [ ] **EXP-092 · P1 · Add finite-value checks**
  - **Why:** NaN/Inf loss or gradients can poison all future updates.
  - **Done when:** Optional checks identify the failing tensor/step and
    support configured skip/abort behavior without silently continuing.

- [ ] **EXP-093 · P1 · Define optimizer parameter groups**
  - **Why:** Different parameter classes may need different learning rates or
    weight decay.
  - **Done when:** Parameter grouping is deterministic, validated, checkpointed,
    and has tests for omitted or duplicated parameters.

- [ ] **EXP-094 · P1 · Add optimizer checkpoint compatibility**
  - **Why:** Resuming with different optimizer settings can corrupt state.
  - **Done when:** Checkpoint records optimizer type/version and relevant
    hyperparameters; restore rejects incompatible state clearly.

- [ ] **EXP-095 · P1 · Add training run metadata**
  - **Why:** Results need traceability to source revision, data, config, and
    hardware.
  - **Done when:** Metadata records non-sensitive run configuration and
    artifact hashes; secrets and raw data are excluded by default.

- [ ] **EXP-096 · P1 · Add checkpoint atomicity tests**
  - **Why:** A crash during save must not replace the only valid checkpoint
    with a partial file.
  - **Done when:** Save uses a documented atomic protocol where supported and
    fault-injection tests prove previous checkpoints remain recoverable.

- [ ] **EXP-097 · P2 · Add checkpoint sharding**
  - **Why:** Large model and optimizer states may exceed practical single-file
    limits.
  - **Done when:** Shards have a manifest, checksums, rank ownership,
    resumable writes, and tested restore across supported parallel layouts.

- [ ] **EXP-098 · P2 · Add training throughput and scaling reports**
  - **Why:** Distributed training needs evidence that extra devices increase
    useful work.
  - **Done when:** Reports include tokens/sec, samples/sec, scaling
    efficiency, communication time, memory, and hardware topology.

### Distributed execution

- [ ] **EXP-100 · P0 · Define communicator lifecycle and groups**
  - **Why:** A process can participate in multiple model, data, or pipeline
    groups; a global collective function is insufficient.
  - **Done when:** Communicator creation, membership, ordering, destruction,
    and concurrent-group behavior are specified in the public or internal
    API.

- [ ] **EXP-101 · P0 · Define rank and local-device mapping**
  - **Why:** Global rank and local GPU assignment differ across launchers and
    node topologies.
  - **Done when:** Mapping is configurable, validated, logged, and tested
    with multiple local devices and non-uniform node layouts.

- [ ] **EXP-102 · P1 · Add rendezvous configuration**
  - **Why:** Processes need a consistent way to discover peers before
    collectives can begin.
  - **Done when:** Endpoint, timeout, credentials, retry, and cleanup rules
    are explicit and independent of a single launcher.

- [ ] **EXP-103 · P1 · Add collective shape validation**
  - **Why:** Rank disagreement on element count or dtype can hang or corrupt
    collective results.
  - **Done when:** Collective metadata is agreed before data movement or
    failures terminate with actionable diagnostics and bounded timeout.

- [ ] **EXP-104 · P1 · Add collective correctness tests**
  - **Why:** A collective returning success does not prove correct arithmetic.
  - **Done when:** Tests cover all-reduce, broadcast, rank-specific inputs,
    varied sizes, uneven buffers, and backend error paths.

- [ ] **EXP-105 · P1 · Add distributed shutdown and abort**
  - **Why:** A failed rank must not leave peers blocked forever.
  - **Done when:** Shutdown and abort are idempotent, can interrupt pending
    operations within configured bounds, and release local resources.

- [ ] **EXP-106 · P2 · Add topology-aware collective selection**
  - **Why:** Ring/tree algorithms and links vary in efficiency across
    topologies.
  - **Done when:** Selection uses measured or declared topology, remains
    overrideable, and has comparative benchmark evidence.

- [ ] **EXP-107 · P2 · Add distributed fault injection**
  - **Why:** Network and process failures are difficult to reproduce by hand.
  - **Done when:** Tests can kill or delay a rank, drop communication, and
    validate documented timeout/recovery behavior.

- [ ] **EXP-108 · P2 · Add distributed job diagnostics**
  - **Why:** Hangs require identifying rank, phase, collective, and last
    progress.
  - **Done when:** Debug diagnostics report rank-local phase and peer state
    with bounded output and without leaking payload contents.

### Serving and runtime operations

- [ ] **EXP-110 · P0 · Define generation request structure**
  - **Why:** A raw prompt string cannot express tokenized input, sampling,
    deadline, cancellation, or model selection consistently.
  - **Done when:** Request and response fields, defaults, validation, version,
    and backward compatibility are documented.

- [ ] **EXP-111 · P1 · Separate prefill and decode paths**
  - **Why:** Their shapes, batching behavior, and bottlenecks differ.
  - **Done when:** Profiling and scheduling distinguish prompt prefill from
    token decode and preserve sequence state between phases.

- [ ] **EXP-112 · P1 · Define KV-cache eviction and capacity behavior**
  - **Why:** A bounded serving system needs predictable handling when active
    sequences exhaust cache memory.
  - **Done when:** Capacity limits, admission decisions, eviction policy,
    cancellation cleanup, and metrics are documented and tested.

- [ ] **EXP-113 · P1 · Add server health and readiness**
  - **Why:** Process liveness alone does not indicate that a model is loaded
    and able to serve requests.
  - **Done when:** Health and readiness distinguish initialization, degraded
    backend, model availability, and shutdown state.

- [ ] **EXP-114 · P1 · Add serving request deadlines**
  - **Why:** Slow requests can consume compute indefinitely and block
    important work.
  - **Done when:** Deadline propagation reaches queueing, tokenization,
    backend execution, and streaming; timed-out work is cleaned up safely.

- [ ] **EXP-115 · P1 · Add graceful shutdown**
  - **Why:** Deployment restarts must not abandon resources or leave requests
    in ambiguous states.
  - **Done when:** Shutdown stops admission, drains or cancels pending work
    according to policy, and releases model/runtime resources within a bound.

- [ ] **EXP-116 · P2 · Add request batching tests**
  - **Why:** Combining variable-length sequences risks cross-request
    contamination.
  - **Done when:** Tests prove isolation of tokens, cache state, sampling
    parameters, cancellation, and errors across batched requests.

- [ ] **EXP-117 · P2 · Add resource-aware admission control**
  - **Why:** Queue length alone does not predict whether a request fits in
    available memory.
  - **Done when:** Admission estimates sequence/cache/resource demand, has
    configurable limits, and reports rejection causes.

- [ ] **EXP-118 · P2 · Add server integration contract tests**
  - **Why:** Protocol behavior can break independently from the inference
    engine.
  - **Done when:** Tests cover normal responses, malformed requests, timeouts,
    cancellation, streaming, overload, readiness, and shutdown.

### Logging, profiling, and benchmarks

- [ ] **EXP-120 · P0 · Define logging data policy**
  - **Why:** Prompts, mission data, and model outputs may be sensitive.
  - **Done when:** Default logs exclude payload content, redaction behavior
    is configurable, and privacy expectations are documented for sinks.

- [ ] **EXP-121 · P1 · Add structured log fields**
  - **Why:** Text-only log messages are difficult to correlate across ranks
    and requests.
  - **Done when:** Logs can include timestamp, severity, subsystem, rank,
    request/run ID, and status in a stable format.

- [ ] **EXP-122 · P1 · Add log sink lifecycle**
  - **Why:** Applications need to configure sinks without global ownership
    ambiguity.
  - **Done when:** Sink registration, callback ownership, thread safety,
    flush, failure behavior, and teardown are tested.

- [ ] **EXP-123 · P1 · Define profiler overhead budget**
  - **Why:** Profiling can perturb latency-sensitive workloads.
  - **Done when:** Disabled and enabled overhead is benchmarked and documented;
    sampling or scoped capture can limit cost.

- [ ] **EXP-124 · P1 · Add trace correlation IDs**
  - **Why:** A request crosses tokenization, model, allocator, and backend
    components.
  - **Done when:** Correlation context can flow through synchronous and
    asynchronous work without global cross-request leakage.

- [ ] **EXP-125 · P1 · Add benchmark correctness preflight**
  - **Why:** Fast incorrect kernels should not appear as performance wins.
  - **Done when:** Benchmarks verify outputs against a reference before
    reporting timing and clearly mark skipped or failed cases.

- [ ] **EXP-126 · P1 · Record benchmark environment**
  - **Why:** Performance numbers are not comparable without compiler,
    hardware, precision, and configuration information.
  - **Done when:** Reports include build revision, compiler, CPU/GPU model,
    thread count, backend, tensor shapes, warmup, and repetition counts.

- [ ] **EXP-127 · P2 · Add profiling export format**
  - **Why:** External visualization tools improve investigation of CPU/GPU
    traces.
  - **Done when:** A documented trace export is validated with a viewer and
    handles asynchronous device events correctly.

### Security, deployment, and long-term maintenance

- [ ] **EXP-130 · P0 · Establish input size limits**
  - **Why:** Parsers and public APIs must not accept unbounded dimensions,
    prompts, metadata, or serialized structures.
  - **Done when:** Configurable upper bounds exist for ranks, dimensions,
    files, metadata, request bytes, tokens, and nesting where relevant.

- [ ] **EXP-131 · P0 · Add malformed-input test corpus**
  - **Why:** File-format and API validation need stable regression cases.
  - **Done when:** Corpus includes truncated, oversized, inconsistent,
    checksum-failing, and unsupported-version examples; tests assert explicit
    errors and no leaks.

- [ ] **EXP-132 · P1 · Add secret handling guidance**
  - **Why:** Distributed credentials and model registry access may introduce
    secrets even if the core has no network dependency.
  - **Done when:** Documentation forbids secrets in config files/logs and
    defines supported secure injection mechanisms for deployment tooling.

- [ ] **EXP-133 · P1 · Add provenance for model artifacts**
  - **Why:** Operators need to distinguish verified artifacts from unknown
    files.
  - **Done when:** Model metadata can record origin, digest, converter
    version, and verification state; policy for signature verification is
    documented.

- [ ] **EXP-134 · P1 · Define backend failure fallback policy**
  - **Why:** Falling back from GPU to CPU may change latency, precision, or
    determinism and should not happen silently.
  - **Done when:** Fallbacks are explicit, configurable, observable, and
    reject operation when policy forbids the selected fallback.

- [ ] **EXP-135 · P1 · Add resource cleanup audit**
  - **Why:** Error handling spans many C resources and external runtimes.
  - **Done when:** Review covers every create/acquire path and confirms
    matching cleanup on success, failure, cancellation, and shutdown.

- [ ] **EXP-136 · P2 · Add long-duration soak tests**
  - **Why:** Memory growth and stale state may not appear in short tests.
  - **Done when:** Repeated inference and concurrent requests run for a
    documented duration while memory, handles, and error rates remain bounded.

- [ ] **EXP-137 · P2 · Add operator runbooks**
  - **Why:** Deployment teams need actionable steps for model load failures,
    device loss, and overload.
  - **Done when:** Runbooks describe symptoms, diagnostics, recovery, and
    escalation without requiring source-code knowledge.

- [ ] **EXP-138 · P3 · Maintain target lifecycle policy**
  - **Why:** Hardware and toolchains age, and unsupported targets need a clear
    lifecycle.
  - **Done when:** Each target has an owner, supported period, update cadence,
    and end-of-support process.

## Definition of done for an implementation item

Unless a task states otherwise, treat an item as complete only when all
applicable conditions below are met:

- The behavior is implemented, not just declared or represented by a TODO
  comment.
- Public inputs and outputs, ownership, errors, and concurrency semantics are
  documented.
- Tests cover normal behavior, boundary conditions, invalid inputs, and
  cleanup paths.
- Optimized code has a reference comparison; hardware-specific code has a
  safe dispatch/fallback path.
- Build options behave as documented with the feature both enabled and
  disabled.
- Diagnostics identify failures without silently changing outputs or
  reporting success.
- Relevant README/API/architecture documentation is updated.
- Review confirms the change does not claim unsupported space or flight
  qualification.
