# CSV Reporting and Charts

The C++ executable runs the three workload patterns at cache capacities 2, 3, 4 and 5, compares FIFO, LRU and ADAPTIVE on the same request sequence, and appends the measured results to `results/workload_results_full.csv`.

Each comparison writes three rows (one per algorithm). Each comparison gets a unique `Run_ID`, so repeated program executions are preserved instead of overwriting earlier results.

## Build and run

Run these commands from the repository root:

```bash
cmake -S . -B build
cmake --build build -j2
./build/a
```

## Install chart dependency

On Ubuntu:

```bash
sudo apt update
sudo apt install python3-matplotlib
```

## Generate charts

From the repository root:

```bash
python3 tools/plot_results.py
```

Charts are written to `results/charts/` and are generated only from rows present in the CSV file.

To use a different fixed capacity for the algorithm/workload comparison charts:

```bash
python3 tools/plot_results.py --capacity 3
```

To use another CSV path or output folder:

```bash
python3 tools/plot_results.py --csv results/workload_results_full.csv --output-dir results/charts
```

## CSV columns

- `Run_ID`: unique identifier for one workload/capacity comparison.
- `Run_Timestamp`: date and time of the comparison.
- `Workload_Name` and `Workload_Description`: scenario identity and explanation.
- `Algorithm_Name`: FIFO, LRU or ADAPTIVE.
- `Cache_Capacity_Entries`: number of entries the cache can hold.
- `Total_Operations_Count`: PUT + GET + REMOVE operations in the workload.
- `GET_Requests_Count`: GET operations; denominator for hit/miss rates.
- `Cache_Hits_Count`, `Cache_Misses_Count`: successful and unsuccessful GETs.
- `Hit_Rate_Percent`, `Miss_Rate_Percent`: percentages over GET requests.
- `Evictions_Count`: entries evicted to make room for new entries.
- `Adaptive_Policy_Switches_Count`: policy changes reported by Adaptive.
