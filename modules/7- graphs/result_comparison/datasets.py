import csv
import os
import random
from datetime import datetime, timedelta

OUTPUT_DIR = "datasets"
os.makedirs(OUTPUT_DIR, exist_ok=True)

STATUSES = ["SUCCESS", "FAIL"]
DEVICES = ["Windows", "Linux", "Mac", "Android", "iOS"]
LOCATIONS = ["Paris", "Berlin", "Tokyo", "NYC", "London"]

def random_timestamp(start, end):
    delta = end - start
    random_seconds = random.randint(0, int(delta.total_seconds()))
    return (start + timedelta(seconds=random_seconds)).strftime("%Y-%m-%d %H:%M:%S")

def generate_login_record(user, timestamp, ip):
    status = random.choices(STATUSES, weights=[8,2])[0]  # mostly SUCCESS
    location = random.choice(LOCATIONS)
    device = random.choice(DEVICES)
    return [timestamp, user, status, ip, location, device]

def write_dataset(filename, records):
    with open(filename, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["timestamp","username","status","ip","location","device"])
        for rec in records:
            writer.writerow(rec)
    print(f"[+] Dataset written to {filename}")

# ----------------------------
# Common settings
# ----------------------------
start_time = datetime(2025, 1, 1, 0, 0, 0)
end_time = datetime(2025, 12, 31, 23, 59, 59)

# ----------------------------
# 1. Small Network (10 users, few logins)
# ----------------------------
users_small = [f"user{i}" for i in range(1, 11)]
records_small = []
for _ in range(50):
    user = random.choice(users_small)
    ts = random_timestamp(start_time, end_time)
    ip = f"192.168.1.{random.randint(1,20)}"
    records_small.append(generate_login_record(user, ts, ip))
write_dataset(os.path.join(OUTPUT_DIR, "small_network.csv"), records_small)

# ----------------------------
# 2. Sparse Network (20 users, low connectivity)
# ----------------------------
users_sparse = [f"user{i}" for i in range(1, 21)]
records_sparse = []
for _ in range(80):
    user = random.choice(users_sparse)
    ts = random_timestamp(start_time, end_time)
    ip = f"10.0.0.{random.randint(1,30)}"
    records_sparse.append(generate_login_record(user, ts, ip))
write_dataset(os.path.join(OUTPUT_DIR, "sparse_network.csv"), records_sparse)

# ----------------------------
# 3. Fully Connected Network (10 users, high chance of cross connections)
# ----------------------------
users_fully = [f"user{i}" for i in range(1, 11)]
records_fully = []
for _ in range(150):
    user = random.choice(users_fully)
    ts = random_timestamp(start_time, end_time)
    # same IPs repeated to create many potential edges
    ip = f"172.16.0.{random.randint(1,5)}"
    records_fully.append(generate_login_record(user, ts, ip))
write_dataset(os.path.join(OUTPUT_DIR, "fully_connected.csv"), records_fully)

# ----------------------------
# 4. Random Network (50 users, random IP sharing)
# ----------------------------
users_random = [f"user{i}" for i in range(1, 51)]
records_random = []
for _ in range(300):
    user = random.choice(users_random)
    ts = random_timestamp(start_time, end_time)
    ip = f"192.168.{random.randint(1,10)}.{random.randint(1,50)}"
    records_random.append(generate_login_record(user, ts, ip))
write_dataset(os.path.join(OUTPUT_DIR, "random_network.csv"), records_random)