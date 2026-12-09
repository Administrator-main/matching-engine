import csv
import math
import hashlib
from time import perf_counter_ns

from order import Order
from matching_engine import MatchingEngine


def load_events():
    events = []

    with open("datasets/mixed_events.csv", newline="") as file:
        for kind, oid, side, price, quantity in csv.reader(file):
            if kind == "NEW":
                events.append((
                    kind,
                    Order(
                        order_id=int(oid),
                        side=side,
                        price=int(price),
                        quantity=int(quantity),
                    )
                ))
            elif kind == "CANCEL":
                events.append((kind, int(oid)))
            else:
                raise ValueError("Invalid event")

    return events


def main():
    events = load_events()

    if not events:
        raise ValueError("Empty dataset")

    engine = MatchingEngine()

    latencies = []
    cancel_results = bytearray()

    new_count = 0
    cancel_count = 0
    cancel_success = 0

    start_total = perf_counter_ns()

    for kind, payload in events:
        start = perf_counter_ns()

        if kind == "CANCEL":
            success = engine.cancel_order(payload)
            cancel_results.append(int(success))
            cancel_count += 1

            if success:
                cancel_success += 1
        else:
            engine.submit_order(payload)
            new_count += 1

        end = perf_counter_ns()
        latencies.append(end - start)

    elapsed = (perf_counter_ns() - start_total) / 1e9

    latencies.sort()

    def percentile(p):
        index = math.ceil(len(latencies) * p) - 1
        return latencies[index] / 1000

    bids = engine.book.bids
    asks = engine.book.asks

    print("\n=== PYTHON MIXED BENCHMARK ===")
    print("Total events:", len(events))
    print("New orders:", new_count)
    print("Cancel attempts:", cancel_count)
    print("Cancel success:", cancel_success)
    print("Cancel failure:", cancel_count - cancel_success)
    print("Trades:", len(engine.trades))
    print("Remaining bids:", len(bids))
    print("Remaining asks:", len(asks))
    print("Remaining orders:", len(bids) + len(asks))

    print(f"Elapsed: {elapsed:.4f} s")
    print(f"Throughput: {len(events)/elapsed:.2f} events/sec")

    for label, p in [
        ("p50", 0.50),
        ("p95", 0.95),
        ("p99", 0.99),
        ("p99.9", 0.999),
        ("p99.99", 0.9999),
    ]:
        print(f"{label} latency: {percentile(p):.2f} us")

    print(f"Max latency: {latencies[-1]/1000:.2f} us")

    trade_hash = hashlib.sha256()

    for trade in engine.trades:
        line = (
            f"{trade.buy_order_id},"
            f"{trade.sell_order_id},"
            f"{trade.price},"
            f"{trade.quantity}\n"
        )
        trade_hash.update(line.encode())

    book_hash = hashlib.sha256()

    for order in bids + asks:
        line = (
            f"{order.order_id},"
            f"{order.side},"
            f"{order.price},"
            f"{order.quantity}\n"
        )
        book_hash.update(line.encode())

    cancel_hash = hashlib.sha256(cancel_results)

    print("Trade SHA-256:", trade_hash.hexdigest())
    print("Book SHA-256:", book_hash.hexdigest())
    print("Cancel SHA-256:", cancel_hash.hexdigest())


if __name__ == "__main__":
    main()
