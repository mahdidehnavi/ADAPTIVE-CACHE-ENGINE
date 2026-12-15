#include "adaptive/AdaptiveController.hpp"


void AdaptiveController::CreatShadowCache(int capacity){
    shadowFIFO.SetShadowCache(capacity,PolicyType::FIFO);
    shadowLRU.SetShadowCache(capacity, PolicyType::LRU);
    window.SetWindow(100);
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

    std::vector<Key> requests = window.getRequests();

    for (const Key& key : requests) {
        shadowFIFO.Get(key);
        shadowLRU.Get(key);
    }

    requestsSinceEvaluation = 0;

    if (shadowFIFO.getHits() > shadowLRU.getHits()) {
        return PolicyType::FIFO;
    }

    if (shadowLRU.getHits() > shadowFIFO.getHits()) {
        return PolicyType::LRU;
    }

    return currentPolicy;
}

void AdaptiveController::clear() {
    window.clear();

    shadowFIFO.Clear();
    shadowLRU.Clear();

    requestsSinceEvaluation = 0;
}