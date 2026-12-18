# ⚙️ ADAPTIVE CACHE ENGINE

[![C++](https://img.shields.io/badge/C++-17-blue.svg)](https://isocpp.org/)
[![CMake](https://img.shields.io/badge/CMake-3.10%2B-green.svg)](https://cmake.org/)
![Platform](https://img.shields.io/badge/Platform-Linux-lightgrey.svg)

> A C++17 cache simulation engine for implementing and comparing replacement policies, featuring an adaptive strategy and performance analysis tools.

---

# 🗂 Table of Contents

- [📖 About the Project](#-about-the-project)
- [✨ Features](#-features)
- [🧠 Cache Replacement Policies](#-cache-replacement-policies)
- [🔬 Workload Simulation](#-workload-simulation)
- [📊 Performance Evaluation](#-performance-evaluation)
- [📁 Project Architecture](#-project-architecture)
- [📥 Installation](#-installation)
- [💻 Usage](#-usage)
- [🛠️ Technologies Used](#️-technologies-used)
- [🎯 Programming Concepts](#-programming-concepts)

---

# 📖 About the Project

**ADAPTIVE CACHE ENGINE** is a C++17 project designed to simulate cache operations and evaluate different cache replacement algorithms.

The engine implements FIFO, LRU, LFU, and an adaptive replacement policy. It also provides workload simulation, performance comparison, CSV export, and chart generation.

---

# ✨ Features

| Feature | Description |
|---|---|
| Cache Management | Create, insert, retrieve, remove, and clear cache entries. |
| Multiple Policies | Supports FIFO, LRU, LFU, and ADAPTIVE. |
| Workload Simulation | Generate and execute predefined workloads. |
| Performance Comparison | Compare policies under identical conditions. |
| Statistics | Track hits, misses, evictions, and hit rate. |
| CSV Export | Save comparison results for further analysis. |
| Visualization | Generate performance charts using Python. |

---

# 🧠 Cache Replacement Policies

| Policy | Description |
|---|---|
| **FIFO** | Replaces the oldest inserted entry. |
| **LRU** | Replaces the least recently accessed entry. |
| **LFU** | Replaces the least frequently accessed entry. |
| **ADAPTIVE** | Uses an adaptive strategy to select between replacement policies. |

---

# 🔬 Workload Simulation

The engine provides different workload scenarios to evaluate cache behavior:

- **Repeated Hot Set** — Repeatedly accesses a small group of entries.
- **Sequential Scan** — Accesses a sequence of different entries.
- **Changing Hot Set** — Changes the frequently accessed entries over time.

---

# 📊 Performance Evaluation

The engine compares policies using the following metrics:

| Metric | Description |
|---|---|
| Hits | Successful cache accesses. |
| Misses | Unsuccessful cache accesses. |
| Hit Rate | Percentage of successful GET requests. |
| Evictions | Number of removed cache entries. |
| Policy Switches | Number of adaptive policy changes. |

### Example Results

Cache Capacity: **3**  
Total Operations: **200**  
Workload: **Repeated Hot Set**

| Policy | Hits | Misses | Evictions | Hit Rate |
|---|---:|---:|---:|---:|
| FIFO | 66 | 134 | 131 | 33.00% |
| LRU | 132 | 68 | 65 | 66.00% |
| LFU | 132 | 68 | 65 | 66.00% |
| ADAPTIVE | 100 | 100 | 97 | 50.00% |

---

# 📁 Project Architecture

The project is organized into independent modules:

| Module | Responsibility |
|---|---|
| `cache` | Cache management and operations. |
| `policies` | Replacement algorithm implementations. |
| `adaptive` | Adaptive policy management. |
| `data_structures` | Supporting data structures. |
| `workload` | Workload generation and execution. |
| `cli` | Command-line interface. |
| `csv` | Exporting comparison results. |
| `tools` | Performance visualization scripts. |
| `tests` | Project testing. |

---

# 📥 Installation

## Prerequisites

- C++17-compatible compiler
- CMake 3.10+
- Git
- Python 3
- Matplotlib

## Clone Repository

```bash
git clone https://github.com/mahdidehnavi/ADAPTIVE-CACHE-ENGINE.git
cd ADAPTIVE-CACHE-ENGINE
```

## Build

```bash
cmake -S . -B build
cmake --build build -j2
```

## Run

```bash
./build/a
```

---

# 💻 Usage

The interactive CLI supports the following commands:

| Command | Description |
|---|---|
| `CREATE <capacity>` | Create a cache. |
| `PUT <key> <value>` | Insert or update an entry. |
| `GET <key>` | Retrieve an entry. |
| `REMOVE <key>` | Remove an entry. |
| `MODE <policy>` | Change replacement mode. |
| `CLEAR` | Clear the cache. |
| `DISPLAY` | Display cache contents. |
| `STATS` | Display cache statistics. |
| `REPLAY <workload>` | Replay a workload. |
| `SEED <scenario> <count>` | Generate a workload. |
| `COMPARE` | Compare replacement policies. |
| `HELP` | Display available commands. |
| `EXIT` | Exit the application. |

### Example

```text
CREATE 3
SEED REPEATED 200
COMPARE
EXIT
```

## CSV Export & Charts

Comparison results are automatically saved to:

```text
results/comparison.csv
```

Generate performance charts using:

```bash
python3 tools/plot_results.py
```

Generated charts:

- `hit_rate.png`
- `hits_misses.png`
- `evictions.png`

Charts are saved in `results/charts/`.

---

# 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Core implementation |
| CMake | Build system |
| STL | Data structures and utilities |
| Python 3 | Data visualization |
| Matplotlib | Chart generation |
| CSV | Experimental data storage |
| Git & GitHub | Version control |

---

# 🎯 Programming Concepts

- Object-Oriented Programming
- Data Structures and Algorithms
- Cache Replacement Algorithms
- Adaptive Algorithm Selection
- Time and Space Complexity
- Modular Software Architecture
- File Handling
- Performance Analysis

---

## ⭐ Support

If you find this project useful, consider giving it a ⭐ on GitHub!
