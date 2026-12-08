import csv
import random
from pathlib import Path

rng = random.Random(42)
total_events = 1_000_000
next_id = 1

new_count = 0
cancel_count = 0

Path("datasets").mkdir(exist_ok=True)

with open(
    "datasets/mixed_events.csv",
    "w",
    newline=""
) as file:
    writer = csv.writer(file)

    for _ in range(total_events):
        if next_id > 1 and rng.random() < 0.3:
            order_id = rng.randint(1, next_id - 1)

            writer.writerow([
                "CANCEL", order_id, "", "", ""
            ])

            cancel_count += 1
        else:
            writer.writerow([
                "NEW",
                next_id,
                rng.choice(["BUY", "SELL"]),
                rng.randint(9900, 10100),
                rng.randint(1, 100)
            ])

            next_id += 1
            new_count += 1

print("Total events:", total_events)
print("New orders:", new_count)
print("Cancel attempts:", cancel_count)
print("Dataset generated successfully")
