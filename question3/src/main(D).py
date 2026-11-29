import metrics
import plot
import multiprocessing as mp
import time
import csv
from statistics import median


# Serial summation of a range
def sum_range(bounds):
    start, end = bounds
    total = 0

    for i in range(start, end):
        total += i

    return total


# Parallel summation using p worker processes
def parallel_sum(n, p):
    chunk = n // p
    ranges = []

    # Divide workload among workers
    for i in range(p):
        start = i * chunk + 1
        end = start + chunk

        # Last worker handles remaining numbers
        if i == p - 1:
            end = n + 1

        ranges.append((start, end))

    # Create p independent worker processes
    with mp.Pool(p) as pool:

        # Blocking operation: distribute tasks and wait
        partial_sums = pool.map(sum_range, ranges)

    # Combine all partial sums
    total = 0

    for value in partial_sums:
        total += value

    return total


# Perform all timing experiments
def main():
    sizes = [1000000, 10000000, 100000000]
    workers = [1, 2, 4, 8]

    # Open CSV file for raw timing measurements
    with open("results/raw_timings.csv", "w", newline="") as file:
        writer = csv.writer(file)

        writer.writerow(
            ["workload", "n", "p", "run", "time_sec"]
        )

        for n in sizes:
            expected = n * (n + 1) // 2
            times = []

            # Run serial implementation five times
            for run in range(1, 6):
                start = time.perf_counter()

                result = sum_range((1, n + 1))

                elapsed = time.perf_counter() - start

                # Verify result outside timed section
                if result != expected:
                    raise ValueError("Incorrect serial result")

                times.append(elapsed)

                writer.writerow(
                    ["serial", n, 1, run, elapsed]
                )

            print(f"Serial: n={n}, median={median(times):.6f}s")

            # Test all worker counts
            for p in workers:
                times = []

                # Repeat each configuration five times
                for run in range(1, 6):
                    start = time.perf_counter()

                    result = parallel_sum(n, p)

                    elapsed = time.perf_counter() - start

                    # Verify parallel result
                    if result != expected:
                        raise ValueError("Incorrect parallel result")

                    times.append(elapsed)

                    writer.writerow(
                        ["parallel", n, p, run, elapsed]
                    )

                print(
                    f"Parallel: n={n}, p={p}, "
                    f"median={median(times):.6f}s"
                )

                file.flush()

    print("Raw timings saved successfully.")


if __name__ == "__main__":

    # Part A: Run timing experiments
    main()

    # Part B: Calculate performance metrics
    metrics.main()

    # Part C: Generate all performance graphs
    plot.main()
