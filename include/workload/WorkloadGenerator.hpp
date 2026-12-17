#pragma once
#include "workload/Workload.hpp"

class WorkloadGenerator {
public:

    static Workload GenerateRepeatedHotSet(
        int hotSetSize = 4,
        int requestCount = 12,
        unsigned int seed = 1
    );

    static Workload GenerateSequentialScan(
        int cacheCapacity,
        int scanLength = 16,
        int initialHotSetSize = -1
    );

    static Workload GenerateChangingHotSet(
        int hotSetSize = 4,
        int requestsPerPhase = 10,
        unsigned int seed = 1
    );

    static Workload GenerateRandom(
        int requestCount,
        int keyCount,
        unsigned int seed
    );
};