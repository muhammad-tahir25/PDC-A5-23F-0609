import csv
from statistics import median


# Calculate speedup
def speedup(ts, tp):
    return ts / tp


# Calculate efficiency
def efficiency(s, p):
    return s / p


# Calculate parallel cost
def cost(p, tp):
    return p * tp


# Calculate total overhead
def overhead(p, tp, ts):
    return p * tp - ts


# Calculate Amdahl's estimated serial fraction
def serial_fraction(s, p):
    if p == 1:
        return None

    return (1 / s - 1 / p) / (1 - 1 / p)


def main():
    timings = {}

    # Read all raw timing measurements
    with open("results/raw_timings.csv", "r") as file:
        reader = csv.DictReader(file)

        for row in reader:
            workload = row["workload"]
            n = int(row["n"])
            p = int(row["p"])
            t = float(row["time_sec"])

            # Group repeated runs by workload, size and p
            key = (workload, n, p)

            if key not in timings:
                timings[key] = []

            timings[key].append(t)

    # Create output CSV file
    with open("results/metrics.csv", "w", newline="") as file:
        writer = csv.writer(file)

        writer.writerow([
            "n", "p", "ts", "tp", "speedup",
            "efficiency", "cost", "overhead",
            "serial_fraction"
        ])

        # Print formatted table header
        print(
            f"{'n':>10} {'p':>3} {'Ts':>10} {'Tp':>10} "
            f"{'Speedup':>9} {'Eff':>9} {'Cost':>10} "
            f"{'Overhead':>10} {'Fraction':>9}"
        )

        print("-" * 100)

        for workload, n, p in sorted(timings):

            # Only calculate metrics for parallel runs
            if workload != "parallel":
                continue

            # Calculate median serial and parallel times
            ts = median(timings[("serial", n, 1)])
            tp = median(timings[("parallel", n, p)])

            # Calculate all five performance metrics
            s = speedup(ts, tp)
            e = efficiency(s, p)
            c = cost(p, tp)
            o = overhead(p, tp, ts)
            f = serial_fraction(s, p)

            # Save metrics to CSV
            writer.writerow([
                n, p, ts, tp, s, e, c, o, f
            ])

            # Amdahl fraction is undefined for p = 1
            fraction = "N/A" if f is None else f"{f:.4f}"

            # Print formatted results
            print(
                f"{n:>10} {p:>3} {ts:>10.6f} "
                f"{tp:>10.6f} {s:>9.4f} {e:>9.4f} "
                f"{c:>10.4f} {o:>10.4f} {fraction:>9}"
            )

    print("\nMetrics saved successfully.")


if __name__ == "__main__":
    main()
