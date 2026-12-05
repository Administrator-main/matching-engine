
import time
import random
import math
import statistics

from order import Order
from matching_engine import MatchingEngine


def benchmark(num_orders: int):

    engine = MatchingEngine()
    rng = random.Random(42)

    orders = []

    for i in range(num_orders):
        orders.append(
            Order(
                order_id=i + 1,
                side=rng.choice(["BUY", "SELL"]),
                price=rng.randint(9900, 10100),
                quantity=rng.randint(1, 100)
            )
        )

    latencies = []

    start_total = time.perf_counter_ns()

    for order in orders:

        start = time.perf_counter_ns()

        engine.submit_order(order)

        end = time.perf_counter_ns()

        latencies.append(end - start)

    end_total = time.perf_counter_ns()

    elapsed = (end_total - start_total) / 1_000_000_000
    throughput = num_orders / elapsed

    latencies.sort()

    def percentile(p):
        index = math.ceil(len(latencies) * p) - 1
        return latencies[index] / 1000

    print("\n=== MATCHCORE BENCHMARK ===")
    print(f"Orders: {num_orders:,}")
    print(f"Trades: {len(engine.trades):,}")
    print(f"Elapsed time: {elapsed:.4f} seconds")
    print(f"Throughput: {throughput:,.2f} orders/sec")
    print(f"Average latency: {statistics.mean(latencies) / 1000:.2f} us")
    print(f"p50 latency: {percentile(0.50):.2f} us")
    print(f"p95 latency: {percentile(0.95):.2f} us")
    print(f"p99 latency: {percentile(0.99):.2f} us")


if __name__ == "__main__":
    benchmark(1000)
    benchmark(10000)
    benchmark(100000)
    benchmark(1000000)