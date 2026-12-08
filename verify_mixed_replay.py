import hashlib
import subprocess
import sys
from pathlib import Path

EXPECTED = {
    "Trade": (
        "8c474efb5518891cbbb33ba4c8e41ea119"
        "5a40f29f779d46ce1f60fb6605a8a4"
    ),
    "Book": (
        "3e44aaeb247577fd9c6ac72e1302a099"
        "e6f26d5a156c15e047878a1432ada8ed"
    ),
    "Cancel": (
        "4cc9df69e3de0724c875f802310578926"
        "4cdf52e1b7a2ef8a123eb038db88691"
    ),
}

FILES = {
    "Trade": "datasets/cpp_mixed_trades.csv",
    "Book": "datasets/cpp_mixed_book.csv",
    "Cancel": "datasets/cpp_mixed_cancels.bin",
}

subprocess.run(
    [sys.executable, "generate_mixed_events.py"],
    check=True,
)

python_output = subprocess.check_output(
    [sys.executable, "benchmark_mixed_shared.py"],
    text=True,
)

print(python_output)

subprocess.run(
    ["./cpp/build/benchmark_mixed_cpp"],
    check=True,
)

print("\n=== DETERMINISTIC REPLAY VERIFICATION ===")

for name, expected in EXPECTED.items():
    cpp_hash = hashlib.sha256(
        Path(FILES[name]).read_bytes()
    ).hexdigest()

    python_match = (
        f"{name} SHA-256: {expected}"
        in python_output.splitlines()
    )

    if not python_match or cpp_hash != expected:
        raise SystemExit(f"FAIL: {name} hash mismatch")

    print(f"PASS: {name} SHA-256")

print("\nAll replay checks passed")
