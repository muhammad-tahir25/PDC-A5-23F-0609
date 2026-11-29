import csv
import matplotlib.pyplot as plt


# Draw an individual performance graph
def draw_plot(ax, data, metric, title, ylabel):

    # Draw one line for each problem size
    for n in sorted(data):
        rows = sorted(data[n], key=lambda row: row["p"])

        p = [row["p"] for row in rows]
        values = [row[metric] for row in rows]

        ax.plot(p, values, marker="o", label=f"n={n}")

    # Add ideal linear speedup
    if metric == "speedup":
        ax.plot(
            [1, 2, 4, 8],
            [1, 2, 4, 8],
            "--",
            label="Ideal speedup"
        )

    # Set graph title and labels
    ax.set_title(title)
    ax.set_xlabel("Number of workers (p)")
    ax.set_ylabel(ylabel)

    ax.set_xticks([1, 2, 4, 8])
    ax.legend()
    ax.grid(True)


def main():
    data = {}

    # Read metrics from CSV
    with open("results/metrics.csv", "r") as file:
        reader = csv.DictReader(file)

        for row in reader:
            n = int(row["n"])

            # Convert required columns to numeric values
            row["p"] = int(row["p"])

            for key in ["tp", "speedup", "efficiency", "overhead"]:
                row[key] = float(row[key])

            # Group measurements by problem size
            if n not in data:
                data[n] = []

            data[n].append(row)

    # Define all four required plots
    plots = [
        ("tp", "Execution Time vs Workers",
         "Execution time (seconds)", "execution_time"),

        ("speedup", "Speedup vs Workers",
         "Speedup (ratio)", "speedup"),

        ("efficiency", "Efficiency vs Workers",
         "Efficiency (ratio)", "efficiency"),

        ("overhead", "Total Overhead vs Workers",
         "Overhead (worker-seconds)", "overhead")
    ]

    # Generate and save each graph separately
    for metric, title, ylabel, filename in plots:
        fig, ax = plt.subplots()

        draw_plot(ax, data, metric, title, ylabel)

        fig.tight_layout()

        fig.savefig(f"figures/{filename}.png", dpi=150)

        plt.close(fig)

    # Create dashboard containing four subplots
    fig, axes = plt.subplots(2, 2, figsize=(12, 8))

    for i in range(4):
        metric, title, ylabel, filename = plots[i]

        draw_plot(
            axes[i // 2][i % 2],
            data, metric, title, ylabel
        )

    fig.suptitle("Parallel Performance Dashboard")
    fig.tight_layout()

    # Save complete dashboard
    fig.savefig("figures/dashboard.png", dpi=150)

    plt.close(fig)

    print("All five figures generated successfully.")


if __name__ == "__main__":
    main()
