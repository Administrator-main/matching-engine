
import csv
import hashlib
import math
import time

from order import Order
from matching_engine import MatchingEngine


def benchmark():
    with open("datasets/orders.csv", newline="") as file:
        orders = [
            Order(int(oid), side, int(price), int(qty))
            for oid, side, price, qty in csv.reader(file)
        ]

    engine = MatchingEngine()
    latencies = []

    start_total = time.perf_counter_ns()

    for order in orders:
        start = time.perf_counter_ns()
        engine.submit_order(order)
        latencies.append(time.perf_counter_ns() - start)

    elapsed = (
        time.perf_counter_ns() - start_total
    ) / 1_000_000_000

    latencies.sort()

    def percentile(p):
        return latencies[
            math.ceil(len(latencies) * p) - 1
        ] / 1000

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

    bids = engine.book.bids
    asks = engine.book.asks

    for order in bids + asks:
        record = (
            f"{order.order_id},"
            f"{order.side},"
            f"{order.price},"
            f"{order.quantity}\n"
        )
        book_hash.update(record.encode())

    print("\n=== PYTHON SHARED BENCHMARK ===")
    print(f"Orders: {len(orders):,}")
    print(f"Trades: {len(engine.trades):,}")
    print(f"Remaining bids: {len(bids):,}")
    print(f"Remaining asks: {len(asks):,}")
    print(f"Elapsed: {elapsed:.4f} s")
    print(f"Throughput: {len(orders)/elapsed:,.2f} orders/sec")
    print(f"p50 latency: {percentile(0.50):.2f} us")
    print(f"p95 latency: {percentile(0.95):.2f} us")
    print(f"p99 latency: {percentile(0.99):.2f} us")
    print(f"Trade hash: {trade_hash.hexdigest()}")
    print(f"Book hash: {book_hash.hexdigest()}")


if __name__ == "__main__":
    benchmark()
