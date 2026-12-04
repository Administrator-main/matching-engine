# MatchCore Performance Report

## Environment

- Hardware: Apple MacBook Air M3
- Memory: 16 GB
- Runtime: Python 3.14.10
- Random seed: 42
- Measurement runs: 3 per configuration
- Reported values: Median across runs

## Problem

The original order book implementation sorted the entire list after each order insertion.

Profiling identified repeated sorting as the primary performance bottleneck, accounting for approximately 94% of the profiled order submission time, based on an approximate comparison of cumulative timings.

## Optimisation

Replaced repeated full-list sorting with binary search insertion using Python's `bisect_right`.

This reduces the insertion-position search complexity to O(log n), while list insertion remains O(n).

Using `bisect_right` preserves FIFO ordering for orders at the same price.

## Benchmark Results

### 10,000 Orders

| Metric | Baseline | Optimised |
|---|---:|---:|
| Throughput (orders/sec) | 86,738.73 | 715,557.11 |
| Mean latency (μs) | 11.44 | 1.32 |
| p50 latency (μs) | 6.79 | 1.04 |
| p95 latency (μs) | 30.42 | 2.62 |
| p99 latency (μs) | 33.42 | 3.62 |
| Executed trades | 7,610 | 7,610 |

## Achievements

- 8.25x throughput improvement
- 89.17% reduction in p99 latency
- All nine existing unit tests passed
- Identical trade counts for the benchmark workload

## Limitations

- Synthetic order flow
- Single-threaded execution
- Three measurement runs per configuration
- No dedicated warm-up phase
- Timing instrumentation overhead included
- O(n) list insertion, removal and cancellation
- Matching trade counts do not guarantee identical execution sequences

## Future Work

- Benchmark larger workloads
- Add deterministic execution-equivalence tests
- Implement a heap-based order book
- Optimise order cancellation
- Investigate memory usage
- Implement a C++ version