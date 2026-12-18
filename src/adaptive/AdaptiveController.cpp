#include "adaptive/AdaptiveController.hpp"
#include <algorithm>
void AdaptiveController::CreatShadowCache(int capacity) {
    shadowFIFO.SetShadowCache(capacity, PolicyType::FIFO);
    shadowLRU.SetShadowCache(capacity, PolicyType::LRU);
    shadowLFU.SetShadowCache(capacity, PolicyType::LFU);

    window.SetWindow(10);
    E=3;
}

void AdaptiveController::recordGet(const Key& key) {
    window.add(key);
    ++requestsSinceEvaluation;
}

bool AdaptiveController::shouldEvaluate() const {
    return window.isFull() &&
           requestsSinceEvaluation >= E;
}

PolicyType AdaptiveController::evaluate(PolicyType currentPolicy) {
    shadowFIFO.Clear();
    shadowLRU.Clear();
    shadowLFU.Clear();

    std::vector<Key> requests = window.getRequests();

    for (const Key& key : requests) {
        shadowFIFO.Get(key);
        shadowLRU.Get(key);
        shadowLFU.Get(key);
    }

    requestsSinceEvaluation = 0;

    int fifoHits = shadowFIFO.getHits();
    int lruHits = shadowLRU.getHits();
    int lfuHits = shadowLFU.getHits();

    int maxHits = std::max({fifoHits, lruHits, lfuHits});

    if (fifoHits == maxHits && currentPolicy == PolicyType::FIFO)
        return PolicyType::FIFO;

    if (lruHits == maxHits && currentPolicy == PolicyType::LRU)
        return PolicyType::LRU;

    if (lfuHits == maxHits && currentPolicy == PolicyType::LFU)
        return PolicyType::LFU;

    if (fifoHits == maxHits)
        return PolicyType::FIFO;

    if (lruHits == maxHits)
        return PolicyType::LRU;

    return PolicyType::LFU;
}

void AdaptiveController::clear() {
    window.clear();

    shadowFIFO.Clear();
    shadowLRU.Clear();
    shadowLFU.Clear();

    requestsSinceEvaluation = 0;
}