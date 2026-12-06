
import hashlib
import math
import random
import time

from order import Order
from matching_engine import MatchingEngine


def benchmark_mixed(num_events=1000000):
    engine = MatchingEngine()
    rng = random.Random(42)

    events = []
    next_id = 1

    for _ in range(num_events):
        if next_id > 1 and rng.random() < 0.3:
            order_id = rng.randint(1, next_id - 1)
            events.append(("CANCEL", order_id))
        else:
            order = Order(
                order_id=next_id,
                side=rng.choice(["BUY", "SELL"]),
                price=rng.randint(9900, 10100),
                quantity=rng.randint(1, 100)
            )
            events.append(("NEW", order))
            next_id += 1

    latencies = []
    cancel_results = []

    start_total = time.perf_counter_ns()

    for event_type, payload in events:
        start = time.perf_counter_ns()

        if event_type == "NEW":
            engine.submit_order(payload)
        else:
            result = engine.cancel_order(payload)
            cancel_results.append(result)

        end = time.perf_counter_ns()
        latencies.append(end - start)

    elapsed = (
        time.perf_counter_ns() - start_total
    ) / 1_000_000_000

    latencies.sort()

    def percentile(p):
        index = math.ceil(len(latencies) * p) - 1
        return latencies[index] / 1000

    trade_hash = hashlib.sha256()

    for trade in engine.trades:
        record = (
            f"{trade.buy_order_id},"
            f"{trade.sell_order_id},"
            f"{trade.price},"
            f"{trade.quantity}\n"
        )
        trade_hash.update(record.encode())

    book_hash = hashlib.sha256()

    remaining = engine.book.bids + engine.book.asks

    for order in remaining:
        record = (
            f"{order.order_id},"
            f"{order.side},"
            f"{order.price},"
            f"{order.quantity}\n"
        )
        book_hash.update(record.encode())

    cancel_hash = hashlib.sha256(
        bytes(cancel_results)
    ).hexdigest()

    successful = sum(cancel_results)

    print("\n=== MIXED WORKLOAD BENCHMARK ===")
    print(f"Events: {num_events:,}")
    print(f"New orders: {next_id - 1:,}")
    print(f"Trades: {len(engine.trades):,}")
    print(f"Cancel attempts: {len(cancel_results):,}")
    print(f"Successful cancellations: {successful:,}")
    print(
        f"Failed cancellations: "
        f"{len(cancel_results) - successful:,}"
    )
    print(f"Remaining orders: {len(remaining):,}")

    print(f"Elapsed time: {elapsed:.4f} s")
    print(
        f"Throughput: "
        f"{num_events / elapsed:,.2f} events/sec"
    )

    print(f"p50 latency: {percentile(0.50):.2f} us")
    print(f"p95 latency: {percentile(0.95):.2f} us")
    print(f"p99 latency: {percentile(0.99):.2f} us")

    print(f"Trade hash: {trade_hash.hexdigest()}")
    print(f"Book hash: {book_hash.hexdigest()}")
    print(f"Cancel hash: {cancel_hash}")


if __name__ == "__main__":
    benchmark_mixed()
