#pragma once

#include <string>
#include <vector>

#include "workload/WorkloadComparator.hpp"

class CSVExporter {
public:
    // Appends one comparison (FIFO, LRU, ADAPTIVE) to a CSV file.
    // A new Run_ID is generated for each workload/capacity comparison.
    static void AppendComparison(
        const std::string& filePath,
        int cacheCapacity,
        const std::vector<WorkloadComparisonRow>& results
    );
};
