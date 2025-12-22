import random
import string
import csv

sizes = [100, 1000, 10000, 100000]

for size in sizes:
    filename = f"blacklist_{size}.csv"
    with open(filename, "w", newline="") as f:
        writer = csv.writer(f)
        for _ in range(size):
            ip = ".".join(str(random.randint(0, 255)) for _ in range(4))
            writer.writerow([ip])
    print(f"Generated {filename} with {size} entries")