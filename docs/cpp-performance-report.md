# MatchCore — C++ Performance Engineering Report

## 1. Executive Summary

MatchCore is a single-threaded limit order matching
engine implemented in Python and C++20.

The project investigates performance optimisation,
memory allocation, data structure design, tail latency,
and deterministic correctness in financial systems.

On a synthetic workload of one million mixed events,
the C++ implementation achieved approximately
6.41 million events per second in median throughput,
with a median p99 latency of 460 nanoseconds.

## 2. Experimental Environment

- Hardware: Apple MacBook Air M3
- Architecture: ARM64
- Memory: 16 GB
- Language: C++20 and Python 3.14
- Build system: CMake
- Build configuration: Release
- Execution model: Single-threaded
- Dataset seed: 42

## 3. Engineering Objectives

- Preserve price-time priority.
- Support partial fills and order cancellation.
- Reduce dynamic memory allocation overhead.
- Improve throughput and tail latency.
- Preserve deterministic matching behaviour.
- Validate memory safety through sanitizers.

## 4. Optimisation Experiments

### 4.1 Memory Layout

Alignment-aware field ordering reduced the Order
structure from 32 bytes to 24 bytes.

This represents a 25% reduction in structure size.

### 4.2 Allocation Reservation

Container reservation was evaluated to reduce
reallocation and hash table growth overhead.

Trade vector reservation produced a modest throughput
improvement in controlled A/B experiments.

### 4.3 Memory Pool

A polymorphic memory resource experiment evaluated
pool-based allocation for order book containers.

Although median throughput improved within the
experiment, tail latency and peak memory usage
did not improve consistently.

The memory pool was retained as an experimental
branch rather than incorporated into the final design.

### 4.4 Index-Based Order Storage

The original linked-list order storage was replaced
with vector-backed nodes connected through integer
indices.

A free list allows released node slots to be reused.

This design reduces dependence on individual
order-node allocations while preserving FIFO
ordering and cancellation functionality.

The performance benefit varied between measurement
sessions. Cache locality was a design motivation,
not a directly measured hardware-counter result.

### 4.5 Node Reservation

Preallocating node capacity was evaluated as an
optional optimisation.

Peak process RSS decreased by approximately 4.7%
in separate memory measurements.

Throughput and extreme tail latency showed
considerable variation between runs.

Reservation remains optional rather than being
treated as an unconditional performance improvement.

## 5. Mixed Workload

The benchmark contains one million deterministic
events generated using random seed 42.

| Metric | Count |
|---|---:|
| Total events | 1,000,000 |
| New orders | 699,469 |
| Cancellation attempts | 300,531 |
| Successful cancellations | 44,988 |
| Failed cancellations | 255,543 |
| Executed trades | 543,335 |
| Remaining orders | 105,438 |

The cancellation success rate is approximately 15%.

Cancellation targets include previously submitted
orders that may already have been filled or cancelled.

## 6. Final Performance Results

Python and C++ replayed the same CSV dataset.

Each implementation was measured six times using
alternating execution order.

| Metric | Python | C++ |
|---|---:|---:|
| Median throughput | 502,121 events/s | 6,407,888 events/s |
| Median p50 | 0.94 us | 0.08 us |
| Median p95 | 4.93 us | 0.27 us |
| Median p99 | 7.205 us | 0.46 us |
| Median p99.9 | 11.165 us | 1.875 us |
| Median p99.99 | 236.54 us | 3.02 us |
| Peak process RSS | 425.72 MiB | 117.80 MiB |

Key findings:

- 12.76x higher median throughput.
- Approximately 93.6% lower median p99 latency.
- Approximately 72.3% lower measured peak process RSS.

RSS measurements were collected separately,
with one measurement per implementation.

Latency statistics are medians of per-run
percentiles, not pooled event-level percentiles.

### Individual Throughput Measurements

| Run | Python events/s | C++ events/s |
|---|---:|---:|
| 1 | 212,026 | 5,252,510 |
| 2 | 491,608 | 7,017,558 |
| 3 | 518,373 | 5,068,432 |
| 4 | 462,048 | 5,948,632 |
| 5 | 520,780 | 6,925,196 |
| 6 | 512,634 | 6,867,143 |

All six runs are included, including slower runs.

### Peak Observed Throughput

A separate new-order-only benchmark achieved
10,209,790 orders per second with p99 latency
of 210 nanoseconds.

This was a single observed result and should not
be interpreted as sustained throughput.

## 7. Correctness Verification

Both implementations produced identical SHA-256
fingerprints for:

- Trade history
- Final order book
- Cancellation outcomes

The project also includes unit tests, FIFO
regression tests, AddressSanitizer and
UndefinedBehaviorSanitizer validation.

## 8. Benchmark Methodology

The measured processing interval includes event
dispatch, matching, cancellation and timing overhead.

The following operations are excluded:

- Dataset generation
- CSV input parsing
- Latency sorting
- Output serialization
- SHA-256 computation

Memory measurements represent peak process RSS,
including input data and benchmark infrastructure.

## 9. Limitations

MatchCore is a research and engineering portfolio
project, not a production exchange.

The benchmark does not include:

- Network latency
- Exchange connectivity
- Persistent storage
- Concurrent order processing
- Production risk management
- Real market data distributions

Operating system scheduling and runtime behaviour
can affect latency measurements.

The experiments do not establish the precise
cause of extreme latency outliers.

Python and C++ use different runtime and timing
infrastructure. Results therefore compare complete
implementations rather than isolated algorithms.

## 10. Reproduction

From the repository root:

    cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release
    cmake --build cpp/build
    ctest --test-dir cpp/build --output-on-failure

    python generate_mixed_events.py

    python benchmark_mixed_shared.py
    ./cpp/build/benchmark_mixed_cpp

    python verify_mixed_replay.py

## 11. Conclusion

The project demonstrates that performance engineering
requires more than maximising throughput.

Data structure selection, memory management,
correctness, reproducibility and the analysis of
performance trade-offs are equally important.

MatchCore provides a reproducible environment for
investigating these engineering decisions.
