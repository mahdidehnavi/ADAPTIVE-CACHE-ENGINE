# ⚙️ ADAPTIVE CACHE ENGINE

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.10%2B-green.svg)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-lightgrey.svg)

> A C++17 cache simulation engine for implementing, testing, and comparing cache replacement policies, featuring an adaptive strategy and performance analysis tools.

---

## 🗂 Table of Contents

- [About](#-about)
- [Features](#-features)
- [Replacement Policies](#-replacement-policies)
- [Workload Simulation](#-workload-simulation)
- [Performance Analysis](#-performance-analysis)
- [Project Architecture](#-project-architecture)
- [Installation](#-installation)
- [CLI Commands](#-cli-commands)
- [Technologies](#-technologies)
- [Programming Concepts](#-programming-concepts)

---

## 📖 About

**Adaptive Cache Engine** is a C++17 project developed to simulate cache behavior and evaluate different cache replacement strategies under various workloads.

It implements FIFO, LRU, LFU, and an adaptive policy that can switch between strategies based on workload behavior.

The project provides an interactive command-line interface, workload simulation, performance comparison, CSV export, and chart generation.

---

## ✨ Features

- Configurable cache capacity.
- Cache operations: PUT, GET, REMOVE, and CLEAR.
- Multiple cache replacement policies.
- Adaptive policy selection.
- Predefined workload generation and replay.
- Performance comparison between policies.
- Cache statistics and eviction tracking.
- CSV export of experimental results.
- Automatic performance chart generation.

---

## 🧠 Replacement Policies

| Policy | Description |
|---|---|
| **FIFO** | Replaces the oldest inserted entry. |
| **LRU** | Replaces the least recently accessed entry. |
| **LFU** | Replaces the least frequently accessed entry. |
| **ADAPTIVE** | Dynamically selects a replacement strategy based on workload behavior. |

---

## 🔬 Workload Simulation

The engine provides predefined workloads to evaluate cache performance under different access patterns:

- **Repeated Hot Set:** Frequently accesses a small group of entries.
- **Sequential Scan:** Accesses a sequence of different entries.
- **Changing Hot Set:** Changes frequently accessed entries over time.

These workloads help analyze how replacement policies respond to different access patterns.

---

## 📊 Performance Analysis

The engine evaluates policies using the following metrics:

| Metric | Description |
|---|---|
| Hits | Successful cache accesses. |
| Misses | Unsuccessful cache accesses. |
| Hit Rate | Percentage of successful GET requests. |
| Evictions | Number of removed cache entries. |
| Policy Switches | Number of adaptive policy changes. |

Hit Rate is calculated as:

\[
Hit\ Rate = \frac{Hits}{GET\ Requests} \times 100
\]

### Example Results

Example comparison using a cache capacity of 3 and 200 requests:

| Policy | Hits | Misses | Evictions | Hit Rate |
|---|---:|---:|---:|---:|
| FIFO | 66 | 134 | 131 | 33.00% |
| LRU | 132 | 68 | 65 | 66.00% |
| LFU | 132 | 68 | 65 | 66.00% |
| ADAPTIVE | 100 | 100 | 97 | 50.00% |

---

## 📁 Project Architecture

The project follows a modular architecture, separating cache management, replacement algorithms, workload simulation, and performance analysis.

| Module | Responsibility |
|---|---|
| **Cache** | Manages cache entries and basic operations. |
| **Policies** | Implements FIFO, LRU, and LFU replacement algorithms. |
| **Adaptive** | Handles adaptive replacement strategy and policy selection. |
| **Data Structures** | Provides supporting data structures. |
| **Workload** | Generates, executes, and compares workloads. |
| **CLI** | Provides an interactive command-line interface. |
| **CSV** | Exports performance results for further analysis. |
| **Tools** | Generates charts from experimental data. |
| **Tests** | Contains tests for project components. |

The separation of these modules improves code organization, maintainability, and extensibility.

---

## 📥 Installation

### Prerequisites

- C++17-compatible compiler
- CMake 3.10+
- Git
- Python 3
- Matplotlib (for charts)

### Clone

```bash
git clone https://github.com/mahdidehnavi/ADAPTIVE-CACHE-ENGINE.git
cd ADAPTIVE-CACHE-ENGINE
```

### Build

```bash
cmake -S . -B build
cmake --build build -j2
```

### Run

```bash
./build/a
```

---

## 💻 CLI Commands

| Command | Description |
|---|---|
| `CREATE <capacity>` | Create a cache. |
| `PUT <key> <value>` | Insert or update an entry. |
| `GET <key>` | Retrieve an entry. |
| `REMOVE <key>` | Remove an entry. |
| `MODE <policy>` | Change replacement mode. |
| `CLEAR` | Clear the cache. |
| `DISPLAY` | Display cache contents. |
| `STATS` | Show cache statistics. |
| `REPLAY <workload>` | Replay a workload. |
| `SEED <scenario> <count>` | Generate a workload. |
| `COMPARE` | Compare replacement policies. |
| `HELP` | Show available commands. |
| `EXIT` | Exit the application. |

### Example

```text
CREATE 3
SEED REPEATED 200
COMPARE
EXIT
```

---

## 📈 CSV Export and Visualization

Comparison results are automatically appended to:

```text
results/comparison.csv
```

To generate performance charts:

```bash
python3 tools/plot_results.py
```

Generated charts:

- `hit_rate.png`
- `hits_misses.png`
- `evictions.png`

Charts are saved in `results/charts/`.

---

## 🛠️ Technologies

| Technology | Purpose |
|---|---|
| C++17 | Main programming language |
| CMake | Build system |
| STL | Data structures and utilities |
| Python 3 | Visualization |
| Matplotlib | Chart generation |
| CSV | Result storage |
| Git & GitHub | Version control |

---

## 🎓 Programming Concepts

- Object-Oriented Programming
- Data Structures and Algorithms
- Cache Replacement Strategies
- Adaptive Algorithm Selection
- Time and Space Complexity
- Modular Software Architecture
- File Handling and CSV Processing
- Performance Evaluation

---

## 🚀 Future Improvements

- Additional replacement algorithms.
- More realistic workloads.
- Improved adaptive selection mechanisms.
- Expanded performance metrics.
- More advanced visualizations.
- Graphical cache monitoring.

---

## 🤝 Contributing

Contributions are welcome.

1. Fork the repository.
2. Create a feature branch.
3. Make and test your changes.
4. Submit a Pull Request.

---

## ⭐ Support

If you find this project useful, consider giving it a ⭐ on GitHub!
