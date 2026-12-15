#pragma once

#include <vector>

#include "workload/WorkloadRunner.hpp"

struct WorkloadComparisonRow {
    PolicyType policy;
    WorkloadRunResult result;
};

class WorkloadComparator {
public:
    static std::vector<WorkloadComparisonRow> Compare(
        const Workload& workload,
        int cacheCapacity,
        bool loadOnMiss = true
    );
}; 