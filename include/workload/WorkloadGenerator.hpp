#pragma once

#include "workload/Workload.hpp"

class WorkloadGenerator {
public:
    static Workload GenerateRepeatedHotSet(
        int hotSetSize,
        int requestCount,
        unsigned int seed = 1
    );

    static Workload GenerateSequentialScan(
        int cacheCapacity,
        int scanLength,
        int initialHotSetSize = -1
    );

    static Workload GenerateChangingHotSet(
        int hotSetSize,
        int requestsPerPhase,
        unsigned int seed = 1
    );
};
