# PDC-A5-23F-0609 — Parallel Performance Analyzer

**Course:** Parallel & Distributed Computing (PDC)
**Student:** Muhammad Tahir — Roll No. 23F-0609
**Repository:** https://github.com/muhammad-tahir25/PDC-A5-23F-0609

## Description

This project measures how well a simple workload scales when it is spread across multiple worker processes. A serial implementation and a parallel implementation are timed for several problem sizes and worker counts. A metrics engine then computes speedup, efficiency, cost, total overhead and the Amdahl serial fraction, and a plotting script generates all required figures automatically.

**Chosen workload: Option 1 — Sum of n numbers** (sum of the integers 1..n).

- **Serial version:** a single-threaded loop that adds 1..n. This is the baseline T_S.
- **Parallel version:** Python `multiprocessing.Pool` with p workers. The range is split into p equal chunks, each worker sums its chunk, and the partial sums are combined in the parent process.
- **Experiment:** p = 1, 2, 4, 8 and n = 10^6, 10^7, 10^8. Every configuration is run 5 times and the median time is used. Every result is verified against the formula n(n+1)/2.

## Machine specifications

| Item | Value |
|---|---|
| CPU model | AMD Ryzen 5 PRO 5650U with Radeon Graphics |
| Cores / threads | 6 physical cores / 12 logical threads |
| RAM | 15.3 GB (16 GB installed) |
| OS | Windows 11 (version 10.0.26300) |
| Python | 3.11.0 |

## Project structure

```
PDC-A5-23F-0609/
├── question1/              MPI point-to-point programs (Q1a, Q1b, Q1c)
├── question2/              MPI collective programs (Q2a, Q2b, Q2c)
├── question3/              Parallel Performance Analyzer
│   ├── src/
│   │   ├── main.py         runs everything end-to-end
│   │   ├── metrics.py      computes the performance metrics
│   │   └── plot.py         generates the figures
│   ├── results/
│   │   ├── raw_timings.csv
│   │   └── metrics.csv
│   ├── figures/            all generated plots
│   └── requirements.txt
├── README.md
└── .gitignore
```

## Installation and usage

```bash
cd question3
pip install -r requirements.txt
python src/main.py
```

This single command runs the timing experiments, writes `results/raw_timings.csv`, computes `results/metrics.csv`, prints the metrics table and saves all five figures to `figures/`. Run it from inside the `question3` folder. The 10^8 runs take several minutes.

## Results

Ts = serial time, Tp = parallel time (median of 5 runs).

| n | p | Ts (s) | Tp (s) | Speedup | Efficiency | Cost (s) | Overhead (s) | Serial fraction |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1,000,000 | 1 | 0.0392 | 0.0462 | 0.8470 | 0.8470 | 0.0462 | 0.0071 | N/A |
| 1,000,000 | 2 | 0.0392 | 0.0305 | 1.2823 | 0.6412 | 0.0611 | 0.0219 | 0.5597 |
| 1,000,000 | 4 | 0.0392 | 0.0351 | 1.1141 | 0.2785 | 0.1406 | 0.1014 | 0.8635 |
| 1,000,000 | 8 | 0.0392 | 0.0408 | 0.9599 | 0.1200 | 0.3263 | 0.2871 | 1.0477 |
| 10,000,000 | 1 | 0.3934 | 0.4233 | 0.9292 | 0.9292 | 0.4233 | 0.0300 | N/A |
| 10,000,000 | 2 | 0.3934 | 0.2282 | 1.7241 | 0.8621 | 0.4563 | 0.0629 | 0.1600 |
| 10,000,000 | 4 | 0.3934 | 0.2516 | 1.5636 | 0.3909 | 1.0063 | 0.6130 | 0.5194 |
| 10,000,000 | 8 | 0.3934 | 0.3239 | 1.2145 | 0.1518 | 2.5911 | 2.1978 | 0.7981 |
| 100,000,000 | 1 | 4.3747 | 3.9736 | 1.1009 | 1.1009 | 3.9736 | -0.4011 | N/A |
| 100,000,000 | 2 | 4.3747 | 2.2861 | 1.9136 | 0.9568 | 4.5722 | 0.1975 | 0.0452 |
| 100,000,000 | 4 | 4.3747 | 2.6500 | 1.6508 | 0.4127 | 10.6000 | 6.2254 | 0.4744 |
| 100,000,000 | 8 | 4.3747 | 2.4576 | 1.7801 | 0.2225 | 19.6607 | 15.2860 | 0.4992 |

## Figures

### Execution time vs. number of workers
![Execution time](question3/figures/execution_time.png)

### Speedup vs. number of workers (with ideal linear speedup)
![Speedup](question3/figures/speedup.png)

### Efficiency vs. number of workers
![Efficiency](question3/figures/efficiency.png)

### Total overhead vs. number of workers
![Overhead](question3/figures/overhead.png)

### Dashboard (all four plots)
![Dashboard](question3/figures/dashboard.png)

## Analysis

The results show that parallelising a cheap, memory-light computation gives only modest gains. Speedup is far below the ideal linear line for every problem size. For n = 10^6 the best speedup is only about 1.28 at p = 2, and at p = 8 the parallel version is actually slower than the serial one (S = 0.96). For n = 10^8 the best speedup is about 1.91 at p = 2, and the curve then flattens at roughly 1.65 to 1.78 for p = 4 and p = 8.

The main reason is **parallel overhead**. Each run creates a new process pool, which means process start-up, sending the chunk bounds to the workers, and collecting the partial results through inter-process communication. These costs are paid in full no matter how small the chunk is. The total overhead T_o = p·T_P − T_S grows quickly with p, from about 0.007 s at p = 1 to about 15.3 s at p = 8 for n = 10^8. This is also why the cost p·T_P keeps rising: more workers are paid for, but the useful work does not shrink in proportion.

**Efficiency** E = S/p falls steadily as p increases. For n = 10^8 it is about 0.96 at p = 2 but only about 0.22 at p = 8. This is the usual trend: adding workers to a fixed problem size reduces efficiency. Efficiency does improve as n grows at a fixed p (for p = 8: 0.12, 0.15, 0.22 for n = 10^6, 10^7, 10^8), because the fixed overhead is spread over more useful computation. This is the idea behind isoefficiency: to keep E constant while p grows, the problem size must grow too.

**Scalability limits** show up in the Amdahl serial fraction f. It rises from about 0.05 at p = 2 to about 0.50 at p = 8 for n = 10^8. A truly serial fraction would stay constant, so this rise means f is absorbing overhead and hardware limits. The machine has 6 physical cores and 12 logical threads, so p = 2 and p = 4 fit on separate physical cores and the poor scaling there is mostly overhead, not a lack of cores. At p = 8 the workers exceed the 6 physical cores, so some of them share a core through simultaneous multithreading (SMT), which gives much less than a full extra core of throughput for a compute-bound loop. This is why speedup does not improve from p = 4 to p = 8. The CPU is also a low-power laptop processor, so the clock speed per core is likely to drop when many cores are busy, which limits scaling further. Overall, the speedup curve implies that only part of the program's run time is truly parallel and scalable, and that this workload needs a larger problem size or less per-run overhead to scale further.

One anomaly: for n = 10^8 at p = 1 the parallel time is slightly lower than the serial time (negative overhead). This is most likely run-to-run timing noise, such as CPU frequency changes and background processes, and not a real speedup.
