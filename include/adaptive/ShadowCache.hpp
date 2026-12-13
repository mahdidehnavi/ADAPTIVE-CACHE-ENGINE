#ifndef SHADOW_CACHE
#define SHADOW_CACHE

#include "include/policies/FIFOPolicy.hpp"
#include "include/policies/LRUPolicy.hpp"
#include <memory>

class ShadowCache {
private:
    int capacity = 0;
    int hits = 0;
    int misses = 0;

    std::unique_ptr<ReplacementPolicy> policy;

public:
    void SetShadowCache(int capacity, PolicyType type);

    bool Get(const Key& key);

    void Clear();

    int getHits() const;
    int getMisses() const;
    double getHitRate() const;
};
#endif /* SHADOW_CACHE */
