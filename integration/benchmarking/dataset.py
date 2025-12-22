import csv
import random
from datetime import datetime, timedelta

# -----------------------------
# CONFIG
# -----------------------------
NUM_RECORDS = 50000  # size of large dataset
NUM_USERS = 5000     # number of unique users
USERS = [f"user{i}" for i in range(1, NUM_USERS+1)]
STATUSES = ["SUCCESS", "FAIL"]
LOCATIONS = ["US", "DE", "FR", "CN", "JP"]
DEVICES = ["Windows", "Linux", "MacOS", "Android", "iPhone"]

def random_ip():
    return f"{random.randint(10, 250)}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}"

def random_timestamp(start):
    delta = timedelta(seconds=random.randint(0, 60*60*24*30))  # within 30 days
    return start + delta

# ----------------- Generate Rows -----------------
rows = []
base_time = datetime(2025, 1, 1, 0, 0, 0)

for _ in range(NUM_RECORDS):
    t = random_timestamp(base_time)
    username = random.choice(USERS)
    status = random.choice(STATUSES)
    ip = random_ip()
    location = random.choice(LOCATIONS)
    device = random.choice(DEVICES)
    rows.append([t.isoformat(), username, status, ip, location, device])

# ----------------- Write CSV -----------------
with open("medium_dataset.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["timestamp", "username", "status", "ip_address", "location", "device"])
    writer.writerows(rows)

print(f"Medium dataset generated: {NUM_RECORDS} records, {NUM_USERS} users")