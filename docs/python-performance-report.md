# MatchCore: Python Performance Engineering Report

## 1. Overview

MatchCore is a single-threaded limit order matching engine designed to explore order book data structures, price-time priority, deterministic execution, and performance optimisation.

The project follows a measurement-driven engineering approach: establish a baseline, identify bottlenecks, implement targeted optimisations, and validate correctness.

## 2. Benchmark Environment

- Hardware: Apple MacBook Air M3, 16 GB RAM
- Language: Python 3.14.10
- Random seed: 42
- Price representation: Integer values
- Timing: `time.perf_counter_ns()`
- Profiling: `cProfile`
- Memory measurement: macOS maximum resident set size (RSS)

Throughput and latency comparisons use the median of three runs unless otherwise stated.

## 3. Architecture Evolution

### List and Full Sorting

The initial implementation sorted the order book after each insertion. Profiling identified repeated sorting as the primary bottleneck.

### Binary Search Insertion

Binary search replaced repeated full sorting, improving throughput by 8.25x on the 10,000-order workload.

However, list insertion still required shifting elements.

### Heap-Based Order Book

Priority queues and hash-based order lookup improved scalability and enabled lazy cancellation.

### Price-Level Order Book

Orders were grouped by price using FIFO queues implemented with `OrderedDict`.

This reduced heap operations but introduced additional overhead when retrieving the best order.

### Best Order Cache

Profiling identified best-order retrieval as a significant hot path.

Caching the best bid and ask reduced internal best-order retrieval calls by 58.67%, improving throughput by 10.01% compared with the uncached price-level implementation.

### Slotted Dataclasses

Adding `slots=True` to the Order and Trade dataclasses reduced per-instance attribute storage overhead.

On the one-million-order matching workload, observed peak process RSS decreased by approximately 18.85%.

## 4. Matching Performance

Workload: 1,000,000 submitted orders.

| Implementation | Orders/sec | p99 latency |
|---|---:|---:|
| Heap | 396,897 | 7.92 us |
| Price Level | 381,822 | 7.33 us |
| Best Order Cache | 420,057 | 6.58 us |
| Slotted Dataclasses | 441,037 | 6.46 us |

The final implementation achieved an 11.12% throughput improvement and an 18.43% reduction in p99 latency relative to the heap-based implementation.

## 5. Mixed Workload Performance

Workload: 1,000,000 events.

- New orders: 699,469
- Cancellation attempts: 300,531
- Successful cancellations: 44,988
- Failed cancellations: 255,543
- Executed trades: 543,335
- Remaining orders: 105,438

| Metric | Heap | Final implementation |
|---|---:|---:|
| Throughput (events/sec) | 529,716 | 575,775 |
| p50 latency (us) | 1.00 | 0.79 |
| p95 latency (us) | 4.96 | 4.46 |
| p99 latency (us) | 7.25 | 6.29 |
| Peak RSS (MiB) | 401.50 | 339.17 |

The final implementation improved mixed-workload throughput by approximately 8.70%, reduced p99 latency by 13.24%, and reduced observed peak RSS by 15.52%.

## 6. Cancellation Trade-offs

A separate benchmark submitted one million buy orders and cancelled 300,000 randomly selected orders.

The heap-based implementation achieved approximately 1.04 million cancellations per second, while the cached price-level implementation achieved approximately 508,000 cancellations per second.

Lazy cancellation provided faster immediate cancellation but deferred heap maintenance.

Direct cancellation performed additional work immediately and removed cancelled orders from their price-level queues.

This experiment demonstrates that identical asymptotic complexity does not necessarily imply identical practical performance.

## 7. Correctness and Determinism

The project includes 21 passing unit tests covering matching, partial fills, price-time priority, cancellation, duplicate order IDs, and cache invalidation.

Differential testing uses SHA-256 fingerprints to compare:

- Ordered trade histories
- Final order book states
- Cancellation outcomes

The tested implementations produced identical fingerprints for the corresponding deterministic workloads.

## 8. Reproduction

Run the automated tests:

```bash
python -m unittest discover -v
```

Run the matching benchmark:

```bash
python benchmark.py
```

Run cancellation and mixed-workload benchmarks:

```bash
python benchmark_cancellation.py
python benchmark_mixed.py
```

Run deterministic verification:

```bash
python verify_engine.py
```

## 9. Limitations

- Benchmarks use synthetic workloads and a fixed random seed.
- Three timing runs provide limited statistical confidence.
- Memory comparisons are based on individual peak RSS measurements.
- RSS includes benchmark data, trade history, and other process allocations.
- Mixed-workload latency combines new orders and cancellation requests.
- Most cancellation attempts in the mixed workload are unsuccessful.
- The engine does not model network latency, persistence, or exchange connectivity.
- Matching fingerprints provide evidence of equivalent execution for the tested workloads, not a formal proof of correctness.

## 10. Future Work

The next development phase will implement a C++ matching engine and compare it against the Python implementation using equivalent event streams and correctness checks.

Future experiments will investigate memory layout, allocation strategies, cache locality, and latency distribution.

The objective is to understand the relationship between algorithmic design, data representation, runtime overhead, and low-latency system performance.