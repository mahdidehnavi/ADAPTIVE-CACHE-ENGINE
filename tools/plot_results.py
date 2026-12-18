import csv
import os
import matplotlib.pyplot as plt

CSV_FILE = "results/comparison.csv"
OUTPUT_DIR = "results/charts"


def load_latest_run():
    if not os.path.exists(CSV_FILE):
        raise FileNotFoundError("CSV file not found.")

    with open(CSV_FILE, "r", newline="") as file:
        reader = csv.DictReader(file)
        rows = list(reader)

    if not rows:
        raise ValueError("CSV file is empty.")

    latest_run = rows[-1]["Run_ID"]

    return [
        row for row in rows
        if row["Run_ID"] == latest_run
    ]


def create_hit_rate_chart(data):
    policies = [row["Policy"] for row in data]
    hit_rates = [float(row["Hit_Rate"]) for row in data]

    plt.figure(figsize=(9, 5))
    plt.bar(policies, hit_rates)

    plt.title("Hit Rate Comparison")
    plt.xlabel("Cache Policy")
    plt.ylabel("Hit Rate (%)")

    plt.tight_layout()
    plt.savefig(f"{OUTPUT_DIR}/hit_rate.png")
    plt.close()


def create_hits_misses_chart(data):
    policies = [row["Policy"] for row in data]
    hits = [int(row["Hits"]) for row in data]
    misses = [int(row["Misses"]) for row in data]

    x = range(len(policies))
    width = 0.35

    plt.figure(figsize=(9, 5))

    plt.bar(
        [i - width / 2 for i in x],
        hits,
        width,
        label="Hits"
    )

    plt.bar(
        [i + width / 2 for i in x],
        misses,
        width,
        label="Misses"
    )

    plt.xticks(list(x), policies)
    plt.title("Hits and Misses Comparison")
    plt.xlabel("Cache Policy")
    plt.ylabel("Number of Requests")
    plt.legend()

    plt.tight_layout()
    plt.savefig(f"{OUTPUT_DIR}/hits_misses.png")
    plt.close()


def create_evictions_chart(data):
    policies = [row["Policy"] for row in data]
    evictions = [int(row["Evictions"]) for row in data]

    plt.figure(figsize=(9, 5))
    plt.bar(policies, evictions)

    plt.title("Evictions Comparison")
    plt.xlabel("Cache Policy")
    plt.ylabel("Number of Evictions")

    plt.tight_layout()
    plt.savefig(f"{OUTPUT_DIR}/evictions.png")
    plt.close()


def main():
    os.makedirs(OUTPUT_DIR, exist_ok=True)

    try:
        data = load_latest_run()

        create_hit_rate_chart(data)
        create_hits_misses_chart(data)
        create_evictions_chart(data)

        print("Charts generated successfully.")
        print(f"Output directory: {OUTPUT_DIR}")

    except (FileNotFoundError, ValueError, KeyError) as error:
        print(f"Error: {error}")


if __name__ == "__main__":
    main()