import csv
import random
from datetime import datetime, timedelta

# -----------------------------------------
# CONFIG
# -----------------------------------------
START = datetime(2025, 1, 1)
END   = datetime(2025, 1, 20)

COUNTRIES = ["MA", "FR", "US", "DE", "JP", "RU", "CN"]
DEVICES   = ["Windows", "Linux", "MacOS", "Android", "iPhone"]

K_SUSPICIOUS = 12   # mirrors your stack threshold

# -----------------------------------------
# LOAD USERS
# -----------------------------------------
with open("users.txt") as f:
    USERS = [u.strip() for u in f if u.strip()]

rows = []

# -----------------------------------------
# HELPERS
# -----------------------------------------
def rand_time():
    return START + timedelta(
        seconds=random.randint(0, int((END - START).total_seconds()))
    )

def random_ip():
    return f"{random.randint(20,250)}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}"

def attacker_ip():
    return f"{random.randint(40,60)}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}"

# -----------------------------------------
# USER PROFILES
# -----------------------------------------
profiles = {}
for u in USERS:
    r = random.random()
    if r < 0.7:
        profiles[u] = "GOOD"
    elif r < 0.9:
        profiles[u] = "RISKY"
    else:
        profiles[u] = "TARGETED"

# -----------------------------------------
# GOOD USERS
# -----------------------------------------
def good_user(u):
    base_ip = random_ip()
    base_loc = random.choice(COUNTRIES)

    for _ in range(random.randint(5, 12)):
        rows.append([
            rand_time(),
            u,
            "SUCCESS" if random.random() > 0.05 else "FAIL",
            base_ip,
            base_loc,
            random.choice(DEVICES)
        ])

# -----------------------------------------
# RISKY USERS
# -----------------------------------------
def risky_user(u):
    for _ in range(random.randint(10, 18)):
        rows.append([
            rand_time(),
            u,
            random.choices(["SUCCESS", "FAIL"], weights=[0.6, 0.4])[0],
            random_ip(),
            random.choice(COUNTRIES),
            random.choice(DEVICES)
        ])

# -----------------------------------------
# TARGETED USERS
# -----------------------------------------
def targeted_user(u):
    good_user(u)

    ip = attacker_ip()
    t = rand_time()

    for _ in range(random.randint(K_SUSPICIOUS + 3, K_SUSPICIOUS * 3)):
        t += timedelta(seconds=random.randint(5, 20))
        rows.append([t, u, "FAIL", ip, "RU", "Botnet"])

# -----------------------------------------
# GENERATE USERS
# -----------------------------------------
for u, p in profiles.items():
    if p == "GOOD":
        good_user(u)
    elif p == "RISKY":
        risky_user(u)
    else:
        targeted_user(u)

# -----------------------------------------
# GLOBAL ATTACKS
# -----------------------------------------
# Password spraying
ip = attacker_ip()
t = rand_time()
for u in random.sample(USERS, min(500, len(USERS))):
    t += timedelta(seconds=2)
    rows.append([t, u, "FAIL", ip, "RU", "Botnet"])

# Botnet wave
for band in [100, 130, 160]:
    t = rand_time()
    for _ in range(200):
        t += timedelta(seconds=random.randint(1, 5))
        rows.append([
            t,
            random.choice(USERS),
            "FAIL",
            f"{band}.{random.randint(0,255)}.{random.randint(0,255)}.{random.randint(1,254)}",
            "RU",
            "Botnet"
        ])

# -----------------------------------------
# FINALIZE
# -----------------------------------------
rows.sort(key=lambda r: r[0])

with open("realistic_login_dataset.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow(["timestamp", "username", "status", "ip_address", "location", "device"])
    for r in rows:
        writer.writerow([r[0].isoformat(), *r[1:]])

print(f"Dataset generated: {len(rows)} rows")