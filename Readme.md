# MatchCore

A high-performance order matching engine implemented in Python
and C++20, developed as an independent systems engineering
project focusing on low-latency execution, algorithm design,
memory efficiency and performance optimisation.

## Key Features

- Price-time priority matching
- Limit order book
- Full and partial order execution
- Order cancellation
- FIFO execution within price levels
- Trade history
- Heap-based and price-level order books
- Index-based order storage
- Free-list memory reuse
- Deterministic execution verification
- Synthetic workload benchmarking
- Automated regression testing
- GitHub Actions CI

## Architecture

```mermaid
flowchart TD
    A[Incoming Orders] --> B[Matching Engine]
    B --> C[Buy Order Book]
    B --> D[Sell Order Book]
    C --> E[Price-Time Priority]
    D --> E
    E --> F[Trade Execution]
    F --> G[Trade History]
```

## Performance

Development benchmarks were conducted locally on
an ARM64 MacBook Air using synthetic order workloads.

| Metric | Observed result |
| --- | ---: |
| Orders processed | 1,000,000 |
| Trades generated | 776,812 |
| C++ throughput, selected run | 6.70 million orders/sec |
| C++ p50 latency, selected run | 0.08 us |
| C++ p99 latency, selected run | 0.33 us |
| Optimised C++ Order struct | 24 bytes |
| Order struct memory reduction | 25% |

Performance results vary across workloads and runs.
These measurements represent in-process matching
performance, not end-to-end exchange latency.

## Performance Engineering

The project evolved through multiple optimisation stages:

1. Basic Python matching engine.
2. Binary search insertion.
3. Heap-based order book.
4. Price-level FIFO queues.
5. Best-order caching.
6. Slotted Python dataclasses.
7. C++20 implementation.
8. Memory layout optimisation.
9. Index-based storage and free-list reuse.

Profiling and repeated benchmarking were used to identify
bottlenecks and evaluate engineering trade-offs.

## Correctness

Python and C++ implementations were validated against
a shared deterministic workload of one million orders.

Matching trade history and final order book hashes
confirmed equivalent outputs for the tested workload.

Regression tests cover price priority, time priority,
partial fills, cancellation and storage reuse.

## Build and Run

Requirements:

- C++20-compatible compiler
- CMake
- Python 3

### Python

```bash
python3 main.py
python3 -m unittest discover -v
python3 benchmark.py
```

### C++

```bash
cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release
cmake --build cpp/build
ctest --test-dir cpp/build --output-on-failure
```

## Testing and Reliability

- Automated unit and regression tests
- AddressSanitizer and UndefinedBehaviorSanitizer
- Deterministic cross-language verification
- Mixed order and cancellation workloads
- GitHub Actions CI

## Limitations

MatchCore is an independent educational project,
not a production trading exchange.

The engine does not represent full exchange infrastructure,
networking, regulatory controls or production risk management.

## Release

v1.0.0

## Author

Shuhei Mikami

Independent systems engineering project exploring
low-latency systems, financial exchange internals
and performance engineering.
