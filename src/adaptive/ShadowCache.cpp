#include "adaptive/ShadowCache.hpp"
#include "policies/FIFOPolicy.hpp"
#include "policies/LRUPolicy.hpp"
#include "policies/LFUPolicy.hpp"

#include <memory>

void ShadowCache::SetShadowCache(int capacity, PolicyType type){
    this->capacity = capacity;

    if (type == PolicyType::FIFO) {
        policy = std::make_unique<FIFOPolicy>();
    }
    else if (type == PolicyType::LRU) {
        policy = std::make_unique<LRUPolicy>();
    }
    else if (type == PolicyType::LFU) {
        policy = std::make_unique<LFUPolicy>();
    }    
}
bool ShadowCache::Get(const Key& key) {

    // Check Hit
    if (policy->contains(key)) {
        ++hits;
        policy->onAccess(key);
        return true;
    }

    // Check Miss
    ++misses;

    // Eviction if full
    if (policy->size() == capacity) {
        policy->evict();
    }

    // Insert missed key
    policy->onInsert(key);

    return false;
}

void ShadowCache::Clear() {
    policy->clear();
    hits = 0;
    misses = 0;
}

int ShadowCache::getHits() const {
    return hits;
}

int ShadowCache::getMisses() const {
    return misses;
}

double ShadowCache::getHitRate() const {
    int total = hits + misses;

    if (total == 0) {
        return 0.0;
    }

    return static_cast<double>(hits) / total;
}