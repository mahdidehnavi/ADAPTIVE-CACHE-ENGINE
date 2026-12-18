// #include <iostream>
// #include "cache/Cache.hpp"

// int main() {
//     Cache cache;
//     cache.Create(2);
//     // cache.SetModeAdaptive();

//     int value;

//     cache.Put("A", 10);
//     cache.Put("B", 20);

//     std::cout << "Initial policy: FIFO\n\n";

//     cache.Get("A", value);
//     cache.Get("B", value);
//     cache.Get("A", value);
//     cache.Get("C", value);
//     cache.Get("A", value);

//     std::cout << "After evaluation:\n";
//     std::cout << "Switch count: "
//               << cache.GetSwitchCount() << '\n';

//     return 0;
// }

#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "csv/csv.hpp"
#include "workload/WorkloadComparator.hpp"
#include "workload/WorkloadGenerator.hpp"

namespace {

void printScenario(
    const Workload& workload,
    int cacheCapacity,
    const std::string& requestDescription
) {
    std::cout << "\n==================================================\n";

    std::cout << "WORKLOAD: "
              << workload.getName() << '\n';

    std::cout << "Cache capacity: "
              << cacheCapacity << '\n';

    std::cout << "Requests: "
              << requestDescription << '\n';

    std::cout << "Total operations: "
              << workload.size() << '\n';

    std::cout << "--------------------------------------------------\n";

    const std::vector<WorkloadComparisonRow> rows =
        WorkloadComparator::Compare(
            workload,
            cacheCapacity
        );

    std::cout << std::left
              << std::setw(12) << "Policy"
              << std::right
              << std::setw(9) << "Hits"
              << std::setw(9) << "Misses"
              << std::setw(12) << "Evictions"
              << std::setw(12) << "Hit Rate"
              << std::setw(12) << "Switches"
              << '\n';

    for (const WorkloadComparisonRow& row : rows) {

        const WorkloadRunResult& result = row.result;

        std::cout << std::left
                  << std::setw(12)
                  << result.policyName

                  << std::right
                  << std::setw(9)
                  << result.hits

                  << std::setw(9)
                  << result.misses

                  << std::setw(12)
                  << result.evictions

                  << std::setw(11)
                  << std::fixed
                  << std::setprecision(2)
                  << result.hitRate
                  << '%'

                  << std::setw(12)
                  << result.policySwitches

                  << '\n';
    }

    CSVExporter::AppendComparison(
        "results/workload_results.csv",
        cacheCapacity,
        rows
    );

    std::cout << "\n[CSV] Results saved successfully!\n";
}

} // namespace


int main() {

    try {

        std::cout << "ADAPTIVE CACHE ENGINE - WORKLOAD DEMO\n";

        std::cout << "Comparing FIFO, LRU and ADAPTIVE\n";


        // ==========================================
        // Scenario 1: Repeated Hot Set
        // ==========================================

        const Workload repeated =
            WorkloadGenerator::GenerateRepeatedHotSet(4, 1000);

        printScenario(
            repeated,
            3,
            "ABCABDABCABD repeated (1000 requests)"
        );


        // ==========================================
        // Scenario 2: Sequential Scan
        // ==========================================

        const Workload sequential =
            WorkloadGenerator::GenerateSequentialScan(4, 100);

        printScenario(
            sequential,
            4,
            "PUT HOT_0..HOT_3, GET A..scan keys, then GET HOT keys"
        );


        // ==========================================
        // Scenario 3: Changing Hot Set
        // ==========================================

        const Workload changing =
            WorkloadGenerator::GenerateChangingHotSet(4, 120);

        printScenario(
            changing,
            4,
            "ABCD hot phase -> WXYZ hot phase (120 requests per phase)"
        );


        // ==========================================
        // Finished
        // ==========================================

        std::cout << "\n==================================================\n";

        std::cout << "All workloads finished successfully.\n";

        std::cout << "CSV file: results/workload_results.csv\n";

        return 0;
    }

    catch (const std::exception& error) {

        std::cerr << "\nERROR: "
                  << error.what()
                  << '\n';

        return 1;
    }
}