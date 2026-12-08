# MatchCore — System Architecture

## 1. Overview

MatchCore is a single-threaded, in-memory limit
order matching engine implemented in C++20 and Python.

The system implements price-time priority,
partial fills, order cancellation and deterministic
event replay.

The Python implementation serves as a reference
for correctness verification and performance comparison.

## 2. High-Level Architecture

```mermaid
flowchart TD
    A[Input Events] --> B[Matching Engine]
    B --> C[Order Validation]
    C --> D[Matching Logic]
    D <--> E[Order Book]
    D --> F[Trade History]
    E --> G[Bid Price Levels]
    E --> H[Ask Price Levels]
    G --> I[Index-Based Node Storage]
    H --> I
    E --> J[Active Order Index]
    I --> K[Free List]
```

## 3. Core Components

### Order

An order contains:

- Order ID
- Limit price
- Remaining quantity
- Buy or sell side

Prices are represented using integers rather than
floating-point numbers to avoid rounding ambiguity.

Alignment-aware field ordering reduced the C++
Order structure from 32 bytes to 24 bytes on
the measured ARM64 platform.

### Trade

A trade records:

- Buy order ID
- Sell order ID
- Execution price
- Executed quantity

Trades are recorded in execution order.

### Matching Engine

The matching engine is responsible for:

- Input validation
- Duplicate order ID detection
- Price-time priority matching
- Partial and complete fills
- Trade generation
- Order cancellation

Execution occurs at the resting order's price.

## 4. Order Book Design

The C++ order book uses:

| Component | Data structure |
|---|---|
| Bid price levels | std::map, descending |
| Ask price levels | std::map, ascending |
| Order storage | std::vector of nodes |
| Active order lookup | std::unordered_map |
| FIFO links | Integer indices |
| Released storage | Free list |

Bid levels are sorted from highest to lowest price.

Ask levels are sorted from lowest to highest price.

Within each price level, orders are processed
in first-in, first-out order.

## 5. Index-Based Storage

Each node contains an Order and two indices
representing its previous and next neighbours.

Price levels maintain head and tail indices.

```mermaid
flowchart LR
    A[Head] --> B[Node 0]
    B <--> C[Node 3]
    C <--> D[Node 7]
    D --> E[End]
```

Integer indices remain valid across vector
reallocations because element positions are preserved.

Pointers and references into the vector may become
invalid when reallocation occurs.

The matching engine must not retain such pointers
across operations that can invalidate them.

## 6. Free List

When an order is removed, its node slot is returned
to a free list.

A subsequent insertion can reuse an available slot
instead of growing the vector.

Reusing a node slot does not determine its FIFO
position. The node is linked to the tail of its
corresponding price level.

This preserves price-time priority.

Node reservation is available as an optional
capacity optimisation.

## 7. Order Matching

For an incoming buy order:

1. Locate the lowest-priced resting sell order.
2. Check whether the incoming price crosses it.
3. Execute the minimum of the two quantities.
4. Record the trade at the resting order's price.
5. Update both remaining quantities.
6. Remove fully filled resting orders.
7. Repeat until matching is no longer possible.
8. Insert any remaining incoming quantity.

Sell orders follow the symmetric process.

## 8. Cancellation

Cancellation begins with an active order ID lookup.

If the order exists:

1. Retrieve its node index.
2. Unlink the node from its price-level FIFO.
3. Remove the price level if it becomes empty.
4. Remove the active order lookup entry.
5. Return the node slot to the free list.

If the order does not exist, cancellation
returns false.

## 9. Complexity Analysis

Let P be the number of active price levels,
N the number of active orders, and H the number
of historically submitted order IDs.

| Operation | Complexity |
|---|---|
| Best bid or ask access | O(1) |
| Active order lookup | O(1) average |
| Historical ID lookup | O(1) average |
| Price level lookup | O(log P) |
| FIFO append or unlink | O(1) |
| Node allocation | Amortised O(1) |
| Resting order insertion | O(log P) amortised, average hashing |
| Cancellation | O(log P) with average hashing |
| Failed cancellation | O(1) average |
| Ordered book snapshot | O(N + P) |

Hash table operations can have linear worst-case
complexity in the number of stored entries.

Vector growth and hash table rehashing may introduce
occasional expensive operations.

An incoming order may execute multiple trades.

For K matched resting orders, matching cost depends
on K, price-level maintenance, and trade storage
allocation. It is not universally O(1).

## 10. Correctness Invariants

The implementation is designed to preserve:

- Unique submitted order IDs
- Positive remaining quantities for active orders
- FIFO ordering within each price level
- Correct bid and ask price ordering
- Consistency between active orders and their index
- Separation of active and released node slots
- Deterministic trade execution order
- Execution at the resting order's price

After processing a valid event, the resting book
should not contain crossed bid and ask prices.

## 11. Testing Strategy

Correctness is evaluated using:

- Python unit tests
- C++ unit tests
- FIFO regression tests
- Vector growth tests
- Repeated insertion and cancellation tests
- AddressSanitizer
- UndefinedBehaviorSanitizer
- Deterministic replay verification

A shared one-million-event mixed workload compares
trade history, final book state and cancellation
outcomes using SHA-256 fingerprints.

These checks provide regression coverage but are
not a formal proof of correctness.

## 12. Engineering Trade-Offs

### Why index-based storage?

Index-based storage reduces dependence on individual
node allocations and enables node slot reuse.

Improved cache locality was a design objective,
although hardware cache miss reductions were not
directly established.

### Why retain ordered maps?

Ordered maps provide straightforward price ordering
without requiring a fixed price range.

A dense price-indexed structure could be explored
for bounded tick ranges.

### Why not adopt the memory pool?

The memory pool experiment showed mixed results
across throughput, tail latency and memory usage.

It was retained as an experimental implementation
rather than adopted unconditionally.

### Why single-threaded?

A single-threaded design simplifies event ordering,
deterministic replay and state ownership.

It also avoids lock contention within the
matching engine itself.

## 13. Known Limitations

- No network gateway or exchange protocol
- No persistent event journal
- No crash recovery mechanism
- No concurrent access guarantees
- No production risk management
- No real market data replay
- No bounded worst-case latency guarantees
- No strong exception-safety guarantee for all
  allocation failures

Historical order IDs and trade history grow
with the number of processed events.

Released node capacity is retained for reuse.

The engine is an engineering research project,
not a production-ready exchange.

## 14. Related Documentation

- [C++ Performance Report](cpp-performance-report.md)
- [Python Performance Report](python-performance-report.md)
