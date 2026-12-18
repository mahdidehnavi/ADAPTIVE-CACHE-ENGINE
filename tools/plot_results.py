import os
import pandas as pd
import matplotlib.pyplot as plt

CSV_FILE = "results/comparison.csv"
OUTPUT_DIR = "results/charts"


def main():
    if not os.path.exists(CSV_FILE):
        print("Error: CSV file not found.")
        return

    os.makedirs(OUTPUT_DIR, exist_ok=True)

    data = pd.read_csv(CSV_FILE)

    if data.empty:
        print("Error: CSV file is empty.")
        return

    latest_run = data["Run_ID"].iloc[-1]
    data = data[data["Run_ID"] == latest_run]

    data = data.sort_values("Policy")

    policies = data["Policy"]

    # Chart 1: Hit Rate
    plt.figure(figsize=(9, 5))
    plt.bar(policies, data["Hit_Rate"])
    plt.title("Hit Rate Comparison")
    plt.xlabel("Cache Policy")
    plt.ylabel("Hit Rate (%)")
    plt.tight_layout()
    plt.savefig(f"{OUTPUT_DIR}/hit_rate.png")
    plt.close()

    # Chart 2: Hits and Misses
    plt.figure(figsize=(9, 5))
    x = range(len(data))
    width = 0.35

    plt.bar(
        [i - width / 2 for i in x],
        data["Hits"],
        width,
        label="Hits"
    )

    plt.bar(
        [i + width / 2 for i in x],
        data["Misses"],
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

    # Chart 3: Evictions
    plt.figure(figsize=(9, 5))
    plt.bar(policies, data["Evictions"])
    plt.title("Evictions Comparison")
    plt.xlabel("Cache Policy")
    plt.ylabel("Number of Evictions")
    plt.tight_layout()
    plt.savefig(f"{OUTPUT_DIR}/evictions.png")
    plt.close()

    print("Charts generated successfully.")
    print(f"Output directory: {OUTPUT_DIR}")


if __name__ == "__main__":
    main()