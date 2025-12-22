import csv
import random
from datetime import datetime, timedelta

# ================================================================
# CONFIG — SCALE THE WHOLE DATASET FROM ONE VARIABLE
# ================================================================
DATASET_SIZE = 10000          # <--- Change this for bigger/smaller dataset
USERS = [
    "Amr", "Reda", "Ihab", "Ilias",
    "Yassine", "Hiba", "Othmane", "Nora",
    "Samir", "Malak", "Achraf", "Imane",
    "Karim", "Aya", "Walid", "Hamza",
    "Soufiane", "Adil", "Mona", "Sana"
]

COUNTRIES = ["MA", "US", "FR", "DE", "JP", "RU", "CN"]
DEVICES = ["Windows", "Linux", "MacOS", "Android", "iPhone"]

def rand_time(start):
    delta = timedelta(seconds=random.randint(0, 3600 * 24))
    return (start + delta).isoformat()

def random_ip():
    return f"{random.randint(10, 200)}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}"

def attacker_ip_burst():
    return f"{random.randint(40, 60)}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}"


rows = []
base_time = datetime(2025, 1, 1, 8, 0, 0)

# ================================================================
# COMPUTE SCALED SIZES
# ================================================================
NUM_NORMAL                = int(DATASET_SIZE * 0.55)
NUM_BURSTS                = int(DATASET_SIZE * 0.002)
NUM_BRUTEFORCE            = int(DATASET_SIZE * 0.0004)
NUM_STEALTH_USERS         = int(DATASET_SIZE * 0.001)
NUM_BOTNET_PER_BAND       = int(DATASET_SIZE * 0.003)
LOGIN_STORM_SIZE          = int(DATASET_SIZE * 0.01)
EXTREME_FAIL_SPAM_SIZE    = int(DATASET_SIZE * 0.015)

# ================================================================
# 1) NORMAL TRAFFIC  (55%)
# ================================================================
for _ in range(NUM_NORMAL):
    rows.append([
        rand_time(base_time),
        random.choice(USERS),
        random.choice(["SUCCESS", "FAIL"]),
        random_ip(),
        random.choice(COUNTRIES),
        random.choice(DEVICES)
    ])

# ================================================================
# 2) BURSTS 8–20 FAILS (~0.2%)
# ================================================================
for _ in range(NUM_BURSTS):
    user = random.choice(USERS)
    ip = random_ip()
    burst_size = random.randint(8, 20)
    for _ in range(burst_size):
        rows.append([
            rand_time(base_time),
            user,
            "FAIL",
            ip,
            random.choice(COUNTRIES),
            random.choice(DEVICES)
        ])

# ================================================================
# 3) BRUTEFORCE 40–80 FAILS SAME USER SAME IP (~0.04%)
# ================================================================
for _ in range(NUM_BRUTEFORCE):
    user = random.choice(USERS)
    atk_ip = attacker_ip_burst()
    for _ in range(random.randint(40, 80)):
        rows.append([
            rand_time(base_time),
            user,
            "FAIL",
            atk_ip,
            "RU",
            "Botnet"
        ])

# ================================================================
# 4) PASSWORD SPRAYING — 1 FAIL per user
# ================================================================
atk_ip = attacker_ip_burst()
for user in USERS:
    rows.append([
        rand_time(base_time),
        user,
        "FAIL",
        atk_ip,
        "RU",
        "Botnet"
    ])

# ================================================================
# 5) STEALTH FAILS (spaced failures) (~0.1%)
# ================================================================
for _ in range(NUM_STEALTH_USERS):
    user = random.choice(USERS)
    ip = random_ip()
    for i in range(random.randint(3, 9)):
        t = base_time + timedelta(minutes=i * random.randint(5, 20))
        rows.append([
            t.isoformat(),
            user,
            "FAIL",
            ip,
            random.choice(COUNTRIES),
            random.choice(DEVICES)
        ])

# ================================================================
# 6) IMPOSSIBLE LOCATION SWITCHES
# ================================================================
for user in USERS:
    t = base_time + timedelta(minutes=random.randint(1, 5))
    for loc in ["MA", "JP", "RU"]:
        rows.append([
            t.isoformat(),
            user,
            "FAIL",
            random_ip(),
            loc,
            random.choice(DEVICES)
        ])
        t += timedelta(seconds=30)

# ================================================================
# 7) IMPOSSIBLE DEVICE SWITCH
# ================================================================
for user in USERS:
    t = base_time + timedelta(minutes=random.randint(10, 20))
    for dev in ["Windows", "iPhone", "Linux"]:
        rows.append([
            t.isoformat(),
            user,
            "FAIL",
            random_ip(),
            random.choice(COUNTRIES),
            dev
        ])
        t += timedelta(seconds=20)

# ================================================================
# 8) BOTNET BANDS
# ================================================================
for band in [100, 120, 150]:
    for _ in range(NUM_BOTNET_PER_BAND):
        rows.append([
            rand_time(base_time),
            random.choice(USERS),
            "FAIL",
            f"{band}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}",
            "RU",
            "Botnet"
        ])

# ================================================================
# 9) LOGIN STORM  (~1%)
# ================================================================
storm_ip = attacker_ip_burst()
for _ in range(LOGIN_STORM_SIZE):
    rows.append([
        rand_time(base_time),
        random.choice(USERS),
        "FAIL",
        storm_ip,
        "CN",
        "Botnet"
    ])

# ================================================================
# 10) EXTREME FAIL SPAM (~1.5%)
# ================================================================
victim = random.choice(USERS)
spam_ip = attacker_ip_burst()
for _ in range(EXTREME_FAIL_SPAM_SIZE):
    rows.append([
        rand_time(base_time),
        victim,
        "FAIL",
        spam_ip,
        "RU",
        "Botnet"
    ])

# ================================================================
# WRITE CSV
# ================================================================
with open("medium_dataset.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["timestamp", "username", "status", "ip_address", "location", "device"])
    writer.writerows(rows)

print(f"Dataset generated with ~{len(rows)} rows.")