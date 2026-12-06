
import hashlib
import math
import random
import time

from order import Order
from matching_engine import MatchingEngine


def benchmark_cancellation(
    num_orders=1000000,
    cancel_ratio=0.3
):
    engine = MatchingEngine()
    rng = random.Random(42)

    orders = [
        Order(
            order_id=i + 1,
            side="BUY",
            price=rng.randint(9900, 10100),
            quantity=rng.randint(1, 100)
        )
        for i in range(num_orders)
    ]

    start = time.perf_counter_ns()

    for order in orders:
        engine.submit_order(order)

    insert_elapsed = (
        time.perf_counter_ns() - start
    ) / 1_000_000_000

    cancel_ids = rng.sample(
        range(1, num_orders + 1),
        int(num_orders * cancel_ratio)
    )

    latencies = []
    successful = 0

    start_total = time.perf_counter_ns()

    for order_id in cancel_ids:
        start = time.perf_counter_ns()

        result = engine.cancel_order(order_id)

        end = time.perf_counter_ns()

        latencies.append(end - start)

        if result:
            successful += 1

    elapsed = (
        time.perf_counter_ns() - start_total
    ) / 1_000_000_000

    latencies.sort()

    def percentile(p):
        index = math.ceil(len(latencies) * p) - 1
        return latencies[index] / 1000

    remaining = engine.book.bids

    book_hash = hashlib.sha256()

    for order in remaining:
        record = (
            f"{order.order_id},"
            f"{order.side},"
            f"{order.price},"
            f"{order.quantity}\n"
        )

        book_hash.update(record.encode())

    assert successful == len(cancel_ids)
    assert len(remaining) == num_orders - successful

    print("\n=== CANCELLATION BENCHMARK ===")
    print(f"Initial orders: {num_orders:,}")
    print(f"Cancellation ratio: {cancel_ratio:.0%}")
    print(f"Successful cancellations: {successful:,}")
    print(f"Remaining orders: {len(remaining):,}")

    print(f"Insert elapsed: {insert_elapsed:.4f} s")
    print(f"Cancel elapsed: {elapsed:.4f} s")

    print(
        f"Cancel throughput: "
        f"{len(cancel_ids) / elapsed:,.2f} cancels/sec"
    )

    print(f"p50 latency: {percentile(0.50):.2f} us")
    print(f"p95 latency: {percentile(0.95):.2f} us")
    print(f"p99 latency: {percentile(0.99):.2f} us")
    print(f"Book hash: {book_hash.hexdigest()}")


if __name__ == "__main__":
    benchmark_cancellation()
