import csv
import random

INPUT_CSV = "realistic_login_dataset.csv"
OUTPUT_CSV = "realistic_login_dataset_dense.csv"

CLUSTER_COUNT = 6
CLUSTER_OVERLAP = 0.35
LOGINS_PER_USER = (5, 9)

def main():
    with open(INPUT_CSV, newline="", encoding="utf-8") as f:
        users = sorted({row["username"] for row in csv.DictReader(f)})

    clusters = [[] for _ in range(CLUSTER_COUNT)]

    for user in users:
        for i in random.sample(range(CLUSTER_COUNT), k=2):
            clusters[i].append(user)

    ip_clusters = [
        [f"10.{i}.{j}.{k}" for j in range(5) for k in range(5)]
        for i in range(CLUSTER_COUNT)
    ]

    device_clusters = [
        ["Windows", "Linux"] if i % 2 == 0 else ["macOS", "Android"]
        for i in range(CLUSTER_COUNT)
    ]

    location_clusters = [
        ["Casablanca", "Rabat"],
        ["Marrakech", "Agadir"],
        ["Fes", "Meknes"],
        ["Tangier", "Tetouan"],
        ["Oujda", "Nador"],
        ["Laayoune", "Dakhla"],
    ]

    rows = []

    for idx, cluster in enumerate(clusters):
        for user in cluster:
            for _ in range(random.randint(*LOGINS_PER_USER)):
                rows.append({
                    "timestamp": "2024-01-01T12:00:00",
                    "username": user,
                    "status": random.choice(["SUCCESS", "FAILURE"]),
                    "ip_address": random.choice(ip_clusters[idx]),
                    "device": random.choice(device_clusters[idx]),
                    "location": random.choice(location_clusters[idx]),
                })

    with open(OUTPUT_CSV, "w", newline="", encoding="utf-8") as f:
        writer = csv.DictWriter(
            f,
            fieldnames=["timestamp", "username", "status", "ip_address", "location", "device"]
        )
        writer.writeheader()
        writer.writerows(rows)

    print("[+] Dense clustered dataset generated")

if __name__ == "__main__":
    main()