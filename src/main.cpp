#include <array>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "csv/csv.hpp"
#include "workload/WorkloadComparator.hpp"
#include "workload/WorkloadGenerator.hpp"

namespace {

constexpr const char* CSV_PATH = "results/workload_results_full.csv";

void printScenario(
    const Workload& workload,
    int cacheCapacity,
    const std::string& requestDescription
) {
    std::cout << "\n==================================================\n";
    std::cout << "WORKLOAD: " << workload.getName() << '\n';
    std::cout << "Cache capacity: " << cacheCapacity << '\n';
    std::cout << "Requests: " << requestDescription << '\n';
    std::cout << "Total operations: " << workload.size() << '\n';
    std::cout << "--------------------------------------------------\n";

    const std::vector<WorkloadComparisonRow> rows =
        WorkloadComparator::Compare(workload, cacheCapacity);

    std::cout << std::left << std::setw(12) << "Policy"
              << std::right << std::setw(9) << "Hits"
              << std::setw(9) << "Misses"
              << std::setw(12) << "Evictions"
              << std::setw(12) << "Hit Rate"
              << std::setw(12) << "Switches" << '\n';

    for (const WorkloadComparisonRow& row : rows) {
        const WorkloadRunResult& result = row.result;
        std::cout << std::left << std::setw(12) << result.policyName
                  << std::right << std::setw(9) << result.hits
                  << std::setw(9) << result.misses
                  << std::setw(12) << result.evictions
                  << std::setw(11) << std::fixed << std::setprecision(2)
                  << result.hitRate << '%'
                  << std::setw(12) << result.policySwitches << '\n';
    }

    CSVExporter::AppendComparison(CSV_PATH, cacheCapacity, rows);
    std::cout << "[CSV] Saved real execution results to " << CSV_PATH << '\n';
}

void runAllCapacities() {
    // A common capacity set makes the capacity-trend charts comparable.
    constexpr std::array<int, 4> capacities{2, 3, 4, 5};

    for (int capacity : capacities) {
        const Workload repeated =
            WorkloadGenerator::GenerateRepeatedHotSet(4, 1000);
        printScenario(
            repeated,
            capacity,
            "ABCABDABCABD repeated; 1000 GET requests"
        );
    }

    for (int capacity : capacities) {
        const Workload sequential =
            WorkloadGenerator::GenerateSequentialScan(capacity, 100);
        printScenario(
            sequential,
            capacity,
            "Preload capacity hot keys, scan 100 unique keys, check hot keys again"
        );
    }

    for (int capacity : capacities) {
        const Workload changing =
            WorkloadGenerator::GenerateChangingHotSet(4, 120);
        printScenario(
            changing,
            capacity,
            "120 GETs from A-D, 120 GETs from W-Z, then final W-Z checks"
        );
    }
}

} // namespace

int main() {
    try {
        std::cout << "ADAPTIVE CACHE ENGINE - CSV EXPERIMENTS\n";
        std::cout << "Policies: FIFO, LRU, ADAPTIVE\n";
        std::cout << "Cache capacities: 2, 3, 4, 5\n";
        std::cout << "Each comparison uses the same workload for all three policies.\n";

        runAllCapacities();

        std::cout << "\n==================================================\n";
        std::cout << "All workload/capacity experiments completed.\n";
        std::cout << "CSV file: " << CSV_PATH << '\n';
        std::cout << "Next: python3 tools/plot_results.py\n";
        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << "\nERROR: " << error.what() << '\n';
        return 1;
    }
}
