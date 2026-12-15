#pragma once

#include <string>

#include "policies/ReplacementPolicy.hpp"
#include "workload/Workload.hpp"

struct WorkloadRunResult {
    std::string workloadName;
    std::string policyName;
    int totalOperations = 0;
    int getRequests = 0;
    int hits = 0;
    int misses = 0;
    int evictions = 0;
    int policySwitches = 0;
    double hitRate = 0.0; // درصد، بین 0 تا 100
};

class WorkloadRunner {
public:
    static WorkloadRunResult Run(
        const Workload& workload,
        int cacheCapacity,
        PolicyType policy,
        bool loadOnMiss = true
    );

    static std::string PolicyName(PolicyType policy);
};