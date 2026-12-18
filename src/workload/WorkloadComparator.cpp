#include "workload/WorkloadComparator.hpp"

#include <stdexcept>

std::vector<WorkloadComparisonRow> WorkloadComparator::Compare(
    const Workload& workload,
    int cacheCapacity,
    bool loadOnMiss
) {
    if (cacheCapacity <= 0) {
        throw std::invalid_argument("Cache capacity must be positive");
    }

    const PolicyType policies[] = {
        PolicyType::FIFO,
        PolicyType::LRU,
        PolicyType::LFU,
        PolicyType::ADAPTIVE
    };

    std::vector<WorkloadComparisonRow> results;
    results.reserve(4);

    for (PolicyType policy : policies) {
        WorkloadComparisonRow row;
        row.policy = policy;
        row.result = WorkloadRunner::Run(
            workload,
            cacheCapacity,
            policy,
            loadOnMiss
        );
        results.push_back(row);
    }
    return results;
}