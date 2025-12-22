import csv

INPUT_CSV = "realistic_login_dataset.csv"
OUTPUT_CSV = "realistic_login_dataset_clean.csv"
NAMES_TXT = "clean_names.txt"
USERNAME_COLUMN = "username"   # change if needed


def load_names(path):
    with open(path, "r", encoding="utf-8") as f:
        names = [line.strip() for line in f if line.strip()]
    return names


def main():
    names = load_names(NAMES_TXT)

    with open(INPUT_CSV, newline="", encoding="utf-8") as infile:
        reader = csv.DictReader(infile)
        rows = list(reader)
        fieldnames = reader.fieldnames

    # Collect unique usernames in order of appearance
    original_users = []
    seen = set()

    for row in rows:
        u = row[USERNAME_COLUMN]
        if u not in seen:
            seen.add(u)
            original_users.append(u)

    if len(names) < len(original_users):
        raise ValueError(
            f"Not enough replacement names: "
            f"{len(names)} < {len(original_users)}"
        )

    # Build deterministic mapping
    user_map = {
        original_users[i]: names[i]
        for i in range(len(original_users))
    }

    # Replace usernames
    for row in rows:
        row[USERNAME_COLUMN] = user_map[row[USERNAME_COLUMN]]

    # Write output
    with open(OUTPUT_CSV, "w", newline="", encoding="utf-8") as outfile:
        writer = csv.DictWriter(outfile, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(rows)

    print("✔ Usernames replaced successfully")
    print(f"✔ Output written to {OUTPUT_CSV}")
    print(f"✔ {len(original_users)} unique users remapped")


if __name__ == "__main__":
    main()