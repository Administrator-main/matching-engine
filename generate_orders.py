
import csv
import random
from pathlib import Path


def generate_orders(num_orders=1_000_000):
    rng = random.Random(42)

    path = Path("datasets/orders.csv")
    path.parent.mkdir(exist_ok=True)

    with path.open("w", newline="") as file:
        writer = csv.writer(file)

        for i in range(num_orders):
            writer.writerow([
                i + 1,
                rng.choice(["BUY", "SELL"]),
                rng.randint(9900, 10100),
                rng.randint(1, 100)
            ])

    print(f"Generated {num_orders:,} orders")
    print(f"Output: {path}")


if __name__ == "__main__":
    generate_orders()
