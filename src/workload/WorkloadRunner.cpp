#include "workload/WorkloadRunner.hpp"

#include "cache/Cache.hpp"

#include <stdexcept>

std::string WorkloadRunner::PolicyName(PolicyType policy) {
    switch (policy) {
        case PolicyType::FIFO:     return "FIFO";
        case PolicyType::LRU:      return "LRU";
        case PolicyType::ADAPTIVE: return "ADAPTIVE";
        case PolicyType::LFU:      return "LFU";
    }
    return "UNKNOWN";
}

WorkloadRunResult WorkloadRunner::Run(
    const Workload& workload,
    int cacheCapacity,
    PolicyType policy,
    bool loadOnMiss
) {
    if (cacheCapacity <= 0) {
        throw std::invalid_argument("Cache capacity must be positive");
    }

    Cache cache;
    cache.Create(cacheCapacity);

    // Cache::Create با FIFO شروع می‌کند؛ سپس حالت موردنظر انتخاب می‌شود.
    switch (policy) {
        case PolicyType::FIFO:
            cache.SetModeFIFO();
            break;
        case PolicyType::LRU:
            cache.SetModeLRU();
            break;
        case PolicyType::ADAPTIVE:
            cache.SetModeAdaptive(); // سیاست اولیه Adaptive در Cache فعلی FIFO است.
            break;
        case PolicyType::LFU:
            cache.SetModeLFU();
            break;
        default:
            throw std::invalid_argument("Unknown replacement policy");
    }

    for (const WorkloadRequest& request : workload.getRequests()) {
        switch (request.type) {
            case RequestType::PUT:
                cache.Put(request.key, request.value);
                break;

            case RequestType::GET: {
                Value value = request.value;
                const bool found = cache.Get(request.key, value);

                // شبیه‌سازی خواندن از منبع اصلی و پر کردن Cache بعد از Miss.
                if (!found && loadOnMiss) {
                    cache.Put(request.key, request.value);
                }
                break;
            }

            case RequestType::REMOVE:
                cache.Remove(request.key);
                break;
        }
    }

    WorkloadRunResult result;
    result.workloadName = workload.getName();
    result.policyName = PolicyName(policy);
    result.totalOperations = workload.size();
    result.hits = cache.hits;
    result.misses = cache.misses;
    result.getRequests = result.hits + result.misses;
    result.evictions = cache.evictions;
    result.policySwitches = cache.GetSwitchCount();

    if (result.getRequests > 0) {
        result.hitRate = 100.0 * static_cast<double>(result.hits)
                       / static_cast<double>(result.getRequests);
    }

    return result;
}