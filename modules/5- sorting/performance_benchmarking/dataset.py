import csv
import random
from datetime import datetime, timedelta

num_records = 100_000
num_users = 1000
users = [f"user_{i}" for i in range(num_users)]
statuses = ["SUCCESS"] * 7 + ["FAIL"] * 3  # 30% failures
locations = ["New York", "Paris", "London", "Tokyo", "Berlin", "Casablanca"]
devices = ["Windows", "Linux", "Mac", "Android", "iOS"]

start_time = datetime(2025, 1, 1)

with open("login_100k.csv", "w", newline="") as csvfile:
    writer = csv.writer(csvfile)
    writer.writerow(["timestamp", "username", "status", "ip", "location", "device"])
    
    for i in range(num_records):
        timestamp = start_time + timedelta(seconds=i*5)
        username = random.choice(users)
        status = random.choice(statuses)
        ip = f"192.168.{random.randint(0,255)}.{random.randint(1,254)}"
        location = random.choice(locations)
        device = random.choice(devices)
        writer.writerow([timestamp.strftime("%Y-%m-%d %H:%M:%S"), username, status, ip, location, device])

print("login_100k.csv generated!")