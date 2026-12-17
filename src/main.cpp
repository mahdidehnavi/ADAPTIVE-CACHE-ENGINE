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
// #include <iomanip>
// #include <iostream>
// #include <string>
// #include <vector>

#include "workload/WorkloadComparator.hpp"
#include "workload/WorkloadGenerator.hpp"

// namespace {

// void printScenario(
//     const Workload& workload,
//     int cacheCapacity,
//     const std::string& requestDescription
// ) {
//     std::cout << "\n==================================================\n";
//     std::cout << "WORKLOAD: " << workload.getName() << '\n';
//     std::cout << "Cache capacity: " << cacheCapacity << '\n';
//     std::cout << "Requests: " << requestDescription << '\n';
//     std::cout << "Total operations: " << workload.size() << '\n';
//     std::cout << "--------------------------------------------------\n";

//     const std::vector<WorkloadComparisonRow> rows =
//         WorkloadComparator::Compare(workload, cacheCapacity);

//     std::cout << std::left
//               << std::setw(12) << "Policy"
//               << std::right
//               << std::setw(9) << "Hits"
//               << std::setw(9) << "Misses"
//               << std::setw(12) << "Evictions"
//               << std::setw(12) << "Hit Rate"
//               << std::setw(12) << "Switches"
//               << '\n';

//     for (const WorkloadComparisonRow& row : rows) {
//         std::cout << std::left << std::setw(12)
//                   << row.result.policyName
//                   << std::right << std::setw(9)
//                   << row.result.hits
//                   << std::setw(9)
//                   << row.result.misses
//                   << std::setw(12)
//                   << row.result.evictions
//                   << std::setw(11)
//                   << std::fixed << std::setprecision(2)
//                   << row.result.hitRate << '%'
//                   << std::setw(12)
//                   << row.result.policySwitches
//                   << '\n';
//     }
// }

// } // namespace

// int main() {
//     try {
//         constexpr int capacity = 4;

//         std::cout << "ADAPTIVE CACHE ENGINE - WORKLOAD DEMO\n";
//         std::cout << "Each scenario is executed independently with its configured capacity.\n";

//         // Scenario 1: Repeated Hot Set
//         const Workload repeated =
//             WorkloadGenerator::GenerateRepeatedHotSet(4, 200);

//         printScenario(
//             repeated,
//             3,
//             "ABCABDABCABD (pattern repeated)"
//         );

//         // Scenario 2: Sequential Scan
//         const Workload sequential =
//             WorkloadGenerator::GenerateSequentialScan(capacity, 16);

//         printScenario(
//             sequential,
//             capacity,
//             "PUT HOT_0..HOT_3, GET A..P, then GET HOT_0..HOT_3"
//         );

//         // Scenario 3: Changing Hot Set
//         const Workload changing =
//             WorkloadGenerator::GenerateChangingHotSet(4, 10);

//         printScenario(
//             changing,
//             capacity,
//             "ABCDABCDAB -> WXYZWXYZWX -> WXYZ"
//         );

//         std::cout << "\n==================================================\n";
//         std::cout << "Workload demo finished.\n";

//         return 0;
//     }
//     catch (const std::exception& error) {
//         std::cerr << "Error: " << error.what() << '\n';
//         return 1;
//     }
// }

#include <iostream>
#include "cli/CLI.hpp"

int main() {
    CLI cli;
    cli.Run();

    return 0;
}